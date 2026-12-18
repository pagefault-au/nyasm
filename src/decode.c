// Iroha instruction database
// The generator compiled me from the Iroha Instruction Database!
// Please don't edit me directly!  >//w//<
// Copyright (c) 2026 pushfq, anakatt, and contributors
// Database tables adapted for C by the Iroha generator.
// SPDX-License-Identifier: CC-BY-4.0
// https://creativecommons.org/licenses/by/4.0/

#include "internal.h"
#include "decode_tables.inc"
#include "decode_nt.inc"

static Iroha_Byte_Units iroha_byte_units(const uint8_t *text, const Iroha_Decode_Info *info) {
    Iroha_Byte_Units units = {0};
    unsigned         count = 0;
    for (unsigned i = 0; i < info->segment_count; ++i) {
        const Iroha_Segment *part = info->segments + i;
        Iroha_Byte_Unit     *unit;
        if (part->kind == IROHA_SEGMENT_DISPLACEMENT) {
            unit = &units.disp;
        } else if (part->kind == IROHA_SEGMENT_IMMEDIATE) {
            unit = &units.immediate[count++];
        } else {
            continue;
        }
        unit->bits    = part->size * 8u;
        unit->segment = i + 1;
        for (unsigned j = 0; j < part->size; ++j) {
            unit->value |= (uint64_t)text[part->offset + j] << (8 * j);
        }
    }
    units.first = count > 2;
    return units;
}

static void iroha_byte_encoded(Iroha_Operand_View *view, const Iroha_Byte_Unit *unit) {
    view->segment      = unit->segment;
    view->encoded_bits = unit->bits;
    view->raw          = unit->value;
}

uint64_t iroha_byte_signed(uint64_t value, unsigned bits) {
    uint64_t sign = UINT64_C(1) << (bits - 1);
    return (value ^ sign) - sign;
}

static inline const Iroha_Byte_Operand *iroha_byte_operand_descriptor(unsigned shape, unsigned i) {
    unsigned id = iroha_shape_id(shape, i) - IROHA_BYTE_SHAPE_START;
    return iroha_byte_descriptors + iroha_byte_shape(id);
}

static inline Iroha_Error iroha_byte_register_operand(const Iroha_Byte_State   *state,
                                                      const Iroha_Byte_Operand *operand,
                                                      uint32_t                 *reg) {
    unsigned choice = iroha_byte_choice(state, operand, state->bitness);
    return iroha_byte_bind(state, NULL, operand, iroha_byte_layouts + choice, reg, NULL, NULL);
}

static inline unsigned iroha_byte_checked_operands(unsigned form) {
    return iroha_byte_check_masks(form - IROHA_X86_IFORM_START);
}

static Iroha_Error iroha_byte_validate_registers(const Iroha_Byte_State *state, unsigned form) {
    unsigned mask = iroha_byte_checked_operands(form);
    if (!mask) {
        return IROHA_ERROR_NONE;
    }
    unsigned shape = iroha_shape_offsets(form);
    for (unsigned i = 0; mask; ++i, mask >>= 1) {
        if (mask & 1u) {
            const Iroha_Byte_Operand *operand = iroha_byte_operand_descriptor(shape, i);
            uint32_t                  reg;
            Iroha_Error               error = iroha_byte_register_operand(state, operand, &reg);
            if (error) {
                return error;
            }
        }
    }
    return IROHA_ERROR_NONE;
}

static unsigned iroha_byte_constraint(const Iroha_Byte_State *state, unsigned form,
                                      unsigned source) {
    unsigned shape = iroha_shape_offsets(form);
    unsigned count = iroha_header_operands[iroha_header(form)];
    for (unsigned i = 0; i < count; ++i) {
        const Iroha_Byte_Operand *operand = iroha_byte_operand_descriptor(shape, i);
        if (operand->source == source && operand->kind == IROHA_OPERAND_KIND_REG) {
            uint32_t reg = 0;
            if (!iroha_byte_register_operand(state, operand, &reg) && reg) {
                return iroha_reg_number(reg);
            }
            break;
        }
    }
    return UINT32_MAX;
}

static void iroha_byte_dimensions(Iroha_Operand_View *view, unsigned bits, unsigned stride) {
    if (stride && stride < bits) {
        view->width = stride;
        view->lanes = bits / stride;
    } else {
        iroha_chunks(bits, &view->width, &view->lanes);
    }
}

static void iroha_byte_source_decorators(const Iroha_Byte_State *state,
                                         const Iroha_Byte_Units *units, Iroha_Operand_View *view) {
    unsigned rounding = iroha_byte_rounding_control(state);
    view->sae         = iroha_byte_sae(state);
    if (rounding) {
        view->rounding = 1u + ((rounding - 1u) & 3u);
        view->sae      = rounding <= 4;
    }
    if (state->space == IROHA_SPACE_X86_MVEX) {
        view->swizzle = iroha_byte_mvex_swizzle(state);
        view->sae |= iroha_byte_mvex_sae(state);
        if (state->mvex_imm_round) {
            view->rounding = iroha_byte_mvex_immediate_rounding(state, units);
        }
    }
}

static Iroha_Mask_Mode iroha_byte_mask_mode(const Iroha_Operand_View *dst, unsigned facts) {
    if (facts & IROHA_MASK_CONTROL) {
        if (dst->zeroing) {
            return IROHA_MASK_MODE_CONTROL_ZEROING;
        }
        return IROHA_MASK_MODE_CONTROL;
    }
    if (dst->zeroing || (dst->reg && iroha_view(dst->reg).file == IROHA_FILE_X86_MASK)) {
        return IROHA_MASK_MODE_ZEROING;
    }
    return IROHA_MASK_MODE_MERGING;
}

static Iroha_Error iroha_byte_operands(const Iroha_Byte_State *state, const uint8_t *text,
                                       const Iroha_Match *match, Iroha_Decode_Info *info) {
    unsigned            shape    = iroha_shape_offsets(match->form);
    unsigned            header   = iroha_header(match->form);
    unsigned            count    = iroha_header_operands[header];
    unsigned            from     = iroha_header_broadcast_from(header);
    Iroha_Byte_Units    units    = iroha_byte_units(text, info);
    Iroha_Operand_View *source   = NULL;
    unsigned            deferred = 0;
    unsigned            regs     = 0;
    uint16_t            registers[IROHA_MAX_OPERANDS];
    for (unsigned i = 0; i < count; ++i) {
        const Iroha_Byte_Operand *operand = iroha_byte_operand_descriptor(shape, i);
        unsigned                  choice  = iroha_byte_choice(state, operand, info->stack_width);
        if (!choice) {
            return IROHA_ERROR_RESERVED;
        }
        const Iroha_Byte_Layout *layout = iroha_byte_layouts + choice;
        Iroha_Operand_View      *view   = info->operands + i;
        unsigned                 bits   = layout->bits;
        unsigned                 kind   = operand->kind;

        view->flags     = operand->flags;
        view->pack      = layout->pack;
        view->address   = kind == IROHA_OPERAND_KIND_MEM || kind == IROHA_OPERAND_KIND_AGEN;
        view->immediate = !view->address && kind != IROHA_OPERAND_KIND_REG;
        if (from && operand->source == IROHA_SOURCE_X86_RELATION_OPERAND_RM) {
            view->broadcast_from   = from;
            view->static_broadcast = info->operands[0].lanes;
        }
        if (operand->reg) {
            view->reg = operand->reg;
        } else {
            if (kind == IROHA_OPERAND_KIND_AGEN && !bits) {
                bits = state->address_size;
            }
            Iroha_Error error =
                iroha_byte_bind(state, &units, operand, layout, &view->reg, view, &bits);
            if (error) {
                return error;
            }
        }
        if (kind == IROHA_OPERAND_KIND_REG) {
            registers[regs++] = view->reg;
            if (!bits) {
                bits = IrohaRegisterWidth(view->reg);
            }
            if (operand->source == IROHA_SOURCE_X86_RELATION_OPERAND_AAA && state->aaa) {
                Iroha_Operand_View *dst = info->operands;
                dst->mask               = view->reg;
                dst->zeroing            = iroha_byte_zeroing(state);
                dst->mask_mode          = iroha_byte_mask_mode(dst, iroha_header_facts[header]);
            }
        } else if (view->address) {
            if (operand->source == IROHA_SOURCE_X86_RELATION_OPERAND_RM) {
                view->flags |= iroha_byte_index_flags(match->form, state->vsib);
            }
            if (!view->base && !view->index && view->encoded_bits == state->address_size) {
                view->value = view->raw;
            }
            if (view->base && iroha_view(view->base).file == IROHA_FILE_X86_IP) {
                view->flags |= IROHA_OPERAND_RELATIVE;
            }
            if (operand->base) {
                deferred |= 1u << i;
            }
            if (state->space == IROHA_SPACE_X86_MVEX) {
                view->conversion    = iroha_byte_mvex_conversion(state);
                view->eviction_hint = iroha_byte_mvex_eviction_hint(state);
            }
        } else if (kind == IROHA_OPERAND_KIND_PTR) {
            view->selector = (uint16_t)units.immediate[1].value;
        } else if (kind == IROHA_OPERAND_KIND_DFV) {
            view->raw = state->vvvv;
        }
        if (operand->visible && !view->immediate &&
            operand->source != IROHA_SOURCE_X86_RELATION_OPERAND_AAA) {
            source = view;
        }
        if (bits) {
            iroha_byte_dimensions(view, bits, layout->stride);
        }
    }
    for (unsigned i = 0; deferred; ++i, deferred >>= 1) {
        if (!(deferred & 1u)) {
            continue;
        }
        const Iroha_Byte_Operand *operand = iroha_byte_operand_descriptor(shape, i);
        Iroha_Operand_View       *view    = info->operands + i;
        view->base                        = registers[operand->base - 1];
        view->index                       = operand->index;
        view->scale                       = operand->scale;
    }
    if (source && (state->round || state->space == IROHA_SPACE_X86_MVEX)) {
        iroha_byte_source_decorators(state, &units, source);
    }
    return IROHA_ERROR_NONE;
}

static inline unsigned iroha_byte_filter(unsigned id, uint32_t key) {
    unsigned selector = iroha_filter_keys[id];
    unsigned base     = selector >> 20;
#ifdef __BMI2__
    unsigned index = _pext_u32(key, selector & 0xfffffu);
#else
    key &= 0xfffffu;
    unsigned index = (key >> (selector & 31u)) & 1u;
    index |= ((key >> ((selector >> 5) & 31u)) & 1u) << 1;
    index |= ((key >> ((selector >> 10) & 31u)) & 1u) << 2;
    index |= ((key >> ((selector >> 15) & 31u)) & 1u) << 3;
#endif
    return iroha_filter_rows[base + index];
}

int iroha_byte_fixed_field(unsigned form, unsigned symbol, unsigned width, uint64_t *out) {
    Iroha_Instruction inst = {.form = (uint16_t)form};
    unsigned base   = IrohaBaseForm(&inst);
    unsigned count  = IrohaMap(&inst, 0).encodings;
    unsigned shift  = iroha_byte_field_shift(symbol, width);
    int      opcode = symbol == IROHA_KEY_OPCODE && width == 8;
    if (!opcode && shift == 32) {
        return 0;
    }
    for (unsigned i = 0; i < count; ++i) {
        unsigned value;
        if (opcode) {
            Iroha_Encoding_Info enc = IrohaEncoding(&inst, i);
            if (enc.flags & IROHA_ENCODING_OPCODE_REG) {
                return 0;
            }
            value = enc.match;
        } else {
            unsigned rule = iroha_byte_descriptor(base, i);
            unsigned plan = iroha_byte_plan(rule);
            uint32_t mask = (uint32_t)iroha_low_mask(width) << shift;
            if ((iroha_byte_pattern_mask[iroha_byte_plan_mask[plan]] & mask) != mask) {
                return 0;
            }
            value = (iroha_byte_expected(rule) & mask) >> shift;
        }
        if (i && value != *out) {
            return 0;
        }
        *out = value;
    }
    return count != 0;
}

void iroha_byte_shape_size(const Iroha_Builder *b, unsigned index, Iroha_Shape *shape) {
    Iroha_Instruction inst = {.form = (uint16_t)b->form};
    unsigned base  = IrohaBaseForm(&inst);
    unsigned first = iroha_shape_offsets(base);
    const Iroha_Byte_Operand *op = iroha_byte_operand_descriptor(first, index);
    if (op->by == IROHA_BYTE_MVEX_SELECTOR) {
        Iroha_Location key = IrohaField(b->step, IROHA_SYM_MVEX_SSS);
        Iroha_Value choice = iroha_bound(b->query->inputs, b->query->count, key);
        if (choice.width == 3 && choice.bits < 8) {
            unsigned layout = iroha_byte_choices[op->layout + choice.bits];
            shape->bits     = iroha_byte_layouts[layout].bits;
            shape->stride   = iroha_byte_layouts[layout].stride;
        }
        return;
    }
    if (op->by) {
        return;
    }
    if (shape->flags & IROHA_REGISTER_OP) {
        unsigned layout = iroha_byte_choices[op->layout];
        unsigned file   = iroha_byte_layouts[layout].file;
        if (file) {
            unsigned reg  = iroha_byte_register(file, 0);
            shape->bits   = IrohaRegisterWidth(reg);
            shape->stride = iroha_tile_stride(reg, shape->bits);
        }
        return;
    }
    if (!(shape->flags & IROHA_MEMORY_OP) || op->width_source) {
        return;
    }
    unsigned count = IrohaMap(&inst, 0).encodings;
    unsigned bits  = 0;
    for (unsigned i = 0; i < count; ++i) {
        unsigned rule = iroha_byte_descriptor(base, i);
        unsigned plan = iroha_byte_plan(rule);
        Iroha_Byte_State state = {0};
        iroha_byte_layout_fields(&state, iroha_byte_plan_layout[plan]);
        state.space = IrohaMap(&inst, i).space;
        unsigned mask = iroha_byte_pattern_mask[iroha_byte_plan_mask[plan]] >> IROHA_BYTE_VL_SHIFT;
        if ((mask & IROHA_BYTE_VL_MASK) == IROHA_BYTE_VL_MASK) {
            state.vl = (iroha_byte_expected(rule) >> IROHA_BYTE_VL_SHIFT) & IROHA_BYTE_VL_MASK;
        } else if (!state.vector && state.space != IROHA_SPACE_X86_MVEX) {
            return;
        }
        unsigned size = iroha_byte_layout_length(&state);
        if (!size || (i && bits != size)) {
            return;
        }
        bits = size;
    }
    shape->bits = bits;
}

static inline void iroha_byte_layout(const Iroha_Context *ctx, Iroha_Byte_State *state,
                                     unsigned form, unsigned encoding) {
    unsigned plan = iroha_byte_plan(iroha_byte_descriptor(form, encoding));
    iroha_byte_apply_layout(ctx, state, iroha_byte_plan_layout[plan]);
}

static inline Iroha_Error iroha_byte_finish(const Iroha_Context *ctx, Iroha_Byte_State *state,
                                            Iroha_Match *match, Iroha_Opcode_Candidate candidate,
                                            unsigned layout) {
    match->form     = (uint16_t)candidate.form;
    match->encoding = (uint16_t)candidate.encoding;
    iroha_byte_apply_layout(ctx, state, layout);
    if (state->payload == IROHA_BYTE_PAYLOAD_NONE) {
        match->fields.nd = 0;
        match->fields.nf = 0;
    } else {
        match->fields.evex_b = 0;
        match->fields.aaa    = 0;
        if (state->payload == IROHA_BYTE_PAYLOAD_SCC) {
            match->fields.nf = 0;
        }
    }
    return IROHA_ERROR_NONE;
}

static inline Iroha_Error iroha_byte_match(const Iroha_Context *ctx, Iroha_Byte_State *state,
                                           Iroha_Match *match, Iroha_Candidate_List list,
                                           uint32_t key, uint32_t known, unsigned remaining) {
    if (!list.count) {
        return IROHA_BYTE_MISMATCH;
    }

    Iroha_Opcode_Candidate winner    = {0};
    unsigned               excluded  = ((1u << list.count) - 1u) ^ remaining;
    unsigned               best      = 0;
    unsigned               selected  = 0;
    unsigned               closest   = 0;
    unsigned               tie       = 0;
    unsigned               rejected  = 0;
    unsigned               diagnosis = 0;
    unsigned               nearest   = UINT32_MAX;
    uint32_t               mismatch  = 0;
    Iroha_Error            error     = IROHA_BYTE_EMPTY;
    while (remaining || excluded) {
        if (!remaining) {
            remaining = excluded;
            excluded  = 0;
        }
        unsigned i = iroha_first_bit(remaining);
        remaining &= remaining - 1;
        unsigned id    = iroha_candidate_id(list, i);
        unsigned rule  = iroha_byte_rule_at(id - IROHA_BYTE_FIRST);
        unsigned plan  = iroha_byte_plan(rule);
        uint32_t mask  = iroha_byte_pattern_mask[iroha_byte_plan_mask[plan]];
        uint32_t value = iroha_byte_expected(rule);
        uint32_t delta = (key ^ value) & mask & known;
        if (delta) {
            if (!closest && !best) {
                unsigned distance = iroha_popcount32(delta) * list.count + i;
                if (distance < nearest) {
                    nearest  = distance;
                    rejected = id;
                    mismatch = delta;
                }
            }
            continue;
        }
        excluded = 0;
        unsigned layout  = iroha_byte_plan_layout[plan];
        unsigned group   = iroha_byte_plan_group[plan];
        unsigned control = iroha_layout_control[layout];
        unsigned bare    = (control & 3u) + 1u == IROHA_MODRM_NO;
        unsigned rank    = 0;
        if (remaining || best) {
            rank = 1u + (bare * IROHA_BYTE_BARE_FIRST << 2) + 2u * !(control & 32u);
            if (rank + 1 < best) {
                continue;
            }
        }
        Iroha_Opcode_Candidate candidate = iroha_candidate(id);
        if (group) {
            unsigned j          = iroha_byte_checks_starts[group];
            unsigned end        = iroha_byte_checks_starts[group + 1];
            state->default_size = (control >> 2) & 7u;
            for (; j < end; ++j) {
                unsigned    check   = iroha_byte_checks[j];
                Iroha_Error failure = iroha_byte_check(ctx, state, check, candidate);
                if (failure) {
                    if (!closest) {
                        error     = failure;
                        closest   = 2;
                        rejected  = id;
                        mismatch  = 0;
                        diagnosis = (iroha_byte_guards[check] >> 13) & 3u;
                    }
                    break;
                }
            }
            if (j < end) {
                continue;
            }
        }
        Iroha_Truth support = iroha_byte_support(ctx, candidate.form);
        if (support == IROHA_NO) {
            if (closest < 3) {
                error   = IROHA_ERROR_FEATURE;
                closest = 3;
            }
            continue;
        }
        if (!bare && !state->has_modrm) {
            error   = IROHA_ERROR_TRUNCATED;
            closest = 4;
            continue;
        }
        if (!rank) {
            return iroha_byte_finish(ctx, state, match, candidate, layout);
        }
        rank += support == IROHA_YES;
        if (rank == best) {
            tie = 1;
        } else if (rank > best) {
            best     = rank;
            tie      = 0;
            selected = layout;
            winner   = candidate;
        }
    }
    if (!best) {
        if (!closest) {
            error = iroha_byte_mismatch(mismatch);
        }
        if (closest < 3 && error == IROHA_BYTE_MISMATCH) {
            return iroha_byte_diagnose(iroha_candidate(rejected).form, mismatch, diagnosis);
        }
        return error;
    }
    if (tie) {
        return IROHA_BYTE_TIE;
    }
    return iroha_byte_finish(ctx, state, match, winner, selected);
}

static Iroha_Error iroha_byte_partial(const Iroha_Context *ctx, Iroha_Byte_State *state,
                                      Iroha_Match *match, uint32_t entry, uint32_t key) {
    if (!(entry >> 31)) {
        Iroha_Candidate_List list = iroha_candidates(entry);
        return iroha_byte_match(ctx, state, match, list, key, ~IROHA_BYTE_MODRM_KEY,
                                (1u << list.count) - 1);
    }
    unsigned    shift     = (entry >> 22) & 31u;
    unsigned    mask      = (entry >> 16) & 63u;
    unsigned    base      = (uint16_t)entry + ((key >> shift) & mask);
    unsigned    free_bits = (IROHA_BYTE_MODRM_KEY >> shift) & mask;
    Iroha_Error error     = IROHA_BYTE_MISMATCH;
    for (unsigned bits = free_bits;; bits = (bits - 1) & free_bits) {
        unsigned child = iroha_op_slots[base + bits];
        if (child) {
            error = iroha_byte_partial(ctx, state, match, child, key);
            if (!error || error == IROHA_ERROR_TRUNCATED) {
                return error;
            }
        }
        if (!bits) {
            return error;
        }
    }
}

static inline Iroha_Error iroha_byte_select(const Iroha_Context *ctx, Iroha_Byte_State *state,
                                            Iroha_Match *match) {
    if (state->map >= IROHA_OP_STRIDE) {
        return IROHA_BYTE_EMPTY;
    }
    unsigned page = iroha_op_pages[state->space * IROHA_OP_STRIDE + state->map];
    if (!page) {
        return IROHA_BYTE_EMPTY;
    }
    unsigned slot = (page - 1) * 256 + state->opcode;
    if (!IROHA_HAS(op_bucket, slot)) {
        return IROHA_BYTE_EMPTY;
    }
    uint32_t entry = iroha_op_slots[IROHA_RANK(op_bucket, slot)];
    uint32_t key   = iroha_byte_key(state);
    if (!state->has_modrm) {
        return iroha_byte_partial(ctx, state, match, entry, key & ~IROHA_BYTE_MODRM_KEY);
    }
    uint32_t             leaf      = iroha_cask_leaf(entry, key);
    Iroha_Candidate_List list      = iroha_candidates(leaf);
    unsigned             remaining = (1u << list.count) - 1u;
    unsigned             filter    = leaf >> 21;
    if (filter) {
        remaining = iroha_byte_filter(filter - 1, key);
    }
    return iroha_byte_match(ctx, state, match, list, key, UINT32_MAX, remaining);
}

static inline Iroha_Error iroha_byte_memory(Iroha_Byte_State *state, Iroha_Byte_Cursor *cursor) {
    if (!state->has_modrm) {
        return iroha_byte_short(cursor);
    }
    iroha_byte_take(cursor, IROHA_SEGMENT_MODRM, 1);
    unsigned row = iroha_byte_memory_row(state);
    unsigned sib = row & 1u;
    if (sib) {
        if (sib > cursor->end - cursor->pos) {
            return iroha_byte_short_field(cursor, sib);
        }
        iroha_byte_read_sib(state, cursor->text[cursor->pos]);
        iroha_byte_take(cursor, IROHA_SEGMENT_SIB, sib);
    }
    if (state->extra_unit) {
        if (cursor->pos == cursor->end) {
            return iroha_byte_short(cursor);
        }
        iroha_byte_read_extra(state, cursor->text[cursor->pos]);
        iroha_byte_take(cursor, IROHA_SEGMENT_ESCAPE, 1);
    }
    unsigned disp = iroha_byte_disp_bytes(row, state->sib_base);
    if (disp) {
        if (disp > cursor->end - cursor->pos) {
            return iroha_byte_short_field(cursor, disp);
        }
        iroha_byte_take(cursor, IROHA_SEGMENT_DISPLACEMENT, disp);
    }
    return IROHA_ERROR_NONE;
}

static inline Iroha_Error iroha_byte_opcode(const Iroha_Context *ctx, Iroha_Byte_State *state,
                                            Iroha_Byte_Cursor *cursor, unsigned validate) {
    if (cursor->pos == cursor->end) {
        return iroha_byte_short(cursor);
    }
    iroha_byte_read_opcode(state, cursor->text[cursor->pos]);
    iroha_byte_take(cursor, IROHA_SEGMENT_OPCODE, 1);
    if (validate) {
        return iroha_byte_opcode_valid(ctx, state);
    }
    return IROHA_ERROR_NONE;
}

static inline Iroha_Error iroha_byte_head(const Iroha_Context *ctx, Iroha_Byte_State *state,
                                          Iroha_Byte_Cursor *cursor, size_t length,
                                          unsigned validate) {
    state->bitness       = ctx->bitness;
    state->emulation8080 = ctx->emulation8080;
    state->space         = IROHA_SPACE_X86_LEGACY;
    cursor->limit        = iroha_byte_limit(ctx);
    cursor->end          = cursor->limit;
    if (length < cursor->end) {
        cursor->end = (unsigned)length;
    }
    Iroha_Error error = iroha_byte_prefixes(ctx, state, cursor);
    if (error) {
        return error;
    }
    error = iroha_byte_escape(ctx, state, cursor);
    if (error) {
        return error;
    }
    if (validate) {
        error = iroha_byte_escape_valid(state);
        if (error) {
            return error;
        }
    }
    if (!state->opcode_last) {
        error = iroha_byte_opcode(ctx, state, cursor, validate);
        if (error) {
            return error;
        }
    }
    state->has_modrm = cursor->pos < cursor->end;
    if (state->has_modrm) {
        iroha_byte_read_modrm(state, cursor->text[cursor->pos]);
        if (validate) {
            error = iroha_byte_check_modrm(ctx, state);
            if (error) {
                return error;
            }
        }
    }
    state->address_size = iroha_byte_address_size(state, IROHA_BYTE_DEFAULT_ADDRESS);
    state->extra_unit   = iroha_byte_extra(state);
    if (state->opcode_last || state->extra_unit) {
        state->modrm = IROHA_MODRM_YES - 1;
        error        = iroha_byte_memory(state, cursor);
        if (error) {
            return error;
        }
        if (state->opcode_last) {
            return iroha_byte_opcode(ctx, state, cursor, validate);
        }
    }
    return IROHA_ERROR_NONE;
}

static inline void iroha_byte_fields(const Iroha_Byte_State *state, Iroha_Fields *fields) {
    fields->bitness     = state->bitness;
    fields->word        = state->opcode;
    fields->mod         = state->mod;
    fields->reg         = state->reg;
    fields->rm          = state->rm;
    fields->pp          = state->pp;
    fields->vl          = state->vl;
    fields->nd          = state->nd;
    fields->nf          = state->nf;
    fields->rep         = state->rep;
    fields->w           = state->w;
    fields->evex_b      = state->evex_b;
    fields->aaa         = state->aaa;
    fields->z           = state->z;
    fields->segment_reg = state->segment_reg;
    fields->lock        = state->lock;
    fields->osz         = state->osz;
    fields->asz         = state->asz;
    fields->rex         = state->rex;
    fields->rex2        = state->rex2;
    fields->mvex_sss    = state->mvex_sss;
    fields->mvex_eh     = state->mvex_eh;
}

static inline Iroha_Error iroha_byte_tail(Iroha_Byte_State *state, Iroha_Byte_Cursor *cursor,
                                          unsigned layout) {
    unsigned width    = state->operand_size;
    unsigned relative = iroha_byte_field_bytes(iroha_stream_relative[layout], width);
    unsigned selector = iroha_stream_far[layout];
    unsigned first    = iroha_byte_field_bytes(iroha_stream_imm0[layout], width);
    unsigned second   = iroha_byte_field_bytes(iroha_stream_imm1[layout], width);
    unsigned moffs    = iroha_stream_moffs[layout] * (state->address_size / 8);
    unsigned bytes    = relative + selector + first + second + moffs;
    if (bytes > cursor->end - cursor->pos) {
        return iroha_byte_short_field(cursor, bytes);
    }
    if (moffs) {
        iroha_byte_take(cursor, IROHA_SEGMENT_DISPLACEMENT, moffs);
    }
    if (relative) {
        iroha_byte_take(cursor, IROHA_SEGMENT_IMMEDIATE, relative);
    }
    if (selector) {
        iroha_byte_take(cursor, IROHA_SEGMENT_IMMEDIATE, selector);
    }
    if (first) {
        iroha_byte_read_imm0(state, cursor->text[cursor->pos]);
        iroha_byte_take(cursor, IROHA_SEGMENT_IMMEDIATE, first);
    }
    if (second) {
        iroha_byte_read_imm1(state, cursor->text[cursor->pos]);
        iroha_byte_take(cursor, IROHA_SEGMENT_IMMEDIATE, second);
    }
    return IROHA_ERROR_NONE;
}

static inline Iroha_Error iroha_byte_choose(const Iroha_Context *ctx, Iroha_Byte_State *state,
                                            Iroha_Match *match) {
    if (state->space == IROHA_SPACE_X86_LEGACY && state->bitness == 64) {
        if (!state->map && !state->lock && state->has_modrm) {
            unsigned entry = iroha_byte_direct[state->opcode + 256u * (state->mod == 3)];
            if (entry) {
                unsigned form = entry - 1;
                if (IrohaSupports(ctx, form) == IROHA_NO) {
                    return IROHA_ERROR_FEATURE;
                }
                match->form     = (uint16_t)form;
                match->encoding = 0;
                iroha_byte_layout(ctx, state, form, 0);
                return IROHA_ERROR_NONE;
            }
        }
    }
    return iroha_byte_select(ctx, state, match);
}

static Iroha_Error iroha_byte_body(const Iroha_Context *ctx, Iroha_Byte_State *state,
                                   Iroha_Byte_Cursor *cursor, Iroha_Match *match) {
    iroha_byte_fields(state, &match->fields);
    Iroha_Error error = iroha_byte_choose(ctx, state, match);
    if (error) {
        if (error == IROHA_ERROR_TRUNCATED) {
            return iroha_byte_short(cursor);
        }
        return error;
    }
    unsigned layout  = iroha_byte_stream_layout(match->form, match->encoding);
    unsigned address = iroha_stream_address[layout];
    if (address != IROHA_BYTE_DEFAULT_ADDRESS) {
        state->address_size = iroha_byte_address_size(state, address);
    }
    if (state->modrm + 1u == IROHA_MODRM_NO) {
        state->mod        = 0;
        state->reg        = 0;
        state->rm         = 0;
        state->has_modrm  = 0;
        match->fields.mod = 0;
        match->fields.reg = 0;
        match->fields.rm  = 0;
    } else if (!state->opcode_last && !state->extra_unit) {
        error = iroha_byte_memory(state, cursor);
        if (error) {
            return error;
        }
    }
    error = iroha_byte_tail(state, cursor, layout);
    if (error) {
        return error;
    }
    iroha_byte_apply_payload(state);
    match->fields.operand_size  = state->operand_size;
    match->fields.nesting_level = state->nesting_level;
    match->size                 = (uint16_t)cursor->pos;
    return IROHA_ERROR_NONE;
}

Iroha_Error iroha_decode_bytes(const Iroha_Context *ctx, const uint8_t *text, size_t length,
                                      Iroha_Match *match, Iroha_Decode_Info *info) {
    Iroha_Byte_State  state  = {0};
    Iroha_Byte_Cursor cursor = {text, info, 0, 0, 0};
    Iroha_Error       error  = iroha_byte_head(ctx, &state, &cursor, length, 1);
    if (error) {
        return error;
    }
    error = iroha_byte_body(ctx, &state, &cursor, match);
    if (error) {
        return error;
    }
    iroha_byte_register_modes(ctx, &state);
    error = iroha_byte_validate(ctx, &state, match);
    if (error || !info) {
        return error;
    }
    if (cursor.pos > UINT8_MAX) {
        return IROHA_ERROR_CAPACITY;
    }
    if (state.segment || state.prefix_3e) {
        iroha_byte_hints(ctx, &state, match);
    }
    if (state.payload == IROHA_BYTE_PAYLOAD_SCC) {
        match->fields.scc = state.scc;
    }
    info->width         = state.operand_size;
    info->address_width = state.address_size;
    info->stack_width   = ctx->stack_width;
    if (!info->stack_width) {
        info->stack_width = ctx->bitness;
    }
    return iroha_byte_operands(&state, text, match, info);
}

static inline int iroha_byte_window(const Iroha_Context *ctx, size_t length) {
    return length >= IROHA_LDE_WINDOW && ctx->arch == IROHA_BYTE_ARCH && iroha_projection_mode(ctx);
}

static IROHA_INLINE unsigned iroha_byte_vector_head(const Iroha_Context *ctx, const uint8_t *text,
                                                    Iroha_Byte_State *state, unsigned *projection,
                                                    unsigned validate) {
    state->bitness       = 64;
    state->space         = IROHA_SPACE_X86_LEGACY;
    state->emulation8080 = ctx->emulation8080;
    unsigned skip        = iroha_byte_vector_escape(ctx, state, text);
    if (!skip || state->map >= IROHA_LDE_STRIDE) {
        return 0;
    }
    iroha_byte_read_opcode(state, text[skip]);
    if (validate) {
        if (iroha_byte_escape_valid(state) || !iroha_byte_vector_valid(ctx, state)) {
            return 0;
        }
        state->has_modrm = 1;
        iroha_byte_read_modrm(state, text[skip + 1]);
        if (iroha_byte_check_modrm(ctx, state)) {
            return 0;
        }
    }
    unsigned page = iroha_lde_pages[state->space * IROHA_LDE_STRIDE + state->map];
    if (!page) {
        return 0;
    }
    unsigned slot = (page - 1) * 256 + state->opcode;
    if (!IROHA_HAS(vector_opcode, slot)) {
        return 0;
    }
    unsigned index  = IROHA_RANK(vector_opcode, slot);
    unsigned vector = iroha_vector_layout[index];
    unsigned size   = skip + (vector & 7u);
    if (vector & 8u) {
        size += (iroha_byte_pair(text + skip + 1) >> 24) & 7u;
    }
    if (size > IROHA_LDE_WINDOW || (size > IROHA_LDE_MIN_LIMIT && size > iroha_byte_limit(ctx))) {
        return 0;
    }
    *projection = index;
    return size;
}

static Iroha_Error iroha_byte_length_stream(const Iroha_Context *ctx, const uint8_t *text,
                                            size_t length, uint16_t *size) {
    if (iroha_byte_window(ctx, length)) {
        Iroha_Byte_State vector = {0};
        unsigned         projection;
        unsigned         n = iroha_byte_vector_head(ctx, text, &vector, &projection, 0);
        if (n) {
            *size = (uint16_t)n;
            return IROHA_ERROR_NONE;
        }
    }
    Iroha_Byte_State  state  = {0};
    Iroha_Byte_Cursor cursor = {text, NULL, 0, 0, 0};
    Iroha_Error       error  = iroha_byte_head(ctx, &state, &cursor, length, 0);
    if (error) {
        return error;
    }
    if (state.map >= IROHA_LDE_STRIDE) {
        return IROHA_ERROR_MAP;
    }
    unsigned page = iroha_lde_pages[state.space * IROHA_LDE_STRIDE + state.map];
    if (!page) {
        return IROHA_ERROR_MAP;
    }
    unsigned profile = iroha_lde_entry((page - 1) * 256 + state.opcode);
    if (!profile) {
        Iroha_Match match = {0};
        error             = iroha_byte_body(ctx, &state, &cursor, &match);
        if (error) {
            return error;
        }
    } else {
        unsigned mode    = iroha_lde_modrm[profile];
        unsigned address = iroha_lde_address[profile];
        unsigned policy  = iroha_lde_policy[profile];
        state.modrm      = mode - 1;
        if (address != IROHA_BYTE_DEFAULT_ADDRESS) {
            state.address_size = iroha_byte_address_size(&state, address);
        }
        if (mode != IROHA_MODRM_NO && !state.opcode_last && !state.extra_unit) {
            error = iroha_byte_memory(&state, &cursor);
            if (error) {
                return error;
            }
        }
        if (policy) {
            state.default_size = policy - 1;
            state.operand_size = iroha_byte_operand_size(ctx, &state);
        }
        unsigned tail  = iroha_lde_tail[profile];
        unsigned bytes = iroha_byte_field_bytes(tail >> 1, state.operand_size);
        bytes += (tail & 1u) * (state.address_size / 8);
        if (bytes > cursor.end - cursor.pos) {
            return iroha_byte_short_field(&cursor, bytes);
        }
        cursor.pos += bytes;
    }
    *size = (uint16_t)cursor.pos;
    return IROHA_ERROR_NONE;
}

static IROHA_INLINE Iroha_Error iroha_byte_length_result(const Iroha_Context *ctx,
                                                         const uint8_t *text, size_t length,
                                                         uint16_t *size) {
    uint16_t    value;
    Iroha_Error error = iroha_byte_length_stream(ctx, text, length, &value);
    if (!error) {
        *size = value;
    }
    return error;
}

IROHA_NOINLINE
Iroha_Legacy_Head iroha_byte_length_extended(const Iroha_Context *ctx, const uint8_t *text,
                                                    unsigned entry) {
    const Iroha_Legacy_Head miss   = {0};
    unsigned                opcode = text[0];
    unsigned                flags  = 0;
    unsigned                skip   = 0;
    while (entry & IROHA_LDE_PREFIX) {
        if (skip == IROHA_LDE_MAX_PREFIXES || (flags & IROHA_LDE_REX) ||
            (flags & entry & IROHA_LDE_REPEAT)) {
            return miss;
        }
        flags |= entry;
        opcode = text[++skip];
        entry  = iroha_lde_first[opcode] >> 16;
    }
    if (entry == IROHA_LDE_ESCAPE) {
        opcode = text[++skip];
        entry  = iroha_lde_map[opcode];
        opcode += 256u;
    }
    return iroha_byte_length_profile(ctx, text, skip, opcode, entry, flags);
}

IROHA_NOINLINE
unsigned iroha_byte_refine(const Iroha_Context *ctx, unsigned entry, unsigned modrm) {
    if (entry >> 24) {
        unsigned alias = iroha_lde_aliases[(uint16_t)entry][modrm & 7u];
        if (iroha_byte_gate(ctx, iroha_lde_alias_gates[alias])) {
            entry = iroha_lde_alias_forms[alias];
        } else {
            entry = iroha_lde_alias_other[alias];
        }
    }
    if (entry && !(entry >> 16) && IrohaSupports(ctx, entry - 1u) == IROHA_NO) {
        return 0;
    }
    return entry;
}

static unsigned iroha_vector_lookup(const Iroha_Context *ctx, const Iroha_Byte_State *state,
                                    uint32_t key) {
    unsigned page = iroha_op_pages[state->space * IROHA_OP_STRIDE + state->map];
    unsigned slot = (page - 1) * 256 + state->opcode;

    uint32_t root             = iroha_op_slots[IROHA_RANK(op_bucket, slot)];
    uint32_t leaf             = iroha_cask_leaf(root, key);
    Iroha_Candidate_List list = iroha_candidates(leaf);

    unsigned remaining        = (1u << list.count) - 1u;
    unsigned filter           = leaf >> 21;
    if (filter) {
        remaining = iroha_byte_filter(filter - 1, key);
    }

    unsigned selected = 0;
    while (remaining) {
        unsigned id    = iroha_candidate_id(list, iroha_first_bit(remaining));
        unsigned rule  = iroha_byte_rule_at(id - IROHA_BYTE_FIRST);
        unsigned plan  = iroha_byte_plan(rule);
        uint32_t mask  = iroha_byte_pattern_mask[iroha_byte_plan_mask[plan]];
        remaining &= remaining - 1;
        if ((key ^ iroha_byte_expected(rule)) & mask) {
            continue;
        }
        if (selected || iroha_byte_plan_group[plan]) {
            return 0;
        }
        selected = id + 1;
    }
    if (!selected) {
        return 0;
    }
    unsigned form = IROHA_RANK(op_start, selected) - 1;
    if (iroha_byte_support(ctx, form) == IROHA_NO) {
        return 0;
    }
    if (!IROHA_HAS(op_start, selected - 1)) {
        form = IROHA_IFORM_COUNT + selected - form - 2;
    }
    return form + 1;
}

static inline unsigned iroha_vector_select(const Iroha_Context *ctx, const Iroha_Byte_State *state,
                                          unsigned index, uint32_t key) {
    if (state->evex_b) {
        return 0;
    }

    unsigned head   = index * 2 + state->w;
    unsigned lane   = (state->mod == 3) | (state->pp << 1) | (state->vl << 3);
    unsigned choice = iroha_vector_row[head] * 32 + lane;
    if (!IROHA_HAS(vector_choice, choice)) {
        return 0;
    }

    unsigned entry = iroha_vector_entries[IROHA_RANK(vector_choice, choice)];
    unsigned check = (entry >> 8) - 1;
    if ((key ^ iroha_vector_expected[check]) & iroha_vector_mask[check]) {
        return 0;
    }
    if (iroha_byte_support_mask(ctx, iroha_vector_support[check]) == IROHA_NO) {
        return 0;
    }
    return iroha_vector_base[head] + (uint8_t)entry + 1;
}

IROHA_NOINLINE
Iroha_Byte_Projection iroha_byte_vector(const Iroha_Context *ctx, const uint8_t *text) {
    Iroha_Byte_State state = {0};
    unsigned         vector;
    unsigned         size = iroha_byte_vector_head(ctx, text, &state, &vector, 1);
    if (!size || state.map >= IROHA_OP_STRIDE) {
        return (Iroha_Byte_Projection){0};
    }

    uint32_t key      = iroha_byte_key(&state);
    unsigned selected = iroha_vector_select(ctx, &state, vector, key);
    if (!selected) {
        selected = iroha_vector_lookup(ctx, &state, key);
        if (!selected) {
            return (Iroha_Byte_Projection){0};
        }
    }

    unsigned form    = selected - 1;
    unsigned layout  = iroha_vector_layout[vector];
    unsigned mode    = 2 * state.z + (state.aaa != 0);
    unsigned variant = (layout >> (4 + 3 * mode)) & 7u;
    if (variant) {
        form = IROHA_ACTIVE_START + IROHA_RANK(conditional, form) * 7 + variant - 1;
    }
    return (Iroha_Byte_Projection){size, form};
}

void iroha_word_shape_size(const Iroha_Builder *b, unsigned base, unsigned index,
                                  Iroha_Shape *shape) {
    const Iroha_Query *q    = b->query;
    Iroha_Instruction  inst = {.form = (uint16_t)b->form};
    unsigned encoding = IrohaEncodingIndex(&inst);
    if (!encoding && IrohaMap(&inst, 0).encodings != 1) {
        return;
    }
    unsigned row    = iroha_word_operand(base, encoding, index);
    unsigned width  = iroha_wo_width(row);
    unsigned stride = iroha_wo_stride(row);
    if (!width || iroha_wo_context(width) || iroha_wo_context(stride)) {
        return;
    }
    Iroha_Encoding_Info enc = IrohaEncoding(&inst, encoding);
    uint32_t word = enc.match;
    uint32_t need = (iroha_wo_mask[width] | iroha_wo_mask[stride]) & ~enc.mask;
    for (unsigned i = 0; need && i < enc.slices; ++i) {
        Iroha_Field_Slice part = IrohaSlice(&enc, i);
        uint32_t mask = need & ((uint32_t)iroha_low_mask(part.width) << part.low);
        if (!mask || !part.symbol) {
            continue;
        }
        Iroha_Value v = iroha_bound(q->inputs, q->count, IrohaField(b->step, part.symbol));
        if (v.width >= part.shift + part.width) {
            word |= ((uint32_t)(v.bits >> part.shift) << part.low) & mask;
            need &= ~mask;
        }
    }
    if (!need) {
        shape->bits = (unsigned)iroha_word_value(NULL, width, word);
        if (stride) {
            shape->stride = (unsigned)iroha_word_value(NULL, stride, word);
        }
    }
}

int iroha_word_scatter(const Iroha_Context *ctx, unsigned expr, uint64_t value,
                              uint32_t *word, uint32_t *taken) {
    uint32_t candidate = *word;
    uint32_t fixed     = *taken;
    uint32_t mask      = iroha_wo_mask[expr];
    uint64_t input     = value;
    if (iroha_wo_negative(expr)) {
        input = 0 - value;
    }
    int prepared = iroha_wo_prepare(expr, &input);
    if (prepared < 0) {
        return -1;
    }
    unsigned list = iroha_wo_parts(prepared);
    for (unsigned i = iroha_wo_cuts_starts[list]; i < iroha_wo_cuts_starts[list + 1]; ++i) {
        unsigned cut    = iroha_wo_cuts[i];
        unsigned low    = cut & 31u;
        unsigned shift  = (cut >> 5) & 63u;
        uint32_t region = (UINT32_MAX >> (31 - (cut >> 11))) << low;
        uint32_t result = ((uint32_t)(input >> shift) << low) & region;
        if ((candidate ^ result) & fixed & region) {
            return -1;
        }
        candidate = (candidate & ~region) | result;
        fixed |= region;
    }
    int complete = !(mask & ~fixed);
    if (complete && iroha_word_value(ctx, expr, candidate) != value) {
        return -1;
    }
    *word  = candidate;
    *taken = fixed;
    return complete;
}

Iroha_Error iroha_word_operands(const Iroha_Context *ctx, unsigned form, unsigned slot,
                                       uint64_t word, Iroha_Decode_Info *info) {
    unsigned shape      = iroha_shape_offsets(form);
    unsigned count      = iroha_header_operands[iroha_header(form)];
    unsigned first      = iroha_wo_offset(IROHA_RANK(wo_offset, slot));
    unsigned memory     = 0;
    unsigned groups     = 0;
    unsigned fractional = 0;
    unsigned vector_bits = 0;
    unsigned numbers[IROHA_MAX_OPERANDS];
    unsigned strides[IROHA_MAX_OPERANDS];
    unsigned sizes[IROHA_MAX_OPERANDS];
    for (unsigned i = 0; i < count; ++i) {
        unsigned row   = iroha_wo_layout(first + i);
        unsigned check = iroha_wo_check(row);
        unsigned emul  = 0;
        if (ctx->has_vtype) {
            unsigned group = iroha_wo_emul(row);
            if (group) {
                emul = (unsigned)iroha_word_value(ctx, group, word);
            }
        }
        if (check) {
            Iroha_Error error = iroha_wo_validate(ctx, check, word, emul);
            if (error) {
                return error;
            }
        }
        Iroha_Error missing = iroha_wo_error(row);
        if (!info && !emul && !missing) {
            continue;
        }
        unsigned operand = iroha_shape_id(shape, i);
        unsigned expr    = iroha_wo_value(row);
        unsigned base    = iroha_wo_base(row);
        unsigned file    = iroha_wo_file(row);
        unsigned stride  = iroha_wo_stride(row);
        unsigned reg     = 0;
        uint64_t value   = iroha_word_value(ctx, expr, word);
        if (stride) {
            stride = (unsigned)iroha_word_value(ctx, stride, word);
        } else {
            stride = iroha_format_stride[iroha_shape_format(operand)];
        }
        if (file) {
            unsigned number = (unsigned)value;
            if (base) {
                number = (unsigned)iroha_word_value(ctx, base, word);
            }
            if (info || missing) {
                unsigned selected = (unsigned)iroha_word_value(ctx, file, word);
                reg               = iroha_wo_register(selected, number);
                if (!reg && missing) {
                    return missing;
                }
            }
            if (emul) {
                unsigned size = (emul + 7) / 8;
                fractional |= (unsigned)(emul < 8) << i;
                unsigned access = iroha_access_code(operand, 0);
                if (access & IROHA_WRITE) {
                    groups |= 1u << i;
                }
                numbers[i] = number;
                sizes[i]   = size;
                strides[i] = stride;
                if (access & IROHA_READ) {
                    groups |= 1u << (16 + i);
                }
            }
        }
        if (!info) {
            continue;
        }
        if (!file) {
            reg = iroha_binding_reg(iroha_shape_binding(operand));
        }
        unsigned flags = iroha_role_flags[iroha_shape_role(operand)];
        unsigned bits  = iroha_wo_width(row);
        if (bits) {
            bits = (unsigned)iroha_word_value(ctx, bits, word);
        } else {
            bits = iroha_operand_bits(operand, ctx->bitness);
        }
        Iroha_Operand_View *view = &info->operands[i];
        view->flags              = iroha_wo_flags(row);
        view->encoded_bits       = iroha_wo_encoded(expr);
        view->segment            = !!(iroha_wo_mask[expr] | iroha_wo_mask[base]);
        if (flags & 2u) {
            view->reg = reg;
            if (!reg) {
                view->value = value;
            }
            if (!bits && !stride && reg) {
                if ((flags & IROHA_SCALABLE_OP) && vector_bits) {
                    bits = vector_bits;
                } else {
                    bits = IrohaRegisterWidth(reg);
                }
            }
        } else if (iroha_wo_memory(row)) {
            view->address = 1;
            view->base    = (uint16_t)reg;
            view->value   = value;
            if (iroha_wo_refs(row)) {
                memory |= 1u << i;
            }
            if (iroha_wo_shift(row)) {
                view->index_shift = (uint8_t)iroha_word_value(ctx, iroha_wo_shift(row), word);
                view->index_kind  = (uint8_t)iroha_word_value(ctx, iroha_wo_kind(row), word);
            }
            if (iroha_wo_subtract(row) && iroha_word_value(ctx, iroha_wo_subtract(row), word)) {
                view->flags |= IROHA_OPERAND_SUBTRACT;
            }
            if (iroha_wo_scale(row) && !view->index_kind && view->index_shift < 8) {
                view->scale = (uint8_t)iroha_word_value(ctx, iroha_wo_scale(row), word);
            }
        } else {
            view->immediate = 1;
            view->value     = value;
            if (iroha_wo_raw(row)) {
                view->raw = iroha_word_value(ctx, iroha_wo_raw(row), word);
            }
        }
        if ((flags & IROHA_SCALABLE_OP) && stride) {
            unsigned width = iroha_element_width(iroha_shape_format(operand), stride);
            unsigned unit  = width;
            if (flags & IROHA_PREDICATE_OP) {
                unit *= 8;
            }
            if (!vector_bits && ctx->vl) {
                if (ctx->vl > 2048 / unit) {
                    return IROHA_ERROR_RANGE;
                }
                vector_bits = (unsigned)ctx->vl * unit;
                if (vector_bits < 128) {
                    vector_bits = 128;
                }
            }
            if (vector_bits % unit) {
                return IROHA_ERROR_RANGE;
            }
            view->width = width;
            view->lanes = vector_bits / unit;
            if (flags & IROHA_MATRIX_OP) {
                view->lanes *= view->lanes;
            }
        } else if (iroha_wo_vector(row)) {
            view->width = stride;
            view->lanes = (unsigned)iroha_word_value(ctx, iroha_wo_vector(row), word);
        } else if (!bits && stride && (flags & IROHA_VECTOR_OP)) {
            view->width = stride;
            view->lanes = iroha_width_lanes[iroha_format_variants[iroha_shape_format(operand)]];
        } else if (stride && stride <= 64 && bits > stride && !(bits % stride)) {
            view->width = stride;
            view->lanes = bits / stride;
        } else if (bits > 64 && !(bits % 64)) {
            view->width = 64;
            view->lanes = bits / 64;
        } else {
            view->width = bits;
            view->lanes = 1;
        }
    }
    for (unsigned writes = groups & 65535u; writes; writes &= writes - 1) {
        unsigned dst = iroha_first_bit(writes);
        for (unsigned reads = groups >> 16; reads; reads &= reads - 1) {
            unsigned src = iroha_first_bit(reads);
            if (strides[src] == strides[dst] || numbers[src] >= numbers[dst] + sizes[dst] ||
                numbers[dst] >= numbers[src] + sizes[src]) {
                continue;
            }
            if (strides[dst] < strides[src] && numbers[dst] == numbers[src]) {
                continue;
            }
            if (strides[dst] > strides[src] && !(fractional & (1u << src)) &&
                numbers[dst] + sizes[dst] == numbers[src] + sizes[src]) {
                continue;
            }
            return (Iroha_Error)IROHA_WO_OVERLAP;
        }
    }
    for (; memory; memory &= memory - 1) {
        unsigned            i    = iroha_first_bit(memory);
        unsigned            refs = iroha_wo_refs(iroha_wo_layout(first + i));
        Iroha_Operand_View *view = &info->operands[i];
        if (refs & 31u) {
            const Iroha_Operand_View *base = &info->operands[(refs & 31u) - 1];
            view->base                     = (uint16_t)base->reg;
            view->segment |= base->segment;
        }
        if (refs >> 5) {
            const Iroha_Operand_View *index = &info->operands[(refs >> 5) - 1];
            view->index                     = (uint16_t)index->reg;
            view->segment |= index->segment;
            if (!view->scale && !view->index_kind && view->index_shift < 8) {
                view->scale = 1;
            }
        }
    }
    return IROHA_ERROR_NONE;
}

Iroha_Error iroha_decode_word(const Iroha_Context *ctx, const uint8_t *text, size_t length,
                                     Iroha_Match *match, Iroha_Decode_Info *info) {
    Iroha_Error error = iroha_word_length(ctx, text, length, &match->size);
    if (error) {
        return error;
    }
    uint32_t    word;
    Iroha_Space space = iroha_word_read(ctx, text, match->size * 8u, &word);
    if (!space) {
        return IROHA_ERROR_MODE;
    }

    uint32_t             leaf   = iroha_word_leaf(space, word);
    Iroha_Candidate_List list   = iroha_candidates(leaf);
    unsigned             mask   = (leaf >> 21) & 511u;
    unsigned             shared = 0;
    uint32_t             fixed  = 0;
    if (mask) {
        fixed  = word & iroha_op_masks[mask - 1];
        shared = list.count;
        if (leaf & (1u << 30)) {
            shared = 1;
        }
    }
    error = IROHA_ERROR_UNALLOCATED;
    for (unsigned i = 0; i < list.count; ++i) {
        unsigned id        = iroha_word_candidate_id(list, i);
        unsigned slot      = iroha_word_slot(id);
        uint64_t preferred = 0;
        uint32_t pattern   = iroha_word_pattern(slot);
        if (i < shared) {
            if (fixed != pattern) {
                continue;
            }
        } else {
            if (pattern & ~word) {
                continue;
            }
            if (iroha_word_filter(slot) & 2u) {
                unsigned page = slot / IROHA_WORD_FILTER_SPAN;
                if ((word & iroha_word_filter_masks[page]) != pattern) {
                    continue;
                }
            } else {
                unsigned desc  = iroha_op_word_id(IROHA_RANK(op_word_id, slot));
                unsigned shape = iroha_op_desc_shape(desc);
                if ((word & iroha_op_masks[iroha_op_shape_mask(shape)]) != pattern) {
                    continue;
                }
                preferred = iroha_op_preferred[iroha_op_shape_preferred(shape)];
            }
        }

        Iroha_Error rejected = iroha_word_check(ctx, slot, word, &match->fields);
        if (!rejected && (word & (uint32_t)(preferred >> 32)) != (uint32_t)preferred) {
            rejected = iroha_word_should(ctx->arch);
        }
        Iroha_Opcode_Candidate candidate;
        if (!rejected) {
            candidate = iroha_candidate(id);
            if (!iroha_word_supported(ctx, (unsigned)candidate.form)) {
                rejected = iroha_word_missing(ctx, &candidate);
                if (!rejected) {
                    slot = iroha_word_slot(iroha_op_first(candidate.form) + candidate.encoding);
                }
            }
        }
        if (!rejected) {
            match->form     = (uint16_t)candidate.form;
            match->encoding = (uint16_t)candidate.encoding;
            if (info) {
                info->segment_count = 1;
                info->segments[0]   = (Iroha_Segment){IROHA_SEGMENT_WORD, 0, (uint8_t)match->size};
            } else if (!iroha_wo_validate_needed(ctx, slot)) {
                return IROHA_ERROR_NONE;
            }
            return iroha_word_operands(ctx, candidate.form, slot, word, info);
        }
        if (error == IROHA_ERROR_UNALLOCATED ||
            (IrohaErrorFlags(ctx->arch, error) & IROHA_ERROR_WEAK)) {
            if (rejected != IROHA_ERROR_UNALLOCATED) {
                error = rejected;
            }
        }
    }
    return error;
}

int iroha_mode(const Iroha_Context *ctx) {
    if ((unsigned)ctx->arch >= IROHA_ARCH_COUNT) {
        return 0;
    }
    unsigned modes = iroha_arches[ctx->arch].bitness;
    if (!(modes & iroha_bitness_mask(ctx->bitness))) {
        return 0;
    }
    return !ctx->stack_width || ctx->stack_width == ctx->bitness ||
           (ctx->bitness <= 32 && ctx->stack_width <= 32 &&
            (modes & iroha_bitness_mask(ctx->stack_width)));
}

Iroha_Error iroha_segments(const Iroha_Segment *segments, unsigned count, size_t size) {
    if (count > 16) {
        return IROHA_ERROR_CAPACITY;
    }
    unsigned end = 0;
    for (unsigned i = 0; i < count; ++i) {
        Iroha_Segment part = segments[i];
        if (!part.size || part.offset != end || part.kind >= IROHA_SEGMENT_COUNT) {
            return IROHA_ERROR_INVALID;
        }
        end += part.size;
    }
    if (count && end != size) {
        return IROHA_ERROR_INVALID;
    }
    return IROHA_ERROR_NONE;
}

Iroha_Step IrohaDecodedStep(const Iroha_Instruction *inst, const Iroha_Decode_Info *info) {
    if (!inst || !info) {
        return (Iroha_Step){0};
    }
    Iroha_Step step    = {0};
    step.instruction   = *inst;
    step.operands      = info->operands;
    step.count         = info->operand_count;
    step.width         = info->width;
    step.address_width = info->address_width;
    step.stack_width   = info->stack_width;
    step.fields        = info->fields;
    step.total_count   = info->total_count;
    return step;
}

Iroha_Error IrohaLength(const Iroha_Context *ctx, const uint8_t *text, size_t length,
                        uint16_t *size) {
    if (!ctx || !size || (length && !text)) {
        return IROHA_ERROR_INVALID;
    }
#ifdef IROHA_BYTE_ARCH
    if (iroha_byte_window(ctx, length)) {
        unsigned n = iroha_byte_length_legacy(ctx, text).size;
        if (n) {
            *size = (uint16_t)n;
            return IROHA_ERROR_NONE;
        }
        return iroha_byte_length_result(ctx, text, length, size);
    }
#endif

    if (!iroha_mode(ctx)) {
        return IROHA_ERROR_MODE;
    }

    if (!length) {
        return IROHA_ERROR_TRUNCATED;
    }

#ifdef IROHA_BYTE_ARCH
    if (iroha_byte_stream(ctx)) {
        return iroha_byte_length_result(ctx, text, length, size);
    }
#endif
#ifdef IROHA_WORD_STREAM
    return iroha_word_length(ctx, text, length, size);
#else
    return IROHA_ERROR_MODE;
#endif
}

static Iroha_Error iroha_custom_decode(const Iroha_Context *ctx, uint32_t ea, const uint8_t *text,
                                       size_t length, Iroha_Match *match, Iroha_Decode_Info *info) {
    Iroha_Error error = ctx->decode(ctx, ea, text, length, match, info);
    if (error) {
        return error;
    }

    const Iroha_Arch *arch = &iroha_arches[ctx->arch];
    if (!match->size || !iroha_in_range(match->form, arch->start, arch->count)) {
        return IROHA_ERROR_INVALID;
    }

    if (match->size > length) {
        return IROHA_ERROR_TRUNCATED;
    }

    if (IrohaSupports(ctx, match->form) == IROHA_NO) {
        return IROHA_ERROR_FEATURE;
    }

    return IROHA_ERROR_NONE;
}

static Iroha_Error iroha_finish_operands(unsigned form, Iroha_Decode_Info *info) {
    unsigned header     = iroha_header(form);
    unsigned mask       = iroha_header_visible[header];
    info->total_count   = iroha_header_operands[header];
    info->operand_count = iroha_popcount32(mask);

    unsigned position = 0;
    for (unsigned i = 0; i < info->total_count; ++i) {
        Iroha_Operand_View *operand = info->operands + i;
        if (operand->segment > info->segment_count) {
            return IROHA_ERROR_OPERAND;
        }

        if (mask & (1u << i)) {
            if (position != i) {
                Iroha_Operand_View  visible = *operand;
                Iroha_Operand_View *first   = info->operands + position;
                memmove(first + 1, first, (i - position) * sizeof(*first));
                *first = visible;
            }
            ++position;
        }
    }

    return IROHA_ERROR_NONE;
}

IROHA_NOINLINE
Iroha_Error IrohaDecodeEx(const Iroha_Context *ctx, uint32_t ea, const uint8_t *text, size_t length,
                          Iroha_Instruction *out, Iroha_Decode_Info *info) {
    if (!ctx || !out || (length && !text)) {
        return IROHA_ERROR_INVALID;
    }
    if (!iroha_mode(ctx)) {
        return IROHA_ERROR_MODE;
    }
    if (!length) {
        return IROHA_ERROR_TRUNCATED;
    }

    Iroha_Match match    = {0};
    match.form           = UINT16_MAX;
    match.fields.bitness = ctx->bitness;

    if (info) {
        memset(info, 0, sizeof(*info));
        info->width         = ctx->bitness;
        info->address_width = ctx->bitness;
    }

    Iroha_Error error;
    if (ctx->decode) {
        error = iroha_custom_decode(ctx, ea, text, length, &match, info);
    } else {
        error = iroha_match(ctx, text, length, &match, info);
    }
    if (error) {
        return error;
    }

    match.fields.bitness   = ctx->bitness;
    Iroha_Instruction inst = {
        .ea   = ea,
        .size = match.size,
    };
    int selected = IrohaSelectForm(match.form, match.encoding, &match.fields);
    if (selected == IROHA_IFORM_INVALID) {
        return IROHA_ERROR_INVALID;
    }
    inst.form = (uint16_t)selected;
    if (inst.size <= sizeof(inst.bytes)) {
        memcpy(inst.bytes, text, inst.size);
    } else {
        memcpy(inst.view, &text, sizeof(text));
    }

    if (info) {
        error = iroha_segments(info->segments, info->segment_count, inst.size);
        if (error) {
            return error;
        }
        info->fields = match.fields;
#ifdef IROHA_VLEN_FIRST
        if (ctx->arch == IROHA_RISCV &&
            iroha_in_range(ctx->chip, IROHA_VLEN_FIRST, IROHA_VLEN_COUNT)) {
            info->fields.vlen = iroha_chip_vlen(ctx->chip - IROHA_VLEN_FIRST);
        }
#endif
        info->stack_width = ctx->stack_width;
        if (!info->stack_width) {
            info->stack_width = ctx->bitness;
        }

        error = iroha_finish_operands(match.form, info);
        if (error) {
            return error;
        }
    }

    *out = inst;
    return IROHA_ERROR_NONE;
}

IROHA_GCC_NOINLINE static Iroha_Error iroha_decode_fallback(const Iroha_Context *ctx, uint32_t ea,
                                         const uint8_t *text, size_t length,
                                         Iroha_Instruction *out) {
    Iroha_Instruction inst;
    Iroha_Error       error = IrohaDecodeEx(ctx, ea, text, length, &inst, NULL);
    if (!error) {
        *out = inst;
    }
    return error;
}

static int iroha_prefix_memory(const Iroha_Decode_Info *info, unsigned form, unsigned reg) {
    unsigned shape      = iroha_shape_offsets(form);
    unsigned visible    = 0;
    unsigned suppressed = info->operand_count;
    for (unsigned i = 0; i < info->total_count; ++i) {
        const Iroha_Byte_Operand *op = iroha_byte_operand_descriptor(shape, i);
        unsigned                  index;
        if (op->visible) {
            index = visible++;
        } else {
            index = suppressed++;
        }
        if (op->kind != IROHA_OPERAND_KIND_MEM || info->operands[index].segment_reg != reg) {
            continue;
        }
        if (op->source == IROHA_SOURCE_X86_RELATION_OPERAND_RM ||
            op->source == IROHA_SOURCE_X86_RELATION_OPERAND_MOFFS ||
            iroha_byte_locals[op->local].overridable || reg == IROHA_REG_X86_DS3) {
            return 1;
        }
    }
    return 0;
}

static int iroha_prefix_repeat(const Iroha_Context *ctx, unsigned form, unsigned rep) {
    unsigned tags = iroha_syntax_tags(IROHA_RANK(syntax_ends, form));
    if ((tags & IROHA_FMT_TAG_REP) || iroha_fmt_hle(tags, rep)) {
        return 1;
    }
    return rep == IROHA_FMT_REP_F2 && (tags & IROHA_FMT_TAG_MPX_PREFIX_ABLE) &&
           iroha_prefix_mpx(ctx);
}

unsigned IrohaPrefixes(const Iroha_Context *ctx, const Iroha_Instruction *inst,
                       const Iroha_Decode_Info *info, Iroha_Prefix_Use *uses, unsigned capacity) {
    if (!ctx || !inst || !info || ctx->arch != IROHA_BYTE_ARCH || !info->segment_count) {
        return 0;
    }
    unsigned legacy = 0;
    unsigned next   = 0;
    if (info->segments[0].kind == IROHA_SEGMENT_PREFIX) {
        legacy = info->segments[0].size;
        next   = 1;
    }
    unsigned count = legacy;
    if (next < info->segment_count && info->segments[next].kind == IROHA_SEGMENT_REX) {
        ++count;
    }
    if (count > inst->size || count > IROHA_COUNT(info->segments)) {
        return 0;
    }
    unsigned form = IrohaBaseForm(inst);
    if (!iroha_in_range(form, IROHA_X86_IFORM_START, IROHA_X86_IFORM_COUNT)) {
        return 0;
    }
    if (!count || !capacity || !uses) {
        return count;
    }
    unsigned header = iroha_header(form);
    if (info->total_count != iroha_header_operands[header] ||
        info->operand_count != iroha_popcount32(iroha_header_visible[header])) {
        return 0;
    }
    if (!legacy) {
        uses[0] = IROHA_PREFIX_EFFECTIVE;
        return count;
    }
    const uint8_t      *bytes     = IrohaBytes(inst);
    const Iroha_Fields *fields    = &info->fields;
    unsigned            pos       = iroha_op_first(form) + IrohaEncodingIndex(inst) - IROHA_BYTE_FIRST;
    unsigned            desc      = iroha_op_byte_id(pos) - IROHA_BYTE_DESCRIPTOR_START;
    unsigned            role      = iroha_prefix_role(desc);
    unsigned last[IROHA_PREFIX_ROLE_COUNT] = {0};
    unsigned mandatory = 0;
    for (unsigned i = 0; i < legacy; ++i) {
        unsigned byte  = bytes[i];
        unsigned bit   = 1u << i;
        unsigned field = iroha_prefix_field(ctx, byte, last[IROHA_PREFIX_ROLE_REP]);
        if (field == IROHA_PREFIX_ROLE_NONE) {
            continue;
        }
        if (field == IROHA_PREFIX_ROLE_SEGMENT) {
            unsigned reg = iroha_byte_segment_reg[iroha_byte_prefix[byte] >> 4];
            if (fields->no_track) {
                if (reg != IROHA_REG_X86_DS) {
                    continue;
                }
            } else if (role == IROHA_PREFIX_ROLE_BRANCH) {
                if (reg != IROHA_REG_X86_CS && reg != IROHA_REG_X86_DS) {
                    bit = 0;
                }
            } else if (ctx->bitness == 64 && reg != IROHA_REG_X86_FS && reg != IROHA_REG_X86_GS) {
                continue;
            }
        } else if (field == IROHA_PREFIX_ROLE_ICE286) {
            if (role == field) {
                mandatory = bit;
            }
            continue;
        } else if (field == IROHA_PREFIX_ROLE_OSZ && role == field && !last[field]) {
            mandatory = bit;
        }
        last[field] = bit;
    }

    if (role == IROHA_PREFIX_ROLE_REP) {
        mandatory = last[IROHA_PREFIX_ROLE_REP];
    } else if (last[IROHA_PREFIX_ROLE_REP] && !iroha_prefix_repeat(ctx, form, fields->rep)) {
        last[IROHA_PREFIX_ROLE_REP] = 0;
    }
    if (last[IROHA_PREFIX_ROLE_SEGMENT] && !fields->no_track && role != IROHA_PREFIX_ROLE_BRANCH &&
        !iroha_prefix_memory(info, form, fields->segment_reg)) {
        last[IROHA_PREFIX_ROLE_SEGMENT] = 0;
    }
    if (last[IROHA_PREFIX_ROLE_DS2_PREFIX] && !iroha_prefix_memory(info, form, IROHA_REG_X86_DS2)) {
        last[IROHA_PREFIX_ROLE_DS2_PREFIX] = 0;
    }
    if (last[IROHA_PREFIX_ROLE_DS3_PREFIX] && !iroha_prefix_memory(info, form, IROHA_REG_X86_DS3)) {
        last[IROHA_PREFIX_ROLE_DS3_PREFIX] = 0;
    }

    unsigned effective = 1u << legacy;
    for (unsigned i = 0; i < IROHA_COUNT(last); ++i) {
        effective |= last[i];
    }
    for (unsigned i = 0; i < count && i < capacity; ++i) {
        uses[i] = (Iroha_Prefix_Use)((effective >> i) & 1u);
        if (mandatory & (1u << i)) {
            uses[i] = IROHA_PREFIX_MANDATORY;
        }
    }
    return count;
}
