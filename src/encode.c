// Iroha instruction database
// The generator compiled me from the Iroha Instruction Database!
// Please don't edit me directly!  >//w//<
// Copyright (c) 2026 pushfq, anakatt, and contributors
// Database tables adapted for C by the Iroha generator.
// SPDX-License-Identifier: CC-BY-4.0
// https://creativecommons.org/licenses/by/4.0/

#include "internal.h"
#include "encode_tables.inc"
#include "encode_nt.inc"

typedef struct Iroha_Byte_Arguments {
    const Iroha_Operand_View *memory;
    const Iroha_Operand_View *relative;
    uint64_t                  imm0;
    uint64_t                  imm1;
    uint64_t                  disp;
    unsigned                  sizes;
    unsigned                  addresses;
    unsigned                  high8;
    unsigned                  byte_op;
    unsigned                  ip_relative;
} Iroha_Byte_Arguments;

static unsigned iroha_byte_sizes(unsigned format, unsigned bits) {
    unsigned variants = iroha_width_variants[iroha_format_variants[format]];
    if (!bits || !variants) {
        return 16 | 32 | 64;
    }
    unsigned sizes = 0;
    if (iroha_variant_bits(variants, 0) == bits) {
        sizes |= 16;
    }
    if (iroha_variant_bits(variants, 1) == bits) {
        sizes |= 32;
    }
    if (iroha_variant_bits(variants, 2) == bits) {
        sizes |= 64;
    }
    return sizes;
}

static int iroha_byte_choose_widths(const Iroha_Context *ctx, Iroha_Byte_State *state,
                                    const Iroha_Byte_Arguments *args, unsigned stream) {
    unsigned profile    = iroha_stream_address[stream];
    state->address_size = iroha_byte_address_size(state, profile);
    if (!(args->addresses & state->address_size)) {
        state->asz ^= 1;
        state->address_size = iroha_byte_address_size(state, profile);
        if (!(args->addresses & state->address_size)) {
            return 0;
        }
    }
    if (args->sizes & state->operand_size) {
        return 1;
    }
    if (state->space == IROHA_SPACE_X86_LEGACY) {
        state->osz ^= 1;
        state->operand_size = iroha_byte_operand_size(ctx, state);
        if (args->sizes & state->operand_size) {
            return 1;
        }
        state->osz ^= 1;
    }
    if (state->bitness == 64) {
        state->w ^= 1;
        state->operand_size = iroha_byte_operand_size(ctx, state);
        return (args->sizes & state->operand_size) != 0;
    }
    return 0;
}

static int iroha_byte_decorate(Iroha_Byte_State *state, const Iroha_Operand_View *view) {
    if ((view->zeroing | view->sae) > 1 || view->rounding > 4 || view->swizzle > 8) {
        return 0;
    }
    if (view->mask) {
        if (iroha_view(view->mask).file != IROHA_FILE_X86_MASK) {
            return 0;
        }
        state->aaa = iroha_reg_number(view->mask);
    }
    state->z |= view->zeroing;
    if (state->space == IROHA_SPACE_X86_MVEX) {
        if (view->eviction_hint) {
            state->mvex_eh = 1;
        }
        if (view->swizzle) {
            state->mvex_eh  = 0;
            state->mvex_sss = view->swizzle - 1;
        }
        if (view->sae || (view->rounding && !state->mvex_imm_round)) {
            state->mvex_eh  = 1;
            state->mvex_sss = view->sae << 2;
            if (view->rounding && !state->mvex_imm_round) {
                state->mvex_sss |= view->rounding - 1;
            }
        }
    } else if (view->broadcast || view->rounding || view->sae) {
        state->evex_b = 1;
        if (view->rounding) {
            state->vl = view->rounding - 1;
        }
    }
    return 1;
}

static unsigned iroha_byte_address_bits(unsigned reg, int index) {
    Iroha_View view = iroha_view(reg);
    if (view.file == IROHA_FILE_X86_GPR16 || view.file == IROHA_FILE_X86_GPR32 ||
        view.file == IROHA_FILE_X86_GPR64) {
        return view.bits;
    }
    if (!index && (reg == IROHA_REG_X86_RIP || reg == IROHA_REG_X86_EIP)) {
        return view.bits;
    }
    return 0;
}

static Iroha_Error iroha_byte_arguments(Iroha_Byte_State *state, Iroha_Byte_Arguments *args,
                                        const Iroha_Step *step, const Iroha_Access_Map *map,
                                        unsigned shape) {
    unsigned next  = 0;
    unsigned slots = map->visible;
    while (slots) {
        unsigned                  id      = iroha_shape_id(shape, iroha_first_bit(slots));
        unsigned                  index   = iroha_byte_shape(id - IROHA_BYTE_SHAPE_START);
        const Iroha_Byte_Operand *operand = iroha_byte_descriptors + index;
        unsigned                  source  = operand->source;
        unsigned                  kind    = operand->kind;
        unsigned                  format  = iroha_shape_format(id);
        slots &= slots - 1;
        if (map->visible_count > step->count && source == IROHA_SOURCE_X86_RELATION_OPERAND_AAA) {
            if (!step->fields.aaa && (!next || !step->operands[0].mask)) {
                state->aaa = 0;
            }
            continue;
        }
        if (next == step->count) {
            return IROHA_ERROR_OPERAND;
        }
        const Iroha_Operand_View *view = step->operands + next++;
        if (!iroha_byte_decorate(state, view)) {
            return IROHA_ERROR_OPERAND;
        }
        if (next == 1 && (kind == IROHA_OPERAND_KIND_REG || kind == IROHA_OPERAND_KIND_MEM)) {
            args->byte_op = iroha_width_bits[iroha_format_bits[format]] == 8;
        }
        unsigned bits = view->encoded_bits;
        if (kind == IROHA_OPERAND_KIND_REG) {
            if (!view->reg || (operand->reg && operand->reg != view->reg)) {
                return IROHA_ERROR_OPERAND;
            }
            Iroha_View reg    = iroha_view(view->reg);
            unsigned   number = iroha_reg_number(view->reg);
            unsigned   bank   = iroha_role_bank[iroha_shape_role(id)];
            if (!operand->reg && iroha_width_bits[iroha_format_bits[format]] &&
                reg.file != IROHA_FILE_X86_GPR8_HIGH) {
                unsigned choice = iroha_byte_choices[operand->layout];
                unsigned file   = iroha_byte_layouts[choice].file;
                if (iroha_byte_register(file, number) != view->reg) {
                    return IROHA_ERROR_OPERAND;
                }
            }
            bits = reg.bits;
            if (bank == IROHA_BANK_X86_CR || bank == IROHA_BANK_X86_DR) {
                bits = view->width;
            }
            if (bank == IROHA_BANK_X86_GPR && !iroha_operand_bits(id, 32)) {
                args->addresses &= bits;
            }
            if (reg.file == IROHA_FILE_X86_GPR8_HIGH) {
                args->high8 = 1;
            } else if (reg.file == IROHA_FILE_X86_GPR8 && number >= 4 && number < 8 &&
                       state->space == IROHA_SPACE_X86_LEGACY) {
                state->rex = 1;
            }
            if (source == IROHA_SOURCE_X86_RELATION_OPERAND_IS4) {
                if (number > IROHA_BYTE_IS4_MASK) {
                    return IROHA_ERROR_OPERAND;
                }
                args->imm0 |= number << IROHA_BYTE_IS4_SHIFT;
            } else {
                if (bank == IROHA_BANK_X86_CR && state->lock) {
                    number &= 7;
                }
                iroha_byte_assign_register(state, source, bank, reg.file, number);
            }
        } else if (kind == IROHA_OPERAND_KIND_MEM || kind == IROHA_OPERAND_KIND_AGEN) {
            if (!view->address && !view->base && !view->index) {
                return IROHA_ERROR_OPERAND;
            }
            bits = view->width;
            if (view->lanes) {
                bits *= view->lanes;
            }
            if (source != IROHA_SOURCE_X86_RELATION_OPERAND_IMPLICIT) {
                args->memory = view;
                if (view->base) {
                    args->addresses &= iroha_byte_address_bits(view->base, 0);
                }
                if (view->index && state->vsib) {
                    unsigned reg = iroha_byte_vsib_register[state->vsib];
                    if (iroha_view(view->index).file != iroha_view(reg).file) {
                        return IROHA_ERROR_OPERAND;
                    }
                } else if (view->index) {
                    args->addresses &= iroha_byte_address_bits(view->index, 1);
                }
                if (source == IROHA_SOURCE_X86_RELATION_OPERAND_MOFFS && view->encoded_bits) {
                    args->addresses &= view->encoded_bits;
                }
            }
        } else {
            if (!view->immediate) {
                return IROHA_ERROR_OPERAND;
            }
            if (kind == IROHA_OPERAND_KIND_DFV) {
                if (view->value > IROHA_BYTE_DFV_MASK) {
                    return IROHA_ERROR_RANGE;
                }
                state->vvvv = IROHA_BYTE_DFV_MASK - (unsigned)view->value;
            } else if (kind != IROHA_OPERAND_KIND_IMM) {
                args->relative = view;
                if (kind == IROHA_OPERAND_KIND_PTR && bits) {
                    bits += 16;
                }
            } else if (source == IROHA_SOURCE_X86_RELATION_OPERAND_IMM1) {
                args->imm1 = view->value;
            } else if (source == IROHA_SOURCE_X86_RELATION_OPERAND_IS4_LOW) {
                if (view->value > IROHA_BYTE_IS4_IMM_MASK) {
                    return IROHA_ERROR_RANGE;
                }
                args->imm0 |= view->value;
            } else if (source == IROHA_SOURCE_X86_RELATION_OPERAND_IMM) {
                args->imm0 = view->value;
            } else if (view->value != IROHA_BYTE_IMPLICIT_IMM) {
                return IROHA_ERROR_OPERAND;
            }
            if (!bits) {
                bits = view->width;
            }
        }
        args->sizes &= iroha_byte_sizes(format, bits);
    }
    if (next != step->count || !args->sizes || !args->addresses) {
        return IROHA_ERROR_OPERAND;
    }
    return IROHA_ERROR_NONE;
}

static int iroha_byte_address16(Iroha_Byte_State *state, const Iroha_Operand_View *mem) {
    if (mem->scale > 1 || state->vsib) {
        return 0;
    }
    state->mod = mem->base != 0;
    for (state->rm = 0; state->rm < 8; ++state->rm) {
        if (iroha_byte_base(state) == mem->base && iroha_byte_index(state) == mem->index) {
            return 1;
        }
    }
    return 0;
}

static int iroha_byte_address32(Iroha_Byte_State *state, const Iroha_Operand_View *mem,
                                unsigned base) {
    unsigned index = 4;
    unsigned scale = 0;
    if (mem->index) {
        index = iroha_reg_number(mem->index);
        if (index > IROHA_BYTE_INDEX_MASK) {
            return 0;
        }
        if (mem->scale > 1) {
            if (mem->scale > 8 || (mem->scale & (mem->scale - 1))) {
                return 0;
            }
            scale = iroha_first_bit(mem->scale);
        }
        state->x = (index >> 3) & 1;
        if (state->vsib) {
            state->v4 = index >> 4;
        } else {
            if (index == 4) {
                return 0;
            }
            state->x4 = index >> 4;
        }
    } else if (state->vsib || mem->scale > 1) {
        return 0;
    }
    if (mem->base) {
        state->ext_b = (base >> 3) & 1;
        state->b4    = base >> 4;
    } else {
        base = 5;
    }
    if (mem->index || (base & 7) == 4 || state->rm == 4 || (!mem->base && state->bitness == 64)) {
        state->rm = 4;
        iroha_byte_read_sib(state, iroha_pack_sib(base, index, scale));
    } else {
        state->rm = base & 7;
    }
    return 1;
}

static int iroha_byte_compress(uint64_t value, unsigned scale, uint64_t *out) {
    if (scale == 1) {
        *out = value;
        return value + 128u <= UINT8_MAX;
    }
    if (!scale) {
        return 0;
    }
    uint64_t magnitude = value;
    if (value >> 63) {
        magnitude = 0 - value;
    }
    if (magnitude > (127u + (value >> 63)) * scale || magnitude % scale) {
        return 0;
    }
    *out = magnitude / scale;
    if (value >> 63) {
        *out = 0 - *out;
    }
    return 1;
}

static Iroha_Error iroha_byte_address(Iroha_Byte_State *state, Iroha_Byte_Arguments *args,
                                      unsigned moffs) {
    const Iroha_Operand_View *mem  = args->memory;
    unsigned                  base = 0;
    args->disp                     = mem->value;
    if (moffs) {
        if (mem->base || mem->index) {
            return IROHA_ERROR_OPERAND;
        }
    } else if (mem->base == IROHA_REG_X86_RIP || mem->base == IROHA_REG_X86_EIP) {
        if (state->bitness != 64 || mem->index || state->rm == 4) {
            return IROHA_ERROR_OPERAND;
        }
        state->rm         = 5;
        state->mod        = 0;
        args->ip_relative = 1;
    } else {
        if (mem->base) {
            base = iroha_reg_number(mem->base);
            if (base > IROHA_BYTE_BASE_MASK) {
                return IROHA_ERROR_OPERAND;
            }
        }
        if (state->address_size == 16) {
            if (!iroha_byte_address16(state, mem)) {
                return IROHA_ERROR_OPERAND;
            }
        } else if (!iroha_byte_address32(state, mem, base)) {
            return IROHA_ERROR_OPERAND;
        }
        state->mod = 0;
        unsigned row  = iroha_byte_memory_row(state);
        unsigned disp = iroha_byte_disp_bytes(row, state->sib_base);
        if (mem->base && (mem->value || mem->encoded_bits || disp)) {
            state->mod = 1;
            if ((mem->encoded_bits && mem->encoded_bits != 8) ||
                !iroha_byte_compress(mem->value, iroha_byte_disp8_scale(state), &args->disp)) {
                if (mem->encoded_bits == 8) {
                    return IROHA_ERROR_RANGE;
                }
                state->mod = 2;
            }
        }
    }
    if (mem->segment_reg && mem->segment_reg != iroha_byte_memory_default_segment(state, base)) {
        if (state->segment_reg && state->segment_reg != mem->segment_reg) {
            return IROHA_ERROR_OPERAND;
        }
        state->segment_reg = mem->segment_reg;
    }
    return IROHA_ERROR_NONE;
}

static int iroha_byte_extensions(Iroha_Byte_State *state, const Iroha_Byte_Arguments *args) {
    if (state->space == IROHA_SPACE_X86_LEGACY || state->space == IROHA_SPACE_X86_3DNOW) {
        state->rex2 |= state->r4 | state->b4 | state->x4;
        if (state->rex2) {
            if (state->space != IROHA_SPACE_X86_LEGACY || state->map > 1) {
                return 0;
            }
            state->rex = 0;
        } else if (iroha_pack_rex(state)) {
            state->rex = 1;
        }
        if (state->rex2 || state->rex) {
            return state->bitness == 64 && !args->high8;
        }
    } else if (state->space != IROHA_SPACE_X86_NEC8080 && args->high8) {
        return 0;
    }
    return 1;
}

static int iroha_byte_scalar(Iroha_Encoded *out, uint64_t value, unsigned count,
                             unsigned is_signed) {
    if (!count) {
        return value == 0;
    }
    unsigned bits = count * 8;
    uint64_t bias = 0;
    if (is_signed) {
        bias = UINT64_C(1) << (bits - 1);
    }
    if (value + bias > iroha_low_mask(bits) || out->size + count > out->capacity) {
        return 0;
    }
    for (unsigned i = 0; i < count; ++i) {
        out->bytes[out->size++] = (uint8_t)value;
        value >>= 8;
    }
    return 1;
}

static Iroha_Error iroha_byte_emit(const Iroha_Context *ctx, const Iroha_Step *step,
                                   const Iroha_Byte_State *state, Iroha_Byte_Arguments *args,
                                   unsigned stream, Iroha_Encoded *out) {
    unsigned order = iroha_byte_header(state, out);
    if (!order) {
        return IROHA_ERROR_OPERAND;
    }
    if (order == 1) {
        iroha_byte_put(out, state->opcode);
    }

    unsigned row = iroha_byte_memory_row(state);
    if (state->modrm + 1 != IROHA_MODRM_NO) {
        iroha_byte_put(out, iroha_pack_modrm(state));
        if (row & 1u) {
            iroha_byte_put(out, state->sib);
        }
        if (iroha_byte_extra(state)) {
            iroha_byte_put(out, iroha_pack_drex(state));
        }
    }
    unsigned width    = state->operand_size;
    unsigned relative = iroha_byte_field_bytes(iroha_stream_relative[stream], width);
    unsigned selector = iroha_stream_far[stream];
    unsigned first    = iroha_byte_field_bytes(iroha_stream_imm0[stream], width);
    unsigned second   = iroha_byte_field_bytes(iroha_stream_imm1[stream], width);
    unsigned signs    = iroha_stream_signed[stream];
    unsigned disp     = iroha_byte_disp_bytes(row, state->sib_base);
    if (iroha_stream_moffs[stream]) {
        disp = state->address_size / 8;
    }
    if (args->memory && args->memory->encoded_bits && args->memory->encoded_bits != disp * 8) {
        return IROHA_ERROR_OPERAND;
    }
    uint64_t next = ctx->image_base + step->instruction.ea + out->size + disp + relative +
                    selector + first + second + (order == 2);
    if (args->ip_relative && (args->memory->flags & IROHA_OPERAND_ABSOLUTE)) {
        if (!ctx->has_address) {
            return IROHA_ERROR_INVALID;
        }
        args->disp -= next;
        if (args->memory->base == IROHA_REG_X86_EIP) {
            if (args->memory->value > UINT32_MAX) {
                return IROHA_ERROR_RANGE;
            }
            args->disp = iroha_byte_signed((uint32_t)args->disp, 32);
        }
    }
    unsigned absolute = args->memory && !args->memory->base && !args->memory->index &&
                        disp * 8 == state->address_size;
    if (!iroha_byte_scalar(out, args->disp, disp, !absolute)) {
        return IROHA_ERROR_RANGE;
    }
    if (order == 2) {
        iroha_byte_put(out, state->opcode);
    }
    if (relative) {
        uint64_t value = args->relative->value;
        if ((signs & 1) && (args->relative->flags & IROHA_OPERAND_ABSOLUTE)) {
            if (!ctx->has_address) {
                return IROHA_ERROR_INVALID;
            }
            value -= next;
        }
        if (!iroha_byte_scalar(out, value, relative, signs & 1) ||
            !iroha_byte_scalar(out, args->relative->selector, selector, 0)) {
            return IROHA_ERROR_RANGE;
        }
    }
    if (!(args->imm0 >> 63) && (width == first * 8 || (args->byte_op && first == 1))) {
        signs &= ~2u;
    }
    if (!iroha_byte_scalar(out, args->imm0, first, signs & 2) ||
        !iroha_byte_scalar(out, args->imm1, second, signs & 4) || out->size > out->capacity) {
        return IROHA_ERROR_RANGE;
    }
    return IROHA_ERROR_NONE;
}

static int iroha_byte_fields_valid(const Iroha_Fields *fields) {
    unsigned flags = fields->osz | fields->asz | fields->w | fields->lock | fields->rex |
                     fields->rex2 | fields->z | fields->evex_b | fields->nd | fields->nf;
    return flags <= 1 && (fields->vl | fields->pp) <= 3 && fields->aaa <= 7 && fields->rep <= 5;
}

static int iroha_byte_preserved(const Iroha_Byte_State *state, const Iroha_Fields *fields) {
    unsigned flags  = iroha_matches(fields->lock, state->lock) &
                      iroha_matches(fields->nd, state->nd) &
                      iroha_matches(fields->nf, state->nf);
    unsigned prefix = iroha_matches(fields->rep, state->rep) &
                      iroha_matches(fields->pp, state->pp);

    return flags & prefix & iroha_matches(fields->vl, state->vl);
}

static Iroha_Error iroha_encode_bytes(const Iroha_Context *ctx, const Iroha_Encode_Request *request,
                                      Iroha_Opcode_Candidate candidate,
                                      const Iroha_Access_Map *map, Iroha_Encoded *out) {
    unsigned form     = candidate.form;
    unsigned encoding = candidate.encoding;
    unsigned shape    = iroha_shape_offsets(form);
    unsigned list     = iroha_header_layout[iroha_header(form)];
    unsigned id       = iroha_map_lists[iroha_map_lists_starts[list] + encoding];
    unsigned space    = iroha_map_space[id];
    if (request->space && request->space != space) {
        return IROHA_ERROR_OPERAND;
    }
    unsigned pos     = iroha_op_first(form) + encoding - IROHA_BYTE_FIRST;
    unsigned pattern = iroha_op_desc_shape(iroha_op_byte_id(pos));
    if (request->attributes && request->attributes != iroha_op_shape_attributes(pattern)) {
        return IROHA_ERROR_OPERAND;
    }

    const Iroha_Step   *step   = &request->step;
    const Iroha_Fields *fields = &step->fields;
    if (!iroha_byte_fields_valid(fields)) {
        return IROHA_ERROR_INVALID;
    }

    unsigned         desc     = iroha_byte_descriptor(form, encoding);
    unsigned         stream   = iroha_byte_stream_layout(form, encoding);
    Iroha_Byte_State state    = {0};
    state.bitness             = ctx->bitness;
    state.space               = space;
    state.map                 = iroha_map_selector[id];
    state.opcode              = iroha_op_byte(IROHA_RANK(op_byte, pos));
    state.segment_reg         = fields->segment_reg;
    state.prefix_3e           = fields->no_track != 0;
    state.lock                = fields->lock;
    state.rep                 = fields->rep;
    state.osz                 = fields->osz;
    state.asz                 = fields->asz;
    state.rex                 = fields->rex;
    state.rex2                = fields->rex2;
    state.w                   = fields->w;
    state.z                   = fields->z;
    state.aaa                 = fields->aaa;
    state.vl                  = fields->vl;
    state.evex_b              = fields->evex_b;
    state.mod                 = 3;
    if (!request->mnemonic && fields->bitness) {
        if (fields->mod > 3 || fields->reg > 7 || fields->rm > 7) {
            return IROHA_ERROR_INVALID;
        }
        state.mod = fields->mod;
        state.reg = fields->reg;
        state.rm  = fields->rm;
    }
    if (fields->branch_hint) {
        if (fields->branch_hint >= IROHA_COUNT(iroha_byte_segment_reg)) {
            return IROHA_ERROR_INVALID;
        }
        unsigned segment = iroha_byte_segment_reg[fields->branch_hint];
        if (!iroha_matches(state.segment_reg, segment)) {
            return IROHA_ERROR_OPERAND;
        }
        state.segment_reg = segment;
    }
    if (state.segment_reg >= IROHA_REG_COUNT ||
        (state.segment_reg && iroha_view(state.segment_reg).file != IROHA_FILE_X86_SEG)) {
        return IROHA_ERROR_OPERAND;
    }
    Iroha_Byte_Arguments args = {0};
    args.sizes                = 16 | 32 | 64;
    args.addresses            = 16 | 32 | 64;
    if (step->width) {
        args.sizes &= iroha_bitness_mask(step->width) << 4;
    } else if (fields->operand_size) {
        args.sizes &= iroha_bitness_mask(fields->operand_size) << 4;
    }
    if (step->address_width) {
        args.addresses &= iroha_bitness_mask(step->address_width) << 4;
    }
    if (!iroha_byte_presets(&state, desc, &args.sizes, &args.addresses) ||
        !iroha_byte_preserved(&state, fields)) {
        return IROHA_ERROR_OPERAND;
    }
    iroha_byte_apply_layout(ctx, &state, iroha_byte_plan_layout[iroha_byte_plan(desc)]);
    Iroha_Error error = iroha_byte_arguments(&state, &args, step, map, shape);
    if (error) {
        return error;
    }
    if (!iroha_byte_choose_widths(ctx, &state, &args, stream)) {
        return IROHA_ERROR_OPERAND;
    }
    if (args.memory) {
        error = iroha_byte_address(&state, &args, iroha_stream_moffs[stream]);
        if (error) {
            return error;
        }
    }
    if (!iroha_byte_extensions(&state, &args)) {
        return IROHA_ERROR_OPERAND;
    }
    if (iroha_op_shape_flags(pattern) & IROHA_ENCODING_OPCODE_REG) {
        state.opcode |= state.srm;
    }
    return iroha_byte_emit(ctx, step, &state, &args, stream, out);
}

static int iroha_same_operand(const Iroha_Context *ctx, const Iroha_Instruction *inst,
                              unsigned width, const Iroha_Operand_View *want,
                              const Iroha_Operand_View *got);

typedef struct Iroha_Word_Build {
    uint32_t word;
    uint32_t taken;
    uint32_t choices;
    uint32_t shape;
    unsigned count;
    unsigned expressions[IROHA_WORD_MAX_CHECKS];
    uint64_t values[IROHA_WORD_MAX_CHECKS];
} Iroha_Word_Build;

static int iroha_word_assign(const Iroha_Context *ctx, Iroha_Word_Build *build, unsigned expr,
                             uint64_t value) {
    int result = iroha_word_scatter(ctx, expr, value, &build->word, &build->taken);
    if (result) {
        return result > 0;
    }

    build->choices |= iroha_wo_mask[expr];
    build->expressions[build->count] = expr;
    build->values[build->count]      = value;
    ++build->count;
    return 1;
}

static int iroha_word_address_reg(const Iroha_Context *ctx, Iroha_Word_Build *build, unsigned first,
                                  unsigned visible, unsigned ref, unsigned expr, unsigned reg) {
    if (ref) {
        if (visible & (1u << (ref - 1))) {
            return 1;
        }
        unsigned row = iroha_wo_layout(first + ref - 1);
        expr         = iroha_wo_value(row);
        build->shape |= iroha_wo_mask[iroha_wo_file(row)];
    }
    if (!expr) {
        return 1;
    }
    return reg && iroha_word_assign(ctx, build, expr, iroha_reg_number(reg));
}

static Iroha_Error iroha_word_bind(const Iroha_Context *ctx, const Iroha_Step *step,
                                   const Iroha_Instruction *inst, unsigned first, unsigned visible,
                                   Iroha_Word_Build *build) {
    unsigned                  shape = iroha_shape_offsets(iroha_base_form(inst->form));
    const Iroha_Operand_View *view  = step->operands;
    for (unsigned remaining = visible; remaining; remaining &= remaining - 1, ++view) {
        unsigned i    = iroha_first_bit(remaining);
        unsigned row  = iroha_wo_layout(first + i);
        unsigned expr = iroha_wo_value(row);
        unsigned role = iroha_shape_role(iroha_shape_id(shape, i));
        build->shape |= iroha_wo_mask[iroha_wo_file(row)];
        if (view->width || view->lanes) {
            build->shape |= iroha_wo_mask[iroha_wo_width(row)];
            build->shape |= iroha_wo_mask[iroha_wo_stride(row)];
            build->shape |= iroha_wo_mask[iroha_wo_vector(row)];
        }

        if ((view->flags & IROHA_OPERAND_RELATIVE) &&
            !(iroha_wo_flags(row) & IROHA_OPERAND_RELATIVE)) {
            return IROHA_ERROR_OPERAND;
        }
        if (iroha_role_flags[role] & 2u) {
            if (view->immediate || view->address) {
                return IROHA_ERROR_OPERAND;
            }
            if (expr) {
                uint64_t number = view->value;
                if (view->reg) {
                    number = iroha_reg_number(view->reg);
                }
                if (!iroha_word_assign(ctx, build, expr, number)) {
                    return IROHA_ERROR_OPERAND;
                }
            }
            continue;
        }

        uint64_t value = view->value;
        if (iroha_wo_memory(row)) {
            if (view->reg || view->immediate) {
                return IROHA_ERROR_OPERAND;
            }
            unsigned refs = iroha_wo_refs(row);
            unsigned base = iroha_wo_base(row);
            if (!iroha_word_address_reg(ctx, build, first, visible, refs & 31u, base, view->base)) {
                return IROHA_ERROR_OPERAND;
            }
            if (!iroha_word_address_reg(ctx, build, first, visible, refs >> 5, 0, view->index)) {
                return IROHA_ERROR_OPERAND;
            }

            unsigned shift    = iroha_wo_shift(row);
            unsigned kind     = iroha_wo_kind(row);
            unsigned subtract = iroha_wo_subtract(row);
            unsigned scale    = iroha_wo_scale(row);
            unsigned count    = view->index_shift;
            if (shift && !count && view->scale > 1) {
                if (view->index_kind || (view->scale & (view->scale - 1))) {
                    return IROHA_ERROR_OPERAND;
                }
                count = iroha_first_bit(view->scale);
            }
            if (shift && !iroha_word_assign(ctx, build, shift, count)) {
                return IROHA_ERROR_RANGE;
            }
            if (kind && !iroha_word_assign(ctx, build, kind, view->index_kind)) {
                return IROHA_ERROR_OPERAND;
            }
            if (subtract && !iroha_word_assign(ctx, build, subtract,
                                               !!(view->flags & IROHA_OPERAND_SUBTRACT))) {
                return IROHA_ERROR_OPERAND;
            }
            if (scale && view->scale && !iroha_word_assign(ctx, build, scale, view->scale)) {
                return IROHA_ERROR_OPERAND;
            }
        } else if (!view->immediate || view->reg || view->address) {
            return IROHA_ERROR_OPERAND;
        }

        if (view->flags & IROHA_OPERAND_ABSOLUTE) {
            if (!ctx->has_address || !(iroha_wo_flags(row) & IROHA_OPERAND_RELATIVE)) {
                return IROHA_ERROR_OPERAND;
            }
            value -= iroha_word_pc(ctx, inst);
        }
        if (!expr) {
            if (value) {
                return IROHA_ERROR_RANGE;
            }
            continue;
        }

        unsigned raw = iroha_wo_raw(row);
        if (raw && (view->flags & IROHA_OPERAND_TRANSFORMED)) {
            uint32_t word  = build->word;
            uint32_t taken = build->taken;
            if (iroha_word_scatter(ctx, raw, view->raw, &word, &taken) > 0 &&
                iroha_word_value(ctx, expr, word) == value) {
                build->word  = word;
                build->taken = taken;
                continue;
            }
        }
        if (!iroha_word_assign(ctx, build, expr, value)) {
            return IROHA_ERROR_RANGE;
        }
    }
    return IROHA_ERROR_NONE;
}

static int iroha_word_shape_matches(const Iroha_Context *ctx, const Iroha_Step *step,
                                    const Iroha_Instruction *inst, unsigned slot, uint32_t word,
                                    unsigned visible) {
    Iroha_Decode_Info info = {.width = (uint16_t)ctx->bitness};
    if (iroha_word_operands(ctx, iroha_base_form(inst->form), slot, word, &info)) {
        return 0;
    }
    const Iroha_Operand_View *view = step->operands;
    for (; visible; visible &= visible - 1, ++view) {
        unsigned index = iroha_first_bit(visible);
        if (!iroha_same_operand(ctx, inst, info.width, view, info.operands + index)) {
            return 0;
        }
    }
    return 1;
}

static int iroha_word_values_match(const Iroha_Context *ctx, const Iroha_Word_Build *build,
                                   uint32_t word) {
    for (unsigned i = 0; i < build->count; ++i) {
        if (iroha_word_value(ctx, build->expressions[i], word) != build->values[i]) {
            return 0;
        }
    }
    return 1;
}

static Iroha_Error iroha_encode_word(const Iroha_Context *ctx, const Iroha_Encode_Request *request,
                                     Iroha_Opcode_Candidate candidate, const Iroha_Template *layout,
                                     Iroha_Encoded *out) {
    const Iroha_Step   *step  = &request->step;
    const Iroha_Fields *input = &step->fields;
    if (layout->operands.visible_count != step->count) {
        return IROHA_ERROR_OPERAND;
    }

    Iroha_Instruction inst = {
        .ea   = step->instruction.ea,
        .form = (uint16_t)candidate.form,
    };
    unsigned form     = candidate.form;
    unsigned encoding = candidate.encoding;
    unsigned slot     = iroha_word_slot(iroha_op_first(form) + encoding);
    unsigned first    = iroha_wo_offset(IROHA_RANK(wo_offset, slot));
    unsigned space    = layout->map.space;
    unsigned visible  = layout->operands.visible;

    const Iroha_Encoding_Info *pattern   = &layout->encoding;
    uint32_t                   fixed     = pattern->match | pattern->should_match;
    uint32_t                   seed      = input->word;
    uint32_t                   selectors = 0;
    if (!seed && (fixed || !input->bitness || !step->instruction.size)) {
        unsigned program = iroha_word_program(IROHA_RANK(word_program, slot));
        uint32_t initial = iroha_word_inputs_value(program, input);
        seed             = iroha_word_defaults(space) | initial;
        selectors        = iroha_word_selector_masks[iroha_word_selector[program]] & ~initial;
    }

    Iroha_Word_Build build;
    build.taken       = pattern->mask | pattern->should_mask;
    build.word        = (seed & ~build.taken) | fixed;
    build.choices     = 0;
    build.shape       = 0;
    build.count       = 0;
    Iroha_Error error = iroha_word_bind(ctx, step, &inst, first, visible, &build);
    if (error) {
        return error;
    }

    uint32_t     choices = build.choices & ~build.taken;
    uint32_t     shape   = build.shape & ~build.taken;
    uint32_t     extra   = (selectors | shape) & ~(build.taken | choices);
    if (!choices && !extra) {
        if (!iroha_word_values_match(ctx, &build, build.word)) {
            return IROHA_ERROR_RANGE;
        }
        out->size = iroha_word_store((Iroha_Space)space, build.word, out->bytes);
        return IROHA_ERROR_NONE;
    }

    Iroha_Error  failure = IROHA_ERROR_RANGE;
    Iroha_Fields fields  = {0};
    uint32_t     change  = 0;
    do {
        uint32_t word = build.word ^ change;
        if (iroha_word_values_match(ctx, &build, word)) {
            failure         = IROHA_ERROR_OPERAND;
            uint32_t select = 0;
            do {
                uint32_t result = word ^ select;
                if (!iroha_word_check(ctx, slot, result, &fields) &&
                    (!shape ||
                     iroha_word_shape_matches(ctx, step, &inst, slot, result, visible))) {
                    out->size = iroha_word_store((Iroha_Space)space, result, out->bytes);
                    return IROHA_ERROR_NONE;
                }
                select = (select - extra) & extra;
            } while (select);
        }
        change = (change - choices) & choices;
    } while (change);
    return failure;
}

static inline int iroha_valid_register(unsigned reg, unsigned first, unsigned count) {
    return !reg || iroha_in_range(reg, first, count);
}

static inline int iroha_valid_forms(const Iroha_Context *ctx, Iroha_Forms forms) {
    const Iroha_Arch *arch = &iroha_arches[ctx->arch];
    return forms.count && iroha_in_range(forms.first, arch->start, arch->count);
}

Iroha_Error iroha_check_step(const Iroha_Context *ctx, const Iroha_Step *step) {
    if (!ctx || !step || (step->count && !step->operands) || step->count > IROHA_MAX_OPERANDS) {
        return IROHA_ERROR_INVALID;
    }
    if (!iroha_mode(ctx)) {
        return IROHA_ERROR_MODE;
    }
#ifdef IROHA_WORD_STREAM
    unsigned first = iroha_register_starts[ctx->arch];
    unsigned count = iroha_register_starts[ctx->arch + 1] - first;
#else
    unsigned first = IROHA_X86_REG_START;
    unsigned count = IROHA_X86_REG_COUNT;
#endif
    for (unsigned i = 0; i < step->count; ++i) {
        const Iroha_Operand_View *view = step->operands + i;
        if (!iroha_valid_register(view->reg, first, count) ||
            !iroha_valid_register(view->mask, first, count)) {
            return IROHA_ERROR_OPERAND;
        }
        if (!iroha_valid_register(view->base, first, count) ||
            !iroha_valid_register(view->index, first, count) ||
            !iroha_valid_register(view->segment_reg, first, count)) {
            return IROHA_ERROR_OPERAND;
        }
    }
    return IROHA_ERROR_NONE;
}

static Iroha_Error iroha_check_form(const Iroha_Context *ctx, const Iroha_Instruction *inst,
                                    unsigned count, Iroha_Template *layout) {
    if (IrohaBaseForm(inst) == IROHA_IFORM_INVALID) {
        return IROHA_ERROR_INVALID;
    }
    if (IrohaSupports(ctx, inst->form) == IROHA_NO) {
        return IROHA_ERROR_FEATURE;
    }
    *layout = IrohaTemplate(inst);
    if (layout->operands.visible_count != count) {
        return IROHA_ERROR_OPERAND;
    }
    return IROHA_ERROR_NONE;
}

static int iroha_same_index(const Iroha_Operand_View *want, const Iroha_Operand_View *got) {
    if (want->index_kind != got->index_kind) {
        return 0;
    }
    if (!got->index_kind && got->index_shift && got->index_shift < 8) {
        if (got->scale == (1u << got->index_shift)) {
            return (want->index_shift || want->scale) && iroha_matches(want->scale, got->scale) &&
                   iroha_matches(want->index_shift, got->index_shift);
        }
    }
    if (want->index_shift != got->index_shift) {
        return 0;
    }
    return want->scale == got->scale || (want->scale <= 1 && got->scale <= 1);
}

static int iroha_same_address(const Iroha_Operand_View *want, const Iroha_Operand_View *got) {
    if (want->base != got->base || want->index != got->index || want->selector != got->selector) {
        return 0;
    }
    if (want->index && !iroha_same_index(want, got)) {
        return 0;
    }
    if ((want->flags ^ got->flags) & IROHA_OPERAND_SUBTRACT) {
        return 0;
    }
    if (want->flags & IROHA_OPERAND_RELATIVE && !(got->flags & IROHA_OPERAND_RELATIVE)) {
        return 0;
    }
    return (!want->address || got->address) && iroha_matches(want->segment_reg, got->segment_reg);
}

static int iroha_same_shape(const Iroha_Operand_View *want, const Iroha_Operand_View *got) {
    if (!iroha_matches(want->width, got->width)) {
        if (want->lanes || want->width != got->width * got->lanes) {
            return 0;
        }
    }
    return iroha_matches(want->lanes, got->lanes) && iroha_matches(want->pack, got->pack) &&
           iroha_matches(want->encoded_bits, got->encoded_bits);
}

static int iroha_same_decorators(const Iroha_Operand_View *want, const Iroha_Operand_View *got) {
    if (!iroha_matches(want->mask, got->mask) || !iroha_matches(want->mask_mode, got->mask_mode)) {
        return 0;
    }
    if (want->broadcast != got->broadcast ||
        !iroha_matches(want->broadcast_from, got->broadcast_from) ||
        !iroha_matches(want->static_broadcast, got->static_broadcast)) {
        return 0;
    }
    if (want->zeroing != got->zeroing || want->sae != got->sae || want->rounding != got->rounding) {
        return 0;
    }
    return want->conversion == got->conversion && want->swizzle == got->swizzle &&
           want->eviction_hint == got->eviction_hint;
}

static int iroha_same_operand(const Iroha_Context *ctx, const Iroha_Instruction *inst,
                              unsigned width, const Iroha_Operand_View *want,
                              const Iroha_Operand_View *got) {
    size_t fields = offsetof(Iroha_Operand_View, mask_mode) + sizeof(want->mask_mode);
    if (!(want->flags & IROHA_OPERAND_ABSOLUTE) && want->value == got->value &&
        !memcmp(want, got, fields)) {
        return 1;
    }
    if (want->reg != got->reg || want->immediate != got->immediate) {
        return 0;
    }
    if (!iroha_same_shape(want, got) || !iroha_same_address(want, got)) {
        return 0;
    }
    if (!iroha_same_decorators(want, got)) {
        return 0;
    }

    if (want->reg) {
        return 1;
    }

    uint64_t value = got->value;
    if (got->immediate && (got->flags & IROHA_OPERAND_SIGNED)) {
        if (width == got->encoded_bits && !(got->flags & IROHA_OPERAND_RELATIVE)) {
            return want->value == value || want->value == (value & iroha_low_mask(width));
        }
    }

    if ((want->flags & IROHA_OPERAND_ABSOLUTE) && (got->flags & IROHA_OPERAND_RELATIVE)) {
        if (!ctx->has_address) {
            return 0;
        }
#ifdef IROHA_BYTE_ARCH
        if (iroha_byte_stream(ctx)) {
            value = iroha_byte_target(ctx->image_base + inst->ea + inst->size, got);
        }
#endif
#ifdef IROHA_WORD_STREAM
        if (!iroha_byte_stream(ctx)) {
            value += iroha_word_pc(ctx, inst);
        }
#endif
    }
    return want->value == value;
}

static inline Iroha_Truth iroha_encoder_support(const Iroha_Context *ctx, unsigned form) {
#ifdef IROHA_BYTE_ARCH
    if (iroha_byte_stream(ctx)) {
        return iroha_byte_support(ctx, form);
    }
#endif
    return IrohaSupports(ctx, form);
}

static int iroha_encoder_operands(unsigned form, unsigned count, Iroha_Access_Map *map) {
    unsigned header    = iroha_header(form);
    map->count         = iroha_header_operands[header];
    map->visible       = iroha_header_visible[header];
    map->visible_count = iroha_popcount32(map->visible);
    return map->visible_count == count || map->visible_count == count + 1;
}

static Iroha_Error iroha_verify_encoding(const Iroha_Context *ctx, const Iroha_Step *step,
                                         Iroha_Opcode_Candidate  candidate,
                                         const Iroha_Access_Map *map, const uint8_t *bytes,
                                         size_t size, int preserve, Iroha_Encoded *out) {
    Iroha_Match match      = {0};
    match.form             = UINT16_MAX;
    match.fields.bitness   = ctx->bitness;
    Iroha_Decode_Info info = {
        .width         = (uint16_t)ctx->bitness,
        .address_width = (uint16_t)ctx->bitness,
    };
    Iroha_Error error = iroha_match(ctx, bytes, size, &match, &info);
    if (error) {
        return error;
    }
    if (match.size != size || match.form != candidate.form ||
        match.encoding != candidate.encoding) {
        return IROHA_ERROR_OPERAND;
    }
    error = iroha_segments(info.segments, info.segment_count, size);
    if (error) {
        return error;
    }
    if (!iroha_matches(step->width, info.width) ||
        !iroha_matches(step->address_width, info.address_width)) {
        return IROHA_ERROR_MODE;
    }
    if (!iroha_matches(step->fields.no_track, match.fields.no_track) ||
        !iroha_matches(step->fields.branch_hint, match.fields.branch_hint)) {
        return IROHA_ERROR_OPERAND;
    }

    match.fields.bitness = ctx->bitness;
    int selected         = IrohaSelectForm(match.form, match.encoding, &match.fields);
    if (selected == IROHA_IFORM_INVALID) {
        return IROHA_ERROR_INVALID;
    }
    if (preserve && (selected != step->instruction.form ||
                     memcmp(&step->fields, &match.fields, IROHA_ENCODING_FIELDS))) {
        return IROHA_ERROR_OPERAND;
    }

    Iroha_Instruction inst = {
        .ea   = step->instruction.ea,
        .size = match.size,
        .form = (uint16_t)selected,
    };
    unsigned width = info.width;
    if (map->visible && info.operands[iroha_first_bit(map->visible)].width == 8) {
        width = 8;
    }
    unsigned next = 0;
    for (unsigned i = 0; i < map->count; ++i) {
        const Iroha_Operand_View *got = info.operands + i;
        if (got->segment > info.segment_count) {
            return IROHA_ERROR_OPERAND;
        }
        if (!(map->visible & (1u << i))) {
            continue;
        }
#ifdef IROHA_BYTE_ARCH
        if (map->visible_count > step->count) {
            unsigned id = iroha_shape_id(iroha_shape_offsets(match.form), i);
            if (iroha_binding_slot(iroha_shape_binding(id)) == IROHA_SYM_OPERAND_AAA) {
                continue;
            }
        }
#endif
        if (next == step->count ||
            !iroha_same_operand(ctx, &inst, width, step->operands + next, got)) {
            return IROHA_ERROR_OPERAND;
        }
        ++next;
    }
    if (next != step->count) {
        return IROHA_ERROR_OPERAND;
    }

    out->size          = size;
    out->form          = inst.form;
    out->segment_count = info.segment_count;
    memcpy(out->segments, info.segments, info.segment_count * sizeof(*info.segments));
    return IROHA_ERROR_NONE;
}

static const uint8_t *iroha_preserved_encoding(const Iroha_Context        *ctx,
                                               const Iroha_Encode_Request *request,
                                               Iroha_Opcode_Candidate      candidate,
                                               Iroha_Encoded              *out) {
    const Iroha_Step        *step   = &request->step;
    const Iroha_Instruction *source = &step->instruction;
    if (request->space && IrohaMap(source, candidate.encoding).space != request->space) {
        return NULL;
    }
    if (request->attributes &&
        IrohaEncoding(source, candidate.encoding).attributes != request->attributes) {
        return NULL;
    }
    const uint8_t   *original = IrohaBytes(source);
    Iroha_Access_Map map;
    if (!original || !iroha_encoder_operands(candidate.form, step->count, &map)) {
        return NULL;
    }
    if (iroha_verify_encoding(ctx, step, candidate, &map, original, source->size, 1, out)) {
        return NULL;
    }
    return original;
}

static Iroha_Error iroha_encode_attempt(const Iroha_Context        *ctx,
                                        const Iroha_Encode_Request *request,
                                        Iroha_Opcode_Candidate candidate, Iroha_Template *layout,
                                        Iroha_Encoded *attempt) {
#ifdef IROHA_BYTE_ARCH
    if (iroha_byte_stream(ctx)) {
        return iroha_encode_bytes(ctx, request, candidate, &layout->operands, attempt);
    }
#endif
#ifdef IROHA_WORD_STREAM
    Iroha_Instruction inst = {.form = (uint16_t)candidate.form};
    layout->map            = IrohaMap(&inst, candidate.encoding);
    if (request->space && request->space != layout->map.space) {
        return IROHA_ERROR_OPERAND;
    }
    layout->encoding = IrohaEncoding(&inst, candidate.encoding);
    if (request->attributes && request->attributes != layout->encoding.attributes) {
        return IROHA_ERROR_OPERAND;
    }
    return iroha_encode_word(ctx, request, candidate, layout, attempt);
#else
    return IROHA_ERROR_MODE;
#endif
}
#ifdef IROHA_WORD_STREAM

static int iroha_has_byte_controls(const Iroha_Fields *fields) {
#ifdef IROHA_BYTE_ARCH
    if (fields->aaa | fields->z | fields->operand_size | fields->nesting_level) {
        return 1;
    }
#endif
    enum { first = offsetof(Iroha_Fields, segment_reg) };
    static const unsigned char empty[IROHA_ENCODING_FIELDS - first] = {0};
    return memcmp((const unsigned char *)fields + first, empty, sizeof empty) != 0;
}
#endif

static Iroha_Error iroha_encode_builtin(const Iroha_Context        *ctx,
                                        const Iroha_Encode_Request *request, Iroha_Encoded *out) {
    const Iroha_Step *step = &request->step;
    Iroha_Forms       forms;
    if (request->mnemonic) {
        forms = IrohaForms(request->mnemonic);
    } else {
        int base = IrohaBaseForm(&step->instruction);
        if (base == IROHA_IFORM_INVALID) {
            return IROHA_ERROR_INVALID;
        }
        forms = (Iroha_Forms){(uint16_t)base, 1};
    }

    if (!iroha_valid_forms(ctx, forms)) {
        return IROHA_ERROR_INVALID;
    }
    if (step->stack_width && step->stack_width != ctx->stack_width &&
        (ctx->stack_width || step->stack_width != ctx->bitness)) {
        return IROHA_ERROR_MODE;
    }
#ifdef IROHA_WORD_STREAM
    if (!iroha_byte_stream(ctx) && iroha_has_byte_controls(&step->fields)) {
        return IROHA_ERROR_OPERAND;
    }
#endif

    uint8_t  bytes[2][16];
    unsigned first = 0;
    if (!request->mnemonic) {
        const Iroha_Instruction *source = &step->instruction;
        first                           = IrohaEncodingIndex(source);
        if (step->fields.bitness && source->size && source->size <= sizeof(bytes[0])) {
            Iroha_Opcode_Candidate candidate = {forms.first, first};
            const uint8_t *original = iroha_preserved_encoding(ctx, request, candidate, out);
            if (original) {
                if (out->size > out->capacity) {
                    return IROHA_ERROR_CAPACITY;
                }
                memmove(out->bytes, original, out->size);
                return IROHA_ERROR_NONE;
            }
        }
    }

    Iroha_Error failure = IROHA_ERROR_FEATURE;
    unsigned    slot    = 0;
    for (unsigned i = 0; i < forms.count && out->size != 1; ++i) {
        unsigned form = forms.first + i;
        if (iroha_encoder_support(ctx, form) == IROHA_NO) {
            continue;
        }

        if (failure == IROHA_ERROR_FEATURE) {
            failure = IROHA_ERROR_OPERAND;
        }

        Iroha_Template layout;
        if (!iroha_encoder_operands(form, step->count, &layout.operands)) {
            continue;
        }
        unsigned end = first + 1;
        if (request->mnemonic) {
            end = iroha_op_first(form + 1) - iroha_op_first(form);
        }

        for (unsigned index = first; index < end; ++index) {
            Iroha_Opcode_Candidate candidate = {(int)form, index};
            Iroha_Encoded          attempt;
            attempt.bytes     = bytes[slot];
            attempt.capacity  = sizeof(bytes[slot]);
            attempt.size      = 0;
            Iroha_Error error = iroha_encode_attempt(ctx, request, candidate, &layout, &attempt);
            if (!error) {
                if (!attempt.size || attempt.size > attempt.capacity) {
                    return IROHA_ERROR_INVALID;
                }
                if (out->size && attempt.size >= out->size) {
                    continue;
                }
                error = iroha_verify_encoding(ctx, step, candidate, &layout.operands, attempt.bytes,
                                              attempt.size, 0, out);
            }
            if (error) {
                if (!request->mnemonic || error == IROHA_ERROR_RANGE) {
                    failure = error;
                }
                continue;
            }
            slot ^= 1;
            if (out->size == 1) {
                break;
            }
        }
    }

    if (!out->size) {
        return failure;
    }
    if (out->size > out->capacity) {
        return IROHA_ERROR_CAPACITY;
    }
    memcpy(out->bytes, bytes[slot ^ 1], out->size);
    return IROHA_ERROR_NONE;
}

Iroha_Error IrohaEncode(const Iroha_Context *ctx, const Iroha_Encode_Request *request,
                        Iroha_Encoded *out) {
    if (!request || !out || (out->capacity && !out->bytes)) {
        return IROHA_ERROR_INVALID;
    }
    const Iroha_Step *step  = &request->step;
    Iroha_Error       error = iroha_check_step(ctx, step);
    if (error) {
        return error;
    }

    out->size          = 0;
    out->segment_count = 0;
    out->form          = UINT16_MAX;
    if (!ctx->encode) {
        return iroha_encode_builtin(ctx, request, out);
    }

    Iroha_Template        layout;
    const Iroha_Template *selected = NULL;
    if (request->mnemonic) {
        if (!iroha_valid_forms(ctx, IrohaForms(request->mnemonic))) {
            return IROHA_ERROR_INVALID;
        }
    } else {
        error = iroha_check_form(ctx, &step->instruction, step->count, &layout);
        if (error) {
            return error;
        }
        out->form = step->instruction.form;
        selected  = &layout;
    }
    error = ctx->encode(ctx, request, selected, out);
    if (error) {
        return error;
    }
    if (!out->size || out->size > UINT16_MAX) {
        return IROHA_ERROR_INVALID;
    }
    if (request->mnemonic) {
        Iroha_Instruction inst = {.form = out->form};
        if (IrohaMnemonic(&inst) != request->mnemonic) {
            return IROHA_ERROR_INVALID;
        }
        error = iroha_check_form(ctx, &inst, step->count, &layout);
        if (error) {
            return error;
        }
    } else if (out->form != step->instruction.form) {
        return IROHA_ERROR_INVALID;
    }
    if (out->size > out->capacity) {
        return IROHA_ERROR_CAPACITY;
    }
    return iroha_segments(out->segments, out->segment_count, out->size);
}
