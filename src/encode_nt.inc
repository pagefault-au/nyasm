// Iroha instruction database
// The generator compiled me from the Iroha Instruction Database!
// Please don't edit me directly!  >//w//<
// Copyright (c) 2026 pushfq, anakatt, and contributors
// Database tables adapted for C by the Iroha generator.
// SPDX-License-Identifier: CC-BY-4.0
// https://creativecommons.org/licenses/by/4.0/

static inline unsigned iroha_pack_rex(const Iroha_Byte_State *state) {
    unsigned value = 0;
    value |= ((state->ext_b & 1u) << 0);
    value |= ((state->r & 1u) << 2);
    value |= ((state->w & 1u) << 3);
    value |= ((state->x & 1u) << 1);
    return value;
}

static inline unsigned iroha_pack_rex2(const Iroha_Byte_State *state) {
    unsigned value = 0;
    value |= ((state->ext_b & 1u) << 0);
    value |= ((state->b4 & 1u) << 4);
    value |= ((state->r & 1u) << 2);
    value |= ((state->r4 & 1u) << 6);
    value |= ((state->w & 1u) << 3);
    value |= ((state->x & 1u) << 1);
    value |= ((state->map & 1u) << 7);
    value |= ((state->x4 & 1u) << 5);
    return value;
}

static inline unsigned iroha_pack_vex2_1(const Iroha_Byte_State *state) {
    unsigned value = 0;
    value |= ((state->pp & 3u) << 0);
    value |= ((~state->r & 1u) << 7);
    value |= ((state->vl & 1u) << 2);
    value |= ((~state->vvvv & 15u) << 3);
    return value;
}

static inline unsigned iroha_pack_vex3_1(const Iroha_Byte_State *state) {
    unsigned value = 0;
    value |= ((~state->ext_b & 1u) << 5);
    value |= ((~state->r & 1u) << 7);
    value |= ((~state->x & 1u) << 6);
    value |= ((state->map & 31u) << 0);
    return value;
}

static inline unsigned iroha_pack_vex3_2(const Iroha_Byte_State *state) {
    unsigned value = 0;
    value |= ((state->pp & 3u) << 0);
    value |= ((state->vl & 1u) << 2);
    value |= ((~state->vvvv & 15u) << 3);
    value |= ((state->w & 1u) << 7);
    return value;
}

static inline unsigned iroha_pack_evex_0(const Iroha_Byte_State *state) {
    unsigned value = 0;
    value |= ((~state->ext_b & 1u) << 5);
    value |= ((state->b4 & 1u) << 3);
    value |= ((~state->r & 1u) << 7);
    value |= ((~state->r4 & 1u) << 4);
    value |= ((~state->x & 1u) << 6);
    value |= ((state->map & 7u) << 0);
    return value;
}

static inline unsigned iroha_pack_evex_1(const Iroha_Byte_State *state) {
    unsigned value = 0;
    value |= ((state->pp & 3u) << 0);
    value |= ((state->u & 1u) << 2);
    value |= ((~state->vvvv & 15u) << 3);
    value |= ((state->w & 1u) << 7);
    if ((state->mod != 3u) == 1u) {
        value = (value & ~4u) | ((~state->x4 & 1u) << 2);
    }
    return value;
}

static inline unsigned iroha_pack_evex_2(const Iroha_Byte_State *state) {
    unsigned value = 0;
    value |= ((state->aaa & 7u) << 0);
    value |= ((state->evex_b & 1u) << 4);
    value |= ((~state->v4 & 1u) << 3);
    value |= ((state->vl & 3u) << 5);
    value |= ((state->z & 1u) << 7);
    if (iroha_in_set(state->payload, UINT64_C(0x6))) {
        value = (value & ~16u) | ((state->nd & 1u) << 4);
        value = (value & ~4u) | ((state->nf & 1u) << 2);
    }
    if (state->payload == 2u) {
        value = (value & ~15u) | ((state->scc & 15u) << 0);
    }
    return value;
}

static inline unsigned iroha_pack_mvex_0(const Iroha_Byte_State *state) {
    unsigned value = 0;
    value |= ((~state->ext_b & 1u) << 5);
    value |= ((~state->r & 1u) << 7);
    value |= ((~state->r4 & 1u) << 4);
    value |= ((~state->x & 1u) << 6);
    value |= ((state->map & 15u) << 0);
    return value;
}

static inline unsigned iroha_pack_mvex_1(const Iroha_Byte_State *state) {
    unsigned value = 0;
    value |= ((state->pp & 3u) << 0);
    value |= ((state->u & 1u) << 2);
    value |= ((~state->vvvv & 15u) << 3);
    value |= ((state->w & 1u) << 7);
    return value;
}

static inline unsigned iroha_pack_mvex_2(const Iroha_Byte_State *state) {
    unsigned value = 0;
    value |= ((state->aaa & 7u) << 0);
    value |= ((state->mvex_sss & 7u) << 4);
    value |= ((state->mvex_eh & 1u) << 7);
    value |= ((~state->v4 & 1u) << 3);
    return value;
}

static inline unsigned iroha_pack_modrm(const Iroha_Byte_State *state) {
    unsigned value = 0;
    value |= ((state->mod & 3u) << 6);
    value |= ((state->reg & 7u) << 3);
    value |= ((state->rm & 7u) << 0);
    return value;
}

static inline unsigned iroha_pack_drex(const Iroha_Byte_State *state) {
    unsigned value = 0;
    value |= ((state->ext_b & 1u) << 0);
    value |= ((state->drex_dest & 15u) << 4);
    value |= ((state->oc0 & 1u) << 3);
    value |= ((state->r & 1u) << 2);
    value |= ((state->x & 1u) << 1);
    return value;
}

static inline unsigned iroha_pack_sib(unsigned base, unsigned index, unsigned scale) {
    unsigned value = 0;
    value |= ((base & 7u) << 0);
    value |= ((index & 7u) << 3);
    value |= ((scale & 3u) << 6);
    return value;
}

enum {
    IROHA_BYTE_BASE_MASK    = 31,
    IROHA_BYTE_INDEX_MASK   = 31,
    IROHA_BYTE_IS4_SHIFT    = 4,
    IROHA_BYTE_IS4_MASK     = 15,
    IROHA_BYTE_IS4_IMM_MASK = 15,
    IROHA_BYTE_DFV_MASK     = 15,
    IROHA_BYTE_IMPLICIT_IMM = 1,
};

static inline void iroha_byte_put(Iroha_Encoded *out, unsigned value) {
    if (out->size < out->capacity) {
        out->bytes[out->size] = (uint8_t)value;
    }
    ++out->size;
}

static inline void iroha_byte_prefix_header(const Iroha_Byte_State *state, Iroha_Encoded *out) {
    if (state->prefix_3e && state->segment_reg != 53) {
        iroha_byte_put(out, 62);
    }
    if (state->rep == 3) {
        iroha_byte_put(out, 242);
    }
    if (state->rep == 2) {
        iroha_byte_put(out, 243);
    }
    if (state->osz == 1) {
        iroha_byte_put(out, 102);
    }
    if (state->asz == 1) {
        iroha_byte_put(out, 103);
    }
    if (state->lock == 1) {
        iroha_byte_put(out, 240);
    }
    if (state->ice286 == 1) {
        iroha_byte_put(out, 241);
    }
    if (state->segment_reg == 55) {
        iroha_byte_put(out, 100);
    }
    if (state->segment_reg == 56) {
        iroha_byte_put(out, 101);
    }
    if (state->rep == 4) {
        iroha_byte_put(out, 100);
    }
    if (state->rep == 5) {
        iroha_byte_put(out, 101);
    }
    if (state->segment_reg == 59) {
        iroha_byte_put(out, 99);
    }
    if (state->segment_reg == 60) {
        iroha_byte_put(out, 214);
    }
    if (state->iram_prefix == 1) {
        iroha_byte_put(out, 241);
    }
    if (state->segment_reg == 52) {
        iroha_byte_put(out, 46);
    }
    if (state->segment_reg == 53) {
        iroha_byte_put(out, 62);
    }
    if (state->segment_reg == 54) {
        iroha_byte_put(out, 38);
    }
    if (state->segment_reg == 58) {
        iroha_byte_put(out, 54);
    }
}

static unsigned iroha_byte_header(const Iroha_Byte_State *state, Iroha_Encoded *out) {
    if (state->prefix_3e | state->rep | state->osz | state->asz |
        state->lock | state->ice286 | state->segment_reg | state->iram_prefix) {
        iroha_byte_prefix_header(state, out);
    }
    if (state->rex) {
        iroha_byte_put(out, 64 | iroha_pack_rex(state));
    }
    switch (state->space) {
    case IROHA_SPACE_X86_LEGACY:
        if (state->rex2 == 1) {
            iroha_byte_put(out, 213);
            iroha_byte_put(out, iroha_pack_rex2(state));
            return 1;
        }
        if (state->map == 1) {
            iroha_byte_put(out, 15);
            return 1;
        }
        if (state->map == 2) {
            iroha_byte_put(out, 15);
            iroha_byte_put(out, 56);
            return 1;
        }
        if (state->map == 3) {
            iroha_byte_put(out, 15);
            iroha_byte_put(out, 58);
            return 1;
        }
        if (state->map == 11) {
            iroha_byte_put(out, 15);
            return 1;
        }
        if (state->map == 12) {
            iroha_byte_put(out, 15);
            iroha_byte_put(out, 122);
            return 1;
        }
        if (state->map == 13) {
            iroha_byte_put(out, 15);
            iroha_byte_put(out, 123);
            return 1;
        }
        return !state->map;
    case IROHA_SPACE_X86_3DNOW:
        if (!state->map) {
            iroha_byte_put(out, 15);
            iroha_byte_put(out, 15);
            return 2;
        }
        return 0;
    case IROHA_SPACE_X86_NEC8080:
        if (!state->map) {
            return 1;
        }
        if (state->map == 1) {
            iroha_byte_put(out, 237);
            return 1;
        }
        return 0;
    case IROHA_SPACE_X86_DREX:
        if (state->map == 4) {
            iroha_byte_put(out, 15);
            iroha_byte_put(out, 36);
            return 1;
        }
        if (state->map == 5) {
            iroha_byte_put(out, 15);
            iroha_byte_put(out, 37);
            return 1;
        }
        return 0;
    case IROHA_SPACE_X86_VEX:
        if (state->map == 1 && state->w == 0 && state->x == 0 && state->ext_b == 0) {
            iroha_byte_put(out, 197);
            iroha_byte_put(out, iroha_pack_vex2_1(state));
            return 1;
        }
        iroha_byte_put(out, 196);
        iroha_byte_put(out, iroha_pack_vex3_1(state));
        iroha_byte_put(out, iroha_pack_vex3_2(state));
        return 1;
    case IROHA_SPACE_X86_XOP:
        iroha_byte_put(out, 143);
        iroha_byte_put(out, iroha_pack_vex3_1(state));
        iroha_byte_put(out, iroha_pack_vex3_2(state));
        return 1;
    case IROHA_SPACE_X86_EVEX:
        iroha_byte_put(out, 98);
        iroha_byte_put(out, iroha_pack_evex_0(state));
        iroha_byte_put(out, iroha_pack_evex_1(state));
        iroha_byte_put(out, iroha_pack_evex_2(state));
        return 1;
    case IROHA_SPACE_X86_MVEX:
        iroha_byte_put(out, 98);
        iroha_byte_put(out, iroha_pack_mvex_0(state));
        iroha_byte_put(out, iroha_pack_mvex_1(state));
        iroha_byte_put(out, iroha_pack_mvex_2(state));
        return 1;
    default:
        return 0;
    }
}

static void iroha_byte_assign_register(Iroha_Byte_State *state, unsigned source, unsigned bank,
                                       unsigned file, unsigned number) {
    switch (source) {
    case IROHA_SOURCE_X86_RELATION_OPERAND_REG:
        state->reg          = (number >> 0) & 7u;
        state->r            = (number >> 3) & 1u;
        state->r4           = (number >> 4) & 1u;
        break;
    case IROHA_SOURCE_X86_RELATION_OPERAND_RM:
        if ((state->space == IROHA_SPACE_X86_EVEX || state->space == IROHA_SPACE_X86_MVEX) &&
            (bank == IROHA_BANK_X86_XMM || bank == IROHA_BANK_X86_YMM || bank == IROHA_BANK_X86_ZMM)) {
            state->rm           = (number >> 0) & 7u;
            state->ext_b        = (number >> 3) & 1u;
            state->x            = (number >> 4) & 1u;
            break;
        }
        state->rm           = (number >> 0) & 7u;
        state->ext_b        = (number >> 3) & 1u;
        state->b4           = (number >> 4) & 1u;
        break;
    case IROHA_SOURCE_X86_RELATION_OPERAND_VVVV:
        state->vvvv         = (number >> 0) & 15u;
        state->v4           = (number >> 4) & 1u;
        break;
    case IROHA_SOURCE_X86_RELATION_OPERAND_OPCODE:
        if (state->space == IROHA_SPACE_X86_NEC8080 && file == IROHA_FILE_X86_GPR8_HIGH) {
            switch (number) {
            case 5: state->srm = 0; break;
            case 6: state->srm = 2; break;
            case 7: state->srm = 4; break;
            }
            break;
        }
        if (state->space == IROHA_SPACE_X86_NEC8080 && file == IROHA_FILE_X86_GPR8) {
            switch (number) {
            case 1: state->srm = 1; break;
            case 2: state->srm = 3; break;
            case 3: state->srm = 5; break;
            case 0: state->srm = 7; break;
            }
            break;
        }
        state->srm          = (number >> 0) & 7u;
        state->ext_b        = (number >> 3) & 1u;
        state->b4           = (number >> 4) & 1u;
        break;
    case IROHA_SOURCE_X86_RELATION_OPERAND_DREX:
        state->drex_dest    = (number >> 0) & 15u;
        break;
    case IROHA_SOURCE_X86_RELATION_OPERAND_AAA:
        state->aaa          = (number >> 0) & 7u;
        break;
    }
}

uint64_t iroha_word_pc(const Iroha_Context *ctx, const Iroha_Instruction *inst) {
    uint64_t pc = ctx->image_base + inst->ea;
    if (ctx->arch == IROHA_ARM && ctx->bitness == 32) {
        pc += 4;
        if (!ctx->thumb) {
            pc += 4;
        }
    }
    switch (iroha_base_form(inst->form)) {
    case 10987:
        return pc & ~UINT64_C(4095);
    case 15059:
    case 15060:
    case 15062:
    case 15324:
    case 15325:
    case 15326:
    case 15327:
    case 15328:
        return pc & ~UINT64_C(3);
    }
    return pc;
}

uint32_t iroha_word_defaults(unsigned space) {
    switch (space) {
    case 10:
        return 3758096384u;
    default:
        return 0;
    }
}
