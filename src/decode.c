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

static inline uint64_t iroha_byte_load(const uint8_t *text, unsigned size) {
    uint64_t value = 0;
    switch (size) {
    case 1:
        return text[0];
    case 2:
        return (uint64_t)text[0] | (uint64_t)text[1] << 8;
    case 4:
        return (uint64_t)text[0] | (uint64_t)text[1] << 8 | (uint64_t)text[2] << 16 |
               (uint64_t)text[3] << 24;
    case 8:
        return (uint64_t)text[0] | (uint64_t)text[1] << 8 | (uint64_t)text[2] << 16 |
               (uint64_t)text[3] << 24 | (uint64_t)text[4] << 32 | (uint64_t)text[5] << 40 |
               (uint64_t)text[6] << 48 | (uint64_t)text[7] << 56;
    }
    for (unsigned j = 0; j < size; ++j) {
        value |= (uint64_t)text[j] << (8 * j);
    }
    return value;
}

static inline void iroha_byte_units(const uint8_t *text, const Iroha_Decode_Info *info,
                                    unsigned first, Iroha_Byte_Units *units) {
    unsigned count = 0;
    *units         = (Iroha_Byte_Units){0};
    if (!first) {
        return;
    }
    for (unsigned i = first - 1; i < info->segment_count; ++i) {
        const Iroha_Segment *part = info->segments + i;
        Iroha_Byte_Unit     *unit;
        if (part->kind == IROHA_SEGMENT_DISPLACEMENT) {
            unit = &units->disp;
        } else if (part->kind == IROHA_SEGMENT_IMMEDIATE) {
            unit = &units->immediate[count++];
        } else {
            continue;
        }
        unit->bits    = part->size * 8u;
        unit->segment = i + 1;
        unit->value |= iroha_byte_load(text + part->offset, part->size);
    }
    units->first = count > 2;
}

static inline const Iroha_Byte_Operand *iroha_byte_operand_descriptor(unsigned shape, unsigned i) {
    unsigned id = iroha_shape_id(shape, i) - IROHA_BYTE_SHAPE_START;
    return iroha_byte_descriptors + iroha_byte_shape(id);
}

static inline Iroha_Error iroha_byte_register_operand(const Iroha_Byte_State   *state,
                                                      const Iroha_Byte_Operand *operand,
                                                      uint32_t                 *reg) {
    Iroha_Byte_Widths widths = iroha_byte_widths_at(state, state->bitness);
    unsigned choice = iroha_byte_choices[operand->layout + widths.index[operand->by]];
    return iroha_byte_bind(state, NULL, operand, iroha_byte_layouts + choice, reg, NULL, NULL);
}

static inline unsigned iroha_byte_operand_plan(unsigned form) {
    unsigned index = form - IROHA_X86_IFORM_START;
    unsigned block = iroha_byte_operand_plans_blocks[index >> 5];
    return iroha_byte_operand_plans[32 * block + (index & 31u)];
}

unsigned iroha_byte_index_flags(unsigned form, unsigned vsib) {
    static const uint8_t flags[] = {
        0, IROHA_OPERAND_VSIB,
        IROHA_OPERAND_MIB, IROHA_OPERAND_MIB,
        IROHA_OPERAND_VSIB | IROHA_OPERAND_QWORD_INDEX,
        IROHA_OPERAND_VSIB | IROHA_OPERAND_QWORD_INDEX,
    };
    unsigned index = iroha_byte_operand_plan(form) & 3u;
    return flags[2 * index + (vsib != 0)];
}

static Iroha_Error iroha_byte_validate_registers(const Iroha_Byte_State *state, unsigned form) {
    unsigned mask = (iroha_byte_operand_plan(form) >> 2) & 3u;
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

static inline void iroha_byte_dimensions(Iroha_Operand_View *view, unsigned bits,
                                         const Iroha_Byte_Layout *layout) {
    if (bits == layout->bits) {
        view->width = layout->width;
        view->lanes = layout->lanes;
    } else if (layout->stride && layout->stride < bits) {
        view->width = layout->stride;
        view->lanes = bits / layout->stride;
    } else if (bits) {
        iroha_chunks(bits, &view->width, &view->lanes);
    }
}

static inline unsigned iroha_byte_register_bits(uint32_t reg) {
    if (reg >= IROHA_REG_COUNT) {
        return 0;
    }
    Iroha_View v = iroha_view(reg);
    if (!(v.flags & IROHA_REG_STATE)) {
        return 0;
    }
    return v.bits;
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

static inline void iroha_byte_relative(unsigned address_size, Iroha_Operand_View *view) {
    if (!view->base && !view->index && view->encoded_bits == address_size) {
        view->value = view->raw;
    }
    if (view->base == IROHA_REG_X86_EIP || view->base == IROHA_REG_X86_RIP) {
        view->flags |= IROHA_OPERAND_RELATIVE;
    }
}

static Iroha_Error iroha_byte_operands(const Iroha_Byte_State  *state,
                                       const Iroha_Byte_Cursor *cursor, const Iroha_Match *match,
                                       Iroha_Decode_Info *info) {
    unsigned shape  = iroha_shape_offsets(match->form);
    unsigned header = iroha_header(match->form);
    unsigned count  = iroha_header_operands[header];
    unsigned from   = iroha_header_broadcast_from(header);
    unsigned regs   = 0;
    uint16_t registers[IROHA_MAX_OPERANDS];
    if (!count) {
        return IROHA_ERROR_NONE;
    }

    Iroha_Byte_Widths   widths   = iroha_byte_widths_at(state, info->stack_width);
    Iroha_Operand_View *source   = NULL;
    unsigned            deferred = 0;
    Iroha_Byte_Units    units;
    iroha_byte_units(cursor->text, info, cursor->units, &units);
    for (unsigned i = 0; i < count; ++i) {
        const Iroha_Byte_Operand *operand = iroha_byte_operand_descriptor(shape, i);
        unsigned                  index   = operand->layout + widths.index[operand->by];
        unsigned                  choice  = iroha_byte_choices[index];
        if (!choice) {
            return IROHA_ERROR_RESERVED;
        }
        const Iroha_Byte_Layout *layout = iroha_byte_layouts + choice;
        Iroha_Operand_View      *view   = info->operands + i;
        unsigned                 bits   = layout->bits;
        unsigned                 kind   = operand->kind;

        view->address   = operand->address;
        view->immediate = operand->immediate;
        view->flags     = operand->flags;
        view->pack      = layout->pack;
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
                bits = iroha_byte_register_bits(view->reg);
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
            iroha_byte_relative(state->address_size, view);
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
        if (operand->decorate) {
            source = view;
        }
        iroha_byte_dimensions(view, bits, layout);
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

static inline int iroha_byte_unsupported(const Iroha_Context *ctx, unsigned form) {
    if (ctx->bitness != 64) {
        return iroha_supports(ctx, (int)form) == IROHA_NO;
    }
    unsigned block   = iroha_form_profiles(form >> 2);
    unsigned profile = iroha_profile_blocks(block * 4 + (form & 3u));
    unsigned index   = iroha_byte_support_profiles[profile];
    if (!index) {
        return iroha_supports(ctx, (int)form) == IROHA_NO;
    }
    uint64_t missing = iroha_byte_missing(ctx);
    return (missing & iroha_byte_support_masks[index * 2]) &&
           (missing & iroha_byte_support_masks[index * 2 + 1]);
}

static inline Iroha_Error iroha_byte_finish(const Iroha_Context *ctx, Iroha_Byte_State *state,
                                            Iroha_Match *match, Iroha_Opcode_Candidate candidate,
                                            unsigned layout) {
    match->form     = (uint16_t)candidate.form;
    match->encoding = (uint16_t)candidate.encoding;
    iroha_byte_apply_layout(ctx, state, layout);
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

int iroha_byte_encodable(const Iroha_Context *ctx, unsigned form) {
    Iroha_Instruction inst    = {.form = (uint16_t)form};
    unsigned          count   = IrohaMap(&inst, 0).encodings;
    uint32_t          settled = (iroha_byte_settled(ctx) & ~(1u << 30)) | 1u << 31;
    Iroha_Context     branch  = *ctx;
    if (!(settled & IROHA_X86_POLICY_NEAR_BRANCH_66_MASK)) {
        branch.known_policies |= IROHA_X86_POLICY_NEAR_BRANCH_66_MASK;
        branch.policies |= IROHA_X86_POLICY_NEAR_BRANCH_66_MASK;
    }
    for (unsigned i = 0; i < count; ++i) {
        unsigned rule    = iroha_byte_descriptor(form, i);
        unsigned plan    = iroha_byte_plan(rule);
        unsigned group   = iroha_byte_plan_group[plan];
        uint32_t mask    = iroha_byte_pattern_mask[iroha_byte_plan_mask[plan]] & IROHA_BYTE_CONTEXT_KEY;
        unsigned space   = IrohaMap(&inst, i).space;
        unsigned choices = 32;
        if (space == IROHA_SPACE_X86_LEGACY && ctx->bitness != 64) {
            choices = 8;
            settled |= 1u << 30;
        } else {
            settled &= ~(1u << 30);
        }
        Iroha_Opcode_Candidate candidate = {.form = (uint16_t)form, .encoding = (uint16_t)i};
        for (unsigned bits = 0; bits < choices; ++bits) {
            Iroha_Byte_State state = {0};
            iroha_byte_layout_fields(&state, iroha_byte_plan_layout[plan]);
            state.space   = space;
            state.bitness = ctx->bitness;
            state.osz     = (bits >> 1) & 1u;
            state.asz     = (bits >> 2) & 1u;
            state.w       = (bits >> 3) & 1u;
            state.rex2    = bits >> 4;
            if ((iroha_byte_key(&state) ^ iroha_byte_expected(rule)) & mask) {
                continue;
            }
            const Iroha_Context *view = bits & 1u ? &branch : ctx;
            unsigned             j    = iroha_byte_checks_starts[group];
            unsigned             end  = iroha_byte_checks_starts[group + 1];
            for (; j < end; ++j) {
                unsigned check    = iroha_byte_checks[j];
                uint32_t policies = iroha_byte_context_checks[check];
                if (policies && !(policies & ~settled) &&
                    iroha_byte_check(view, &state, check, candidate)) {
                    break;
                }
            }
            if (j == end) {
                return 1;
            }
        }
    }
    return !count;
}

static inline int iroha_byte_take_modrm(Iroha_Byte_State *state, Iroha_Byte_Cursor *cursor,
                                         unsigned row) {
    iroha_byte_take(cursor, IROHA_SEGMENT_MODRM, 1);
    if (row & 1u) {
        if (cursor->pos >= cursor->end) {
            return 0;
        }
        iroha_byte_read_sib(state, cursor->text[cursor->pos]);
        iroha_byte_take(cursor, IROHA_SEGMENT_SIB, 1);
    }
    return 1;
}

static inline Iroha_Error iroha_byte_memory(Iroha_Byte_State *state, Iroha_Byte_Cursor *cursor) {
    if (!state->has_modrm) {
        return iroha_byte_short(cursor);
    }
    unsigned row = iroha_byte_memory_row(state);
    if (!iroha_byte_take_modrm(state, cursor, row)) {
        return iroha_byte_short_field(cursor, 1);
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

enum {
    IROHA_BYTE_UNCHECKED = 0,
    IROHA_BYTE_VALIDATE  = 1,
    IROHA_BYTE_SETTLE    = 2,
};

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
    if (validate == IROHA_BYTE_VALIDATE) {
        error = iroha_byte_escape_valid(state);
        if (error) {
            return error;
        }
    }
    if (!state->opcode_last) {
        error = iroha_byte_opcode(ctx, state, cursor, validate == IROHA_BYTE_VALIDATE);
        if (error) {
            return error;
        }
    }
    state->has_modrm = cursor->pos < cursor->end;
    if (state->has_modrm) {
        iroha_byte_read_modrm(state, cursor->text[cursor->pos]);
        if (validate == IROHA_BYTE_VALIDATE) {
            error = iroha_byte_check_modrm(ctx, state);
            if (error) {
                return error;
            }
        } else if (validate == IROHA_BYTE_SETTLE) {
            iroha_byte_settle_modrm(state);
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
            return iroha_byte_opcode(ctx, state, cursor, validate == IROHA_BYTE_VALIDATE);
        }
    }
    return IROHA_ERROR_NONE;
}

static inline void iroha_byte_fields(const Iroha_Byte_State *state, Iroha_Fields *fields) {
    fields->bitness       = state->bitness;
    fields->word          = state->opcode;
    fields->mod           = state->mod;
    fields->reg           = state->reg;
    fields->rm            = state->rm;
    fields->pp            = state->pp;
    fields->vl            = state->vl;
    fields->rep           = state->rep;
    fields->w             = state->w;
    fields->z             = state->z;
    fields->segment_reg   = state->segment_reg;
    fields->lock          = state->lock;
    fields->osz           = state->osz;
    fields->asz           = state->asz;
    fields->rex           = state->rex;
    fields->rex2          = state->rex2;
    fields->mvex_sss      = state->mvex_sss;
    fields->mvex_eh       = state->mvex_eh;
    fields->operand_size  = state->operand_size;
    fields->nesting_level = state->nesting_level;
    if (state->payload == IROHA_BYTE_PAYLOAD_NONE) {
        fields->evex_b = state->evex_b;
        fields->aaa    = state->aaa;
    } else {
        fields->nd = state->nd;
        if (state->payload == IROHA_BYTE_PAYLOAD_SCC) {
            fields->scc = state->scc;
        } else {
            fields->nf = state->nf;
        }
    }
}

static inline Iroha_Error iroha_byte_tail(Iroha_Byte_State *state, Iroha_Byte_Cursor *cursor,
                                          unsigned layout) {
    unsigned width  = state->operand_size;
    unsigned column = (width > 16) + (width > 32);
    uint32_t fixed  = iroha_stream_tail[3 * layout + column];
    unsigned moffs  = iroha_stream_moffs[layout] * (state->address_size / 8);
    if (!(fixed | moffs)) {
        return IROHA_ERROR_NONE;
    }
    unsigned relative = fixed & 255u;
    unsigned selector = (fixed >> 8) & 255u;
    unsigned first    = (fixed >> 16) & 255u;
    unsigned second   = fixed >> 24;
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

static inline Iroha_Error iroha_byte_read_address(Iroha_Byte_State *state, Iroha_Byte_Cursor *cursor,
                                                  unsigned address) {
    if (address != IROHA_BYTE_DEFAULT_ADDRESS) {
        state->address_size = iroha_byte_address_size(state, address);
    }
    if (state->modrm + 1u == IROHA_MODRM_NO) {
        state->mod       = 0;
        state->reg       = 0;
        state->rm        = 0;
        state->has_modrm = 0;
    } else if (!state->opcode_last && !state->extra_unit) {
        return iroha_byte_memory(state, cursor);
    }
    return IROHA_ERROR_NONE;
}

static Iroha_Error iroha_byte_body(const Iroha_Context *ctx, Iroha_Byte_State *state,
                                   Iroha_Byte_Cursor *cursor, Iroha_Match *match, int selected) {
    Iroha_Error error;
    if (selected == IROHA_IFORM_INVALID) {
        error = iroha_byte_select(ctx, state, match);
        if (error == IROHA_ERROR_TRUNCATED) {
            return iroha_byte_short(cursor);
        }
        if (error) {
            return error;
        }
    } else {
        Iroha_Opcode_Candidate candidate = iroha_form_encoding(selected);
        if (candidate.form >= IROHA_IFORM_COUNT) {
            return IROHA_ERROR_INVALID;
        }
        unsigned rule = iroha_byte_descriptor(candidate.form, candidate.encoding);
        unsigned plan = iroha_byte_plan(rule);
        iroha_byte_finish(ctx, state, match, candidate, iroha_byte_plan_layout[plan]);
    }

    unsigned layout = iroha_byte_stream_layout(match->form, match->encoding);
    error = iroha_byte_read_address(state, cursor, iroha_stream_address[layout]);
    if (error) {
        return error;
    }
    error = iroha_byte_tail(state, cursor, layout);
    if (error) {
        return error;
    }
    iroha_byte_apply_payload(state);
    match->size = (uint16_t)cursor->pos;
    return IROHA_ERROR_NONE;
}

Iroha_Error iroha_decode_bytes(const Iroha_Context *ctx, const uint8_t *text, size_t length,
                                      Iroha_Match *match, Iroha_Decode_Info *info, int selected) {
    unsigned mode = IROHA_BYTE_VALIDATE;
    if (selected != IROHA_IFORM_INVALID) {
        mode = IROHA_BYTE_SETTLE;
    }
    Iroha_Byte_State  state  = {0};
    Iroha_Byte_Cursor cursor = {text, info, 0, 0, 0, 0};
    Iroha_Error       error  = iroha_byte_head(ctx, &state, &cursor, length, mode);
    if (error) {
        return error;
    }
    error = iroha_byte_body(ctx, &state, &cursor, match, selected);
    if (error) {
        return error;
    }
    iroha_byte_register_modes(ctx, &state);
    if (mode == IROHA_BYTE_VALIDATE) {
        error = iroha_byte_validate(ctx, &state, match);
        if (error) {
            return error;
        }
    }
    iroha_byte_fields(&state, &match->fields);
    if (!info) {
        return IROHA_ERROR_NONE;
    }
    if (cursor.pos > UINT8_MAX) {
        return IROHA_ERROR_CAPACITY;
    }
    if (state.segment || state.prefix_3e) {
        iroha_byte_hints(ctx, &state, match, &match->fields);
    }
    info->width         = state.operand_size;
    info->address_width = state.address_size;
    info->stack_width   = iroha_stack_width(ctx);
    return iroha_byte_operands(&state, &cursor, match, info);
}

static unsigned iroha_group_length(const Iroha_Context *ctx, const Iroha_Byte_State *state,
                                   const Iroha_Byte_Cursor *cursor, size_t length) {
    if (!iroha_projection_mode(ctx) || length < IROHA_INLINE_BYTES) {
        return 0;
    }
    if (state->space != IROHA_SPACE_X86_LEGACY || state->map > 1) {
        return 0;
    }
    if (state->lock || state->rex2) {
        return 0;
    }
    if (state->ice286 || state->iram_prefix) {
        return 0;
    }
    if (state->ds2_prefix || state->ds3_prefix) {
        return 0;
    }
    unsigned group = iroha_length_group[256 * state->map + state->opcode];
    if (!group) {
        return 0;
    }
    unsigned prefixes = cursor->pos - 1 - state->map;
    if (prefixes > IROHA_INLINE_BYTES - 4) {
        return 0;
    }
    unsigned repeat = 0;
    for (unsigned i = 0; i < prefixes; ++i) {
        unsigned byte = cursor->text[i];
        if (iroha_byte_prefix[byte] == 1) {
            if (i + 1 != prefixes) {
                return 0;
            }
            continue;
        }
        if ((byte & 0xfeu) == 0xf2u) {
            if (repeat || ctx->emulation8080) {
                return 0;
            }
            repeat = 1;
        } else if (!iroha_byte_feature(ctx, IROHA_FEATURE_X86_I386, 1)) {
            return 0;
        }
    }
    unsigned widths = iroha_length_widths[8 * group + state->reg];
    unsigned shift = 4 * state->w + 8 * (state->osz && !state->w);
    unsigned bytes = (widths >> shift) & 15u;
    if (!bytes) {
        return 0;
    }
    unsigned size = cursor->pos - 1 + bytes;
    if (widths >> 12) {
        unsigned row = iroha_byte_memory_rows[(state->mod << 3) | state->rm];
        unsigned base = cursor->text[cursor->pos + 1] & 7u;
        size += (row & 1u) + iroha_byte_disp_bytes(row, base);
    }
    if (size > IROHA_INLINE_BYTES || size > cursor->limit) {
        return 0;
    }
    return size;
}

static Iroha_Error iroha_byte_length_stream(const Iroha_Context *ctx, const uint8_t *text,
                                            size_t length, uint16_t *size) {
    Iroha_Byte_State  state  = {0};
    Iroha_Byte_Cursor cursor = {text, NULL, 0, 0, 0, 0};
    Iroha_Error       error  = iroha_byte_head(ctx, &state, &cursor, length, IROHA_BYTE_UNCHECKED);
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
        unsigned group = iroha_group_length(ctx, &state, &cursor, length);
        if (group) {
            *size = (uint16_t)group;
            return IROHA_ERROR_NONE;
        }
        Iroha_Match match = {0};
        error = iroha_byte_body(ctx, &state, &cursor, &match, IROHA_IFORM_INVALID);
        if (error) {
            return error;
        }
    } else {
        state.modrm = iroha_lde_modrm[profile] - 1;
        error = iroha_byte_read_address(&state, &cursor, iroha_lde_address[profile]);
        if (error) {
            return error;
        }
        unsigned policy = iroha_lde_policy[profile];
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

typedef struct Iroha_Byte_Projection {
    unsigned size;
    unsigned form;
} Iroha_Byte_Projection;

static inline void iroha_byte_store(const uint8_t *text, uint32_t ea, Iroha_Instruction *out,
                                    Iroha_Byte_Projection result) {
    out->size = (uint16_t)result.size;
    out->form = (uint16_t)result.form;
    out->ea   = ea;
    iroha_store_inline(text, out, result.size);
}

typedef const uint64_t *Iroha_Scan;

enum {
    iroha_scan_window = 16,
    iroha_scan_pair   = 256,
    iroha_scan_pair2  = iroha_scan_pair + 2048,
    iroha_scan_start  = iroha_scan_pair2 + 256,
    iroha_scan_block
};

static inline unsigned iroha_scan_mode(const Iroha_Context *ctx) {
    return ctx->bitness >> 5;
}

static inline Iroha_Scan iroha_scan_tables(const Iroha_Context *ctx) {
    unsigned bits = ctx->bitness;
    if (bits != 64 && bits != 32 && bits != 16) {
        return NULL;
    }
    if (ctx->emulation8080 || (ctx->stack_width && ctx->stack_width != ctx->bitness)) {
        return NULL;
    }
    return iroha_scan_lanes + iroha_scan_block * iroha_scan_mode(ctx);
}

static inline const uint8_t *iroha_scan_filter(const Iroha_Context *ctx) {
    uint64_t known = ctx->chip | ctx->known_policies;
#if defined(__GNUC__)
#pragma GCC unroll 16
#endif
    for (unsigned i = 0; i < IROHA_FEATURE_WORDS; ++i) {
        known |= ctx->known.words[i];
    }
    if (!known) {
        return NULL;
    }
    return iroha_scan_allowed + 256 * iroha_scan_mode(ctx);
}

static inline unsigned iroha_scan_pair_index(const uint8_t *text) {
    return (text[0] | ((unsigned)text[1] << 8)) & 2047u;
}

static inline uint64_t iroha_scan_pair_at(Iroha_Scan scan, const uint8_t *text) {
    return scan[iroha_scan_pair + iroha_scan_pair_index(text)];
}

static inline uint32_t iroha_scan_pick_at(uint32_t page, unsigned opcode, uint32_t key) {
    unsigned rows = (page >> 12) & 0xfff00u;
    unsigned row  = iroha_scan_pick_row[rows + opcode];
    unsigned base = row >> 17;
    if (row & 0x1f800u) {
        base = iroha_scan_page[base + ((row & key) >> 11 & 63u)];
    }
    unsigned index = base + (row & key & 2047u);
    unsigned block = iroha_scan_pick_blocks[index >> 2];
    unsigned slot  = index & 3u;
    unsigned pick  = iroha_scan_pick[4u * (block & 65535u) + slot];
    unsigned guard = iroha_scan_guard[4u * (block >> 16) + slot];
    return pick | (guard << 16);
}

static inline unsigned iroha_scan_holds(unsigned size, unsigned form, uint32_t key) {
    if (size - 1u >= IROHA_INLINE_BYTES || !form) {
        return 0;
    }
    unsigned check = form >> 16;
    return !((key ^ iroha_scan_check_want[check]) & iroha_scan_check_mask[check]);
}

#define iroha_scan_at(name, index) \
    iroha_scan_##name[8u * iroha_scan_##name##_blocks[(index) >> 3] + ((index) & 7u)]

IROHA_NOINLINE
static Iroha_Byte_Projection iroha_scan_table(Iroha_Scan s, const uint8_t *text) {
    uint32_t step = (uint32_t)s[iroha_scan_start];
    uint32_t key  = 0;
    unsigned at   = 0;
    do {
        unsigned byte = text[at++];
        key |= iroha_scan_at(bits, ((step >> 2) & 0x3f00u) + byte);
        step = iroha_scan_at(step, ((step & 0x3feu) << 7) + byte);
    } while ((step & 1u) && at < IROHA_INLINE_BYTES);
    if (!step || (step & 1u)) {
        return (Iroha_Byte_Projection){0};
    }

    uint32_t done   = iroha_scan_done[step >> 1];
    unsigned skip   = at + 1u - (done & 3u);
    unsigned opcode = text[skip];
    unsigned entry  = iroha_scan_at(size, (done & 0xfff00u) + opcode);
    unsigned fill   = iroha_scan_pair_index(text + skip + 1);
    unsigned size   = skip + (entry & 15u) + iroha_scan_at(tail, (entry & 0xf800u) + fill);
    key |= (uint32_t)(s[iroha_scan_pair + fill] >> 49) & iroha_scan_modrm;
    unsigned form = iroha_scan_pick_at(done, opcode, key);
    if (!entry || !iroha_scan_holds(size, form, key)) {
        return (Iroha_Byte_Projection){0};
    }
    return (Iroha_Byte_Projection){size, (uint16_t)(form - 1u)};
}

static inline unsigned iroha_scan_size_at(unsigned lane, unsigned modrm) {
    unsigned tail = (modrm >> (4u * (lane & 7u))) & 15u;
    return ((lane >> 4) & 15u) + tail;
}

static inline unsigned iroha_scan_vector_key(unsigned unit, unsigned byte) {
    unsigned row = iroha_scan_vector_keys[unit] * 256u;
    return iroha_scan_at(bits, row + byte);
}

static IROHA_INLINE Iroha_Byte_Projection iroha_scan_short(Iroha_Scan s, const uint8_t *text) {
    unsigned row   = (unsigned)(s[text[0]] >> 6) & 0x3f00u;
    uint64_t two   = iroha_scan_at(second, row + text[1]);
    unsigned lane  = (unsigned)(s[iroha_scan_pair2 + text[2]] >> (two & 63u));
    unsigned modrm = (unsigned)(iroha_scan_pair_at(s, text + 3) >> 32);
    unsigned size  = iroha_scan_size_at(lane, modrm);
    uint32_t key   = (uint32_t)(two >> 32) | ((modrm >> 17) & iroha_scan_modrm);
    unsigned form  = iroha_scan_pick_at((uint32_t)two, text[2], key);
    if (iroha_scan_holds(size, form, key)) {
        return (Iroha_Byte_Projection){size, (uint16_t)(form - 1u)};
    }
    return iroha_scan_table(s, text);
}

static IROHA_INLINE Iroha_Byte_Projection iroha_scan_rest(Iroha_Scan s, const uint8_t *text) {
    if (s != iroha_scan_lanes + 2 * iroha_scan_block) {
        return iroha_scan_short(s, text);
    }

    unsigned lead = text[0];
    if (lead == 0x62 || lead == 0xc4) {
        unsigned evex = lead == 0x62;
        unsigned skip = 3 + evex;
        unsigned page = 64 * evex + (text[1] & 31u) + ((text[2] >> 2) & 32u);
        unsigned key  = iroha_scan_vector_key(2 * evex, text[1]);
        key |= iroha_scan_vector_key(2 * evex + 1, text[2]);
        if (evex) {
            key |= iroha_scan_vector_key(4, text[3]);
        }
        unsigned done   = iroha_scan_vector_pages[page];
        unsigned opcode = text[skip];
        unsigned entry  = iroha_scan_at(size, (done & 0xfff00u) + opcode);
        unsigned modrm  = (unsigned)(iroha_scan_pair_at(s, text + skip + 1) >> 32);
        unsigned size   = skip + (entry & 15u) + ((modrm >> 4) & 15u);
        key |= (modrm >> 17) & iroha_scan_modrm;
        unsigned form = iroha_scan_pick_at(done, opcode, key);
        if (done && entry >> 11 == iroha_scan_memory && iroha_scan_holds(size, form, key)) {
            return (Iroha_Byte_Projection){size, (uint16_t)(form - 1u)};
        }
    } else {
        unsigned prefix = lead == 0x66 || (lead & 0xfeu) == 0xf2;
        unsigned rex    = text[prefix];
        unsigned extend = (rex & 0xf0u) == 0x40;
        unsigned skip   = prefix + extend + 1u;
        if (text[skip - 1] == 0x0f) {
            unsigned group = 3 * !prefix + (lead == 0xf3) + 2 * (lead == 0xf2);
            unsigned row   = 2 * group + (extend & (rex >> 3));
            unsigned entry = iroha_scan_escape[256 * row + text[skip]];
            unsigned modrm = (unsigned)(iroha_scan_pair_at(s, text + skip + 1) >> 32);
            unsigned size  = skip + (entry >> 30) + ((modrm >> 4) & 15u);
            unsigned form  = (entry >> (15 * (text[skip + 1] >= 192))) & 32767u;
            if (form && size <= IROHA_INLINE_BYTES) {
                return (Iroha_Byte_Projection){size, (uint16_t)(form - 1u)};
            }
        }
    }
    return iroha_scan_short(s, text);
}

IROHA_NOINLINE
static Iroha_Byte_Projection iroha_scan_one(Iroha_Scan s, const uint8_t *text) {
    return iroha_scan_rest(s, text);
}

#undef iroha_scan_at

static IROHA_INLINE Iroha_Byte_Projection iroha_scan(Iroha_Scan s, const uint8_t *text,
                                                      unsigned batch64) {
    if (batch64 &&
        (text[0] == 0x62 || text[0] == 0x66 ||
         text[0] == 0xf3 || text[0] == 0xc4)) {
        return iroha_scan_rest(iroha_scan_lanes + 2 * iroha_scan_block, text);
    }
    uint64_t lead     = s[text[0]];
    uint64_t next     = iroha_scan_pair_at(s, text + 1);
    unsigned first    = (unsigned)(next >> 32);
    unsigned second   = (unsigned)(iroha_scan_pair_at(s, text + 2) >> 32);
    unsigned lane     = (unsigned)lead + (unsigned)(next >> ((lead >> 8) & 63u));
    unsigned skip     = ((unsigned)lead >> 3) & 1u;
    unsigned modrm    = first ^ ((first ^ second) & (0u - skip));
    unsigned size     = iroha_scan_size_at(lane, modrm);
    unsigned row      = iroha_scan_primary[(lead >> 32) + text[skip]];
    unsigned form     = iroha_scan_forms[(row >> 8) + ((modrm >> 20) & row & 255u)];
    if ((size - 1u >= IROHA_INLINE_BYTES) | !form) {
        if (!batch64) {
            return iroha_scan_one(s, text);
        }
        return iroha_scan_rest(s, text);
    }
    return (Iroha_Byte_Projection){size, (uint16_t)(form - 1u)};
}

IROHA_NOINLINE
static Iroha_Byte_Projection iroha_scan_filtered(Iroha_Scan scan, const Iroha_Context *ctx,
                                                  const uint8_t *allowed, const uint8_t *text) {
    unsigned skip = allowed[text[0]] == 2;
    if (allowed[text[skip]] != 1) {
        return (Iroha_Byte_Projection){0};
    }
    Iroha_Byte_Projection hit = iroha_scan(scan, text, 0);
    if (!hit.size || hit.size > iroha_byte_limit(ctx)) {
        return (Iroha_Byte_Projection){0};
    }
    if (iroha_byte_unsupported(ctx, iroha_base_form(hit.form))) {
        return (Iroha_Byte_Projection){0};
    }
    return hit;
}

static IROHA_INLINE Iroha_Byte_Projection iroha_scan_project(Iroha_Scan scan,
                                                              const Iroha_Context *ctx,
                                                              const uint8_t *allowed,
                                                              const uint8_t *text, unsigned batch64) {
    if (allowed) {
        return iroha_scan_filtered(scan, ctx, allowed, text);
    }
    return iroha_scan(scan, text, batch64);
}

static IROHA_INLINE Iroha_Byte_Projection iroha_byte_project(const Iroha_Context *ctx,
                                                             const uint8_t *text, size_t length) {
    if (length < iroha_scan_window) {
        return (Iroha_Byte_Projection){0};
    }
    Iroha_Scan scan = iroha_scan_tables(ctx);
    if (!scan) {
        return (Iroha_Byte_Projection){0};
    }
    return iroha_scan_project(scan, ctx, iroha_scan_filter(ctx), text, 0);
}

static inline unsigned iroha_byte_fill_kind(const Iroha_Context *ctx, const uint8_t *text,
                                             unsigned form) {
    if (form - IROHA_X86_IFORM_START >= IROHA_X86_IFORM_COUNT) {
        return IROHA_BYTE_FILL_NONE;
    }
    unsigned fill = iroha_byte_operand_plan(form) >> 4;
    if (!fill || iroha_byte_scaled_base(ctx)) {
        return IROHA_BYTE_FILL_NONE;
    }
    if (fill >= IROHA_BYTE_FILL_VECTOR) {
        if (text[0] == 0x62) {
            unsigned extension = (text[1] & 8u) | (~text[2] & 4u);
            if (extension || (text[3] & 0x97u)) {
                return IROHA_BYTE_FILL_NONE;
            }
        }
        return fill;
    }
    const uint8_t *allowed = iroha_scan_allowed + 256 * iroha_scan_mode(ctx);
    unsigned       opcode  = text[allowed[text[0]] == 2];
    if (allowed[opcode] == 1 || opcode == 0x0f || opcode == 0xc7) {
        return fill;
    }
    if (fill == IROHA_BYTE_FILL_CALL && text[0] == 0x67 && text[1] == 0xe8) {
        return fill;
    }
    return IROHA_BYTE_FILL_NONE;
}

static inline void iroha_fill_modrm(Iroha_Fields *fields, unsigned byte) {
    fields->mod = byte >> 6;
    fields->reg = (byte >> 3) & 7u;
    fields->rm  = byte & 7u;
}

static inline void iroha_fill_number(Iroha_Byte_Cursor *cursor, Iroha_Operand_View *view,
                                      unsigned kind, unsigned bytes) {
    view->flags        = IROHA_OPERAND_SIGNED;
    view->encoded_bits = bytes * 8u;
    view->raw          = iroha_byte_load(cursor->text + cursor->pos, bytes);
    view->value        = iroha_byte_signed(view->raw, view->encoded_bits);
    iroha_byte_take(cursor, kind, bytes);
    view->segment = cursor->info->segment_count;
}

static Iroha_Error iroha_fill_memory(Iroha_Byte_Cursor *cursor, unsigned rex,
                                      Iroha_Operand_View *view) {
    Iroha_Decode_Info *info = cursor->info;
    Iroha_Byte_State   state = {
        .bitness      = info->stack_width,
        .address_size = info->address_width,
        .mod          = info->fields.mod,
        .rm           = info->fields.rm,
        .ext_b        = rex & 1u,
        .x            = (rex >> 1) & 1u,
        .modrm        = IROHA_MODRM_YES - 1,
    };
    unsigned row = iroha_byte_memory_row(&state);
    if (!iroha_byte_take_modrm(&state, cursor, row)) {
        return IROHA_ERROR_TRUNCATED;
    }

    view->address     = 1;
    view->base        = iroha_byte_base(&state);
    view->index       = iroha_byte_index(&state);
    view->scale       = (view->index != 0) << (state.sib >> 6);
    view->segment_reg = iroha_byte_memory_default_segment(&state, iroha_reg_value(view->base));

    unsigned bytes = iroha_byte_disp_bytes(row, state.sib_base);
    if (bytes) {
        if (bytes > cursor->end - cursor->pos) {
            return IROHA_ERROR_TRUNCATED;
        }
        iroha_fill_number(cursor, view, IROHA_SEGMENT_DISPLACEMENT, bytes);
        iroha_byte_relative(info->address_width, view);
    }
    return IROHA_ERROR_NONE;
}

static inline unsigned iroha_fill_rex(Iroha_Byte_Cursor *cursor) {
    unsigned byte = cursor->text[cursor->pos];
    if (iroha_byte_prefix[byte] != 1) {
        return 0;
    }
    cursor->info->fields.rex = 1;
    cursor->info->fields.w   = (byte >> 3) & 1u;
    iroha_byte_take(cursor, IROHA_SEGMENT_REX, 1);
    return byte & 7u;
}

static Iroha_Error iroha_fill_vector(Iroha_Byte_Cursor *cursor, unsigned form, unsigned id) {
    const Iroha_Byte_Pattern *plan   = iroha_byte_patterns + id;
    Iroha_Decode_Info        *info   = cursor->info;
    Iroha_Fields             *fields = &info->fields;
    const uint8_t            *text   = cursor->text;
    unsigned lead   = text[0];
    unsigned rex    = 0;
    unsigned high   = 0;
    unsigned source = 0;
    if (lead == 0x62 || (lead & 0xfeu) == 0xc4) {
        unsigned length = 2u + (lead != 0xc5) + (lead == 0x62);
        unsigned control = text[1u + (lead != 0xc5)];
        rex = (~(unsigned)text[1] >> 5) & 7u;
        if (lead == 0xc5) {
            rex &= 4u;
        }
        source = (~control >> 3) & 15u;
        fields->pp = control & 3u;
        fields->w = (lead != 0xc5) & (control >> 7);
        if (lead == 0x62) {
            high = (rex & 2u) << 3;
            rex |= ~text[1] & 16u;
            source |= (~(unsigned)text[3] & 8u) << 1;
            fields->vl = (text[3] >> 5) & 3u;
            iroha_byte_take(cursor, IROHA_SEGMENT_EVEX, length);
        } else {
            fields->vl = (control >> 2) & 1u;
            iroha_byte_take(cursor, IROHA_SEGMENT_VEX, length);
        }
        if (fields->bitness != 64) {
            rex = 0;
            source &= 7u;
        }
    } else {
        if (lead == 0x66 || (lead & 0xfeu) == 0xf2) {
            fields->osz = lead == 0x66;
            fields->rep = (iroha_byte_prefix[lead] >> 4) * (lead != 0x66);
            iroha_byte_take(cursor, IROHA_SEGMENT_PREFIX, 1);
        }
        rex = iroha_fill_rex(cursor);
        if (text[cursor->pos] != 0x0f) {
            return IROHA_ERROR_INVALID;
        }
        unsigned map = text[cursor->pos + 1];
        iroha_byte_take(cursor, IROHA_SEGMENT_ESCAPE, 1 + (map == 0x38 || map == 0x3a));
    }

    fields->word = text[cursor->pos];
    iroha_byte_take(cursor, IROHA_SEGMENT_OPCODE, 1);
    iroha_fill_modrm(fields, text[cursor->pos]);
    unsigned mode = (fields->bitness >> 5) * 4u;
    fields->operand_size = iroha_byte_widths[mode + 2u * fields->osz + fields->w];
    info->width = fields->operand_size;
    info->total_count = plan->count;
    info->operand_count = plan->count;
    unsigned numbers[] = {
        fields->reg + 2u * (rex & 4u) + (rex & 16u),
        fields->rm + 8u * (rex & 1u) + high,
        source,
        0,
    };
    unsigned count = plan->count - plan->immediate;
    for (unsigned i = 0; i < count; ++i) {
        const Iroha_Byte_Vector *vector = iroha_byte_vectors + plan->operands[i];
        Iroha_Operand_View *view = info->operands + i;
        view->reg = vector->base + numbers[vector->slot];
        view->width = vector->width;
        view->lanes = vector->lanes;
        view->pack = vector->pack;
    }
    if (plan->memory) {
        unsigned index = plan->memory - 1;
        Iroha_Operand_View *view = info->operands + index;
        Iroha_Error error = iroha_fill_memory(cursor, rex, view);
        if (error) {
            return error;
        }
        if (lead == 0x62 && fields->mod == 1) {
            Iroha_Byte_State state = {.space = IROHA_SPACE_X86_EVEX, .vl = fields->vl};
            unsigned rule = iroha_byte_descriptor(form, 0);
            iroha_byte_layout_fields(&state, iroha_byte_plan_layout[iroha_byte_plan(rule)]);
            error = iroha_byte_bind_value(view, view->raw, iroha_byte_disp8_scale(&state));
            if (error) {
                return error;
            }
        }
    } else {
        iroha_byte_take(cursor, IROHA_SEGMENT_MODRM, 1);
    }
    if (plan->immediate) {
        Iroha_Operand_View *imm = info->operands + count;
        imm->width = 8;
        imm->lanes = 1;
        imm->immediate = 1;
        imm->encoded_bits = 8;
        imm->raw = text[cursor->pos];
        imm->value = imm->raw;
        iroha_byte_take(cursor, IROHA_SEGMENT_IMMEDIATE, 1);
        imm->segment = info->segment_count;
    }
    if (cursor->pos != cursor->end) {
        return IROHA_ERROR_INVALID;
    }
    return IROHA_ERROR_NONE;
}

static Iroha_Error iroha_byte_fill(const Iroha_Context *ctx, const uint8_t *text,
                                    Iroha_Decode_Info *info, Iroha_Byte_Projection seed,
                                    unsigned fill) {
    Iroha_Byte_Cursor cursor = {text, info, seed.size, seed.size, 0, 0};
    Iroha_Fields     *fields = &info->fields;
    unsigned          bits   = ctx->bitness;
    unsigned          rex    = 0;

    fields->bitness     = bits;
    info->address_width = bits;
    info->stack_width   = bits;
    if (fill >= IROHA_BYTE_FILL_VECTOR) {
        return iroha_fill_vector(&cursor, seed.form, fill - IROHA_BYTE_FILL_VECTOR + 1);
    }
    if (text[0] == 0x67) {
        fields->asz = 1;
        info->address_width = 32;
        if (bits == 32) {
            info->address_width = 16;
        }
        iroha_byte_take(&cursor, IROHA_SEGMENT_PREFIX, 1);
    } else if (bits == 64) {
        rex = iroha_fill_rex(&cursor);
    }
    if (text[cursor.pos] == 0x0f) {
        iroha_byte_take(&cursor, IROHA_SEGMENT_ESCAPE, 1);
    }
    unsigned opcode = text[cursor.pos];
    fields->word = opcode;
    iroha_byte_take(&cursor, IROHA_SEGMENT_OPCODE, 1);

    unsigned width = bits;
    if (fill < IROHA_BYTE_FILL_BRANCH && bits == 64) {
        width = 32u << fields->w;
    }
    unsigned base = iroha_byte_gpr[width >> 5];
    if (!base) {
        return IROHA_ERROR_REGISTER;
    }
    fields->operand_size = width;
    info->width          = width;

    Iroha_Operand_View *views = info->operands;
    unsigned            immediate = 0;
    if (fill >= IROHA_BYTE_FILL_BRANCH) {
        unsigned visible = fill != IROHA_BYTE_FILL_RETURN;
        unsigned stack   = fill != IROHA_BYTE_FILL_BRANCH;
        unsigned ip      = fill == IROHA_BYTE_FILL_BRANCH || fill >= IROHA_BYTE_FILL_CALL;
        unsigned count   = visible + ip + 3u * stack;
        info->operand_count = visible;
        info->total_count   = count;
        for (unsigned i = 0; i < count; ++i) {
            views[i].width = width;
            views[i].lanes = 1;
        }
        if (stack) {
            unsigned marker = IROHA_REG_X86_STACKPUSH;
            if (fill == IROHA_BYTE_FILL_POP || fill == IROHA_BYTE_FILL_RETURN) {
                marker = IROHA_REG_X86_STACKPOP;
            }
            views[visible].reg           = marker;
            views[count - 2].address     = 1;
            views[count - 2].base        = base + 4;
            views[count - 2].segment_reg = IROHA_REG_X86_SS;
            views[count - 1].reg         = base + 4;
        }
        if (ip) {
            views[visible + stack].reg = iroha_byte_ip[width >> 5];
            immediate = visible;
        } else {
            views->reg = base + (opcode & 7u) + 8u * (rex & 1u);
        }
    } else {
        unsigned            index = fill == IROHA_BYTE_FILL_REG_RM;
        Iroha_Operand_View *rm    = views + index;
        rm->width = width;
        rm->lanes = 1;
        unsigned ext = base + 8u * (rex & 1u);
        if (fill == IROHA_BYTE_FILL_OPCODE_IMM) {
            rm->reg = ext + (opcode & 7u);
        } else {
            if (cursor.pos >= cursor.end) {
                return IROHA_ERROR_TRUNCATED;
            }
            iroha_fill_modrm(fields, text[cursor.pos]);
            if (fields->mod == 3) {
                iroha_byte_take(&cursor, IROHA_SEGMENT_MODRM, 1);
                rm->reg = ext + fields->rm;
            } else {
                if (width != info->address_width) {
                    unsigned shape = iroha_shape_offsets(seed.form);
                    if (iroha_byte_operand_descriptor(shape, index)->kind == IROHA_OPERAND_KIND_AGEN) {
                        rm->width = info->address_width;
                    }
                }
                Iroha_Error error = iroha_fill_memory(&cursor, rex, rm);
                if (error) {
                    return error;
                }
            }
        }
        unsigned count = 2 - (fill == IROHA_BYTE_FILL_RM);
        info->operand_count = count;
        info->total_count   = count;
        if (fill == IROHA_BYTE_FILL_RM_REG || fill == IROHA_BYTE_FILL_REG_RM) {
            Iroha_Operand_View *reg = views + (index ^ 1u);
            reg->width = width;
            reg->lanes = 1;
            reg->reg   = base + fields->reg + 2u * (rex & 4u);
        } else if (count == 2) {
            immediate = 2;
        }
    }
    if (immediate) {
        Iroha_Operand_View *imm = views + (immediate - 1);
        unsigned bytes = seed.size - cursor.pos;
        if (bytes - 1u >= sizeof(imm->raw)) {
            return IROHA_ERROR_INVALID;
        }
        iroha_fill_number(&cursor, imm, IROHA_SEGMENT_IMMEDIATE, bytes);
        imm->width     = imm->encoded_bits;
        imm->lanes     = 1;
        imm->immediate = 1;
        if (immediate == 1) {
            imm->flags |= IROHA_OPERAND_RELATIVE;
        }
    }
    if (cursor.pos != seed.size) {
        return IROHA_ERROR_INVALID;
    }
    return IROHA_ERROR_NONE;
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
        } else if (stride > 64 && bits == stride && (flags & IROHA_VECTOR_OP)) {
            view->width = stride;
            view->lanes = 1;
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

uint32_t iroha_scale_views(Iroha_Builder *b, const Iroha_Operand_View *const *views,
                                  Iroha_Operand_View *sized, uint32_t vl) {
    const Iroha_Step *step = b->decoded;
    unsigned          form = iroha_base_form(b->form);
    unsigned          slot = iroha_word_slot(iroha_op_first(form) + IrohaEncodingIndex(&step->instruction));
    Iroha_Context     ctx  = {.arch = b->arch, .bitness = step->fields.bitness, .vl = vl};
    Iroha_Decode_Info info = {0};
    if (!vl || !ctx.bitness || iroha_word_operands(&ctx, form, slot, step->fields.word, &info)) {
        return IROHA_PARTIAL;
    }
    for (unsigned i = 0; i < b->operands; ++i) {
        if (!views[i]) {
            continue;
        }
        if (info.operands[i].lanes > IROHA_MAX_LANES) {
            return IROHA_LIMIT;
        }
        sized[i]       = *views[i];
        sized[i].width = info.operands[i].width;
        sized[i].lanes = info.operands[i].lanes;
        b->views[i]    = sized + i;
    }
    return IROHA_OK;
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
    if (iroha_byte_stream(ctx)) {
        Iroha_Byte_Projection hit = iroha_byte_project(ctx, text, length);
        if (hit.size) {
            *size = (uint16_t)hit.size;
            return IROHA_ERROR_NONE;
        }
    }
    if (!iroha_mode(ctx)) {
        return IROHA_ERROR_MODE;
    }

    if (!length) {
        return IROHA_ERROR_TRUNCATED;
    }

    if (iroha_byte_stream(ctx)) {
        return iroha_byte_length_stream(ctx, text, length, size);
    }
    return iroha_word_length(ctx, text, length, size);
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

    if (iroha_supports(ctx, match->form) == IROHA_NO) {
        return IROHA_ERROR_FEATURE;
    }

    return IROHA_ERROR_NONE;
}

static Iroha_Error iroha_finish_operands(unsigned form, Iroha_Decode_Info *info, int builtin) {
    unsigned header     = iroha_header(form);
    unsigned mask       = iroha_header_visible[header];
    info->total_count   = iroha_header_operands[header];
    if (builtin && !(mask & (mask + 1u))) {
        info->operand_count = iroha_first_bit(~(uint64_t)mask);
        return IROHA_ERROR_NONE;
    }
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

static Iroha_Error iroha_decode_full(const Iroha_Context *ctx, uint32_t ea, const uint8_t *text,
                                     size_t length, Iroha_Instruction *out,
                                     Iroha_Decode_Info *info) {
    if (!ctx || !out || (length && !text)) {
        return IROHA_ERROR_INVALID;
    }
    if (!iroha_mode(ctx)) {
        return IROHA_ERROR_MODE;
    }
    if (!length) {
        return IROHA_ERROR_TRUNCATED;
    }

    Iroha_Error error;
    int builtin = !ctx->decode && iroha_byte_stream(ctx);
    if (info && builtin) {
        Iroha_Byte_Projection seed = iroha_byte_project(ctx, text, length);
        if (seed.size) {
            memset(info, 0, sizeof(*info));
            unsigned fill = iroha_byte_fill_kind(ctx, text, seed.form);
            if (fill) {
                error = iroha_byte_fill(ctx, text, info, seed, fill);
            } else {
                Iroha_Match match = {0};
                error = iroha_decode_bytes(ctx, text, length, &match, info, seed.form);
                if (match.size != seed.size) {
                    error = IROHA_ERROR_INVALID;
                }
                if (!error) {
                    info->fields = match.fields;
                    error = iroha_finish_operands(match.form, info, builtin);
                    if (error) {
                        return error;
                    }
                }
            }
            if (!error) {
                info->fields.not_guest = ctx->not_guest;
                iroha_byte_store(text, ea, out, seed);
                return IROHA_ERROR_NONE;
            }
        }
    }
    Iroha_Match match    = {0};
    match.form           = UINT16_MAX;
    match.fields.bitness = ctx->bitness;

    if (info) {
        memset(info, 0, sizeof(*info));
        info->width         = ctx->bitness;
        info->address_width = ctx->bitness;
    }

    if (ctx->decode) {
        error = iroha_custom_decode(ctx, ea, text, length, &match, info);
    } else {
        error = iroha_match(ctx, text, length, &match, info);
    }
    if (error) {
        return error;
    }
    int selected = IrohaSelectForm(match.form, match.encoding, &match.fields);
    if (selected == IROHA_IFORM_INVALID) {
        return IROHA_ERROR_INVALID;
    }

    match.fields.bitness   = ctx->bitness;
    Iroha_Instruction inst = {
        .ea   = ea,
        .size = match.size,
    };
    inst.form = (uint16_t)selected;
    if (inst.size > sizeof(inst.bytes)) {
        memcpy(inst.view, &text, sizeof(text));
    } else if (length >= sizeof(inst.bytes)) {
        iroha_store_inline(text, &inst, inst.size);
    } else {
        memcpy(inst.bytes, text, inst.size);
    }

    if (info) {
        if (!builtin) {
            error = iroha_segments(info->segments, info->segment_count, inst.size);
            if (error) {
                return error;
            }
            info->stack_width = iroha_stack_width(ctx);
        }
        info->fields = match.fields;
        info->fields.not_guest = ctx->not_guest;
        info->fields.itstate = ctx->itstate;
        for (unsigned i = 0; i < IROHA_COUNT(iroha_stage_features); ++i) {
            unsigned bit = iroha_stage_features[i];
            info->fields.stage_known |= (uint32_t)(IROHA_TEST(ctx->known.words, bit) != 0) << i;
            info->fields.stage_present |= (uint32_t)(IROHA_TEST(ctx->present.words, bit) != 0) << i;
        }
        if (ctx->arch == IROHA_RISCV &&
            iroha_in_range(ctx->chip, IROHA_VLEN_FIRST, IROHA_VLEN_COUNT)) {
            info->fields.vlen = iroha_chip_vlen(ctx->chip - IROHA_VLEN_FIRST);
        }
        error = iroha_finish_operands(match.form, info, builtin);
        if (error) {
            return error;
        }
    }

    *out = inst;
    return IROHA_ERROR_NONE;
}

IROHA_NOINLINE
Iroha_Error IrohaDecodeEx(const Iroha_Context *ctx, uint32_t ea, const uint8_t *text, size_t length,
                          Iroha_Instruction *out, Iroha_Decode_Info *info) {
    if (!info) {
        return IrohaDecode(ctx, ea, text, length, out);
    }
    return iroha_decode_full(ctx, ea, text, length, out, info);
}

static IROHA_INLINE unsigned iroha_project_word(const Iroha_Context *ctx, const uint8_t *text,
                                                  size_t length, uint32_t ea, Iroha_Instruction *out) {
    if (length < 4) {
        return 0;
    }
#if defined(_WIN32) || (defined(__BYTE_ORDER__) && __BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__)
    uint32_t word;
    memcpy(&word, text, sizeof(word));
#else
    uint32_t word = (uint32_t)text[0] | ((uint32_t)text[1] << 8) | ((uint32_t)text[2] << 16) |
                    ((uint32_t)text[3] << 24);
#endif
    unsigned size;
    unsigned handle = iroha_direct_form(ctx, word, &size);
    if (!handle) {
        return 0;
    }
    word &= UINT32_MAX >> (8u * (4u - size));
    out->ea       = ea;
    out->size     = (uint16_t)size;
    out->form     = (uint16_t)(handle - 1u);
    out->bytes[0] = (uint8_t)word;
    out->bytes[1] = (uint8_t)(word >> 8);
    out->bytes[2] = (uint8_t)(word >> 16);
    out->bytes[3] = (uint8_t)(word >> 24);
    memset(out->bytes + 4, 0, sizeof(out->bytes) - 4);
    return 1;
}

Iroha_Error IrohaDecode(const Iroha_Context *ctx, uint32_t ea, const uint8_t *text, size_t length,
                        Iroha_Instruction *out) {
    if (!ctx || !out || (length && !text)) {
        return IROHA_ERROR_INVALID;
    }
    if (!ctx->decode && text) {
        if (iroha_byte_stream(ctx)) {
            Iroha_Byte_Projection hit = iroha_byte_project(ctx, text, length);
            if (hit.size) {
                iroha_byte_store(text, ea, out, hit);
                return IROHA_ERROR_NONE;
            }
        }
        if (iroha_projection_mode(ctx) && iroha_project_word(ctx, text, length, ea, out)) {
            return IROHA_ERROR_NONE;
        }
    }
    return iroha_decode_full(ctx, ea, text, length, out, NULL);
}

Iroha_Error IrohaDecodeStream(const Iroha_Context *ctx, uint32_t ea, const uint8_t *text,
                              size_t length, Iroha_Instruction *out, size_t capacity,
                              size_t *count) {
    if (!count) {
        return IROHA_ERROR_INVALID;
    }
    *count = 0;
    if (!ctx || (capacity && !out) || (length && !text)) {
        return IROHA_ERROR_INVALID;
    }

    size_t done = 0;
    size_t pos  = 0;
    Iroha_Scan scan = NULL;
    if (iroha_byte_stream(ctx) && !ctx->decode) {
        scan = iroha_scan_tables(ctx);
    }
    if (scan) {
        const uint8_t *allowed = iroha_scan_filter(ctx);
        while (done < capacity && length - pos >= iroha_scan_window) {
            const uint8_t        *at    = text + pos;
            Iroha_Instruction    *inst  = out + done;
            uint32_t              where = ea + (uint32_t)pos;
            Iroha_Byte_Projection hit   =
                iroha_scan_project(scan, ctx, allowed, at, ctx->bitness == 64);
            if (hit.size) {
                iroha_byte_store(at, where, inst, hit);
                pos += hit.size;
            } else {
                Iroha_Error error = iroha_decode_full(ctx, where, at, length - pos, inst, NULL);
                if (error) {
                    *count = done;
                    return error;
                }
                pos += inst->size;
            }
            ++done;
        }
    }
    while (done < capacity && pos < length) {
        Iroha_Error error = IrohaDecode(ctx, ea + (uint32_t)pos, text + pos, length - pos, out + done);
        if (error) {
            *count = done;
            return error;
        }
        pos += out[done++].size;
    }
    *count = done;
    return IROHA_ERROR_NONE;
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
