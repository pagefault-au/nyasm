// Iroha instruction database
// The generator compiled me from the Iroha Instruction Database!
// Please don't edit me directly!  >//w//<
// Copyright (c) 2026 pushfq, anakatt, and contributors
// Database tables adapted for C by the Iroha generator.
// SPDX-License-Identifier: CC-BY-4.0
// https://creativecommons.org/licenses/by/4.0/

static inline unsigned iroha_byte_feature(const Iroha_Context *ctx, unsigned id, unsigned initial) {
    if (IROHA_TEST(ctx->known.words, id)) {
        return IROHA_TEST(ctx->present.words, id);
    }
    return initial;
}

static inline int iroha_byte_gate(const Iroha_Context *ctx, unsigned gate) {
    unsigned present = iroha_byte_feature(ctx, gate >> 2, (gate >> 1) & 1u);
    return present == (gate & 1u);
}

enum {
    IROHA_BYTE_PAYLOAD_NONE = 0,
    IROHA_BYTE_PAYLOAD_APX  = 1,
    IROHA_BYTE_PAYLOAD_SCC  = 2,
};

enum {
    IROHA_BYTE_VSIB_NONE = 0,
    IROHA_BYTE_VSIB_XMM  = 1,
    IROHA_BYTE_VSIB_YMM  = 2,
    IROHA_BYTE_VSIB_ZMM  = 3,
};

static inline unsigned iroha_byte_policy_opcode_0f_role_chip(unsigned i) {
    return iroha_packed(iroha_byte_policy_opcode_0f_role_chip_data, i, 2u);
}

static inline unsigned iroha_byte_policy_opcode_0f_role(const Iroha_Context *ctx) {
    if (!(iroha_bitness_mask(ctx->bitness) & 1u)) {
        return 0u;
    }
    if ((ctx->known_policies & IROHA_X86_POLICY_OPCODE_0F_ROLE_MASK) == IROHA_X86_POLICY_OPCODE_0F_ROLE_MASK) {
        return (ctx->policies & IROHA_X86_POLICY_OPCODE_0F_ROLE_MASK) >> 0;
    }
    unsigned index = ctx->chip - 1u;
    if (index < 248u) {
        return iroha_byte_policy_opcode_0f_role_chip(index);
    }
    return 0u;
}

static inline unsigned iroha_byte_policy_i86_aliases_chip(unsigned i) {
    return iroha_packed(iroha_byte_policy_i86_aliases_chip_data, i, 1u);
}

static inline unsigned iroha_byte_policy_i86_aliases(const Iroha_Context *ctx) {
    if (!(iroha_bitness_mask(ctx->bitness) & 1u) || iroha_byte_feature(ctx, IROHA_FEATURE_X86_I186, 0u)) {
        return 0u;
    }
    if ((ctx->known_policies & IROHA_X86_POLICY_I86_ALIASES_MASK) == IROHA_X86_POLICY_I86_ALIASES_MASK) {
        return (ctx->policies & IROHA_X86_POLICY_I86_ALIASES_MASK) >> 2;
    }
    unsigned index = ctx->chip - 1u;
    if (index < 248u) {
        return iroha_byte_policy_i86_aliases_chip(index);
    }
    return 0u;
}

static inline unsigned iroha_byte_policy_modrm_reg_partial_chip(unsigned i) {
    return iroha_packed(iroha_byte_policy_modrm_reg_partial_chip_data, i, 1u);
}

static inline unsigned iroha_byte_policy_modrm_reg_partial(const Iroha_Context *ctx) {
    if (!(iroha_bitness_mask(ctx->bitness) & 1u)) {
        return 0u;
    }
    if ((ctx->known_policies & IROHA_X86_POLICY_MODRM_REG_PARTIAL_MASK) == IROHA_X86_POLICY_MODRM_REG_PARTIAL_MASK) {
        return (ctx->policies & IROHA_X86_POLICY_MODRM_REG_PARTIAL_MASK) >> 3;
    }
    unsigned index = ctx->chip - 1u;
    if (index < 248u) {
        return iroha_byte_policy_modrm_reg_partial_chip(index);
    }
    return 0u;
}

static inline unsigned iroha_byte_policy_vector_escape_probe_chip(unsigned i) {
    return iroha_packed(iroha_byte_policy_vector_escape_probe_chip_data, i, 1u);
}

static inline unsigned iroha_byte_policy_vector_escape_probe(const Iroha_Context *ctx) {
    if ((ctx->known_policies & IROHA_X86_POLICY_VECTOR_ESCAPE_PROBE_MASK) == IROHA_X86_POLICY_VECTOR_ESCAPE_PROBE_MASK) {
        return (ctx->policies & IROHA_X86_POLICY_VECTOR_ESCAPE_PROBE_MASK) >> 4;
    }
    unsigned index = ctx->chip - 1u;
    if (index < 248u) {
        return iroha_byte_policy_vector_escape_probe_chip(index);
    }
    return 1u;
}

static inline unsigned iroha_byte_policy_cyrix_emmi_map(const Iroha_Context *ctx) {
    if (!(iroha_bitness_mask(ctx->bitness) & 3u)) {
        return 0u;
    }
    if ((ctx->known_policies & IROHA_X86_POLICY_CYRIX_EMMI_MAP_MASK) == IROHA_X86_POLICY_CYRIX_EMMI_MAP_MASK) {
        return (ctx->policies & IROHA_X86_POLICY_CYRIX_EMMI_MAP_MASK) >> 5;
    }
    return 0u;
}

static inline unsigned iroha_byte_policy_pentium_rep_loop_chip(unsigned i) {
    return iroha_packed(iroha_byte_policy_pentium_rep_loop_chip_data, i, 1u);
}

static inline unsigned iroha_byte_policy_pentium_rep_loop(const Iroha_Context *ctx) {
    if (!(iroha_bitness_mask(ctx->bitness) & 3u)) {
        return 0u;
    }
    if ((ctx->known_policies & IROHA_X86_POLICY_PENTIUM_REP_LOOP_MASK) == IROHA_X86_POLICY_PENTIUM_REP_LOOP_MASK) {
        return (ctx->policies & IROHA_X86_POLICY_PENTIUM_REP_LOOP_MASK) >> 7;
    }
    unsigned index = ctx->chip - 1u;
    if (index < 248u) {
        return iroha_byte_policy_pentium_rep_loop_chip(index);
    }
    return 0u;
}

static inline unsigned iroha_byte_policy_ud0_short_chip(unsigned i) {
    return iroha_packed(iroha_byte_policy_ud0_short_chip_data, i, 1u);
}

static inline unsigned iroha_byte_policy_ud0_short(const Iroha_Context *ctx) {
    if ((ctx->known_policies & IROHA_X86_POLICY_UD0_MASK) == IROHA_X86_POLICY_UD0_MASK) {
        return (ctx->policies & IROHA_X86_POLICY_UD0_MASK) >> 8;
    }
    unsigned index = ctx->chip - 1u;
    if (index < 248u) {
        return iroha_byte_policy_ud0_short_chip(index);
    }
    return 0u;
}

static inline unsigned iroha_byte_policy_first_rep_prefix_chip(unsigned i) {
    return iroha_packed(iroha_byte_policy_first_rep_prefix_chip_data, i, 1u);
}

static inline unsigned iroha_byte_policy_first_rep_prefix(const Iroha_Context *ctx) {
    if ((ctx->known_policies & IROHA_X86_POLICY_FIRST_REP_PREFIX_MASK) == IROHA_X86_POLICY_FIRST_REP_PREFIX_MASK) {
        return (ctx->policies & IROHA_X86_POLICY_FIRST_REP_PREFIX_MASK) >> 10;
    }
    unsigned index = ctx->chip - 1u;
    if (index < 248u) {
        return iroha_byte_policy_first_rep_prefix_chip(index);
    }
    return 0u;
}

static inline unsigned iroha_byte_policy_sev_es_guest_chip(unsigned i) {
    return iroha_packed(iroha_byte_policy_sev_es_guest_chip_data, i, 1u);
}

static inline unsigned iroha_byte_policy_sev_es_guest(const Iroha_Context *ctx) {
    if (!(iroha_byte_feature(ctx, IROHA_FEATURE_X86_SEV_ES, 0u))) {
        return 0u;
    }
    if ((ctx->known_policies & IROHA_X86_POLICY_SEV_ES_CONTEXT_MASK) == IROHA_X86_POLICY_SEV_ES_CONTEXT_MASK) {
        return (ctx->policies & IROHA_X86_POLICY_SEV_ES_CONTEXT_MASK) >> 11;
    }
    unsigned index = ctx->chip - 1u;
    if (index < 248u) {
        return iroha_byte_policy_sev_es_guest_chip(index);
    }
    return 0u;
}

static inline unsigned iroha_byte_policy_prefixes_66_f0_only_chip(unsigned i) {
    return iroha_packed(iroha_byte_policy_prefixes_66_f0_only_chip_data, i, 1u);
}

static inline unsigned iroha_byte_policy_prefixes_66_f0_only(const Iroha_Context *ctx) {
    if (!(iroha_bitness_mask(ctx->bitness) & 2u)) {
        return 0u;
    }
    if ((ctx->known_policies & IROHA_X86_POLICY_PREFIXES_66_F0_ONLY_MASK) == IROHA_X86_POLICY_PREFIXES_66_F0_ONLY_MASK) {
        return (ctx->policies & IROHA_X86_POLICY_PREFIXES_66_F0_ONLY_MASK) >> 12;
    }
    unsigned index = ctx->chip - 1u;
    if (index < 248u) {
        return iroha_byte_policy_prefixes_66_f0_only_chip(index);
    }
    return 0u;
}

static inline uint32_t iroha_byte_settled(const Iroha_Context *ctx) {
    uint32_t known = ctx->known_policies;
    if (!(iroha_bitness_mask(ctx->bitness) & 1u)) {
        known |= IROHA_X86_POLICY_OPCODE_0F_ROLE_MASK;
    }
    if (ctx->chip - 1u < 248u) {
        known |= IROHA_X86_POLICY_OPCODE_0F_ROLE_MASK;
    }
    if (!(iroha_bitness_mask(ctx->bitness) & 1u) || iroha_byte_feature(ctx, IROHA_FEATURE_X86_I186, 0u)) {
        known |= IROHA_X86_POLICY_I86_ALIASES_MASK;
    }
    if (ctx->chip - 1u < 248u) {
        known |= IROHA_X86_POLICY_I86_ALIASES_MASK;
    }
    if (!(iroha_bitness_mask(ctx->bitness) & 1u)) {
        known |= IROHA_X86_POLICY_MODRM_REG_PARTIAL_MASK;
    }
    if (ctx->chip - 1u < 248u) {
        known |= IROHA_X86_POLICY_MODRM_REG_PARTIAL_MASK;
    }
    if (ctx->chip - 1u < 248u) {
        known |= IROHA_X86_POLICY_VECTOR_ESCAPE_PROBE_MASK;
    }
    if (!(iroha_bitness_mask(ctx->bitness) & 3u)) {
        known |= IROHA_X86_POLICY_CYRIX_EMMI_MAP_MASK;
    }
    if (!(iroha_bitness_mask(ctx->bitness) & 3u)) {
        known |= IROHA_X86_POLICY_PENTIUM_REP_LOOP_MASK;
    }
    if (ctx->chip - 1u < 248u) {
        known |= IROHA_X86_POLICY_PENTIUM_REP_LOOP_MASK;
    }
    if (ctx->chip - 1u < 248u) {
        known |= IROHA_X86_POLICY_UD0_MASK;
    }
    if (ctx->chip - 1u < 248u) {
        known |= IROHA_X86_POLICY_NEAR_BRANCH_66_MASK;
    }
    if (ctx->chip - 1u < 248u) {
        known |= IROHA_X86_POLICY_FIRST_REP_PREFIX_MASK;
    }
    if (ctx->chip - 1u < 248u) {
        known |= IROHA_X86_POLICY_SEV_ES_CONTEXT_MASK;
    }
    if (!(iroha_bitness_mask(ctx->bitness) & 2u)) {
        known |= IROHA_X86_POLICY_PREFIXES_66_F0_ONLY_MASK;
    }
    if (ctx->chip - 1u < 248u) {
        known |= IROHA_X86_POLICY_PREFIXES_66_F0_ONLY_MASK;
    }
    return known;
}

typedef struct Iroha_Byte_Cursor {
    const uint8_t     *text;
    Iroha_Decode_Info *info;
    unsigned           end;
    unsigned           limit;
    unsigned           pos;
    unsigned           units;
} Iroha_Byte_Cursor;

static inline Iroha_Error iroha_byte_short(const Iroha_Byte_Cursor *cursor) {
    if (cursor->end == cursor->limit) {
        return IROHA_ERROR_TOO_LONG;
    }
    return IROHA_ERROR_TRUNCATED;
}

static inline Iroha_Error iroha_byte_short_field(const Iroha_Byte_Cursor *cursor, unsigned bytes) {
    if (bytes > cursor->limit - cursor->pos) {
        return IROHA_ERROR_TOO_LONG;
    }
    return IROHA_ERROR_TRUNCATED;
}

static inline void iroha_byte_take(Iroha_Byte_Cursor *cursor, unsigned kind, unsigned bytes) {
    Iroha_Decode_Info *info = cursor->info;
    if (info) {
        // Remembers where the displacement and immediate segments start (index + 1).
        if (kind >= IROHA_SEGMENT_DISPLACEMENT && !cursor->units) {
            cursor->units = info->segment_count + 1u;
        }
        info->segments[info->segment_count++] = (Iroha_Segment){kind, cursor->pos, bytes};
    }
    cursor->pos += bytes;
}

static unsigned iroha_byte_scale(const Iroha_Byte_State *state) {
    unsigned slot = iroha_byte_scale_0[state->rm + (state->address_size >> 5) * 8u];
    slot = iroha_byte_scale_1[((state->sib >> 6) & 3u) + slot * 4u];
    return slot;
}

static unsigned iroha_byte_memory_segment(const Iroha_Byte_State *state, unsigned base, unsigned kind) {
    if (kind == IROHA_OPERAND_KIND_AGEN) {
        return iroha_byte_memory_default_segment(state, base);
    }
    unsigned slot = iroha_byte_memory_segment_0[state->segment + (state->bitness >> 5) * 7u + state->ds2_prefix * 21u + state->ds3_prefix * 42u];
    if (!slot) {
        return iroha_byte_memory_default_segment(state, base);
    }
    return slot;
}

static unsigned iroha_byte_implicit_segment(const Iroha_Byte_State *state, const Iroha_Byte_Local *local) {
    unsigned slot = iroha_byte_implicit_segment_0[state->segment + (state->bitness >> 5) * 7u + state->ds2_prefix * 21u + state->ds3_prefix * 42u];
    slot = iroha_byte_implicit_segment_1[local->fixed_segment + local->overridable * 7u + slot * 14u];
    return slot;
}

unsigned iroha_byte_layout_vector(const Iroha_Byte_State *state) {
    if ((state->vector != 0u)) {
        return state->vector;
    }
    if ((state->space - IROHA_SPACE_X86_LEGACY) == 5u) {
        return 512u;
    }
    if ((iroha_in_set((state->space - IROHA_SPACE_X86_LEGACY), UINT64_C(0xe)) && (state->vl != 3u))) {
        return (128u << state->vl);
    }
    return 0u;
}

static unsigned iroha_byte_layout_length(const Iroha_Byte_State *state) {
    if (state->tuple == 2u) {
        return (iroha_byte_layout_vector(state) >> 1u);
    }
    if (state->tuple == 3u) {
        return (iroha_byte_layout_vector(state) >> 2u);
    }
    return iroha_byte_layout_vector(state);
}

static unsigned iroha_byte_layout_broadcast(const Iroha_Byte_State *state) {
    if (((state->space - IROHA_SPACE_X86_LEGACY) == 5u && (state->broadcast != 0u))) {
        return 1u;
    }
    if ((((state->space - IROHA_SPACE_X86_LEGACY) == 1u && (state->mod != 3u)) && state->evex_b == 1u)) {
        return 1u;
    }
    return 0u;
}

static unsigned iroha_byte_zeroing(const Iroha_Byte_State *state) {
    if (((state->space - IROHA_SPACE_X86_LEGACY) == 1u && state->payload == 0u)) {
        return state->z;
    }
    return 0;
}

static unsigned iroha_byte_rounding_control(const Iroha_Byte_State *state) {
    if ((((state->round == 1u && (state->space - IROHA_SPACE_X86_LEGACY) == 5u) && state->mvex_eh == 1u) && state->mod == 3u)) {
        return ((state->mvex_sss ^ 4u) + 1u);
    }
    if ((((state->round == 1u && (state->space - IROHA_SPACE_X86_LEGACY) == 1u) && state->evex_b == 1u) && state->mod == 3u)) {
        return (state->vl + 1u);
    }
    return 0u;
}

static unsigned iroha_byte_sae(const Iroha_Byte_State *state) {
    if (state->round == 2u) {
        return 1u;
    }
    return 0;
}

static unsigned iroha_byte_mvex_swizzle(const Iroha_Byte_State *state) {
    if (state->mvex_swizzle && (state->mvex_eh == 0u)) {
        return (state->mvex_sss + 1u);
    }
    return 0;
}

static unsigned iroha_byte_mvex_broadcast(const Iroha_Byte_State *state) {
    return state->broadcast;
}

static unsigned iroha_byte_mvex_conversion(const Iroha_Byte_State *state) {
    return state->convert;
}

static unsigned iroha_byte_mvex_eviction_hint(const Iroha_Byte_State *state) {
    if (state->mvex_evict) {
        return state->mvex_eh;
    }
    return 0;
}

static unsigned iroha_byte_mvex_sae(const Iroha_Byte_State *state) {
    if (state->mvex_sae && (state->mvex_eh == 1u)) {
        return ((state->mvex_sss >> 2) & 1u);
    }
    return 0;
}

static unsigned iroha_byte_mvex_immediate_rounding(const Iroha_Byte_State *state, const Iroha_Byte_Units *units) {
    if (state->mvex_imm_round) {
        return ((units->immediate[units->first].value & 3u) + 1u);
    }
    return 0;
}

static void iroha_byte_broadcast(const Iroha_Byte_State *state, Iroha_Operand_View *view,
                                 unsigned *bits) {
    Iroha_Byte_Broadcast ratio = iroha_byte_broadcasts[iroha_byte_mvex_broadcast(state)];
    if (ratio.to) {
        view->broadcast_from = ratio.from;
        view->broadcast      = ratio.to;
    } else if (state->element && *bits > state->element) {
        view->broadcast_from = 1;
        view->broadcast      = *bits / state->element;
        *bits                = state->element;
    }
}

IROHA_NOINLINE
static Iroha_Error iroha_byte_bind_register(uint32_t *reg, unsigned file, unsigned number,
                                            Iroha_Error failure) {
    *reg = iroha_byte_register(file, number);
    if (!*reg) {
        return failure;
    }
    return IROHA_ERROR_NONE;
}

static inline Iroha_Error iroha_byte_bind_value(Iroha_Operand_View *view, uint64_t value,
                                                unsigned factor) {
    view->value = value;
    if (!factor) {
        return IROHA_ERROR_RESERVED;
    }
    if ((view->flags & IROHA_OPERAND_SIGNED) && view->encoded_bits) {
        view->value = iroha_byte_signed(value, view->encoded_bits) * factor;
    }
    return IROHA_ERROR_NONE;
}

static Iroha_Error iroha_byte_bind(const Iroha_Byte_State *state, const Iroha_Byte_Units *units,
                                   const Iroha_Byte_Operand *operand, const Iroha_Byte_Layout *layout,
                                   uint32_t *reg, Iroha_Operand_View *view, unsigned *bits) {
    const Iroha_Byte_Local *local = iroha_byte_locals + operand->local;
    if (view && view->address) {
        switch (operand->source) {
        case 1:
        view->segment_reg = iroha_byte_implicit_segment(state, local);
        return IROHA_ERROR_NONE;
        case 2:
        view->base = iroha_byte_base(state);
        view->index = iroha_byte_index(state);
        if (view->index) {
            view->scale = iroha_byte_scale(state);
            if (!view->scale) {
                view->scale = 1;
            }
        }
        view->segment_reg = iroha_byte_memory_segment(state, iroha_reg_value(view->base), operand->kind);
        if (state->scaled_base && state->sib >> 6 && view->base && !view->index) {
            view->index = view->base;
            view->base  = 0;
            view->scale = 1u << (state->sib >> 6);
        }
        if (!*bits && !operand->width_source) {
            *bits = iroha_byte_layout_length(state);
        }
        if (!view->static_broadcast && iroha_byte_layout_broadcast(state)) {
            iroha_byte_broadcast(state, view, bits);
        }
        if (!units->disp.segment) {
            return IROHA_ERROR_NONE;
        }
        if ((state->mod == 1u && iroha_in_set((state->space - IROHA_SPACE_X86_LEGACY), UINT64_C(0x22)))) {
            iroha_byte_encoded(view, &units->disp);
            view->flags |= IROHA_OPERAND_SIGNED;
            return iroha_byte_bind_value(view, units->disp.value, iroha_byte_disp8_scale(state));
        }
        iroha_byte_encoded(view, &units->disp);
        view->flags |= IROHA_OPERAND_SIGNED;
        return iroha_byte_bind_value(view, units->disp.value, 1);
        case 3:
        view->base = iroha_byte_base(state);
        view->index = iroha_byte_index(state);
        if (view->index) {
            view->scale = iroha_byte_scale(state);
            if (!view->scale) {
                view->scale = 1;
            }
        }
        view->segment_reg = iroha_byte_memory_default_segment(state, iroha_reg_value(view->base));
        if (state->scaled_base && state->sib >> 6 && view->base && !view->index) {
            view->index = view->base;
            view->base  = 0;
            view->scale = 1u << (state->sib >> 6);
        }
        if (!units->disp.segment) {
            return IROHA_ERROR_NONE;
        }
        if ((state->mod == 1u && iroha_in_set((state->space - IROHA_SPACE_X86_LEGACY), UINT64_C(0x22)))) {
            iroha_byte_encoded(view, &units->disp);
            view->flags |= IROHA_OPERAND_SIGNED;
            return iroha_byte_bind_value(view, units->disp.value, iroha_byte_disp8_scale(state));
        }
        iroha_byte_encoded(view, &units->disp);
        view->flags |= IROHA_OPERAND_SIGNED;
        return iroha_byte_bind_value(view, units->disp.value, 1);
        case 9:
        view->segment_reg = iroha_byte_memory_segment(state, iroha_reg_value(view->base), operand->kind);
        if (!units->disp.segment) {
            return IROHA_ERROR_NONE;
        }
        iroha_byte_encoded(view, &units->disp);
        return iroha_byte_bind_value(view, units->disp.value, 1);
        default:
            return IROHA_ERROR_OPERAND;
        }
    }
    switch (operand->source) {
    case 1: {
        if (local->bank == 14u) {
            return iroha_byte_bind_register(reg, 1, iroha_byte_maps[0 + (state->bitness >> 5)], IROHA_ERROR_REGISTER);
        }
        if (local->bank == 18u) {
            return iroha_byte_bind_register(reg, 1, iroha_byte_maps[3 + (state->bitness >> 5)], IROHA_ERROR_REGISTER);
        }
        if (local->bank == 17u) {
            return iroha_byte_bind_register(reg, 1, iroha_byte_maps[0 + (state->operand_size >> 5)], IROHA_ERROR_REGISTER);
        }
        if (local->kind == 1u) {
            return iroha_byte_bind_value(view, 1u, 1);
        }
        if (local->kind == 5u) {
            iroha_byte_encoded(view, &units->immediate[0]);
            view->flags |= IROHA_OPERAND_SIGNED;
            return iroha_byte_bind_value(view, units->immediate[0].value, 1);
        }
        if (iroha_in_set(local->kind, UINT64_C(0x90))) {
            iroha_byte_encoded(view, &units->immediate[0]);
            return iroha_byte_bind_value(view, units->immediate[0].value, 1);
        }
        if (local->kind == 0u) {
            return iroha_byte_bind_register(reg, layout->file, local->register_number, IROHA_ERROR_REGISTER);
        }
        return IROHA_ERROR_OPERAND;
    }
    case 2: {
        if ((((local->bank == 9u && state->b4 == 0u) && state->ext_b == 0u) && (state->rm <= 3u))) {
            return iroha_byte_bind_register(reg, layout->file, state->rm, IROHA_ERROR_REGISTER);
        }
        if (local->bank == 9u) {
            return IROHA_ERROR_NONE;
        }
        if (((((local->special & 4u) && state->rm == 4u) && state->ext_b == 0u) && state->b4 == 0u)) {
            return IROHA_ERROR_REGISTER;
        }
        if (((((local->bank == 2u && state->rex == 0u) && state->rex2 == 0u) && (state->space - IROHA_SPACE_X86_LEGACY) == 0u) && (state->rm >= 4u))) {
            return iroha_byte_bind_register(reg, 20, state->rm, IROHA_ERROR_OPERAND);
        }
        if (local->count == 4u) {
            return iroha_byte_bind_register(reg, layout->file, (state->rm & 3u), IROHA_ERROR_REGISTER);
        }
        if ((iroha_in_set(state->bitness, UINT64_C(0x100010000)) || local->count == 8u)) {
            return iroha_byte_bind_register(reg, layout->file, state->rm, IROHA_ERROR_REGISTER);
        }
        if ((iroha_in_set((state->space - IROHA_SPACE_X86_LEGACY), UINT64_C(0x22)) && iroha_in_set(local->bank, UINT64_C(0x38)))) {
            return iroha_byte_bind_register(reg, layout->file, ((((state->x << 1) | state->ext_b) << 3) | state->rm), IROHA_ERROR_REGISTER);
        }
        if ((state->rex2 == 1u && iroha_in_set(local->bank, UINT64_C(0x38)))) {
            return iroha_byte_bind_register(reg, layout->file, ((state->ext_b << 3) | state->rm), IROHA_ERROR_REGISTER);
        }
        return iroha_byte_bind_register(reg, layout->file, ((((state->b4 << 1) | state->ext_b) << 3) | state->rm), IROHA_ERROR_REGISTER);
    }
    case 4: {
        iroha_byte_encoded(view, &units->immediate[units->first]);
        return iroha_byte_bind_value(view, units->immediate[units->first].value, 1);
    }
    case 5: {
        if ((((local->bank == 9u && state->r4 == 0u) && state->r == 0u) && (state->reg <= 3u))) {
            return iroha_byte_bind_register(reg, layout->file, state->reg, IROHA_ERROR_REGISTER);
        }
        if (local->bank == 9u) {
            return IROHA_ERROR_NONE;
        }
        if (((((local->bank == 2u && state->rex == 0u) && state->rex2 == 0u) && (state->space - IROHA_SPACE_X86_LEGACY) == 0u) && (state->reg >= 4u))) {
            return iroha_byte_bind_register(reg, 20, state->reg, IROHA_ERROR_OPERAND);
        }
        if (local->group == 2u) {
            return iroha_byte_bind_register(reg, layout->file, (state->reg & ~1u), IROHA_ERROR_REGISTER);
        }
        if (local->count == 4u) {
            return iroha_byte_bind_register(reg, layout->file, (state->reg & 3u), IROHA_ERROR_REGISTER);
        }
        if ((local->bank == 13u && state->nec_v55 == 1u)) {
            return iroha_byte_bind_register(reg, layout->file, state->reg, IROHA_ERROR_REGISTER);
        }
        if ((local->bank == 13u && state->modrm_reg_partial == 1u)) {
            return iroha_byte_bind_register(reg, layout->file, (state->reg & 3u), IROHA_ERROR_REGISTER);
        }
        if (((local->bank == 11u && state->lock == 1u) && state->altmovcr8 == 1u)) {
            return iroha_byte_bind_register(reg, layout->file, ((1u << 3) | state->reg), IROHA_ERROR_REGISTER);
        }
        if ((iroha_in_set(state->bitness, UINT64_C(0x100010000)) || local->count == 8u)) {
            return iroha_byte_bind_register(reg, layout->file, state->reg, IROHA_ERROR_REGISTER);
        }
        if ((state->rex2 == 1u && iroha_in_set(local->bank, UINT64_C(0x38)))) {
            return iroha_byte_bind_register(reg, layout->file, ((state->r << 3) | state->reg), IROHA_ERROR_REGISTER);
        }
        return iroha_byte_bind_register(reg, layout->file, ((((state->r4 << 1) | state->r) << 3) | state->reg), IROHA_ERROR_REGISTER);
    }
    case 6: {
        if ((((local->special & 4u) && (state->vvvv & 15u) == 4u) && state->v4 == 0u)) {
            return IROHA_ERROR_REGISTER;
        }
        if (local->kind == 6u) {
            return iroha_byte_bind_value(view, (15u - (state->vvvv & 15u)), 1);
        }
        if ((local->group == 4u && iroha_in_set(state->bitness, UINT64_C(0x100010000)))) {
            return iroha_byte_bind_register(reg, layout->file, (((state->vvvv & 15u) & 7u) & ~3u), IROHA_ERROR_REGISTER);
        }
        if (local->group == 4u) {
            return iroha_byte_bind_register(reg, layout->file, (((state->v4 << 4) | (state->vvvv & 15u)) & ~3u), IROHA_ERROR_REGISTER);
        }
        if ((iroha_in_set(state->bitness, UINT64_C(0x100010000)) || local->count == 8u)) {
            return iroha_byte_bind_register(reg, layout->file, ((state->vvvv & 15u) & 7u), IROHA_ERROR_REGISTER);
        }
        return iroha_byte_bind_register(reg, layout->file, ((state->v4 << 4) | (state->vvvv & 15u)), IROHA_ERROR_REGISTER);
    }
    case 7: {
        return iroha_byte_bind_register(reg, layout->file, state->aaa, IROHA_ERROR_REGISTER);
    }
    case 8: {
        if (((state->space - IROHA_SPACE_X86_LEGACY) == 6u && iroha_in_set(((state->opcode >> 0) & 7u), UINT64_C(0x15)))) {
            return iroha_byte_bind_register(reg, 20, iroha_byte_maps[6 + ((state->opcode >> 0) & 7u)], IROHA_ERROR_OPERAND);
        }
        if (((state->space - IROHA_SPACE_X86_LEGACY) == 6u && (((((state->opcode >> 0) & 7u)) >> 0) & 1u) == 1u)) {
            return iroha_byte_bind_register(reg, 5, iroha_byte_maps[14 + ((state->opcode >> 0) & 7u)], IROHA_ERROR_OPERAND);
        }
        if (((((local->bank == 2u && state->rex == 0u) && state->rex2 == 0u) && (state->space - IROHA_SPACE_X86_LEGACY) == 0u) && (((state->opcode >> 0) & 7u) >= 4u))) {
            return iroha_byte_bind_register(reg, 20, ((state->opcode >> 0) & 7u), IROHA_ERROR_OPERAND);
        }
        if ((iroha_in_set(state->bitness, UINT64_C(0x100010000)) || local->count == 8u)) {
            return iroha_byte_bind_register(reg, layout->file, ((state->opcode >> 0) & 7u), IROHA_ERROR_REGISTER);
        }
        return iroha_byte_bind_register(reg, layout->file, ((((state->b4 << 1) | state->ext_b) << 3) | ((state->opcode >> 0) & 7u)), IROHA_ERROR_REGISTER);
    }
    case 10: {
        iroha_byte_encoded(view, &units->immediate[units->first + 1]);
        return iroha_byte_bind_value(view, units->immediate[units->first + 1].value, 1);
    }
    case 11: {
        if (iroha_in_set(state->bitness, UINT64_C(0x100010000))) {
            iroha_byte_encoded(view, &units->immediate[units->first]);
            return iroha_byte_bind_register(reg, layout->file, ((units->immediate[units->first].value >> 4) & 7u), IROHA_ERROR_REGISTER);
        }
        iroha_byte_encoded(view, &units->immediate[units->first]);
        return iroha_byte_bind_register(reg, layout->file, ((units->immediate[units->first].value >> 4) & 15u), IROHA_ERROR_REGISTER);
    }
    case 12: {
        if (iroha_in_set(state->bitness, UINT64_C(0x100010000))) {
            return iroha_byte_bind_register(reg, layout->file, (state->drex_dest & 7u), IROHA_ERROR_REGISTER);
        }
        return iroha_byte_bind_register(reg, layout->file, state->drex_dest, IROHA_ERROR_REGISTER);
    }
    case 13: {
        iroha_byte_encoded(view, &units->immediate[units->first]);
        return iroha_byte_bind_value(view, (units->immediate[units->first].value & 15u), 1);
    }
    case 14: {
        return iroha_byte_bind_register(reg, layout->file, (state->reg ^ 1u), IROHA_ERROR_REGISTER);
    }
    default:
        return IROHA_ERROR_OPERAND;
    }
}

#define IROHA_BYTE_MVEX_SELECTOR 4u

typedef struct Iroha_Byte_Widths {
    unsigned index[5];
} Iroha_Byte_Widths;

static inline Iroha_Byte_Widths iroha_byte_widths_at(const Iroha_Byte_State *state,
                                                      unsigned stack_width) {
    return (Iroha_Byte_Widths){{
        0,
        state->operand_size >> 5,
        state->address_size >> 5,
        stack_width >> 5,
        state->mvex_sss,
    }};
}

typedef enum Iroha_Byte_Fill {
    IROHA_BYTE_FILL_NONE       = 0,
    IROHA_BYTE_FILL_RM_REG     = 1,
    IROHA_BYTE_FILL_REG_RM     = 2,
    IROHA_BYTE_FILL_RM_IMM     = 3,
    IROHA_BYTE_FILL_OPCODE_IMM = 4,
    IROHA_BYTE_FILL_RM         = 5,
    IROHA_BYTE_FILL_BRANCH     = 6,
    IROHA_BYTE_FILL_PUSH       = 7,
    IROHA_BYTE_FILL_POP        = 8,
    IROHA_BYTE_FILL_CALL       = 9,
    IROHA_BYTE_FILL_RETURN     = 10,
    IROHA_BYTE_FILL_VECTOR     = 11,
} Iroha_Byte_Fill;

static inline uint32_t iroha_byte_key(const Iroha_Byte_State *state) {
    uint32_t key = (state->mod == 3);
    key |= (state->reg & 7u) << 1;
    key |= (state->rm & 7u) << 4;
    key |= (state->pp & 3u) << 7;
    key |= (state->vl & 3u) << 9;
    key |= (state->nd & 1u) << 11;
    key |= (state->nf & 1u) << 12;
    key |= (state->rep & 7u) << 13;
    key |= (state->w & 1u) << 16;
    key |= (state->evex_b & 1u) << 17;
    key |= (uint32_t)state->v4 << 18;
    key |= (uint32_t)state->u << 19;
    key |= (uint32_t)state->z << 20;
    key |= (uint32_t)state->aaa << 21;
    key |= (uint32_t)(state->vvvv & 15u) << 24;
    key |= (uint32_t)state->r4 << 28;
    key |= (uint32_t)state->osz << 29;
    key |= (uint32_t)state->asz << 30;
    key |= (uint32_t)state->lock << 31;
    return key;
}

#define IROHA_BYTE_MODRM_KEY 127u
#define IROHA_BYTE_EMPTY IROHA_ERROR_UNALLOCATED
#define IROHA_BYTE_TIE IROHA_ERROR_UNALLOCATED
#define IROHA_BYTE_MISMATCH IROHA_ERROR_RESERVED

static Iroha_Error iroha_byte_diagnose(unsigned form, uint32_t delta, unsigned diagnosis) {
    uint64_t sources = 0;
    if ((delta && !(delta & ~268435470u)) || diagnosis == 1u) {
        sources |= IROHA_BIT(IROHA_SOURCE_X86_RELATION_OPERAND_REG);
    }
    if ((delta && !(delta & ~112u)) || diagnosis == 2u) {
        sources |= IROHA_BIT(IROHA_SOURCE_X86_RELATION_OPERAND_RM);
    }
    if ((delta && !(delta & ~251920384u)) || diagnosis == 3u) {
        sources |= IROHA_BIT(IROHA_SOURCE_X86_RELATION_OPERAND_VVVV);
    }
    if (!sources) {
        return IROHA_BYTE_MISMATCH;
    }
    Iroha_Instruction inst = {0};
    inst.form              = (uint16_t)form;
    unsigned count         = IrohaAccess(&inst).count;
    for (unsigned i = 0; i < count; ++i) {
        Iroha_Operand_Info operand = IrohaOperand(&inst, i, 0);
        if ((sources & IROHA_BIT(operand.source)) &&
            (UINT64_C(243456) & IROHA_BIT(operand.bank))) {
            return IROHA_ERROR_REGISTER;
        }
    }
    return IROHA_BYTE_MISMATCH;
}

#define IROHA_BYTE_CONTEXT_KEY 1610678272u

static inline Iroha_Error iroha_byte_mismatch(uint32_t difference) {
    if (difference & 384u) {
        return IROHA_ERROR_UNALLOCATED;
    }
    if (difference & 1073741824u) {
        return IROHA_ERROR_PREFIX;
    }
    if (difference & 2147483648u) {
        return IROHA_ERROR_LOCK;
    }
    if (difference & 536870912u) {
        return IROHA_ERROR_UNALLOCATED;
    }
    if (difference & 57344u) {
        return IROHA_ERROR_UNALLOCATED;
    }
    return IROHA_BYTE_MISMATCH;
}

static inline Iroha_Error iroha_byte_require(unsigned valid, Iroha_Error error) {
    if (valid) {
        return IROHA_ERROR_NONE;
    }
    return error;
}

static inline Iroha_Error iroha_byte_context_check(const Iroha_Context *ctx, unsigned arg) {
    switch (arg >> 2) {
    case 0:
        return iroha_byte_require(iroha_byte_policy_i86_aliases(ctx) == (arg & 3u), IROHA_ERROR_UNALLOCATED);
    case 1:
        return iroha_byte_require(iroha_byte_policy_amd_branch(ctx) == (arg & 3u), IROHA_ERROR_FEATURE);
    case 2:
        return iroha_byte_require(iroha_byte_policy_pentium_rep_loop(ctx) == (arg & 3u), IROHA_ERROR_FEATURE);
    case 3:
        return iroha_byte_require(iroha_byte_policy_ud0_short(ctx) == (arg & 3u), IROHA_ERROR_FEATURE);
    case 4:
        return iroha_byte_require((iroha_byte_feature(ctx, IROHA_FEATURE_X86_CET_SS, 1u) != 0) == (arg & 3u), IROHA_ERROR_FEATURE);
    case 5:
        return iroha_byte_require(iroha_byte_policy_opcode_0f_role(ctx) == (arg & 3u), IROHA_ERROR_UNALLOCATED);
    case 6:
        return iroha_byte_require(iroha_byte_policy_modrm_reg_partial(ctx) == (arg & 3u), IROHA_ERROR_UNALLOCATED);
    case 7:
        return iroha_byte_require((iroha_byte_feature(ctx, IROHA_FEATURE_X86_BHI_CTRL, 1u) != 0) == (arg & 3u), IROHA_ERROR_FEATURE);
    case 8:
        return iroha_byte_require(((iroha_byte_feature(ctx, IROHA_FEATURE_X86_USER_DOITM, 0u) != 0) || (iroha_byte_feature(ctx, IROHA_FEATURE_X86_SUP_DOITM, 0u) != 0)) == (arg & 3u), IROHA_ERROR_FEATURE);
    case 9:
        return iroha_byte_require(((iroha_byte_feature(ctx, IROHA_FEATURE_X86_3DNOWEXT, 1u) == 1u) || (iroha_byte_feature(ctx, IROHA_FEATURE_X86_K6_3DNOW_UNDOCUMENTED, 0u) == 1u)), IROHA_ERROR_FEATURE);
    case 10:
        return iroha_byte_require(iroha_byte_policy_sev_es_guest(ctx) == (arg & 3u), IROHA_ERROR_MODE);
    case 11:
        return iroha_byte_require(iroha_byte_policy_cyrix_emmi_map(ctx) == (arg & 3u), IROHA_ERROR_FEATURE);
    case 12:
        return iroha_byte_require((iroha_byte_feature(ctx, IROHA_FEATURE_X86_IA64, 0u) != 0) == (arg & 3u), IROHA_ERROR_FEATURE);
    }
    return IROHA_ERROR_INVALID;
}

static inline Iroha_Error iroha_byte_combined_check(const Iroha_Context *ctx,
                                                    const Iroha_Byte_State *state, unsigned arg) {
    switch (arg) {
    case 0:
        return iroha_byte_require((((state->bitness != 64u) || state->w == 0u) || iroha_byte_policy_amd_branch(ctx) == 0u), IROHA_ERROR_RESERVED);
    case 1:
        return iroha_byte_require(((((iroha_byte_feature(ctx, IROHA_FEATURE_X86_CET_SS, 1u) != 0) != 1u) || (!state->has_modrm || (state->reg != 1u))) || (state->w != 0u)), IROHA_ERROR_RESERVED);
    case 2:
        return iroha_byte_require(((((iroha_byte_feature(ctx, IROHA_FEATURE_X86_CET_SS, 1u) != 0) != 1u) || (!state->has_modrm || (state->reg != 1u))) || (state->w != 1u)), IROHA_ERROR_RESERVED);
    case 3:
        return iroha_byte_require(((((iroha_byte_feature(ctx, IROHA_FEATURE_X86_USER_DOITM, 0u) != 0) || (iroha_byte_feature(ctx, IROHA_FEATURE_X86_SUP_DOITM, 0u) != 0)) != 1u) || (!state->has_modrm || (state->reg != 6u))), IROHA_ERROR_RESERVED);
    case 4:
        return iroha_byte_require((((((iroha_byte_feature(ctx, IROHA_FEATURE_X86_USER_DOITM, 0u) != 0) || (iroha_byte_feature(ctx, IROHA_FEATURE_X86_SUP_DOITM, 0u) != 0)) != 1u) || (!state->has_modrm || (state->reg != 7u))) || (!state->has_modrm || (state->rm != 4u))), IROHA_ERROR_RESERVED);
    case 5:
        return iroha_byte_require((((((iroha_byte_feature(ctx, IROHA_FEATURE_X86_BHI_CTRL, 1u) != 0) != 1u) || (!state->has_modrm || (state->reg != 7u))) || (!state->has_modrm || (state->rm != 0u))) || (state->w != 1u)), IROHA_ERROR_RESERVED);
    case 6:
        return iroha_byte_require((((!state->has_modrm || (state->reg != 7u)) || (!state->has_modrm || (state->rm != 2u))) || (iroha_byte_feature(ctx, IROHA_FEATURE_X86_IBT, 1u) != 1u)), IROHA_ERROR_RESERVED);
    case 7:
        return iroha_byte_require((((!state->has_modrm || (state->reg != 7u)) || (!state->has_modrm || (state->rm != 3u))) || (iroha_byte_feature(ctx, IROHA_FEATURE_X86_IBT, 1u) != 1u)), IROHA_ERROR_RESERVED);
    case 8:
        return iroha_byte_require(((((state->bitness != 64u) || (!state->has_modrm || (state->mod != 0u))) || (!state->has_modrm || (state->rm != 5u))) || (iroha_byte_feature(ctx, IROHA_FEATURE_X86_ICACHE_PREFETCH, 1u) != 1u)), IROHA_ERROR_RESERVED);
    case 9:
        return iroha_byte_require(((!state->has_modrm || (state->reg != 0u)) || (iroha_byte_feature(ctx, IROHA_FEATURE_X86_CLDEMOTE, 1u) != 1u)), IROHA_ERROR_RESERVED);
    case 10:
        return iroha_byte_require(((state->bitness != 64u) || state->w == 0u), IROHA_ERROR_RESERVED);
    case 11:
        return iroha_byte_require(((state->rep != 2u) || (iroha_byte_feature(ctx, IROHA_FEATURE_X86_BMI1, 1u) != 1u)), IROHA_ERROR_RESERVED);
    case 12:
        return iroha_byte_require(((state->rep != 2u) || (iroha_byte_feature(ctx, IROHA_FEATURE_X86_LZCNT, 1u) != 1u)), IROHA_ERROR_RESERVED);
    case 13:
        return iroha_byte_require((iroha_byte_policy_modrm_reg_partial(ctx) == 1u && (!state->has_modrm || (state->reg != 0u))), IROHA_ERROR_RESERVED);
    case 14:
        return iroha_byte_require(((state->osz == 0u || state->w == 0u) || iroha_byte_feature(ctx, IROHA_FEATURE_X86_MOVBE_REJECTS_66_W, 0u) == 0u), IROHA_ERROR_RESERVED);
    case 15:
        return iroha_byte_require(((state->lock == 0u || iroha_byte_feature(ctx, IROHA_FEATURE_X86_ALTMOVCR8, 0u) == 0u) || (!state->has_modrm || (state->reg != 0u))), IROHA_ERROR_RESERVED);
    case 16:
        return iroha_byte_require(((state->bitness != 64u) || state->r4 == 0u), IROHA_ERROR_RESERVED);
    case 17:
        return iroha_byte_require((iroha_byte_policy_cyrix_emmi_map(ctx) == 0u || state->bitness == 64u), IROHA_ERROR_RESERVED);
    case 18:
        return iroha_byte_require((state->vl == 0u || iroha_byte_feature(ctx, IROHA_FEATURE_X86_VCVT_TO_GPR_REJECTS_L, 0u) == 0u), IROHA_ERROR_RESERVED);
    case 19:
        return iroha_byte_require(((state->bitness != 64u) || ((state->vvvv & 15u) < 8u)), IROHA_ERROR_RESERVED);
    case 20:
        return iroha_byte_require(((state->rep == 0u || iroha_byte_feature(ctx, IROHA_FEATURE_X86_SEV_ES, 0u) == 0u) || iroha_byte_policy_sev_es_guest(ctx) == 0u), IROHA_ERROR_RESERVED);
    case 21:
        return iroha_byte_require(((state->bitness == 16u && state->osz == 1u) || (state->bitness == 32u && state->osz == 0u)), IROHA_ERROR_RESERVED);
    case 22:
        return iroha_byte_require((iroha_byte_feature(ctx, IROHA_FEATURE_X86_FPU_387_OPS, 1u) == 0u || (!state->has_modrm || (state->rm != 1u))), IROHA_ERROR_RESERVED);
    }
    return IROHA_ERROR_INVALID;
}

static inline Iroha_Error iroha_byte_check(const Iroha_Context *ctx, const Iroha_Byte_State *state,
                                           unsigned check, Iroha_Opcode_Candidate candidate) {
    unsigned gate = iroha_byte_guards[check];
    if (gate < 32768u) {
        return iroha_byte_require(iroha_byte_gate(ctx, gate), IROHA_ERROR_FEATURE);
    }
    unsigned arg = (uint8_t)gate;
    switch ((gate >> 8) & 31u) {
    case 0:
        return iroha_byte_require((arg >> (state->bitness >> 4)) & 1u, IROHA_ERROR_MODE);
    case 1:
        return iroha_byte_require((arg >> (iroha_byte_operand_size(ctx, state) >> 4)) & 1u, IROHA_ERROR_RESERVED);
    case 2:
        return iroha_byte_require((arg >> (iroha_byte_candidate_address(state, candidate.form, candidate.encoding) >> 4)) & 1u, IROHA_ERROR_MODE);
    case 3:
        return iroha_byte_require(state->rex2 == arg, IROHA_ERROR_PREFIX);
    case 4:
        return iroha_byte_require(state->ext_b == arg, IROHA_ERROR_RESERVED);
    case 5:
        return iroha_byte_require(state->b4 == arg, IROHA_ERROR_RESERVED);
    case 6:
        return iroha_byte_require((arg >> state->rep) & 1u, IROHA_ERROR_UNALLOCATED);
    case 7:
        return iroha_byte_require((arg >> ((state->opcode >> 0) & 7u)) & 1u, IROHA_ERROR_RESERVED);
    case 8:
        return iroha_byte_require(state->scc == arg, IROHA_ERROR_RESERVED);
    case 9:
        return iroha_byte_require(!state->has_modrm || ((arg >> state->reg) & 1u), IROHA_ERROR_RESERVED);
    case 10:
        return iroha_byte_require(state->r == arg, IROHA_ERROR_RESERVED);
    case 11:
        return iroha_byte_require(!state->has_modrm || ((arg >> state->rm) & 1u), IROHA_ERROR_RESERVED);
    case 12:
        return iroha_byte_require((state->vvvv & 15u) < arg, IROHA_ERROR_RESERVED);
    case 13:
        return iroha_byte_require(state->x == arg, IROHA_ERROR_RESERVED);
    case 14:
        return iroha_byte_require(!state->has_modrm || ((arg >> state->mod) & 1u), IROHA_ERROR_RESERVED);
    case 15:
        return iroha_byte_require((arg >> state->mvex_sss) & 1u, IROHA_ERROR_RESERVED);
    case 16:
        return iroha_byte_require(state->mvex_eh == arg, IROHA_ERROR_RESERVED);
    case 17:
        return iroha_byte_require((arg >> state->aaa) & 1u, IROHA_ERROR_RESERVED);
    case 18:
        return iroha_byte_require(state->oc0 == arg, IROHA_ERROR_RESERVED);
    case 19:
        return iroha_byte_require(state->ice286 == arg, IROHA_ERROR_PREFIX);
    case 20:
        return iroha_byte_require(state->emulation8080 == arg, IROHA_ERROR_MODE);
    case 30:
        return iroha_byte_context_check(ctx, arg);
    case 31:
        return iroha_byte_combined_check(ctx, state, arg);
    }
    return IROHA_ERROR_INVALID;
}

static inline Iroha_Error iroha_byte_escape_valid(const Iroha_Byte_State *state) {
    if ((state->map >= 16u)) {
        return IROHA_ERROR_UNALLOCATED;
    }
    if ((((state->space - IROHA_SPACE_X86_LEGACY) == 5u) && (state->u == 1u))) {
        return IROHA_ERROR_RESERVED;
    }
    return IROHA_ERROR_NONE;
}

static inline Iroha_Error iroha_byte_opcode_valid(const Iroha_Context *ctx, const Iroha_Byte_State *state) {
    if (((state->rex2 == 1u) && (iroha_byte_feature(ctx, IROHA_FEATURE_X86_APX_F, 1u) == 0u))) {
        return IROHA_ERROR_FEATURE;
    }
    if (((state->rex == 1u) && (state->rex2 == 1u))) {
        return IROHA_ERROR_REX_PREFIX;
    }
    if (((state->rex2 == 1u) && ((((state->map == 0u) && iroha_in_set((((state->opcode) >> 4) & 15u), UINT64_C(0x4490))) && (state->opcode != 161u)) || ((state->map == 1u) && iroha_in_set((((state->opcode) >> 4) & 15u), UINT64_C(0x108)))))) {
        return IROHA_ERROR_UNALLOCATED;
    }
    if ((((state->space - IROHA_SPACE_X86_LEGACY) == 1u) && ((iroha_byte_feature(ctx, IROHA_FEATURE_X86_EVEX, 1u) == 0u) || (iroha_byte_feature(ctx, IROHA_FEATURE_X86_KNC, 0u) == 1u)))) {
        return IROHA_ERROR_FEATURE;
    }
    if ((((state->space - IROHA_SPACE_X86_LEGACY) == 2u) && (iroha_byte_feature(ctx, IROHA_FEATURE_X86_VEX, 1u) == 0u))) {
        return IROHA_ERROR_FEATURE;
    }
    if ((((((state->space - IROHA_SPACE_X86_LEGACY) == 3u) && (iroha_byte_feature(ctx, IROHA_FEATURE_X86_XOP, 1u) == 0u)) && (iroha_byte_feature(ctx, IROHA_FEATURE_X86_LWP, 1u) == 0u)) && (iroha_byte_feature(ctx, IROHA_FEATURE_X86_TBM, 1u) == 0u))) {
        return IROHA_ERROR_FEATURE;
    }
    if ((((state->space - IROHA_SPACE_X86_LEGACY) == 7u) && (state->rex == 1u))) {
        return IROHA_ERROR_REX_PREFIX;
    }
    if ((iroha_in_set((state->space - IROHA_SPACE_X86_LEGACY), UINT64_C(0x2e)) && (state->osz == 1u))) {
        return IROHA_ERROR_LEGACY_PREFIX;
    }
    if ((iroha_in_set((state->space - IROHA_SPACE_X86_LEGACY), UINT64_C(0x2e)) && ((((state->rep) >> 1) & 3u) == 1u))) {
        return IROHA_ERROR_LEGACY_PREFIX;
    }
    if ((iroha_in_set((state->space - IROHA_SPACE_X86_LEGACY), UINT64_C(0x2e)) && (state->lock == 1u))) {
        return IROHA_ERROR_LOCK;
    }
    if ((iroha_in_set((state->space - IROHA_SPACE_X86_LEGACY), UINT64_C(0x2e)) && (state->rex == 1u))) {
        return IROHA_ERROR_REX_PREFIX;
    }
    if ((((((state->space - IROHA_SPACE_X86_LEGACY) == 1u) && (state->map != 4u)) && (state->z == 1u)) && (state->aaa == 0u))) {
        return IROHA_ERROR_EVEX_Z;
    }
    if (((((state->space - IROHA_SPACE_X86_LEGACY) == 1u) && (state->v4 == 1u)) && iroha_in_set(state->bitness, UINT64_C(0x100010000)))) {
        return IROHA_ERROR_EVEX_V;
    }
    if (((((state->space - IROHA_SPACE_X86_LEGACY) == 1u) && (state->b4 == 1u)) && iroha_in_set(state->bitness, UINT64_C(0x100010000)))) {
        return IROHA_ERROR_RESERVED;
    }
    return IROHA_ERROR_NONE;
}

static inline Iroha_Error iroha_byte_modrm_valid(const Iroha_Context *ctx, const Iroha_Byte_State *state) {
    if (((((state->space - IROHA_SPACE_X86_LEGACY) == 1u) && (iroha_byte_feature(ctx, IROHA_FEATURE_X86_APX_F, 1u) == 0u)) && ((state->b4 == 1u) || (state->x4 == 1u)))) {
        return IROHA_ERROR_RESERVED;
    }
    if (((((state->space - IROHA_SPACE_X86_LEGACY) == 1u) && (state->x4 == 1u)) && iroha_in_set(state->bitness, UINT64_C(0x100010000)))) {
        return IROHA_ERROR_RESERVED;
    }
    if (((((state->space - IROHA_SPACE_X86_LEGACY) == 1u) && (state->vl == 3u)) && (state->mod != 3u))) {
        return IROHA_ERROR_EVEX_LL;
    }
    if ((((((state->space - IROHA_SPACE_X86_LEGACY) == 1u) && (state->vl == 3u)) && (state->mod == 3u)) && (state->evex_b == 0u))) {
        return IROHA_ERROR_EVEX_LL;
    }
    return IROHA_ERROR_NONE;
}

static unsigned iroha_byte_constraint(const Iroha_Byte_State *state, unsigned form,
                                      unsigned source);

static inline unsigned iroha_byte_distinct_value(const Iroha_Byte_State *state, unsigned form,
                                                 unsigned mask) {
    if (mask & 1u) {
        return iroha_reg_number(iroha_byte_index(state));
    }
    return iroha_byte_constraint(state, form, iroha_first_bit(mask));
}

static int iroha_byte_conflict(const Iroha_Byte_State *state, unsigned form, unsigned mask) {
    unsigned a = iroha_byte_distinct_value(state, form, mask);
    mask &= mask - 1;
    unsigned b = iroha_byte_distinct_value(state, form, mask);
    mask &= mask - 1;
    if (a == b || !mask) {
        return a == b;
    }
    unsigned c = iroha_byte_distinct_value(state, form, mask);
    return a == c || b == c;
}

static Iroha_Error iroha_byte_validate_registers(const Iroha_Byte_State *state, unsigned form);

static inline Iroha_Error iroha_byte_validate(const Iroha_Context *ctx, Iroha_Byte_State *state,
                                              Iroha_Match *match) {
    if (((state->lock == 1u) && (iroha_byte_feature(ctx, IROHA_FEATURE_X86_I386, 1u) == 1u)) && !(state->rule & 128u)) {
        return IROHA_ERROR_LOCK;
    }
    if (((state->payload == 1u) && ((((state->aaa) >> 0) & 3u) != 0u))) {
        return IROHA_ERROR_RESERVED;
    }
    if (!(state->rule & 64u)) {
        return iroha_byte_validate_registers(state, match->form);
    }
    unsigned layout = iroha_header_layout[iroha_header(match->form)];
    unsigned map    = iroha_map_lists[iroha_map_lists_starts[layout] + match->encoding];
    unsigned list   = iroha_map_checks[map];
    unsigned end    = iroha_checks_starts[list + 1];
    for (unsigned i = iroha_checks_starts[list]; i < end; ++i) {
        unsigned rule  = iroha_checks[i];
        unsigned group = rule - IROHA_REJECT_X86_GATHER_VEX;
        if (group < 6u) {
            if (iroha_byte_conflict(state, match->form, iroha_byte_distinct[group])) {
                return IROHA_ERROR_SAME_REGISTER;
            }
            continue;
        }
        switch (rule) {
        case IROHA_REJECT_X86_KNC_EXPONENT_RESERVED:
            if (state->imm8_high == 1u) {
                return IROHA_ERROR_RESERVED;
            }
            break;
        case IROHA_REJECT_X86_EVEX_GPR_R4_WITHOUT_APX:
            if (((state->r4 == 1u) && (iroha_byte_feature(ctx, IROHA_FEATURE_X86_APX_F, 1u) == 0u))) {
                return IROHA_ERROR_REGISTER;
            }
            break;
        case IROHA_REJECT_X86_CONTROL_R4:
            if (state->r4 == 1u) {
                return IROHA_ERROR_REGISTER;
            }
            break;
        case IROHA_REJECT_X86_GATHER_MASK:
            if (state->aaa == 0u) {
                return IROHA_ERROR_REGISTER;
            }
            break;
        case IROHA_REJECT_X86_UNDEFINED_SEGMENT:
            if ((((state->reg >= 6u) && (iroha_byte_policy_modrm_reg_partial(ctx) == 0u)) && (iroha_byte_feature(ctx, IROHA_FEATURE_X86_NEC_V55, 0u) == 0u))) {
                return IROHA_ERROR_REGISTER;
            }
            break;
        case IROHA_REJECT_X86_ABSENT_FS_GS:
            if ((((((state->reg) >> 1) & 3u) == 2u) && ((iroha_byte_feature(ctx, IROHA_FEATURE_X86_NEC_V55, 0u) == 1u) || ((iroha_byte_feature(ctx, IROHA_FEATURE_X86_I386, 1u) == 0u) && (iroha_byte_policy_modrm_reg_partial(ctx) == 0u))))) {
                return IROHA_ERROR_REGISTER;
            }
            break;
        case IROHA_REJECT_X86_CS_DESTINATION:
            if (((state->reg == 1u) && (iroha_byte_policy_modrm_reg_partial(ctx) == 0u))) {
                return IROHA_ERROR_REGISTER;
            }
            break;
        case IROHA_REJECT_X86_ABSENT_CR4:
            if (((state->reg == 4u) && (iroha_byte_feature(ctx, IROHA_FEATURE_X86_CR4_REGISTER, 1u) == 0u))) {
                return IROHA_ERROR_REGISTER;
            }
            break;
        case IROHA_REJECT_X86_CR1:
            if (state->reg == 1u) {
                return IROHA_ERROR_REGISTER;
            }
            break;
        case IROHA_REJECT_X86_CR5_7:
            if ((state->reg >= 5u)) {
                return IROHA_ERROR_REGISTER;
            }
            break;
        case IROHA_REJECT_X86_CR9_15:
            if ((state->reg >= 1u)) {
                return IROHA_ERROR_REGISTER;
            }
            break;
        case IROHA_REJECT_X86_DR8_15:
            if (state->r == 1u) {
                return IROHA_ERROR_REGISTER;
            }
            break;
        case IROHA_REJECT_X86_TEST_REGISTER_MEMORY:
            if (((state->mod != 3u) && (iroha_byte_feature(ctx, IROHA_FEATURE_X86_TEST_REGISTER_MOD_ALIAS, 0u) == 0u))) {
                return IROHA_ERROR_REGISTER;
            }
            break;
        default:
            return IROHA_ERROR_INVALID;
        }
    }
    return iroha_byte_validate_registers(state, match->form);
}

#define IROHA_BYTE_VL_SHIFT 9u
#define IROHA_BYTE_VL_MASK 3u

static unsigned iroha_byte_field_shift(unsigned symbol, unsigned width) {
    uint64_t mask = iroha_low_mask(width);
#define IROHA_BYTE_FIELD(id, bits, shift) case id: if (mask == (bits)) { return (shift); } break
    switch (symbol) {
    IROHA_BYTE_FIELD(83, 1u, 31);
    IROHA_BYTE_FIELD(84, 7u, 13);
    IROHA_BYTE_FIELD(96, 7u, 4);
    IROHA_BYTE_FIELD(154, 1u, 16);
    IROHA_BYTE_FIELD(175, 3u, 7);
    IROHA_BYTE_FIELD(176, 1u, 12);
    IROHA_BYTE_FIELD(184, 7u, 1);
    IROHA_BYTE_FIELD(187, 1u, 11);
    IROHA_BYTE_FIELD(230, 1u, 17);
    IROHA_BYTE_FIELD(236, 7u, 21);
    IROHA_BYTE_FIELD(966, 1u, 20);
    IROHA_BYTE_FIELD(1998, 1u, 19);
    IROHA_BYTE_FIELD(2057, 3u, 9);
    }
#undef IROHA_BYTE_FIELD
    return 32;
}

#define IROHA_BYTE_BARE_FIRST 1u

int iroha_byte_presets(Iroha_Byte_State *state, unsigned desc,
                              unsigned *sizes, unsigned *addresses) {
    unsigned plan  = iroha_byte_plan(desc);
    unsigned group = iroha_byte_plan_group[plan];
    unsigned width = iroha_preset_width[group];
    *sizes        &= iroha_preset_sizes[width];
    *addresses    &= iroha_preset_addresses[width];
    if (!*sizes || !*addresses || !(state->bitness & iroha_preset_modes[width])) {
        return 0;
    }

    uint32_t mask  = iroha_byte_pattern_mask[iroha_byte_plan_mask[plan]];
    uint32_t value = iroha_byte_expected(desc);
    state->aaa      = ((state->aaa & ~(mask >> 21)) | (value >> 21)) & 7u;
    state->evex_b   = ((state->evex_b & ~(mask >> 17)) | (value >> 17)) & 1u;
    if (mask & 1u) {
        state->mod = 3u * ((value >> 0) & 1u);
    }
    state->nd       = ((state->nd & ~(mask >> 11)) | (value >> 11)) & 1u;
    state->nf       = ((state->nf & ~(mask >> 12)) | (value >> 12)) & 1u;
    state->pp       = ((state->pp & ~(mask >> 7)) | (value >> 7)) & 3u;
    state->r4       = ((state->r4 & ~(mask >> 28)) | (value >> 28)) & 1u;
    state->reg      = ((state->reg & ~(mask >> 1)) | (value >> 1)) & 7u;
    state->rm       = ((state->rm & ~(mask >> 4)) | (value >> 4)) & 7u;
    state->u        = ((state->u & ~(mask >> 19)) | (value >> 19)) & 1u;
    state->v4       = ((state->v4 & ~(mask >> 18)) | (value >> 18)) & 1u;
    state->vl       = ((state->vl & ~(mask >> 9)) | (value >> 9)) & 3u;
    state->vvvv     = ((state->vvvv & ~(mask >> 24)) | (value >> 24)) & 15u;
    state->w        = ((state->w & ~(mask >> 16)) | (value >> 16)) & 1u;
    state->z        = ((state->z & ~(mask >> 20)) | (value >> 20)) & 1u;
    state->asz      = ((state->asz & ~(mask >> 30)) | (value >> 30)) & 1u;
    state->lock     = ((state->lock & ~(mask >> 31)) | (value >> 31)) & 1u;
    state->osz      = ((state->osz & ~(mask >> 29)) | (value >> 29)) & 1u;
    state->rep      = ((state->rep & ~(mask >> 13)) | (value >> 13)) & 7u;

    unsigned range = iroha_preset_range[group];
    unsigned end   = iroha_preset_updates_starts[range + 1];
    for (unsigned i = iroha_preset_updates_starts[range]; i < end; ++i) {
        const Iroha_Byte_Update *update = iroha_byte_updates + iroha_preset_updates[i];
        if (!(state->bitness & update->modes)) {
            continue;
        }

        unsigned *field = (unsigned *)((unsigned char *)state + update->offset);
        if (update->mask) {
            *field = (*field & ~update->mask) | update->value;
        } else if (*field < update->value) {
            *field = update->value;
        }
    }
    return 1;
}

static inline void iroha_byte_rex(Iroha_Byte_State *state, unsigned last) {
    state->ext_b          = last & 1u;
    state->r              = (last >> 2) & 1u;
    state->w              = (last >> 3) & 1u;
    state->x              = (last >> 1) & 1u;
    state->rex            = 1;
}

static Iroha_Error iroha_byte_prefixes(const Iroha_Context *ctx, Iroha_Byte_State *state,
                                       Iroha_Byte_Cursor *cursor) {
    if (cursor->end && state->bitness == 16 && (state->emulation8080 == 1u)) {
        state->space = IROHA_SPACE_X86_NEC8080;
        return IROHA_ERROR_NONE;
    }

    unsigned last   = 0;
    unsigned strong = 0;
    unsigned pos    = 0;
    for (; pos < cursor->end; ++pos) {
        unsigned byte   = cursor->text[pos];
        unsigned prefix = iroha_byte_prefix[byte];
        if (!prefix) {
            break;
        }
        if (prefix == 1) {
            if (!(state->bitness == 64)) {
                break;
            }
            last = byte;
            continue;
        }
        unsigned value = prefix >> 4;
        switch (prefix & 15u) {
        case 2:
            if (((state->emulation8080 == 0u) && (iroha_byte_policy_prefixes_66_f0_only(ctx) == 0u))) {
                if (!strong || !(state->bitness == 64)) {
                    state->segment_reg    = iroha_byte_segment_reg[value];
                    state->segment        = value;
                    state->prefix_3e     |= byte == 62;
                }
                last = 0;
                continue;
            }
            break;
        case 3:
            if (iroha_byte_feature(ctx, IROHA_FEATURE_X86_NEC_V55, 0u) == 1u) {
                state->ds2_prefix    |= byte == 99;
                state->ds3_prefix    |= byte == 214;
                last = 0;
                continue;
            }
            break;
        case 4:
            if (((iroha_byte_feature(ctx, IROHA_FEATURE_X86_I386, 1u) == 1u) && (iroha_byte_policy_prefixes_66_f0_only(ctx) == 0u))) {
                strong                = 1;
                state->segment_reg    = iroha_byte_segment_reg[value];
                state->segment        = value;
                last = 0;
                continue;
            }
            if (((iroha_byte_feature(ctx, IROHA_FEATURE_X86_NEC_V20, 0u) == 1u) && (state->emulation8080 == 0u))) {
                state->rep            = value;
                last = 0;
                continue;
            }
            break;
        case 5:
            if (iroha_byte_feature(ctx, IROHA_FEATURE_X86_I386, 1u) == 1u) {
                if (state->osz && iroha_byte_policy_prefixes_66_f0_only(ctx)) {
                    return IROHA_ERROR_PREFIX;
                }
                state->osz            = 1;
                last = 0;
                continue;
            }
            break;
        case 6:
            if (((iroha_byte_feature(ctx, IROHA_FEATURE_X86_I386, 1u) == 1u) && (iroha_byte_policy_prefixes_66_f0_only(ctx) == 0u))) {
                state->asz            = 1;
                last = 0;
                continue;
            }
            break;
        case 7:
            if (state->emulation8080 == 0u) {
                if (state->lock && iroha_byte_policy_prefixes_66_f0_only(ctx)) {
                    return IROHA_ERROR_PREFIX;
                }
                state->lock           = 1;
                last = 0;
                continue;
            }
            break;
        case 8:
            if (iroha_byte_policy_i86_aliases(ctx) == 1u) {
                state->lock           = 1;
                last = 0;
                continue;
            }
            if (iroha_byte_feature(ctx, IROHA_FEATURE_X86_LOADALL286, 0u) == 1u) {
                state->ice286         = 1;
                last = 0;
                continue;
            }
            if (iroha_byte_feature(ctx, IROHA_FEATURE_X86_NEC_V55, 0u) == 1u) {
                state->iram_prefix    = 1;
                last = 0;
                continue;
            }
            break;
        case 9:
            if (((state->emulation8080 == 0u) && (iroha_byte_policy_prefixes_66_f0_only(ctx) == 0u))) {
                if (!state->rep || !iroha_byte_policy_first_rep_prefix(ctx)) {
                    state->rep            = value;
                }
                last = 0;
                continue;
            }
            break;
        }
        break;
    }
    if (pos == cursor->end) {
        return iroha_byte_short(cursor);
    }
    unsigned legacy = pos - (last != 0);
    if (legacy) {
        if (legacy > UINT8_MAX && cursor->info) {
            return IROHA_ERROR_CAPACITY;
        }
        iroha_byte_take(cursor, IROHA_SEGMENT_PREFIX, legacy);
    }
    if (last) {
        iroha_byte_rex(state, last);
        iroha_byte_take(cursor, IROHA_SEGMENT_REX, 1);
    }
    return IROHA_ERROR_NONE;
}

static Iroha_Error iroha_byte_escape(const Iroha_Context *ctx, Iroha_Byte_State *state,
                                     Iroha_Byte_Cursor *cursor) {
    const uint8_t *text = cursor->text + cursor->pos;
    unsigned       left = cursor->end - cursor->pos;
    switch (text[0]) {
    case 15:
        if (state->space == IROHA_SPACE_X86_LEGACY &&
            left >= 2 &&
            text[1] == 56 &&
            (((iroha_byte_policy_opcode_0f_role(ctx) == 0u) && (iroha_byte_feature(ctx, IROHA_FEATURE_X86_CYRIX_SMINT, 0u) == 0u)))) {
            state->map            = 2;
            iroha_byte_take(cursor, IROHA_SEGMENT_ESCAPE, 2);
            return IROHA_ERROR_NONE;
        }
        if (state->space == IROHA_SPACE_X86_LEGACY &&
            left >= 2 &&
            text[1] == 58 &&
            ((((iroha_byte_policy_opcode_0f_role(ctx) == 0u) && (iroha_byte_feature(ctx, IROHA_FEATURE_X86_GEODE_DMM, 0u) == 0u)) && (iroha_byte_feature(ctx, IROHA_FEATURE_X86_MEDIAGX, 0u) == 0u)))) {
            state->map            = 3;
            iroha_byte_take(cursor, IROHA_SEGMENT_ESCAPE, 2);
            return IROHA_ERROR_NONE;
        }
        if (state->space == IROHA_SPACE_X86_LEGACY &&
            left >= 2 &&
            text[1] == 15 &&
            (((iroha_byte_policy_opcode_0f_role(ctx) == 0u) && (iroha_byte_feature(ctx, IROHA_FEATURE_X86_UDBG, 0u) == 0u)))) {
            state->space          = IROHA_SPACE_X86_3DNOW;
            state->opcode_last    = 1;
            iroha_byte_take(cursor, IROHA_SEGMENT_ESCAPE, 2);
            return IROHA_ERROR_NONE;
        }
        if (state->space == IROHA_SPACE_X86_LEGACY &&
            left >= 2 &&
            text[1] == 36 &&
            (((iroha_byte_policy_opcode_0f_role(ctx) == 0u) && (iroha_byte_feature(ctx, IROHA_FEATURE_X86_SSE5, 0u) == 1u)))) {
            state->space          = IROHA_SPACE_X86_DREX;
            state->map            = 4;
            iroha_byte_take(cursor, IROHA_SEGMENT_ESCAPE, 2);
            return IROHA_ERROR_NONE;
        }
        if (state->space == IROHA_SPACE_X86_LEGACY &&
            left >= 2 &&
            text[1] == 37 &&
            (((iroha_byte_policy_opcode_0f_role(ctx) == 0u) && (iroha_byte_feature(ctx, IROHA_FEATURE_X86_SSE5, 0u) == 1u)))) {
            state->space          = IROHA_SPACE_X86_DREX;
            state->map            = 5;
            iroha_byte_take(cursor, IROHA_SEGMENT_ESCAPE, 2);
            return IROHA_ERROR_NONE;
        }
        if (state->space == IROHA_SPACE_X86_LEGACY &&
            left >= 2 &&
            text[1] == 122 &&
            (((iroha_byte_policy_opcode_0f_role(ctx) == 0u) && (iroha_byte_feature(ctx, IROHA_FEATURE_X86_SSE5, 0u) == 1u)))) {
            state->map            = 12;
            iroha_byte_take(cursor, IROHA_SEGMENT_ESCAPE, 2);
            return IROHA_ERROR_NONE;
        }
        if (state->space == IROHA_SPACE_X86_LEGACY &&
            left >= 2 &&
            text[1] == 123 &&
            (((iroha_byte_policy_opcode_0f_role(ctx) == 0u) && (iroha_byte_feature(ctx, IROHA_FEATURE_X86_SSE5, 0u) == 1u)))) {
            state->map            = 13;
            iroha_byte_take(cursor, IROHA_SEGMENT_ESCAPE, 2);
            return IROHA_ERROR_NONE;
        }
        if (state->space == IROHA_SPACE_X86_LEGACY &&
            (iroha_byte_policy_opcode_0f_role(ctx) == 0u)) {
            state->map            = 1;
            iroha_byte_take(cursor, IROHA_SEGMENT_ESCAPE, 1);
            return IROHA_ERROR_NONE;
        }
        if (state->space == IROHA_SPACE_X86_LEGACY &&
            (((iroha_byte_policy_opcode_0f_role(ctx) == 3u) && (state->emulation8080 == 0u)))) {
            state->map            = 11;
            iroha_byte_take(cursor, IROHA_SEGMENT_ESCAPE, 1);
            return IROHA_ERROR_NONE;
        }
        break;
    case 237:
        if (state->bitness == 16 &&
            (state->emulation8080 == 1u)) {
            state->space          = IROHA_SPACE_X86_NEC8080;
            state->map            = 1;
            iroha_byte_take(cursor, IROHA_SEGMENT_ESCAPE, 1);
            return IROHA_ERROR_NONE;
        }
        break;
    case 213:
        if (state->space == IROHA_SPACE_X86_LEGACY &&
            state->bitness == 64) {
            if (left < 2) {
                return iroha_byte_short_field(cursor, 2);
            }
            state->ext_b          = text[1] & 1u;
            state->b4             = (text[1] >> 4) & 1u;
            state->r              = (text[1] >> 2) & 1u;
            state->r4             = (text[1] >> 6) & 1u;
            state->w              = (text[1] >> 3) & 1u;
            state->x              = (text[1] >> 1) & 1u;
            state->map            = (text[1] >> 7) & 1u;
            state->x4             = (text[1] >> 5) & 1u;
            state->rex2           = 1;
            iroha_byte_take(cursor, IROHA_SEGMENT_REX2, 2);
            return IROHA_ERROR_NONE;
        }
        break;
    case 197:
        if (state->space == IROHA_SPACE_X86_LEGACY &&
            (((iroha_byte_policy_vector_escape_probe(ctx) == 1u) || (iroha_byte_feature(ctx, IROHA_FEATURE_X86_VEX, 1u) == 1u))) &&
            (state->bitness == 64 || (left > 1 && (text[1] & 255u) >= 192))) {
            if (left < 2) {
                return iroha_byte_short_field(cursor, 2);
            }
            state->space          = IROHA_SPACE_X86_VEX;
            state->pp             = text[1] & 3u;
            state->r              = (~(unsigned)text[1] >> 7) & 1u;
            state->vl             = (text[1] >> 2) & 1u;
            state->vvvv           = (~(unsigned)text[1] >> 3) & 15u;
            state->map            = 1;
            state->w              = 0;
            state->x              = 0;
            state->ext_b          = 0;
            iroha_byte_take(cursor, IROHA_SEGMENT_VEX, 2);
            return IROHA_ERROR_NONE;
        }
        break;
    case 196:
        if (state->space == IROHA_SPACE_X86_LEGACY &&
            (((iroha_byte_policy_vector_escape_probe(ctx) == 1u) || (iroha_byte_feature(ctx, IROHA_FEATURE_X86_VEX, 1u) == 1u))) &&
            (state->bitness == 64 || (left > 1 && (text[1] & 255u) >= 192))) {
            if (left < 3) {
                return iroha_byte_short_field(cursor, 3);
            }
            state->space          = IROHA_SPACE_X86_VEX;
            state->ext_b          = (~(unsigned)text[1] >> 5) & 1u;
            state->r              = (~(unsigned)text[1] >> 7) & 1u;
            state->x              = (~(unsigned)text[1] >> 6) & 1u;
            state->map            = text[1] & 31u;
            state->pp             = text[2] & 3u;
            state->vl             = (text[2] >> 2) & 1u;
            state->vvvv           = (~(unsigned)text[2] >> 3) & 15u;
            state->w              = (text[2] >> 7) & 1u;
            iroha_byte_take(cursor, IROHA_SEGMENT_VEX, 3);
            return IROHA_ERROR_NONE;
        }
        break;
    case 143:
        if (state->space == IROHA_SPACE_X86_LEGACY &&
            (((((iroha_byte_policy_vector_escape_probe(ctx) == 1u) || (iroha_byte_feature(ctx, IROHA_FEATURE_X86_XOP, 1u) == 1u)) || (iroha_byte_feature(ctx, IROHA_FEATURE_X86_LWP, 1u) == 1u)) || (iroha_byte_feature(ctx, IROHA_FEATURE_X86_TBM, 1u) == 1u))) &&
            (left > 1 && (text[1] & 31u) >= 8)) {
            if (left < 3) {
                return iroha_byte_short_field(cursor, 3);
            }
            state->space          = IROHA_SPACE_X86_XOP;
            state->ext_b          = (~(unsigned)text[1] >> 5) & 1u;
            state->r              = (~(unsigned)text[1] >> 7) & 1u;
            state->x              = (~(unsigned)text[1] >> 6) & 1u;
            state->map            = text[1] & 31u;
            state->pp             = text[2] & 3u;
            state->vl             = (text[2] >> 2) & 1u;
            state->vvvv           = (~(unsigned)text[2] >> 3) & 15u;
            state->w              = (text[2] >> 7) & 1u;
            iroha_byte_take(cursor, IROHA_SEGMENT_XOP, 3);
            return IROHA_ERROR_NONE;
        }
        break;
    case 98:
        if (state->space == IROHA_SPACE_X86_LEGACY &&
            (((((iroha_byte_policy_vector_escape_probe(ctx) == 1u) || (iroha_byte_feature(ctx, IROHA_FEATURE_X86_EVEX, 1u) == 1u)) && (iroha_byte_policy_i86_aliases(ctx) == 0u)) && (iroha_in_set(state->bitness, UINT64_C(0x100010000)) || (iroha_byte_feature(ctx, IROHA_FEATURE_X86_KNC, 0u) == 0u)))) &&
            (state->bitness == 64 || (left > 1 && (text[1] & 255u) >= 192))) {
            if (left < 4) {
                return iroha_byte_short_field(cursor, 4);
            }
            state->space          = IROHA_SPACE_X86_EVEX;
            state->ext_b          = (~(unsigned)text[1] >> 5) & 1u;
            state->b4             = (text[1] >> 3) & 1u;
            state->r              = (~(unsigned)text[1] >> 7) & 1u;
            state->r4             = (~(unsigned)text[1] >> 4) & 1u;
            state->x              = (~(unsigned)text[1] >> 6) & 1u;
            state->map            = text[1] & 7u;
            state->pp             = text[2] & 3u;
            state->u              = (text[2] >> 2) & 1u;
            state->vvvv           = (~(unsigned)text[2] >> 3) & 15u;
            state->w              = (text[2] >> 7) & 1u;
            state->x4             = (~(unsigned)text[2] >> 2) & 1u;
            state->aaa            = text[3] & 7u;
            state->evex_b         = (text[3] >> 4) & 1u;
            state->v4             = (~(unsigned)text[3] >> 3) & 1u;
            state->vl             = (text[3] >> 5) & 3u;
            state->z              = (text[3] >> 7) & 1u;
            state->nd             = (text[3] >> 4) & 1u;
            state->nf             = (text[3] >> 2) & 1u;
            state->scc            = text[3] & 15u;
            iroha_byte_take(cursor, IROHA_SEGMENT_EVEX, 4);
            return IROHA_ERROR_NONE;
        }
        if (state->bitness == 64 &&
            (iroha_byte_feature(ctx, IROHA_FEATURE_X86_KNC, 0u) == 1u)) {
            if (left < 4) {
                return iroha_byte_short_field(cursor, 4);
            }
            state->space          = IROHA_SPACE_X86_MVEX;
            state->ext_b          = (~(unsigned)text[1] >> 5) & 1u;
            state->r              = (~(unsigned)text[1] >> 7) & 1u;
            state->r4             = (~(unsigned)text[1] >> 4) & 1u;
            state->x              = (~(unsigned)text[1] >> 6) & 1u;
            state->map            = text[1] & 15u;
            state->pp             = text[2] & 3u;
            state->u              = (text[2] >> 2) & 1u;
            state->vvvv           = (~(unsigned)text[2] >> 3) & 15u;
            state->w              = (text[2] >> 7) & 1u;
            state->aaa            = text[3] & 7u;
            state->mvex_sss       = (text[3] >> 4) & 7u;
            state->mvex_eh        = (text[3] >> 7) & 1u;
            state->v4             = (~(unsigned)text[3] >> 3) & 1u;
            iroha_byte_take(cursor, IROHA_SEGMENT_MVEX, 4);
            return IROHA_ERROR_NONE;
        }
        break;
    }
    return IROHA_ERROR_NONE;
}

static inline void iroha_byte_read_opcode(Iroha_Byte_State *state, unsigned byte) {
    state->opcode         = byte;
    state->srm            = byte & 7u;
}

static inline void iroha_byte_read_modrm(Iroha_Byte_State *state, unsigned byte) {
    state->mod            = (byte >> 6) & 3u;
    state->reg            = (byte >> 3) & 7u;
    state->rm             = byte & 7u;
}

static inline void iroha_byte_read_imm0(Iroha_Byte_State *state, unsigned byte) {
    state->imm8_high      = (byte >> 7) & 1u;
}

static inline void iroha_byte_read_imm1(Iroha_Byte_State *state, unsigned byte) {
    state->nesting_level  = byte & 31u;
}

static inline unsigned iroha_byte_memory_form(const Iroha_Byte_State *state) {
    if ((state->mod != 3u)) {
        return 1;
    }
    return 0;
}

static inline void iroha_byte_settle_modrm(Iroha_Byte_State *state) {
    if (!(iroha_byte_memory_form(state) == 1u)) {
        state->x4 = 0;
    }
}

static inline Iroha_Error iroha_byte_check_modrm(const Iroha_Context *ctx, Iroha_Byte_State *state) {
    iroha_byte_settle_modrm(state);
    return iroha_byte_modrm_valid(ctx, state);
}

static inline void iroha_byte_read_extra(Iroha_Byte_State *state, unsigned byte) {
    state->ext_b          = byte & 1u;
    state->drex_dest      = (byte >> 4) & 15u;
    state->oc0            = (byte >> 3) & 1u;
    state->r              = (byte >> 2) & 1u;
    state->x              = (byte >> 1) & 1u;
}

static inline unsigned iroha_byte_limit(const Iroha_Context *ctx) {
    if (((iroha_byte_feature(ctx, IROHA_FEATURE_X86_I386, 1u) == 0u) && (iroha_byte_feature(ctx, IROHA_FEATURE_X86_I286REAL, 1u) == 1u))) {
        return 10;
    }
    if (iroha_byte_feature(ctx, IROHA_FEATURE_X86_I386, 1u) == 1u) {
        return 15;
    }
    return UINT16_MAX;
}

static inline void iroha_byte_apply_payload(Iroha_Byte_State *state) {
    if (iroha_in_set(state->payload, UINT64_C(0x6))) {
        state->evex_b         = 0;
    }
    if (state->payload == 2u) {
        state->v4             = 0;
    }
}

static inline unsigned iroha_byte_scaled_base(const Iroha_Context *ctx) {
    (void)ctx;
    return 0;
}

static inline void iroha_byte_register_modes(const Iroha_Context *ctx, Iroha_Byte_State *state) {
    state->nec_v55           = iroha_byte_feature(ctx, IROHA_FEATURE_X86_NEC_V55, 0u);
    state->altmovcr8         = iroha_byte_feature(ctx, IROHA_FEATURE_X86_ALTMOVCR8, 0u);
    state->modrm_reg_partial = iroha_byte_policy_modrm_reg_partial(ctx);
    state->scaled_base       = iroha_byte_scaled_base(ctx);
}

#define IROHA_BYTE_DEFAULT_ADDRESS 2u

static inline unsigned iroha_byte_hint_prefix(unsigned i) {
    unsigned page  = i / 16u;
    unsigned lane  = i % 16u;
    unsigned entry = iroha_byte_hint_prefix_pages[page];
    unsigned width = entry & 3u;
    unsigned bit   = (entry >> 2) * 16u + lane * width;
    unsigned base  = ((entry >> 2) & 0u);
    return base + iroha_bits_at(iroha_byte_hint_prefix_packed, bit, width);
}

#define IROHA_BYTE_HINT_COUNT 100u

static void iroha_byte_hints(const Iroha_Context *ctx, const Iroha_Byte_State *state,
                             const Iroha_Match *match, Iroha_Fields *fields) {
    unsigned index = iroha_op_first(match->form) + match->encoding - IROHA_BYTE_FIRST;
    if (index >= IROHA_BYTE_HINT_COUNT) {
        return;
    }
    unsigned hint = iroha_byte_hint_prefix(index);
    if (hint == 1u && iroha_in_set(state->segment, UINT64_C(0x6))) {
        fields->branch_hint = state->segment;
        return;
    }
    if ((((((iroha_byte_feature(ctx, IROHA_FEATURE_X86_IBT, 1u) == 1u) && (hint == 2u)) && (state->bitness == 64u)) && (state->prefix_3e == 1u)) && iroha_in_set(state->segment, UINT64_C(0x4f)))) {
        fields->no_track = 2u;
        return;
    }
    if (((((iroha_byte_feature(ctx, IROHA_FEATURE_X86_IBT, 1u) == 1u) && (hint == 2u)) && iroha_in_set(state->bitness, UINT64_C(0x100010000))) && (state->segment == 2u))) {
        fields->no_track = 2u;
        return;
    }
}

#define IROHA_LDE_STRIDE 14u

static inline unsigned iroha_lde_entry(unsigned i) {
    unsigned page  = i / 16u;
    unsigned lane  = i % 16u;
    unsigned entry = iroha_lde_entry_pages[page];
    unsigned width = entry & 7u;
    unsigned bit   = (entry >> 6) * 16u + lane * width;
    unsigned base  = ((entry >> 3) & 7u);
    return base + iroha_bits_at(iroha_lde_entry_packed, bit, width);
}

#define iroha_scan_memory 6u
#define iroha_scan_modrm 2040u

static inline unsigned iroha_wo_gate_values(unsigned i) {
    unsigned page  = i / 64u;
    unsigned lane  = i % 64u;
    unsigned entry = iroha_wo_gate_values_pages[page];
    unsigned width = entry & 3u;
    unsigned bit   = (entry >> 4) * 64u + lane * width;
    unsigned base  = ((entry >> 2) & 3u);
    return base + iroha_bits_at(iroha_wo_gate_values_packed, bit, width);
}

static inline unsigned iroha_wo_gate(unsigned i) {
    if (!IROHA_HAS(wo_gate, i)) {
        return 0u;
    }
    return iroha_wo_gate_values(IROHA_RANK(wo_gate, i));
}

static inline int iroha_wo_validate_needed(const Iroha_Context *ctx, unsigned slot) {
    unsigned gate = iroha_wo_gate(slot);
    if (gate == 2) {
        return (IROHA_TEST(ctx->present.words, IROHA_FEATURE_RISCV_E) == 1u);
    }
    if (gate == 3) {
        return ctx->has_vtype;
    }
    if (gate == 4) {
        return ctx->has_vtype || (IROHA_TEST(ctx->present.words, IROHA_FEATURE_RISCV_E) == 1u);
    }
    return gate;
}

static inline unsigned iroha_wo_check_values(unsigned i) {
    unsigned page  = i / 16u;
    unsigned lane  = i % 16u;
    unsigned entry = iroha_wo_check_values_pages[page];
    unsigned width = entry & 7u;
    unsigned bit   = (entry >> 9) * 16u + lane * width;
    unsigned base  = ((entry >> 3) & 63u);
    return base + iroha_bits_at(iroha_wo_check_values_packed, bit, width);
}

static inline unsigned iroha_wo_check(unsigned i) {
    if (!IROHA_HAS(wo_check, i)) {
        return 0u;
    }
    return iroha_wo_check_values(IROHA_RANK(wo_check, i));
}

static inline unsigned iroha_wo_emul_values(unsigned i) {
    unsigned page  = i / 16u;
    unsigned lane  = i % 16u;
    unsigned entry = iroha_wo_emul_values_pages[page];
    unsigned width = entry & 15u;
    unsigned bit   = (entry >> 14) * 16u + lane * width;
    unsigned base  = ((entry >> 4) & 1023u) + (lane - 16u) * 1u;
    return base + iroha_bits_at(iroha_wo_emul_values_packed, bit, width);
}

static inline unsigned iroha_wo_emul(unsigned i) {
    if (!IROHA_HAS(wo_emul, i)) {
        return 0u;
    }
    return iroha_wo_emul_values(IROHA_RANK(wo_emul, i));
}

static inline unsigned iroha_wo_context(unsigned i) {
    unsigned page  = i / 64u;
    unsigned lane  = i % 64u;
    unsigned entry = iroha_wo_context_pages[page];
    unsigned width = entry & 1u;
    unsigned bit   = (entry >> 1) * 64u + lane * width;
    unsigned base  = ((entry >> 1) & 0u);
    return base + iroha_bits_at(iroha_wo_context_packed, bit, width);
}

static inline Iroha_Error iroha_wo_error(unsigned row) {
    switch (row) {
    case 884: return IROHA_ERROR_REGISTER;
    default: return IROHA_ERROR_NONE;
    }
}

#define IROHA_WO_OVERLAP IROHA_ERROR_RESERVED

static inline unsigned iroha_wo_encoded(unsigned i) {
    unsigned page  = i / 32u;
    unsigned lane  = i % 32u;
    unsigned entry = iroha_wo_encoded_pages[page];
    unsigned width = entry & 7u;
    unsigned bit   = (entry >> 5) * 32u + lane * width;
    unsigned base  = ((entry >> 3) & 3u);
    return base + iroha_bits_at(iroha_wo_encoded_packed, bit, width);
}

static inline unsigned iroha_wo_parts_values(unsigned i) {
    unsigned page  = i / 16u;
    unsigned lane  = i % 16u;
    unsigned entry = iroha_wo_parts_values_pages[page];
    unsigned width = entry & 15u;
    unsigned bit   = (entry >> 13) * 16u + lane * width;
    unsigned base  = ((entry >> 4) & 511u) + (lane - 16u) * 1u;
    return base + iroha_bits_at(iroha_wo_parts_values_packed, bit, width);
}

static inline unsigned iroha_wo_parts(unsigned i) {
    if (!IROHA_HAS(wo_parts, i)) {
        return 0u;
    }
    return iroha_wo_parts_values(IROHA_RANK(wo_parts, i));
}

static inline unsigned iroha_wo_negative(unsigned i) {
    unsigned page  = i / 32u;
    unsigned lane  = i % 32u;
    unsigned entry = iroha_wo_negative_pages[page];
    unsigned width = entry & 1u;
    unsigned bit   = (entry >> 1) * 32u + lane * width;
    unsigned base  = ((entry >> 1) & 0u);
    return base + iroha_bits_at(iroha_wo_negative_packed, bit, width);
}

static uint64_t iroha_wo_eval(const Iroha_Context *ctx, unsigned node, uint64_t word) {
    (void)ctx;
    (void)word;
    uint32_t entry = iroha_wo_nodes[node];
    uint32_t args  = entry >> 6;
    unsigned a     = args & 2047u;
    unsigned b     = args >> 11;
    switch (entry & 63u) {
    case 0: return args;
    case 1: return iroha_wo_cut((uint16_t)args, word);
    case 2: return iroha_wo_signed(iroha_wo_cut((uint16_t)args, word), args >> 16);
    case 3: return iroha_wo_eval(ctx, a, word) * iroha_wo_eval(ctx, b, word);
    case 4: return iroha_wo_eval(ctx, a, word) - iroha_wo_eval(ctx, b, word);
    case 5: return iroha_wo_eval(ctx, a, word) == iroha_wo_eval(ctx, b, word);
    case 6: return iroha_wo_eval(ctx, a, word) && iroha_wo_eval(ctx, b, word);
    case 7: return iroha_wo_eval(ctx, (unsigned)iroha_wo_choose(iroha_wo_eval(ctx, a, word), iroha_wo_yes[b], iroha_wo_no[b]), word);
    case 8: return iroha_wo_table(args >> 16, iroha_wo_cut((uint16_t)args, word));
    case 9: return iroha_wo_gather(a, word);
    case 10: return iroha_wo_float(iroha_wo_eval(ctx, a, word), iroha_wo_eval(ctx, b, word));
    case 11: return iroha_wo_signed(iroha_wo_gather(a, word), b);
    case 12: return iroha_wo_bitmask(iroha_wo_eval(ctx, a, word), b);
    case 13: return UINT64_C(1) << (iroha_wo_eval(ctx, a, word) & 31u);
    case 14: return iroha_wo_table(b, iroha_wo_gather(a, word));
    case 15: return iroha_wo_eval(ctx, a, word) << iroha_wo_eval(ctx, b, word);
    case 16: return (iroha_wo_eval(ctx, a, word) >> (b & 63u)) & (UINT64_MAX >> (63u - (b >> 6)));
    case 17: return (iroha_wo_eval(ctx, a, word) << iroha_wo_shift_width[b >> 11]) | iroha_wo_eval(ctx, b & 2047u, word);
    case 18: return iroha_wo_table(b, iroha_wo_eval(ctx, a, word));
    case 19: return iroha_wo_bytes(iroha_wo_eval(ctx, a, word));
    case 20: return iroha_wo_eval(ctx, a, word) >= iroha_wo_eval(ctx, b, word);
    case 21: return iroha_wo_eval(ctx, a, word) + iroha_wo_eval(ctx, b, word);
    case 22: return (ctx->vl * ctx->vl) * b;
    case 23: return iroha_wo_cut((uint16_t)args, word) | iroha_wo_constant[args >> 16];
    case 24: return ctx->vl * b;
    case 25: return iroha_wo_gather(a, word) | iroha_wo_constant[b];
    case 26: return iroha_wo_eval(ctx, a, word) >> iroha_wo_eval(ctx, b, word);
    case 27: return iroha_wo_eval(ctx, a, word) || iroha_wo_eval(ctx, b, word);
    case 28: return iroha_wo_signed(iroha_wo_eval(ctx, a, word), b);
    case 29: return iroha_wo_eval(ctx, a, word) * (2 * !!iroha_wo_eval(ctx, b, word) - 1);
    case 30: return iroha_wo_modified(iroha_wo_eval(ctx, a, word), b);
    case 31: return 0 - iroha_wo_eval(ctx, a, word);
    case 32: return !iroha_wo_eval(ctx, a, word);
    case 33: return iroha_wo_simd(iroha_wo_eval(ctx, a, word));
    case 34: return ctx->custom;
    case 35: return IROHA_TEST(ctx->present.words, iroha_wo_features[b]);
    case 36: return ctx->bitness;
    case 37: return (ctx->vsew & 7u);
    case 38: return ctx->vlmul & b;
    default: return 0;
    }
}

uint64_t iroha_word_value(const Iroha_Context *ctx, unsigned expr, uint64_t word) {
    return iroha_wo_eval(ctx, expr, word);
}

static Iroha_Error iroha_wo_validate(const Iroha_Context *ctx, unsigned check, uint64_t word,
                                      unsigned emul) {
    (void)ctx;
    (void)word;
    (void)emul;
    unsigned tests  = iroha_wo_check_tests[check];
    unsigned number = (unsigned)(word >> iroha_wo_check_shift[check]) & iroha_wo_check_mask[check];
    (void)number;
    unsigned bank = iroha_wo_check_bank[check];
    if (bank) {
        tests &= iroha_wo_bank_tests[iroha_word_value(ctx, bank, word)];
    }
    if ((tests & 1u)) {
        if (!iroha_wo_valid_replication((((uint64_t)((((uint64_t)(((word >> 26) & 1u)) << 3) | (((word >> 12) & 7u)))) << 8) | (((word >> 0) & 255u))))) {
            return IROHA_ERROR_UNPREDICTABLE;
        }
    }
    if ((tests & 2u) && (IROHA_TEST(ctx->present.words, IROHA_FEATURE_RISCV_E) == 1u)) {
        if (number >= 16u) {
            return IROHA_ERROR_REGISTER;
        }
    }
    if ((tests & 4u)) {
        if ((number & 1u) == 1u) {
            return IROHA_ERROR_RESERVED;
        }
    }
    if ((tests & 8u) && ctx->has_vtype) {
        if (0u) {
            return IROHA_ERROR_RESERVED;
        }
        if (0u) {
            return IROHA_ERROR_RESERVED;
        }
        if ((emul == 16u) && ((number & 1u) == 1u)) {
            return IROHA_ERROR_RESERVED;
        }
        if ((emul == 32u) && ((number & 3u) != 0u)) {
            return IROHA_ERROR_RESERVED;
        }
        if ((emul == 64u) && ((number & 7u) != 0u)) {
            return IROHA_ERROR_RESERVED;
        }
    }
    if ((tests & 16u) && (IROHA_TEST(ctx->present.words, IROHA_FEATURE_RISCV_E) == 1u)) {
        if (number > 1u) {
            return IROHA_ERROR_REGISTER;
        }
    }
    if ((tests & 32u)) {
        if ((number == 5u) || (number == 6u)) {
            return IROHA_ERROR_RESERVED;
        }
    }
    if ((tests & 64u) && (number == 7u)) {
        if (ctx->frm >= 5u) {
            return IROHA_ERROR_RESERVED;
        }
    }
    if ((tests & 128u) && ctx->has_vtype) {
        if ((iroha_wo_lookup(13, 4, (ctx->vsew & 7u)) == 0u) && 1u) {
            return IROHA_ERROR_RESERVED;
        }
        if (1u && (emul == 0u)) {
            return IROHA_ERROR_RESERVED;
        }
        if ((emul == 16u) && ((number & 1u) == 1u)) {
            return IROHA_ERROR_RESERVED;
        }
        if ((emul == 32u) && ((number & 3u) != 0u)) {
            return IROHA_ERROR_RESERVED;
        }
        if ((emul == 64u) && ((number & 7u) != 0u)) {
            return IROHA_ERROR_RESERVED;
        }
    }
    if ((tests & 256u) && ctx->has_vtype) {
        if (((0u + 1u) * ((emul + 7u) >> 3u)) > 8u) {
            return IROHA_ERROR_RESERVED;
        }
        if ((number + ((0u + 1u) * ((emul + 7u) >> 3u))) > 32u) {
            return IROHA_ERROR_RESERVED;
        }
    }
    if ((tests & 512u) && ctx->has_vtype) {
        if ((iroha_wo_lookup(3531, 4, (ctx->vsew & 7u)) == 0u) && 1u) {
            return IROHA_ERROR_RESERVED;
        }
        if (1u && (emul == 0u)) {
            return IROHA_ERROR_RESERVED;
        }
        if ((emul == 16u) && ((number & 1u) == 1u)) {
            return IROHA_ERROR_RESERVED;
        }
        if ((emul == 32u) && ((number & 3u) != 0u)) {
            return IROHA_ERROR_RESERVED;
        }
        if ((emul == 64u) && ((number & 7u) != 0u)) {
            return IROHA_ERROR_RESERVED;
        }
    }
    if ((tests & 1024u) && ctx->has_vtype) {
        if (((0u + 1u) * ((emul + 7u) >> 3u)) > 8u) {
            return IROHA_ERROR_RESERVED;
        }
        if ((number + ((0u + 1u) * ((emul + 7u) >> 3u))) > 32u) {
            return IROHA_ERROR_RESERVED;
        }
    }
    if ((tests & 2048u) && ctx->has_vtype) {
        if (0u) {
            return IROHA_ERROR_RESERVED;
        }
        if (1u && (emul == 0u)) {
            return IROHA_ERROR_RESERVED;
        }
        if ((emul == 16u) && ((number & 1u) == 1u)) {
            return IROHA_ERROR_RESERVED;
        }
        if ((emul == 32u) && ((number & 3u) != 0u)) {
            return IROHA_ERROR_RESERVED;
        }
        if ((emul == 64u) && ((number & 7u) != 0u)) {
            return IROHA_ERROR_RESERVED;
        }
    }
    if ((tests & 4096u) && ctx->has_vtype) {
        if (((0u + 1u) * ((emul + 7u) >> 3u)) > 8u) {
            return IROHA_ERROR_RESERVED;
        }
        if ((number + ((0u + 1u) * ((emul + 7u) >> 3u))) > 32u) {
            return IROHA_ERROR_RESERVED;
        }
    }
    if ((tests & 8192u) && ctx->has_vtype) {
        if ((iroha_wo_lookup(228, 4, (ctx->vsew & 7u)) == 0u) && 1u) {
            return IROHA_ERROR_RESERVED;
        }
        if (1u && (emul == 0u)) {
            return IROHA_ERROR_RESERVED;
        }
        if ((emul == 16u) && ((number & 1u) == 1u)) {
            return IROHA_ERROR_RESERVED;
        }
        if ((emul == 32u) && ((number & 3u) != 0u)) {
            return IROHA_ERROR_RESERVED;
        }
        if ((emul == 64u) && ((number & 7u) != 0u)) {
            return IROHA_ERROR_RESERVED;
        }
    }
    if ((tests & 16384u) && ctx->has_vtype) {
        if (((0u + 1u) * ((emul + 7u) >> 3u)) > 8u) {
            return IROHA_ERROR_RESERVED;
        }
        if ((number + ((0u + 1u) * ((emul + 7u) >> 3u))) > 32u) {
            return IROHA_ERROR_RESERVED;
        }
    }
    if ((tests & 32768u) && ctx->has_vtype) {
        if ((iroha_wo_lookup(228, 4, (ctx->vsew & 7u)) == 0u) && (iroha_wo_choose((1u && (((word >> 0) & 127u) == 43u)), 1u, 0u) == 0u)) {
            return IROHA_ERROR_RESERVED;
        }
        if (0u) {
            return IROHA_ERROR_RESERVED;
        }
        if ((emul == 16u) && ((number & 1u) == 1u)) {
            return IROHA_ERROR_RESERVED;
        }
        if ((emul == 32u) && ((number & 3u) != 0u)) {
            return IROHA_ERROR_RESERVED;
        }
        if ((emul == 64u) && ((number & 7u) != 0u)) {
            return IROHA_ERROR_RESERVED;
        }
    }
    if ((tests & 65536u) && ctx->has_vtype) {
        if (((((word >> 29) & 7u) + 1u) * ((emul + 7u) >> 3u)) > 8u) {
            return IROHA_ERROR_RESERVED;
        }
        if ((number + ((((word >> 29) & 7u) + 1u) * ((emul + 7u) >> 3u))) > 32u) {
            return IROHA_ERROR_RESERVED;
        }
    }
    if ((tests & 131072u) && ctx->has_vtype && ((((IROHA_TEST(ctx->present.words, IROHA_FEATURE_RISCV_ZVE32X) == 1u) && (((word >> 0) & 127u) == 7u)) && (((word >> 29) & 7u) != 0u)) && (((word >> 7) & 31u) < (number + ((emul + 7u) >> 3u))))) {
        if (number < (((word >> 7) & 31u) + ((((word >> 29) & 7u) + 1u) * ((iroha_wo_lookup(3535, 8, (ctx->vlmul & 7u)) + 7u) >> 3u)))) {
            return IROHA_ERROR_RESERVED;
        }
    }
    if ((tests & 262144u) && ctx->has_vtype) {
        if ((iroha_wo_lookup(13, 4, (ctx->vsew & 7u)) == 0u) && (iroha_wo_choose((1u && (((word >> 0) & 127u) == 43u)), 1u, 0u) == 0u)) {
            return IROHA_ERROR_RESERVED;
        }
        if (0u) {
            return IROHA_ERROR_RESERVED;
        }
        if ((emul == 16u) && ((number & 1u) == 1u)) {
            return IROHA_ERROR_RESERVED;
        }
        if ((emul == 32u) && ((number & 3u) != 0u)) {
            return IROHA_ERROR_RESERVED;
        }
        if ((emul == 64u) && ((number & 7u) != 0u)) {
            return IROHA_ERROR_RESERVED;
        }
    }
    if ((tests & 524288u) && ctx->has_vtype) {
        if ((iroha_wo_lookup(3543, 4, (ctx->vsew & 7u)) == 0u) && 1u) {
            return IROHA_ERROR_RESERVED;
        }
        if (1u && (emul == 0u)) {
            return IROHA_ERROR_RESERVED;
        }
        if ((emul == 16u) && ((number & 1u) == 1u)) {
            return IROHA_ERROR_RESERVED;
        }
        if ((emul == 32u) && ((number & 3u) != 0u)) {
            return IROHA_ERROR_RESERVED;
        }
        if ((emul == 64u) && ((number & 7u) != 0u)) {
            return IROHA_ERROR_RESERVED;
        }
    }
    if ((tests & 1048576u) && ctx->has_vtype) {
        if ((iroha_wo_lookup(2046, 4, (ctx->vsew & 7u)) == 0u) && 1u) {
            return IROHA_ERROR_RESERVED;
        }
        if (1u && (emul == 0u)) {
            return IROHA_ERROR_RESERVED;
        }
        if ((emul == 16u) && ((number & 1u) == 1u)) {
            return IROHA_ERROR_RESERVED;
        }
        if ((emul == 32u) && ((number & 3u) != 0u)) {
            return IROHA_ERROR_RESERVED;
        }
        if ((emul == 64u) && ((number & 7u) != 0u)) {
            return IROHA_ERROR_RESERVED;
        }
    }
    if ((tests & 2097152u) && ctx->has_vtype) {
        if ((iroha_wo_lookup(1841, 4, (ctx->vsew & 7u)) == 0u) && 1u) {
            return IROHA_ERROR_RESERVED;
        }
        if (1u && (emul == 0u)) {
            return IROHA_ERROR_RESERVED;
        }
        if ((emul == 16u) && ((number & 1u) == 1u)) {
            return IROHA_ERROR_RESERVED;
        }
        if ((emul == 32u) && ((number & 3u) != 0u)) {
            return IROHA_ERROR_RESERVED;
        }
        if ((emul == 64u) && ((number & 7u) != 0u)) {
            return IROHA_ERROR_RESERVED;
        }
    }
    if ((tests & 4194304u) && ctx->has_vtype) {
        if ((iroha_wo_lookup(3531, 4, (ctx->vsew & 7u)) == 0u) && (iroha_wo_choose((1u && (((word >> 0) & 127u) == 43u)), 1u, 0u) == 0u)) {
            return IROHA_ERROR_RESERVED;
        }
        if (0u) {
            return IROHA_ERROR_RESERVED;
        }
        if ((emul == 16u) && ((number & 1u) == 1u)) {
            return IROHA_ERROR_RESERVED;
        }
        if ((emul == 32u) && ((number & 3u) != 0u)) {
            return IROHA_ERROR_RESERVED;
        }
        if ((emul == 64u) && ((number & 7u) != 0u)) {
            return IROHA_ERROR_RESERVED;
        }
    }
    if ((tests & 8388608u) && ctx->has_vtype) {
        if (1u && (iroha_wo_choose((1u && (((word >> 0) & 127u) == 43u)), 1u, 0u) == 0u)) {
            return IROHA_ERROR_RESERVED;
        }
        if (0u) {
            return IROHA_ERROR_RESERVED;
        }
        if ((emul == 16u) && ((number & 1u) == 1u)) {
            return IROHA_ERROR_RESERVED;
        }
        if ((emul == 32u) && ((number & 3u) != 0u)) {
            return IROHA_ERROR_RESERVED;
        }
        if ((emul == 64u) && ((number & 7u) != 0u)) {
            return IROHA_ERROR_RESERVED;
        }
    }
    if ((tests & 16777216u) && ctx->has_vtype) {
        if ((iroha_wo_lookup(3579, 7, iroha_wo_lookup(3547, 32, (((uint64_t)((ctx->vsew & 7u)) << 2) | ((ctx->vlmul & 3u))))) == 0u) && 1u) {
            return IROHA_ERROR_RESERVED;
        }
        if (1u && (emul == 0u)) {
            return IROHA_ERROR_RESERVED;
        }
        if ((emul == 16u) && ((number & 1u) == 1u)) {
            return IROHA_ERROR_RESERVED;
        }
        if ((emul == 32u) && ((number & 3u) != 0u)) {
            return IROHA_ERROR_RESERVED;
        }
        if ((emul == 64u) && ((number & 7u) != 0u)) {
            return IROHA_ERROR_RESERVED;
        }
    }
    if ((tests & 33554432u) && ctx->has_vtype) {
        if (((0u + 1u) * ((emul + 7u) >> 3u)) > 8u) {
            return IROHA_ERROR_RESERVED;
        }
        if ((number + ((0u + 1u) * ((emul + 7u) >> 3u))) > 32u) {
            return IROHA_ERROR_RESERVED;
        }
    }
    return IROHA_ERROR_NONE;
}

static int iroha_wo_prepare(unsigned expr, uint64_t *value) {
    if (!IROHA_HAS(wo_inverse, expr)) {
        return (int)expr;
    }
unsigned index = IROHA_RANK(wo_inverse, expr);
unsigned arg   = iroha_wo_inverse_arg[index];
unsigned code;
int      ok;
switch (iroha_wo_inverse_kind[index]) {
case 1:
    if (*value >> 63) {
        *value = 0 - *value;
    }
    return (int)expr;
case 2:
    ok = iroha_wo_encode_mask(*value, arg, &code);
    break;
case 3:
    ok = iroha_wo_encode_modified(*value, arg, &code);
    break;
default:
    ok = iroha_wo_encode_simd(*value, arg, &code);
    break;
}
if (!ok) {
    return -1;
}
*value = code;
expr   = iroha_wo_inverse_raw[index];
    return (int)expr;
}

static IROHA_INLINE Iroha_Error iroha_word_length(const Iroha_Context *ctx, const uint8_t *text,
                                                 size_t length, uint16_t *size) {
    switch (ctx->arch) {
    case IROHA_ARM: {
        if (length < 2u) {
            return IROHA_ERROR_TRUNCATED;
        }
        uint32_t word = ((uint32_t)text[0] << 0) | ((uint32_t)text[1] << 8);
        if ((ctx->bitness == 64u) || (ctx->thumb == 0u)) {
            if (length < 4u) {
                return IROHA_ERROR_TRUNCATED;
            }
            *size = 4;
            return IROHA_ERROR_NONE;
        }
        else if (((word >> 11) & 31u) < 29u) {
            *size = 2;
            return IROHA_ERROR_NONE;
        }
        else {
            if (length < 4u) {
                return IROHA_ERROR_TRUNCATED;
            }
            *size = 4;
            return IROHA_ERROR_NONE;
        }
    }
    case IROHA_RISCV: {
        static const uint8_t modes[IROHA_CUSTOM_COUNT] = {
            96, 96, 96, 96, 64, 64, 96, 32, 32, 32, 64,
        };
        if (ctx->custom >= IROHA_CUSTOM_COUNT || !(modes[ctx->custom] & ctx->bitness)) {
            return IROHA_ERROR_FEATURE;
        }
        if (length < 2u) {
            return IROHA_ERROR_TRUNCATED;
        }
        uint32_t word = ((uint32_t)text[0] << 0) | ((uint32_t)text[1] << 8);
        if ((word & 3u) != 3u) {
            *size = 2;
            return IROHA_ERROR_NONE;
        }
        else if (((word >> 2) & 7u) != 7u) {
            if (length < 4u) {
                return IROHA_ERROR_TRUNCATED;
            }
            *size = 4;
            return IROHA_ERROR_NONE;
        }
        else if ((ctx->custom == 7u) || (ctx->custom == 10u)) {
            if (length < 4u) {
                return IROHA_ERROR_TRUNCATED;
            }
            *size = 4;
            return IROHA_ERROR_NONE;
        }
        else {
            return IROHA_ERROR_LENGTH;
        }
    }
    default:
        return IROHA_ERROR_MODE;
    }
}

static IROHA_INLINE Iroha_Space iroha_word_read(const Iroha_Context *ctx, const uint8_t *text,
                                               unsigned bits, uint32_t *value) {
    switch (ctx->arch) {
    case IROHA_ARM:
        if (bits == 32u && (ctx->bitness == 64u)) {
            *value = ((uint32_t)text[0] << 0) | ((uint32_t)text[1] << 8) | ((uint32_t)text[2] << 16) | ((uint32_t)text[3] << 24);
            return IROHA_SPACE_ARM_A64;
        }
        if (bits == 32u && ((ctx->bitness == 32u) && (ctx->thumb == 0u))) {
            *value = ((uint32_t)text[0] << 0) | ((uint32_t)text[1] << 8) | ((uint32_t)text[2] << 16) | ((uint32_t)text[3] << 24);
            return IROHA_SPACE_ARM_A32;
        }
        if (((ctx->bitness == 32u) && (ctx->thumb == 1u)) && (bits == 16u)) {
            *value = ((uint32_t)text[0] << 0) | ((uint32_t)text[1] << 8);
            return IROHA_SPACE_ARM_T16;
        }
        if (((ctx->bitness == 32u) && (ctx->thumb == 1u)) && (bits == 32u)) {
            *value = ((uint32_t)text[0] << 16) | ((uint32_t)text[1] << 24) | ((uint32_t)text[2] << 0) | ((uint32_t)text[3] << 8);
            return IROHA_SPACE_ARM_T32;
        }
        break;
    case IROHA_RISCV:
        if (bits == 16u) {
            *value = ((uint32_t)text[0] << 0) | ((uint32_t)text[1] << 8);
            return IROHA_SPACE_RISCV_COMPRESSED;
        }
        if (bits == 32u) {
            *value = ((uint32_t)text[0] << 0) | ((uint32_t)text[1] << 8) | ((uint32_t)text[2] << 16) | ((uint32_t)text[3] << 24);
            return IROHA_SPACE_RISCV_BASE;
        }
        break;
    default:
        break;
    }
    return IROHA_SPACE_NONE;
}

static inline unsigned iroha_word_inputs_values(unsigned i) {
    unsigned page  = i / 8u;
    unsigned lane  = i % 8u;
    unsigned entry = iroha_word_inputs_values_pages[page];
    unsigned width = entry & 3u;
    unsigned bit   = (entry >> 5) * 8u + lane * width;
    unsigned base  = ((entry >> 2) & 7u);
    return base + iroha_bits_at(iroha_word_inputs_values_packed, bit, width);
}

static inline unsigned iroha_word_inputs(unsigned i) {
    if (!IROHA_HAS(word_inputs, i)) {
        return 0u;
    }
    return iroha_word_inputs_values(IROHA_RANK(word_inputs, i));
}

uint32_t iroha_word_inputs_value(unsigned program, const Iroha_Fields *fields) {
    uint32_t word = 0;
    switch (iroha_word_inputs(program)) {
    case 1:
        word |= ((fields->Q >> 0) & 1u) << 30;
        break;
    case 2:
        word |= ((fields->W >> 0) & 1u) << 21;
        break;
    case 3:
        word |= ((fields->Rt >> 0) & 15u) << 12;
        break;
    case 4:
        word |= ((fields->rd >> 0) & 31u) << 7;
        break;
    case 5:
        word |= ((fields->rs1 >> 0) & 31u) << 15;
        break;
    case 6:
        word |= ((fields->uimm >> 0) & 31u) << 15;
        break;
    case 7:
        word |= ((fields->vm >> 0) & 1u) << 25;
        break;
    case 8:
        word |= ((fields->wd >> 0) & 1u) << 26;
        word |= ((fields->vm >> 0) & 1u) << 25;
        break;
    }
    return word;
}

#define IROHA_WORD_FILTER_SPAN 64u

static inline unsigned iroha_word_filter(unsigned i) {
    return iroha_packed(iroha_word_filter_data, i, 2u);
}

static inline unsigned iroha_word_checks(unsigned i) {
    return iroha_packed(iroha_word_checks_data, i, 9u);
}

typedef enum Iroha_Guard {
    IROHA_GUARD_LITERAL    = 0,
    IROHA_GUARD_BITS       = 1,
    IROHA_GUARD_CONTEXT    = 2,
    IROHA_GUARD_FEATURE    = 3,
    IROHA_GUARD_ALLOWED    = 4,
    IROHA_GUARD_MATCH      = 5,
    IROHA_GUARD_CLEAR      = 6,
    IROHA_GUARD_FULL       = 7,
    IROHA_GUARD_SAME       = 8,
    IROHA_GUARD_BELOW      = 9,
    IROHA_GUARD_TABLE      = 10,
    IROHA_GUARD_CONTEXTEQ  = 11,
    IROHA_GUARD_CONTEXTANY = 12,
    IROHA_GUARD_AND        = 13,
    IROHA_GUARD_OR         = 14,
    IROHA_GUARD_EQ         = 15,
    IROHA_GUARD_LT         = 16,
    IROHA_GUARD_ADD        = 17,
    IROHA_GUARD_SUB        = 18,
    IROHA_GUARD_MUL        = 19,
    IROHA_GUARD_DIV        = 20,
    IROHA_GUARD_MOD        = 21,
    IROHA_GUARD_SHL        = 22,
    IROHA_GUARD_SHR        = 23,
    IROHA_GUARD_MERGE      = 24,
    IROHA_GUARD_INTERSECT  = 25,
    IROHA_GUARD_MEMBER     = 26,
    IROHA_GUARD_SINGLE     = 27,
} Iroha_Guard;

static inline uint64_t iroha_guard_context(const Iroha_Context *ctx, unsigned field) {
    switch (field) {
    case 0: return ctx->itstate;
    case 1: return ctx->bitness;
    case 2: return ctx->vsew;
    case 3: return ctx->has_vtype;
    case 4: return ctx->vlmul;
    case 5: return ctx->vl;
    case 6: return ctx->vstart;
    case 7: return ctx->custom;
    case 8: return ctx->altfmt;
    default: return 0;
    }
}

static inline unsigned iroha_guard_bits(uint32_t word, unsigned cut) {
    return (word >> (cut & 31u)) & (UINT32_MAX >> (31u - (cut >> 5)));
}

static uint64_t iroha_guard_binary(const Iroha_Context *ctx, uint32_t word, unsigned op, unsigned arg);

static inline uint64_t iroha_word_guard(const Iroha_Context *ctx, uint32_t word, unsigned code) {
    unsigned op  = (code >> 1) & 31u;
    unsigned arg = code >> 6;
    uint64_t result;
    switch (op) {
    case IROHA_GUARD_MATCH:
        result = (word & iroha_guard_masks[iroha_guard_left[arg]]) == iroha_guard_masks[iroha_guard_right[arg]];
        break;
    case IROHA_GUARD_CLEAR:
        result = !(word & iroha_guard_masks[arg]);
        break;
    case IROHA_GUARD_FULL:
        result = !(~word & iroha_guard_masks[arg]);
        break;
    case IROHA_GUARD_SAME:
        result = iroha_guard_bits(word, iroha_guard_left[arg]) ==
                 iroha_guard_bits(word, iroha_guard_right[arg]);
        break;
    case IROHA_GUARD_BITS:
        result = iroha_guard_bits(word, arg);
        break;
    case IROHA_GUARD_BELOW:
        result = iroha_guard_bits(word, iroha_guard_left[arg]) < iroha_guard_right[arg];
        break;
    case IROHA_GUARD_TABLE: {
        unsigned index = iroha_guard_bits(word, iroha_guard_left[arg]);
        result = (iroha_guard_values[iroha_guard_right[arg]] >> index) & 1u;
        break;
    }
    case IROHA_GUARD_CONTEXTEQ:
        result = iroha_guard_context(ctx, iroha_guard_left[arg]) == iroha_guard_right[arg];
        break;
    case IROHA_GUARD_CONTEXTANY:
        result = !!(iroha_guard_context(ctx, iroha_guard_left[arg]) & iroha_guard_right[arg]);
        break;
    case IROHA_GUARD_CONTEXT:
        result = iroha_guard_context(ctx, arg);
        break;
    case IROHA_GUARD_FEATURE:
        result = IROHA_TEST(ctx->present.words, iroha_guard_features[arg]);
        break;
    case IROHA_GUARD_ALLOWED: {
        unsigned bit = iroha_guard_features[arg];
        result = IROHA_TEST(ctx->present.words, bit) || !IROHA_TEST(ctx->known.words, bit);
        break;
    }
    case IROHA_GUARD_LITERAL:
        result = iroha_guard_values[arg];
        break;
    default:
        result = iroha_guard_binary(ctx, word, op, arg);
        break;
    }
    if (code & 1u) {
        return !result;
    }
    return result;
}

static uint64_t iroha_guard_binary(const Iroha_Context *ctx, uint32_t word, unsigned op, unsigned arg) {
    uint32_t pair = iroha_guard_pairs[arg];
    uint64_t a    = iroha_word_guard(ctx, word, pair & 65535u);
    if (op == IROHA_GUARD_AND) {
        return a && iroha_word_guard(ctx, word, pair >> 16);
    }
    if (op == IROHA_GUARD_OR) {
        return a || iroha_word_guard(ctx, word, pair >> 16);
    }
    uint64_t b = iroha_word_guard(ctx, word, pair >> 16);
    switch (op) {
    case IROHA_GUARD_EQ:        return a == b;
    case IROHA_GUARD_LT:        return a < b;
    case IROHA_GUARD_ADD:       return a + b;
    case IROHA_GUARD_SUB:       return a - b;
    case IROHA_GUARD_MUL:       return a * b;
    case IROHA_GUARD_DIV:       return a / b;
    case IROHA_GUARD_MOD:       return a % b;
    case IROHA_GUARD_SHL:       return a << b;
    case IROHA_GUARD_SHR:       return a >> b;
    case IROHA_GUARD_MERGE:     return a | b;
    case IROHA_GUARD_INTERSECT: return a & b;
    case IROHA_GUARD_MEMBER:    return a < 64 && ((b >> a) & 1u);
    case IROHA_GUARD_SINGLE:    return (a & b) && !(a & (a - 1));
    default:                    return 0;
    }
}

Iroha_Error iroha_word_check(const Iroha_Context *ctx, unsigned slot,
                                    uint32_t word, Iroha_Fields *fields) {
    if (fields) {
        fields->bitness = ctx->bitness;
        fields->word    = word;
    }
    if (!(iroha_word_filter(slot) & 1u)) {
        return IROHA_ERROR_NONE;
    }
    unsigned program = iroha_word_program(IROHA_RANK(word_program, slot));
    unsigned end     = iroha_word_checks_starts[program + 1];
    for (unsigned i = iroha_word_checks_starts[program]; i < end; ++i) {
        unsigned check  = iroha_word_checks(i);
        int      action = iroha_guard_action[check];
        if (!fields && (action < 0 || action == IROHA_ERROR_FEATURE)) {
            continue;
        }
        uint64_t value = iroha_word_guard(ctx, word, iroha_guard_code[check]);
        if (action < 0) {
            uint32_t *out = (uint32_t *)((unsigned char *)fields + ~action);
            *out = (uint32_t)value;
        } else if (value) {
            return (Iroha_Error)action;
        }
    }
    return IROHA_ERROR_NONE;
}

static Iroha_Error iroha_word_should(Iroha_Architecture arch) {
    switch (arch) {
    case IROHA_ARM:
        return IROHA_ERROR_UNPREDICTABLE;
    default:
        return IROHA_ERROR_UNALLOCATED;
    }
}

static Iroha_Error iroha_word_missing(const Iroha_Context *ctx, Iroha_Opcode_Candidate *candidate) {
    if (candidate->form == 15409 && candidate->encoding == 0u) {
        candidate->form     = 15395;
        candidate->encoding = 1u;
        if (iroha_supports(ctx, candidate->form) != IROHA_NO) {
            return IROHA_ERROR_NONE;
        }
        return IROHA_ERROR_FEATURE;
    }
    if (candidate->form == 15409 && candidate->encoding == 1u) {
        candidate->form     = 15397;
        candidate->encoding = 1u;
        if (iroha_supports(ctx, candidate->form) != IROHA_NO) {
            return IROHA_ERROR_NONE;
        }
        return IROHA_ERROR_FEATURE;
    }
    if (candidate->form == 15410 && candidate->encoding == 0u) {
        candidate->form     = 15395;
        candidate->encoding = 1u;
        if (iroha_supports(ctx, candidate->form) != IROHA_NO) {
            return IROHA_ERROR_NONE;
        }
        return IROHA_ERROR_FEATURE;
    }
    if (candidate->form == 15410 && candidate->encoding == 1u) {
        candidate->form     = 15397;
        candidate->encoding = 1u;
        if (iroha_supports(ctx, candidate->form) != IROHA_NO) {
            return IROHA_ERROR_NONE;
        }
        return IROHA_ERROR_FEATURE;
    }
    if (candidate->form == 15412 && candidate->encoding == 0u) {
        candidate->form     = 15395;
        candidate->encoding = 1u;
        if (iroha_supports(ctx, candidate->form) != IROHA_NO) {
            return IROHA_ERROR_NONE;
        }
        return IROHA_ERROR_FEATURE;
    }
    if (candidate->form == 15412 && candidate->encoding == 1u) {
        candidate->form     = 15397;
        candidate->encoding = 1u;
        if (iroha_supports(ctx, candidate->form) != IROHA_NO) {
            return IROHA_ERROR_NONE;
        }
        return IROHA_ERROR_FEATURE;
    }
    return IROHA_ERROR_FEATURE;
}

static IROHA_INLINE unsigned iroha_direct_form(const Iroha_Context *ctx, uint32_t word,
                                                  unsigned *size) {
    switch (ctx->arch) {
    case IROHA_ARM: {
        if (!(iroha_word_allowed(ctx, 872u))) {
            return 0;
        }
        if (!(((ctx->bitness == 64u) || (ctx->thumb == 0u)) && (ctx->bitness == 64u))) {
            return 0;
        }
        unsigned key = ((word >> 21) & 2047u);
        *size = 4;
        unsigned id = iroha_direct_arm[key];
        const Iroha_ARM_Row *row = &iroha_direct_arm_rows[id];
        if ((word & row->mask) != row->match) {
            return 0;
        }
        unsigned choice = row->choice;
        unsigned form   = row->form;
        if (!choice) {
            return form;
        }
        unsigned guard = iroha_direct_arm_low_guard[choice];
        if (word & iroha_direct_arm_selector[choice]) {
            form  = iroha_direct_arm_alternate[choice];
            guard = iroha_direct_arm_high_guard[choice];
        }
        switch (guard) {
        case 1:
            if (!(iroha_guard_bits(word, 74u) < 5u)) {
                return 0;
            }
            break;
        case 2:
            if (((UINT64_C(16753531353454084096) >> iroha_guard_bits(word, 170u)) & 1u)) {
                return 0;
            }
            break;
        case 3:
            if ((iroha_guard_bits(word, 128u) == iroha_guard_bits(word, 138u))) {
                return 0;
            }
            break;
        case 4:
            if ((!((word & 992u) == 992u) && ((iroha_guard_bits(word, 128u) == iroha_guard_bits(word, 133u)) || (iroha_guard_bits(word, 133u) == iroha_guard_bits(word, 138u))))) {
                return 0;
            }
            break;
        case 5:
            if ((iroha_guard_bits(word, 128u) == iroha_guard_bits(word, 138u)) || (!((word & 992u) == 992u) && ((iroha_guard_bits(word, 128u) == iroha_guard_bits(word, 133u)) || (iroha_guard_bits(word, 133u) == iroha_guard_bits(word, 138u))))) {
                return 0;
            }
            break;
        case 6:
            if ((!((word & 992u) == 992u) && (iroha_guard_bits(word, 128u) == iroha_guard_bits(word, 133u)))) {
                return 0;
            }
            break;
        case 7:
            if (!((UINT64_C(196) >> iroha_guard_bits(word, 77u)) & 1u)) {
                return 0;
            }
            break;
        case 8:
            if (((iroha_guard_bits(word, 128u) == iroha_guard_bits(word, 144u)) || (iroha_guard_bits(word, 138u) == iroha_guard_bits(word, 144u))) || (!((word & 992u) == 992u) && (iroha_guard_bits(word, 133u) == iroha_guard_bits(word, 144u)))) {
                return 0;
            }
            break;
        case 9:
            if ((((UINT64_C(7530159316599308288) >> iroha_guard_bits(word, 170u)) & 1u) && !((word & 4194304u) == 4194304u)) || ((word & 64512u) == 64512u)) {
                return 0;
            }
            break;
        case 10:
            if (((word & 64512u) == 64512u)) {
                return 0;
            }
            break;
        }
        return form;
    }
    case IROHA_RISCV: {
        if (ctx->custom) {
            return 0;
        }
        if (!(iroha_word_allowed(ctx, 1423u))) {
            return 0;
        }
        if (!(iroha_word_allowed(ctx, 1281u) | iroha_word_allowed(ctx, 1276u))) {
            return 0;
        }
        if ((IROHA_TEST(ctx->present.words, IROHA_FEATURE_RISCV_E) == 1u)) {
            return 0;
        }
        unsigned wide = !((word & 3u) != 3u);
        *size = 2u + 2u * wide;
#if defined(__BMI2__) && defined(__clang__) && defined(__x86_64__)
        static const uint64_t masks[] = {
            64611u,
            64611u,
            64611u,
            3221254268u | IROHA_BIT(32),
        };
        uint64_t mask = masks[word & 3u];
        unsigned key  = (unsigned)_pext_u64(word | IROHA_BIT(32), mask);
#elif defined(__BMI2__)
        unsigned mask = 64611u;
        if (wide) {
            mask = 3221254268u;
        }
        unsigned key = _pext_u32(word, mask) + 1024u * wide;
#else
        unsigned narrow_key = ((word >> 0) & 3u) | ((word >> 3) & 12u) | ((word >> 6) & 1008u);
        unsigned wide_key   = ((word >> 2) & 31u) | ((word >> 7) & 224u) | ((word >> 22) & 768u);
        unsigned key = (narrow_key & (wide - 1u)) | ((wide_key + 1024u) & (0u - wide));
#endif
        unsigned id = iroha_direct_riscv[key];
        const Iroha_RISCV_Row *row = &iroha_direct_riscv_rows[id];
        unsigned allowed = (word | 1u) & row->exclude;
        if ((word & row->mask) || !allowed) {
            return 0;
        }
        unsigned high = (word & row->selector) != 0;
        return (uint16_t)(row->forms >> (16u * high));
    }
    default:
        return 0;
    }
}

typedef enum Iroha_Prefix_Role {
    IROHA_PREFIX_ROLE_NONE        = 0,
    IROHA_PREFIX_ROLE_OSZ         = 1,
    IROHA_PREFIX_ROLE_REP         = 2,
    IROHA_PREFIX_ROLE_ICE286      = 3,
    IROHA_PREFIX_ROLE_BRANCH      = 4,
    IROHA_PREFIX_ROLE_ASZ         = 5,
    IROHA_PREFIX_ROLE_LOCK        = 6,
    IROHA_PREFIX_ROLE_SEGMENT     = 7,
    IROHA_PREFIX_ROLE_DS2_PREFIX  = 8,
    IROHA_PREFIX_ROLE_DS3_PREFIX  = 9,
    IROHA_PREFIX_ROLE_IRAM_PREFIX = 10,
    IROHA_PREFIX_ROLE_COUNT       = 11,
} Iroha_Prefix_Role;

static inline unsigned iroha_prefix_role_values(unsigned i) {
    unsigned page  = i / 32u;
    unsigned lane  = i % 32u;
    unsigned entry = iroha_prefix_role_values_pages[page];
    unsigned width = entry & 3u;
    unsigned bit   = (entry >> 4) * 32u + lane * width;
    unsigned base  = ((entry >> 2) & 3u);
    return base + iroha_bits_at(iroha_prefix_role_values_packed, bit, width);
}

static inline unsigned iroha_prefix_role(unsigned i) {
    if (!IROHA_HAS(prefix_role, i)) {
        return 0u;
    }
    return iroha_prefix_role_values(IROHA_RANK(prefix_role, i));
}

static unsigned iroha_prefix_field(const Iroha_Context *ctx, unsigned byte, unsigned have_rep) {
    switch (byte) {
    case 0x26:
        return IROHA_PREFIX_ROLE_SEGMENT;
    case 0x2e:
        return IROHA_PREFIX_ROLE_SEGMENT;
    case 0x36:
        return IROHA_PREFIX_ROLE_SEGMENT;
    case 0x3e:
        return IROHA_PREFIX_ROLE_SEGMENT;
    case 0x63:
        return IROHA_PREFIX_ROLE_DS2_PREFIX;
    case 0x64:
        if (((iroha_byte_feature(ctx, IROHA_FEATURE_X86_I386, 1u) == 1u) && (iroha_byte_policy_prefixes_66_f0_only(ctx) == 0u))) {
            return IROHA_PREFIX_ROLE_SEGMENT;
        }
        return IROHA_PREFIX_ROLE_REP;
    case 0x65:
        if (((iroha_byte_feature(ctx, IROHA_FEATURE_X86_I386, 1u) == 1u) && (iroha_byte_policy_prefixes_66_f0_only(ctx) == 0u))) {
            return IROHA_PREFIX_ROLE_SEGMENT;
        }
        return IROHA_PREFIX_ROLE_REP;
    case 0x66:
        return IROHA_PREFIX_ROLE_OSZ;
    case 0x67:
        return IROHA_PREFIX_ROLE_ASZ;
    case 0xd6:
        return IROHA_PREFIX_ROLE_DS3_PREFIX;
    case 0xf0:
        return IROHA_PREFIX_ROLE_LOCK;
    case 0xf1:
        if (iroha_byte_policy_i86_aliases(ctx) == 1u) {
            return IROHA_PREFIX_ROLE_LOCK;
        }
        if (iroha_byte_feature(ctx, IROHA_FEATURE_X86_LOADALL286, 0u) == 1u) {
            return IROHA_PREFIX_ROLE_ICE286;
        }
        return IROHA_PREFIX_ROLE_IRAM_PREFIX;
    case 0xf2:
        if (have_rep && iroha_byte_policy_first_rep_prefix(ctx)) {
            return IROHA_PREFIX_ROLE_NONE;
        }
        return IROHA_PREFIX_ROLE_REP;
    case 0xf3:
        if (have_rep && iroha_byte_policy_first_rep_prefix(ctx)) {
            return IROHA_PREFIX_ROLE_NONE;
        }
        return IROHA_PREFIX_ROLE_REP;
    default:
        return IROHA_PREFIX_ROLE_NONE;
    }
}

static int iroha_prefix_mpx(const Iroha_Context *ctx) {
    return iroha_byte_feature(ctx, IROHA_FEATURE_X86_MPX, 0u);
}
