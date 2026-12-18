// Iroha instruction database
// The generator compiled me from the Iroha Instruction Database!
// Please don't edit me directly!  >//w//<
// Copyright (c) 2026 pushfq, anakatt, and contributors
// Database tables adapted for C by the Iroha generator.
// SPDX-License-Identifier: CC-BY-4.0
// https://creativecommons.org/licenses/by/4.0/

#ifndef IROHA_INTERNAL_H
#define IROHA_INTERNAL_H

#include "../include/iroha.h"

#include <string.h>
#if defined(_MSC_VER)

#include <intrin.h>
#endif
#if defined(__BMI2__)

#include <immintrin.h>
#endif
#if defined(_MSC_VER)

#define IROHA_NOINLINE __declspec(noinline)
#define IROHA_INLINE __forceinline
#elif defined(__GNUC__) || defined(__clang__)
#define IROHA_NOINLINE __attribute__((noinline))
#define IROHA_INLINE inline __attribute__((always_inline))
#else
#define IROHA_NOINLINE
#define IROHA_INLINE inline
#endif
#if defined(__GNUC__) && !defined(__clang__)
#define IROHA_GCC_NOINLINE IROHA_NOINLINE
#else
#define IROHA_GCC_NOINLINE
#endif
#if defined(__clang__) || defined(__GNUC__)
#define IROHA_HIDDEN __attribute__((visibility("hidden")))
#else
#define IROHA_HIDDEN
#endif
#if defined(__clang__) || defined(__GNUC__)
#define IROHA_PREFETCH(address) __builtin_prefetch((address), 0, 3)
#elif defined(_MSC_VER) && (defined(_M_X64) || defined(_M_IX86))

#include <xmmintrin.h>

#define IROHA_PREFETCH(address) _mm_prefetch((const char *)(address), _MM_HINT_T0)
#elif defined(_MSC_VER) && defined(_M_ARM64)
#define IROHA_PREFETCH(address) __prefetch(address)
#else
#define IROHA_PREFETCH(address) ((void)0)
#endif
#ifndef IROHA_ENABLE_SIMD_PROCESSING
#define IROHA_ENABLE_SIMD_PROCESSING 1
#endif
#if IROHA_ENABLE_SIMD_PROCESSING
#if defined(__AVX2__) || defined(_M_AVX2)
#define IROHA_AVX2 1

#include <immintrin.h>
#elif defined(__SSE2__) || defined(_M_X64) || (defined(_M_IX86_FP) && _M_IX86_FP >= 2)

#define IROHA_SSE2 1

#include <emmintrin.h>
#elif defined(__ARM_NEON) || defined(__ARM_NEON__) || defined(_M_ARM64)

#define IROHA_NEON 1

#include <arm_neon.h>
#elif defined(__wasm_simd128__)

#define IROHA_WASM_SIMD 1

#include <wasm_simd128.h>
#endif
#endif

static inline int iroha_projection_mode(const Iroha_Context *ctx) {
    return ctx->bitness == 64 && (!ctx->stack_width || ctx->stack_width == 64);
}

#define IROHA_COUNT(a) (sizeof(a) / sizeof((a)[0]))
#define IROHA_WORD(i) ((i) >> 6)
#define IROHA_WORDS(n) IROHA_WORD((n) + 63u)
#define IROHA_BIT(i) (UINT64_C(1) << ((i) & 63u))
#define IROHA_TEST(words, i) iroha_test_bit((words), (i))
#define IROHA_HAS(name, i) ((iroha_##name##_bits[(i) >> 5] >> ((i) & 31)) & 1u)

static inline int iroha_in_range(unsigned value, unsigned first, unsigned count) {
    return value - first < count;
}

static inline int iroha_matches(unsigned wanted, unsigned actual) {
    return !wanted || wanted == actual;
}

static inline uint64_t iroha_low_mask(unsigned width) {
    if (width >= 64) {
        return UINT64_MAX;
    }
    return IROHA_BIT(width) - 1;
}

static inline unsigned iroha_test_bit(const uint64_t *words, unsigned bit) {
    return (words[IROHA_WORD(bit)] & IROHA_BIT(bit)) != 0;
}

static inline unsigned iroha_bits_at(const uint32_t *words, unsigned bit, unsigned width) {
    words += bit >> 5;
    uint64_t pair = words[0] | (uint64_t)words[1] << 32;
    return (unsigned)((pair >> (bit & 31)) & ((UINT64_C(1) << width) - 1));
}

static inline unsigned iroha_packed(const uint32_t *words, unsigned index, unsigned width) {
    return iroha_bits_at(words, index * width, width);
}

static inline unsigned iroha_popcount32(uint32_t x) {
#if defined(__GNUC__) || defined(__clang__)
    return (unsigned)__builtin_popcount(x);
#else
    static const uint8_t counts[16] = {0, 1, 1, 2, 1, 2, 2, 3, 1, 2, 2, 3, 2, 3, 3, 4};
    unsigned count = 0;
    for (unsigned i = 0; i < 32; i += 4) {
        count += counts[(x >> i) & 15];
    }
    return count;
#endif
}

static inline unsigned iroha_first_bit(uint64_t bits) {
#if defined(__GNUC__) || defined(__clang__)
    return (unsigned)__builtin_ctzll(bits);
#elif defined(_MSC_VER) && (defined(_M_X64) || defined(_M_ARM64))
    unsigned long bit;
    _BitScanForward64(&bit, bits);
    return (unsigned)bit;
#else
    uint64_t below = (bits & (0 - bits)) - 1;
    return iroha_popcount32((uint32_t)below) + iroha_popcount32((uint32_t)(below >> 32));
#endif
}

#define IROHA_RANK(name, i) (iroha_##name##_rank[(i) >> 5] + \
    iroha_popcount32(iroha_##name##_bits[(i) >> 5] & ((1u << ((i) & 31)) - 1)))

typedef struct Iroha_Arch {
    uint16_t start;
    uint16_t count;
    uint16_t bitness;
} Iroha_Arch;

IROHA_HIDDEN extern const Iroha_Arch iroha_arches[3];

typedef struct Iroha_Routine_Info {
    uint32_t      status;
    uint32_t      id;
    Iroha_Routine routine;
} Iroha_Routine_Info;

enum {
    IROHA_INTEGER   = 1,
    IROHA_INPUT     = 2,
    IROHA_OUTPUT    = 4,
    IROHA_PARAMETER = 8,
    IROHA_ARRAY     = 16,
    IROHA_RESULT    = 128,
};

typedef enum Iroha_Kind {
    IROHA_KIND_MISSING     = 0,
    IROHA_KIND_INSTRUCTION = 1,
    IROHA_KIND_FUNCTION    = 2,
    IROHA_KIND_SUBROUTINE  = 3,
    IROHA_KIND_BEHAVIOUR   = 4,
    IROHA_KIND_PROCEDURE   = 5,
    IROHA_KIND_SERVICE     = 6,
    IROHA_KIND_SPACE       = 7,
    IROHA_KIND_PARAMETER   = 8,
    IROHA_KIND_BEFORE      = 9,
    IROHA_KIND_BETWEEN     = 10,
    IROHA_KIND_AFTER       = 11,
    IROHA_KIND_OUTLINE     = 12,
} Iroha_Kind;

#define IROHA_ROUTINE_COUNT 8170u
#define IROHA_LITERAL_COMPONENTS 4u

IROHA_HIDDEN extern const uint32_t iroha_iform_to_routine_bits[623];

IROHA_HIDDEN extern const uint16_t iroha_iform_to_routine_rank[623];

IROHA_HIDDEN extern const uint32_t iroha_iform_to_routine_pages[257];

IROHA_HIDDEN extern const uint32_t iroha_iform_to_routine_packed[1558];

static inline unsigned iroha_iform_to_routine(unsigned i) {
    unsigned page  = i / 32u;
    unsigned lane  = i % 32u;
    unsigned entry = iroha_iform_to_routine_pages[page];
    unsigned width = entry & 15u;
    unsigned bit   = (entry >> 17) * 32u + lane * width;
    unsigned base  = ((entry >> 4) & 8191u) + (lane - 32u) * 1u;
    return base + iroha_bits_at(iroha_iform_to_routine_packed, bit, width);
}

IROHA_HIDDEN extern const uint32_t iroha_routine_profile_data[2810];

static inline unsigned iroha_routine_profile(unsigned i) {
    return iroha_packed(iroha_routine_profile_data, i, 11u);
}

IROHA_HIDDEN extern const uint32_t iroha_routine_size_pages[256];

IROHA_HIDDEN extern const uint32_t iroha_routine_size_packed[1933];

static inline unsigned iroha_routine_size(unsigned i) {
    unsigned page  = i / 32u;
    unsigned lane  = i % 32u;
    unsigned entry = iroha_routine_size_pages[page];
    unsigned width = entry & 15u;
    unsigned bit   = (entry >> 10) * 32u + lane * width;
    unsigned base  = ((entry >> 4) & 63u);
    return base + iroha_bits_at(iroha_routine_size_packed, bit, width);
}

typedef struct Iroha_Profile {
    uint16_t slots;
    uint8_t  arity;
    uint8_t  kind;
    uint16_t nodes;
} Iroha_Profile;

IROHA_HIDDEN extern const Iroha_Profile iroha_profiles[1842];

IROHA_HIDDEN extern const uint32_t iroha_ir_alias_bits[256];

IROHA_HIDDEN extern const uint16_t iroha_ir_alias_rank[256];

IROHA_HIDDEN extern const uint16_t iroha_ir_targets[484];

IROHA_HIDDEN extern const uint32_t iroha_ir_start_pages[61];

IROHA_HIDDEN extern const uint32_t iroha_ir_start_packed[2806];

static inline unsigned iroha_ir_start(unsigned i) {
    unsigned page  = i / 128u;
    unsigned lane  = i % 128u;
    unsigned entry = iroha_ir_start_pages[page];
    unsigned width = entry & 15u;
    unsigned bit   = (entry >> 22) * 128u + lane * width;
    unsigned base  = ((entry >> 4) & 262143u) + (lane - 128u) * 4u;
    return base + iroha_bits_at(iroha_ir_start_packed, bit, width);
}

#define IROHA_FRAGMENT_DEPTH 8u

IROHA_HIDDEN extern const uint8_t iroha_ir[202642];

typedef struct Iroha_Cursor {
    uint32_t at;
    uint32_t index;
    uint16_t pc;
    uint16_t depth;
    uint32_t resume[IROHA_FRAGMENT_DEPTH];
    uint16_t end[IROHA_FRAGMENT_DEPTH];
} Iroha_Cursor;

static inline unsigned iroha_routine_offset(unsigned id) {
    unsigned before = IROHA_RANK(ir_alias, id);
    if (IROHA_HAS(ir_alias, id)) {
        return iroha_ir_start(iroha_ir_targets[before]);
    }
    return iroha_ir_start(id - before);
}

static inline Iroha_Routine_Info iroha_routine_by_id(uint32_t id) {
    Iroha_Routine_Info info = {0};
    if (id >= IROHA_ROUTINE_COUNT) {
        info.status = IROHA_INVALID;
        return info;
    }

    if (!id) {
        info.status = IROHA_MISSING_SEMANTICS;
        return info;
    }

    info.status     = IROHA_OK;
    info.id         = id;
    Iroha_Profile p = iroha_profiles[iroha_routine_profile(id)];
    info.routine    = (Iroha_Routine){
        iroha_routine_offset(id), iroha_routine_size(id), p.slots, p.arity, p.kind, p.nodes};
    return info;
}

static inline Iroha_Routine_Info iroha_routine(int iform) {
    if ((unsigned)iform >= IROHA_IFORM_COUNT) {
        return (Iroha_Routine_Info){.status = IROHA_INVALID};
    }

    return iroha_routine_by_id(
        iroha_iform_to_routine(IROHA_RANK(iform_to_routine, (unsigned)iform)));
}

typedef enum Iroha_Scalar {
    IROHA_SCALAR_NONE      = 0,
    IROHA_SCALAR_WORD      = 1,
    IROHA_SCALAR_SHIFT     = 2,
    IROHA_SCALAR_DIVIDE    = 3,
    IROHA_SCALAR_COMPARE   = 4,
    IROHA_SCALAR_SIGNED    = 5,
    IROHA_SCALAR_UNARY     = 6,
    IROHA_SCALAR_PREDICATE = 7,
    IROHA_SCALAR_INTEGER   = 8,
    IROHA_SCALAR_MERGE     = 9,
    IROHA_SCALAR_SLICE     = 10,
    IROHA_SCALAR_RESIZE    = 11,
    IROHA_SCALAR_INSERT    = 12,
} Iroha_Scalar;

IROHA_HIDDEN extern const uint64_t iroha_reference_inputs[2];

typedef struct Iroha_Rule {
    uint8_t inputs;
    uint8_t result;
    uint8_t scalar;
} Iroha_Rule;

IROHA_HIDDEN extern const Iroha_Rule iroha_rules[IROHA_OP_EFFECT + 1];

IROHA_HIDDEN int iroha_is_branch(unsigned op);

IROHA_HIDDEN int iroha_decode_node(Iroha_Cursor *pc, uint32_t end, Iroha_Node *n, uint64_t *components);

IROHA_HIDDEN int iroha_describe(Iroha_Node *n);

static inline Iroha_Node iroha_operation(Iroha_Routine r, Iroha_Cursor *cursor, uint64_t *components) {
    Iroha_Node node = {0};
    if (cursor->pc >= r.size || !iroha_decode_node(cursor, r.size, &node, components)) {
        return (Iroha_Node){0};
    }

    if (!iroha_describe(&node)) {
        return (Iroha_Node){0};
    }

    return node;
}

IROHA_HIDDEN Iroha_Decoded iroha_graph(Iroha_Routine_Info info, Iroha_Node *nodes, uint32_t capacity);
#if defined(IROHA_AVX2) || defined(IROHA_SSE2)
#if defined(IROHA_AVX2)

#define IROHA_X86(name)         _mm256_##name
#else
#define IROHA_X86(name)         _mm_##name
#endif
#endif

static inline Iroha_Value iroha_value(uint64_t bits, unsigned width) {
    if (width > 64 && width != IROHA_UNSIZED) {
        return (Iroha_Value){0};
    }

    return (Iroha_Value){bits & iroha_low_mask(width), (uint8_t)width};
}

IROHA_HIDDEN unsigned iroha_scalar_kind(unsigned op);

IROHA_HIDDEN unsigned iroha_result_width(unsigned kind, unsigned x, unsigned y);

IROHA_HIDDEN unsigned iroha_slice_width(Iroha_Value high, Iroha_Value low);

IROHA_HIDDEN unsigned iroha_cast_width(Iroha_Value size);

IROHA_HIDDEN Iroha_Value iroha_bit_count(unsigned op, Iroha_Value x);

IROHA_HIDDEN Iroha_Value iroha_binary(unsigned op, unsigned kind, Iroha_Value x, Iroha_Value y);

IROHA_HIDDEN Iroha_Value iroha_scalar_eval(unsigned op, unsigned kind, const Iroha_Value *x,
                                     const Iroha_Value *y, const Iroha_Value *z);

IROHA_HIDDEN Iroha_Value iroha_compute(unsigned op, const Iroha_Value *values, uint32_t x, uint32_t y,
                                 uint32_t z);

IROHA_HIDDEN unsigned iroha_math_op(uint64_t key);

#define IROHA_VLEN_FIRST 392u
#define IROHA_VLEN_COUNT 145u

IROHA_HIDDEN extern const uint32_t iroha_chip_vlen_data[51];

static inline unsigned iroha_chip_vlen(unsigned i) {
    return iroha_packed(iroha_chip_vlen_data, i, 11u);
}

#define IROHA_ENCODING_FIELDS (offsetof(Iroha_Fields, no_track) + 1u)

IROHA_HIDDEN extern const uint16_t iroha_access_offsets[29];

IROHA_HIDDEN extern const uint8_t iroha_field_slots[95];

IROHA_HIDDEN extern const uint16_t iroha_field_symbols[29];

IROHA_HIDDEN extern const uint8_t iroha_access_field[20];

IROHA_HIDDEN extern const uint8_t iroha_access_value[20];

IROHA_HIDDEN extern const uint8_t iroha_access_accept[20];

IROHA_HIDDEN extern const uint8_t iroha_access_starts[16];

IROHA_HIDDEN extern const uint8_t iroha_access_bases[15];

IROHA_HIDDEN extern const uint8_t iroha_access_variants[43];

#define IROHA_ACTIVE_START 22534u
#define IROHA_ACTIVE_END 61741u

IROHA_HIDDEN extern const uint32_t iroha_op_offset_bits[623];

IROHA_HIDDEN extern const uint16_t iroha_op_offset_rank[623];

IROHA_HIDDEN extern const uint32_t iroha_op_offset_pages[60];

IROHA_HIDDEN extern const uint32_t iroha_op_offset_packed[127];

IROHA_HIDDEN extern const uint32_t iroha_alternate_forms_pages[163];

IROHA_HIDDEN extern const uint32_t iroha_alternate_forms_packed[393];

static inline unsigned iroha_alternate_forms(unsigned i) {
    unsigned page  = i / 16u;
    unsigned lane  = i % 16u;
    unsigned entry = iroha_alternate_forms_pages[page];
    unsigned width = entry & 15u;
    unsigned bit   = (entry >> 19) * 16u + lane * width;
    unsigned base  = ((entry >> 4) & 32767u) + (lane - 16u) * 1u;
    return base + iroha_bits_at(iroha_alternate_forms_packed, bit, width);
}

IROHA_HIDDEN extern const uint32_t iroha_conditional_forms_pages[351];

IROHA_HIDDEN extern const uint32_t iroha_conditional_forms_packed[420];

static inline unsigned iroha_conditional_forms(unsigned i) {
    unsigned page  = i / 16u;
    unsigned lane  = i % 16u;
    unsigned entry = iroha_conditional_forms_pages[page];
    unsigned width = entry & 15u;
    unsigned bit   = (entry >> 19) * 16u + lane * width;
    unsigned base  = ((entry >> 4) & 32767u) + (lane - 16u) * 1u;
    return base + iroha_bits_at(iroha_conditional_forms_packed, bit, width);
}

IROHA_HIDDEN extern const uint32_t iroha_conditional_bits[705];

IROHA_HIDDEN extern const uint16_t iroha_conditional_rank[705];

IROHA_HIDDEN extern const uint16_t iroha_map_lists_starts[288];

IROHA_HIDDEN extern const uint8_t iroha_map_lists[457];

IROHA_HIDDEN extern const uint16_t iroha_checks_starts[169];

IROHA_HIDDEN extern const uint8_t iroha_checks[322];

IROHA_HIDDEN extern const uint8_t iroha_map_space[242];

IROHA_HIDDEN extern const uint8_t iroha_map_selector[242];

IROHA_HIDDEN extern const uint8_t iroha_map_checks[242];

IROHA_HIDDEN extern const uint8_t iroha_reject_arch[177];

IROHA_HIDDEN extern const uint8_t iroha_reject_error[177];

IROHA_HIDDEN extern const uint8_t iroha_reject_stage[177];

IROHA_HIDDEN extern const uint8_t iroha_reject_attached[177];

IROHA_HIDDEN extern const uint16_t iroha_reject_guard[177];

IROHA_HIDDEN extern const uint8_t iroha_escape_arch[18];

IROHA_HIDDEN extern const uint16_t iroha_escape_code[18];

IROHA_HIDDEN extern const uint8_t iroha_escape_size[18];

IROHA_HIDDEN extern const uint8_t iroha_escape_space[18];

IROHA_HIDDEN extern const uint8_t iroha_escape_map[18];

IROHA_HIDDEN extern const uint8_t iroha_escape_flags[18];

IROHA_HIDDEN extern const uint8_t iroha_escape_units[18];

IROHA_HIDDEN extern const uint8_t iroha_escape_mask[18];

IROHA_HIDDEN extern const uint8_t iroha_escape_next[18];

IROHA_HIDDEN extern const uint16_t iroha_escape_guard[18];

IROHA_HIDDEN extern const uint8_t iroha_error_flags[78];

IROHA_HIDDEN extern const uint32_t iroha_mnemonic_bits[623];

IROHA_HIDDEN extern const uint16_t iroha_mnemonic_rank[623];

IROHA_HIDDEN extern const uint32_t iroha_first_form_delta_bits[236];

IROHA_HIDDEN extern const uint16_t iroha_first_form_delta_rank[236];

IROHA_HIDDEN extern const uint32_t iroha_first_form_delta_pages[241];

IROHA_HIDDEN extern const uint32_t iroha_first_form_delta_packed[484];

#define IROHA_INDEX_CARRY IROHA_REG_ARM_C
#define IROHA_BYTE_ARCH 0u
#define IROHA_WORD_STREAM 1

enum {
    IROHA_KEY_ADD_WITH_CARRY = 159,
    IROHA_KEY_POPPAR         = 4,
    IROHA_KEY_SRC            = 47,
    IROHA_KEY_DST            = 48,
    IROHA_KEY_NF             = 138,
    IROHA_KEY_SPACE          = 824,
    IROHA_KEY_CAT            = 1,
    IROHA_KEY_ADDRESS        = 112,
    IROHA_KEY_NUMBER         = 160,
    IROHA_KEY_FAULTS         = 1212,
    IROHA_KEY_REGISTER       = 1020,
    IROHA_KEY_POPCNT         = 150,
    IROHA_KEY_LEADZ          = 5,
    IROHA_KEY_TRAILZ         = 149,
    IROHA_KEY_ROL            = 3,
    IROHA_KEY_ROR            = 2,
    IROHA_KEY_SAR            = 148,
    IROHA_KEY_SDIV           = 144,
    IROHA_KEY_SREM           = 145,
    IROHA_KEY_UDIV           = 141,
    IROHA_KEY_UREM           = 142,
    IROHA_KEY_IANY           = 196,
    IROHA_KEY_FORMAT         = 549,
    IROHA_KEY_FEATURE        = 102,
    IROHA_KEY_SEGMENT        = 111,
    IROHA_KEY_BASE           = 551,
    IROHA_KEY_INDEX          = 552,
    IROHA_KEY_DISP           = 235,
    IROHA_KEY_SCALE          = 553,
    IROHA_KEY_MATCH          = 1028,
    IROHA_KEY_ENCODINGS      = 1027,
    IROHA_KEY_FP_COMPARE     = 200,
    IROHA_KEY_FAULT          = 58,
    IROHA_KEY_TRAP           = 140,
    IROHA_KEY_OPCODE         = 46,
    IROHA_KEY_BITNESS        = 107,
    IROHA_KEY_OPERAND_SIZE   = 814,
    IROHA_KEY_ADDRESS_SIZE   = 270,
    IROHA_KEY_LENGTH         = 1144,
    IROHA_KEY_SME_MAX_SVL    = 1201,
};

typedef struct Iroha_View {
    uint32_t bits;
    uint16_t offset;
    uint8_t  arch;
    uint8_t  flags;
    uint8_t  file;
    uint8_t  reg_class;
} Iroha_View;

IROHA_HIDDEN extern const uint8_t iroha_reg_width[1281];

IROHA_HIDDEN extern const uint8_t iroha_reg_high[1281];

IROHA_HIDDEN extern const uint8_t iroha_reg_offset[1281];

IROHA_HIDDEN extern const uint8_t iroha_reg_kind[1281];

IROHA_HIDDEN extern const uint32_t iroha_reg_displacement_bits[41];

IROHA_HIDDEN extern const uint16_t iroha_reg_displacement_rank[41];

IROHA_HIDDEN extern const uint32_t iroha_reg_displacement_values_pages[35];

IROHA_HIDDEN extern const uint32_t iroha_reg_displacement_values_packed[73];

static inline unsigned iroha_reg_displacement_values(unsigned i) {
    unsigned page  = i / 16u;
    unsigned lane  = i % 16u;
    unsigned entry = iroha_reg_displacement_values_pages[page];
    unsigned width = entry & 15u;
    unsigned bit   = (entry >> 12) * 16u + lane * width;
    unsigned base  = ((entry >> 4) & 255u);
    return base + iroha_bits_at(iroha_reg_displacement_values_packed, bit, width);
}

static inline unsigned iroha_reg_displacement(unsigned i) {
    if (!IROHA_HAS(reg_displacement, i)) {
        return 0u;
    }
    return iroha_reg_displacement_values(IROHA_RANK(reg_displacement, i));
}

IROHA_HIDDEN extern const uint8_t iroha_reg_arch[102];

IROHA_HIDDEN extern const uint8_t iroha_reg_flags[102];

IROHA_HIDDEN extern const uint8_t iroha_reg_file[102];

IROHA_HIDDEN extern const uint8_t iroha_reg_class[102];

IROHA_HIDDEN extern const uint32_t iroha_reg_bits[66];

IROHA_HIDDEN extern const uint32_t iroha_reg_numbers[111];

IROHA_HIDDEN extern const uint16_t iroha_reg_back[208];

IROHA_HIDDEN extern const uint32_t iroha_reg_view_pages[462];

IROHA_HIDDEN extern const uint32_t iroha_reg_view_packed[3280];

static inline unsigned iroha_reg_view(unsigned i) {
    unsigned page  = i / 32u;
    unsigned lane  = i % 32u;
    unsigned entry = iroha_reg_view_pages[page];
    unsigned width = entry & 15u;
    unsigned bit   = (entry >> 15) * 32u + lane * width;
    unsigned base  = ((entry >> 4) & 2047u);
    return base + iroha_bits_at(iroha_reg_view_packed, bit, width);
}

IROHA_HIDDEN extern const uint32_t iroha_reg_delta_bits[462];

IROHA_HIDDEN extern const uint16_t iroha_reg_delta_rank[462];

IROHA_HIDDEN extern const uint8_t iroha_reg_delta_data[4513];

static inline unsigned iroha_reg_delta(unsigned i) {
    return iroha_reg_delta_data[i];
}

#define IROHA_REG_MAX_WIDTH 2048u

IROHA_HIDDEN extern const uint32_t iroha_reg_width_key_bits[65];

IROHA_HIDDEN extern const uint8_t iroha_reg_width_key_rank[65];

IROHA_HIDDEN extern const uint32_t iroha_reg_width_key_values_data[4];

static inline unsigned iroha_reg_width_key_values(unsigned i) {
    return iroha_packed(iroha_reg_width_key_values_data, i, 7u);
}

static inline unsigned iroha_reg_width_key(unsigned i) {
    if (!IROHA_HAS(reg_width_key, i)) {
        return 0u;
    }
    return iroha_reg_width_key_values(IROHA_RANK(reg_width_key, i));
}

IROHA_HIDDEN extern const uint8_t iroha_reg_offset_key[97];

IROHA_HIDDEN extern const uint8_t iroha_reg_slot[117];

IROHA_HIDDEN extern const uint16_t iroha_reg_change[204];

IROHA_HIDDEN extern const uint32_t iroha_reg_layout_bits[101];

IROHA_HIDDEN extern const uint16_t iroha_reg_layout_rank[101];

IROHA_HIDDEN extern const uint32_t iroha_reg_layout_values_pages[21];

IROHA_HIDDEN extern const uint32_t iroha_reg_layout_values_packed[56];

static inline unsigned iroha_reg_layout_values(unsigned i) {
    unsigned page  = i / 16u;
    unsigned lane  = i % 16u;
    unsigned entry = iroha_reg_layout_values_pages[page];
    unsigned width = entry & 15u;
    unsigned bit   = (entry >> 12) * 16u + lane * width;
    unsigned base  = ((entry >> 4) & 255u) + (lane - 16u) * 1u;
    return base + iroha_bits_at(iroha_reg_layout_values_packed, bit, width);
}

static inline unsigned iroha_reg_layout(unsigned i) {
    if (!IROHA_HAS(reg_layout, i)) {
        return 0u;
    }
    return iroha_reg_layout_values(IROHA_RANK(reg_layout, i));
}

IROHA_HIDDEN extern const uint16_t iroha_reg_family_pages[116];

IROHA_HIDDEN extern const uint32_t iroha_reg_family_packed[478];

static inline unsigned iroha_reg_family(unsigned i) {
    unsigned page  = i / 128u;
    unsigned lane  = i % 128u;
    unsigned entry = iroha_reg_family_pages[page];
    unsigned width = entry & 15u;
    unsigned bit   = (entry >> 4) * 128u + lane * width;
    unsigned base  = ((entry >> 4) & 0u);
    return base + iroha_bits_at(iroha_reg_family_packed, bit, width);
}

#define IROHA_REG_STRIDE 20u

static inline Iroha_View iroha_view(uint32_t reg) {
    unsigned i = iroha_reg_view(reg);
    unsigned k = iroha_reg_kind[i];
    return (Iroha_View){iroha_reg_bits[iroha_reg_width[i]], iroha_reg_offset[i],
                        iroha_reg_arch[k], iroha_reg_flags[k], iroha_reg_file[k], iroha_reg_class[k]};
}

static inline unsigned iroha_reg_value(unsigned reg) {
    return (reg + iroha_reg_delta(IROHA_RANK(reg_delta, reg))) & 255u;
}

static inline uint16_t iroha_reg_base(uint32_t reg) {
    unsigned i    = iroha_reg_view(reg);
    unsigned back = iroha_reg_back[iroha_reg_displacement(i)];
    if (!iroha_reg_file[iroha_reg_kind[i]]) {
        back += iroha_reg_value(reg);
    }
    return (uint16_t)(reg - back);
}

static inline uint32_t iroha_reg_number(uint32_t reg) {
    unsigned i = iroha_reg_view(reg);
    if (!iroha_reg_file[iroha_reg_kind[i]]) {
        return 0;
    }
    return iroha_reg_numbers[iroha_reg_high[i]] | iroha_reg_value(reg);
}

IROHA_HIDDEN extern const uint32_t iroha_shape_format_pages[87];

IROHA_HIDDEN extern const uint32_t iroha_shape_format_packed[1616];

static inline unsigned iroha_shape_format(unsigned i) {
    unsigned page  = i / 64u;
    unsigned lane  = i % 64u;
    unsigned entry = iroha_shape_format_pages[page];
    unsigned width = entry & 15u;
    unsigned bit   = (entry >> 15) * 64u + lane * width;
    unsigned base  = ((entry >> 4) & 2047u);
    return base + iroha_bits_at(iroha_shape_format_packed, bit, width);
}

IROHA_HIDDEN extern const uint32_t iroha_shape_binding_pages[87];

IROHA_HIDDEN extern const uint32_t iroha_shape_binding_packed[1284];

static inline unsigned iroha_shape_binding(unsigned i) {
    unsigned page  = i / 64u;
    unsigned lane  = i % 64u;
    unsigned entry = iroha_shape_binding_pages[page];
    unsigned width = entry & 15u;
    unsigned bit   = (entry >> 14) * 64u + lane * width;
    unsigned base  = ((entry >> 4) & 1023u);
    return base + iroha_bits_at(iroha_shape_binding_packed, bit, width);
}

IROHA_HIDDEN extern const uint32_t iroha_shape_role_pages[87];

IROHA_HIDDEN extern const uint32_t iroha_shape_role_packed[1030];

static inline unsigned iroha_shape_role(unsigned i) {
    unsigned page  = i / 64u;
    unsigned lane  = i % 64u;
    unsigned entry = iroha_shape_role_pages[page];
    unsigned width = entry & 7u;
    unsigned bit   = (entry >> 10) * 64u + lane * width;
    unsigned base  = ((entry >> 3) & 127u);
    return base + iroha_bits_at(iroha_shape_role_packed, bit, width);
}

IROHA_HIDDEN extern const uint16_t iroha_shape_access_pages[87];

IROHA_HIDDEN extern const uint32_t iroha_shape_access_packed[592];

static inline unsigned iroha_shape_access(unsigned i) {
    unsigned page  = i / 64u;
    unsigned lane  = i % 64u;
    unsigned entry = iroha_shape_access_pages[page];
    unsigned width = entry & 7u;
    unsigned bit   = (entry >> 5) * 64u + lane * width;
    unsigned base  = ((entry >> 3) & 3u);
    return base + iroha_bits_at(iroha_shape_access_packed, bit, width);
}

IROHA_HIDDEN extern const uint32_t iroha_width_bits[48];

IROHA_HIDDEN extern const uint32_t iroha_width_variants[165];

IROHA_HIDDEN extern const uint8_t iroha_width_kind[165];

IROHA_HIDDEN extern const uint8_t iroha_width_element[165];

IROHA_HIDDEN extern const uint16_t iroha_width_lanes[165];

IROHA_HIDDEN extern const uint8_t iroha_width_ieee[165];

IROHA_HIDDEN extern const uint32_t iroha_width_conversion_bits[6];

IROHA_HIDDEN extern const uint8_t iroha_width_conversion_rank[6];

IROHA_HIDDEN extern const uint8_t iroha_width_conversion_values_pages[1];

IROHA_HIDDEN extern const uint32_t iroha_width_conversion_values_packed[2];

static inline unsigned iroha_width_conversion_values(unsigned i) {
    unsigned page  = i / 32u;
    unsigned lane  = i % 32u;
    unsigned entry = iroha_width_conversion_values_pages[page];
    unsigned width = entry & 1u;
    unsigned bit   = (entry >> 7) * 32u + lane * width;
    unsigned base  = ((entry >> 1) & 63u) + (lane - 32u) * 1u;
    return base + iroha_bits_at(iroha_width_conversion_values_packed, bit, width);
}

static inline unsigned iroha_width_conversion(unsigned i) {
    if (!IROHA_HAS(width_conversion, i)) {
        return 0u;
    }
    return iroha_width_conversion_values(IROHA_RANK(width_conversion, i));
}

#define IROHA_CONVERSION_TYPES 1

typedef uint8_t Iroha_Conversion_Types[8];

IROHA_HIDDEN extern const Iroha_Conversion_Types iroha_conversion_type[22];

IROHA_HIDDEN extern const uint8_t iroha_format_bits[1339];

IROHA_HIDDEN extern const uint16_t iroha_format_stride[1339];

IROHA_HIDDEN extern const uint8_t iroha_format_variants[1339];

IROHA_HIDDEN extern const uint16_t iroha_format_detail[1339];

IROHA_HIDDEN extern const uint8_t iroha_format_pack[1339];

IROHA_HIDDEN extern const uint32_t iroha_format_memory_bits[42];

IROHA_HIDDEN extern const uint8_t iroha_format_memory_rank[42];

IROHA_HIDDEN extern const uint32_t iroha_format_memory_values_data[13];

static inline unsigned iroha_format_memory_values(unsigned i) {
    return iroha_packed(iroha_format_memory_values_data, i, 5u);
}

static inline unsigned iroha_format_memory(unsigned i) {
    if (!IROHA_HAS(format_memory, i)) {
        return 0u;
    }
    return iroha_format_memory_values(IROHA_RANK(format_memory, i));
}

IROHA_HIDDEN extern const uint8_t iroha_memory_start[29];

IROHA_HIDDEN extern const uint8_t iroha_memory_shift[29];

IROHA_HIDDEN extern const uint8_t iroha_memory_mask[29];

IROHA_HIDDEN extern const uint8_t iroha_memory_atomic_bytes[29];

IROHA_HIDDEN extern const uint8_t iroha_memory_whole[29];

IROHA_HIDDEN extern const uint8_t iroha_memory_alignment[29];

IROHA_HIDDEN extern const uint8_t iroha_memory_exclusive[29];

IROHA_HIDDEN extern const uint8_t iroha_memory_misalignable[29];

IROHA_HIDDEN extern const uint8_t iroha_memory_nontemporal[29];

IROHA_HIDDEN extern const uint8_t iroha_memory_orders[11];

IROHA_HIDDEN extern const uint32_t iroha_binding_reg_bits[28];

IROHA_HIDDEN extern const uint16_t iroha_binding_reg_rank[28];

IROHA_HIDDEN extern const uint32_t iroha_binding_reg_values_pages[17];

IROHA_HIDDEN extern const uint32_t iroha_binding_reg_values_packed[84];

static inline unsigned iroha_binding_reg_values(unsigned i) {
    unsigned page  = i / 16u;
    unsigned lane  = i % 16u;
    unsigned entry = iroha_binding_reg_values_pages[page];
    unsigned width = entry & 15u;
    unsigned bit   = (entry >> 18) * 16u + lane * width;
    unsigned base  = ((entry >> 4) & 16383u);
    return base + iroha_bits_at(iroha_binding_reg_values_packed, bit, width);
}

static inline unsigned iroha_binding_reg(unsigned i) {
    if (!IROHA_HAS(binding_reg, i)) {
        return 0u;
    }
    return iroha_binding_reg_values(IROHA_RANK(binding_reg, i));
}

IROHA_HIDDEN extern const uint32_t iroha_binding_name_bits[28];

IROHA_HIDDEN extern const uint16_t iroha_binding_name_rank[28];

IROHA_HIDDEN extern const uint32_t iroha_binding_name_values_pages[21];

IROHA_HIDDEN extern const uint32_t iroha_binding_name_values_packed[195];

static inline unsigned iroha_binding_name_values(unsigned i) {
    unsigned page  = i / 32u;
    unsigned lane  = i % 32u;
    unsigned entry = iroha_binding_name_values_pages[page];
    unsigned width = entry & 15u;
    unsigned bit   = (entry >> 10) * 32u + lane * width;
    unsigned base  = ((entry >> 4) & 63u);
    return base + iroha_bits_at(iroha_binding_name_values_packed, bit, width);
}

static inline unsigned iroha_binding_name(unsigned i) {
    if (!IROHA_HAS(binding_name, i)) {
        return 54u;
    }
    return iroha_binding_name_values(IROHA_RANK(binding_name, i));
}

IROHA_HIDDEN extern const uint32_t iroha_binding_slot_bits[28];

IROHA_HIDDEN extern const uint8_t iroha_binding_slot_rank[28];

IROHA_HIDDEN extern const uint32_t iroha_binding_slot_values_data[47];

static inline unsigned iroha_binding_slot_values(unsigned i) {
    return iroha_packed(iroha_binding_slot_values_data, i, 11u);
}

static inline unsigned iroha_binding_slot(unsigned i) {
    if (!IROHA_HAS(binding_slot, i)) {
        return 0u;
    }
    return iroha_binding_slot_values(IROHA_RANK(binding_slot, i));
}

IROHA_HIDDEN extern const uint32_t iroha_binding_source_bits[28];

IROHA_HIDDEN extern const uint16_t iroha_binding_source_rank[28];

IROHA_HIDDEN extern const uint32_t iroha_binding_source_values_pages[21];

IROHA_HIDDEN extern const uint32_t iroha_binding_source_values_packed[140];

static inline unsigned iroha_binding_source_values(unsigned i) {
    unsigned page  = i / 32u;
    unsigned lane  = i % 32u;
    unsigned entry = iroha_binding_source_values_pages[page];
    unsigned width = entry & 15u;
    unsigned bit   = (entry >> 13) * 32u + lane * width;
    unsigned base  = ((entry >> 4) & 511u);
    return base + iroha_bits_at(iroha_binding_source_values_packed, bit, width);
}

static inline unsigned iroha_binding_source(unsigned i) {
    if (!IROHA_HAS(binding_source, i)) {
        return 0u;
    }
    return iroha_binding_source_values(IROHA_RANK(binding_source, i));
}

IROHA_HIDDEN extern const uint32_t iroha_role_flags[120];

IROHA_HIDDEN extern const uint8_t iroha_role_class[120];

IROHA_HIDDEN extern const uint8_t iroha_role_kind[120];

IROHA_HIDDEN extern const uint8_t iroha_role_bank[120];

IROHA_HIDDEN extern const uint32_t iroha_role_count[120];

IROHA_HIDDEN extern const uint16_t iroha_role_upper_bits[120];

IROHA_HIDDEN extern const uint8_t iroha_header_operands[747];

IROHA_HIDDEN extern const uint8_t iroha_header_facts[747];

IROHA_HIDDEN extern const uint16_t iroha_header_layout[747];

IROHA_HIDDEN extern const uint8_t iroha_header_tests[747];

IROHA_HIDDEN extern const uint8_t iroha_header_arch[747];

IROHA_HIDDEN extern const uint16_t iroha_header_visible[747];

IROHA_HIDDEN extern const uint32_t iroha_header_broadcast_from_bits[24];

IROHA_HIDDEN extern const uint8_t iroha_header_broadcast_from_rank[24];

IROHA_HIDDEN extern const uint32_t iroha_header_broadcast_from_values_data[3];

static inline unsigned iroha_header_broadcast_from_values(unsigned i) {
    return iroha_packed(iroha_header_broadcast_from_values_data, i, 4u);
}

static inline unsigned iroha_header_broadcast_from(unsigned i) {
    if (!IROHA_HAS(header_broadcast_from, i)) {
        return 0u;
    }
    return iroha_header_broadcast_from_values(IROHA_RANK(header_broadcast_from, i));
}

IROHA_HIDDEN extern const uint8_t iroha_accesses[216];

IROHA_HIDDEN extern const uint32_t iroha_state_views_bits[173];

IROHA_HIDDEN extern const uint16_t iroha_state_views_rank[173];

IROHA_HIDDEN extern const uint16_t iroha_state_views_data[1695];

IROHA_HIDDEN extern const uint32_t iroha_field_widths_bits[173];

IROHA_HIDDEN extern const uint8_t iroha_field_widths_rank[173];

IROHA_HIDDEN extern const uint16_t iroha_field_widths_pages[23];

IROHA_HIDDEN extern const uint32_t iroha_field_widths_packed[28];

IROHA_HIDDEN extern const uint32_t iroha_form_header_bits[623];

IROHA_HIDDEN extern const uint16_t iroha_form_header_rank[623];

IROHA_HIDDEN extern const uint32_t iroha_form_header_pages[123];

IROHA_HIDDEN extern const uint32_t iroha_form_header_packed[1742];

static inline unsigned iroha_form_header(unsigned i) {
    unsigned page  = i / 64u;
    unsigned lane  = i % 64u;
    unsigned entry = iroha_form_header_pages[page];
    unsigned width = entry & 15u;
    unsigned bit   = (entry >> 14) * 64u + lane * width;
    unsigned base  = ((entry >> 4) & 1023u);
    return base + iroha_bits_at(iroha_form_header_packed, bit, width);
}

IROHA_HIDDEN extern const uint32_t iroha_operand_shape_pages[395];

IROHA_HIDDEN extern const uint32_t iroha_operand_shape_packed[7842];

static inline unsigned iroha_operand_shape(unsigned i) {
    unsigned page  = i / 64u;
    unsigned lane  = i % 64u;
    unsigned entry = iroha_operand_shape_pages[page];
    unsigned width = entry & 15u;
    unsigned bit   = (entry >> 17) * 64u + lane * width;
    unsigned base  = ((entry >> 4) & 8191u);
    return base + iroha_bits_at(iroha_operand_shape_packed, bit, width);
}

IROHA_HIDDEN extern const uint32_t iroha_shape_offsets_pages[623];

IROHA_HIDDEN extern const uint32_t iroha_shape_offsets_packed[5345];

static inline unsigned iroha_shape_offsets(unsigned i) {
    unsigned page  = i / 32u;
    unsigned lane  = i % 32u;
    unsigned entry = iroha_shape_offsets_pages[page];
    unsigned width = entry & 15u;
    unsigned bit   = (entry >> 19) * 32u + lane * width;
    unsigned base  = ((entry >> 4) & 32767u) + (lane - 32u) * 1u;
    return base + iroha_bits_at(iroha_shape_offsets_packed, bit, width);
}

#define IROHA_VARIANT_BITS 10u

IROHA_HIDDEN unsigned iroha_op_first(unsigned form);

static inline unsigned iroha_encoding_handle(unsigned form) {
    if (form < IROHA_ACTIVE_START) {
        return form;
    }
    if (form >= IROHA_ACTIVE_END) {
        return IROHA_ACTIVE_START;
    }
    return iroha_conditional_forms((form - IROHA_ACTIVE_START) / 7);
}

static inline unsigned iroha_base_form(unsigned form) {
    unsigned id = iroha_encoding_handle(form);
    if (id < IROHA_IFORM_COUNT) {
        return id;
    }
    if (id >= IROHA_ACTIVE_START) {
        return IROHA_IFORM_COUNT;
    }
    return iroha_alternate_forms(id - IROHA_IFORM_COUNT);
}

static inline unsigned iroha_variant(unsigned form) {
    if (form < IROHA_ACTIVE_START) {
        return 0;
    }
    return 1 + (form - IROHA_ACTIVE_START) % 7;
}

IROHA_HIDDEN unsigned iroha_header(unsigned form);

static inline unsigned iroha_shape_id(unsigned shape, unsigned index) {
    return iroha_operand_shape(shape + index);
}

static inline unsigned iroha_access_code(unsigned id, unsigned variant) {
    return iroha_accesses[8 * iroha_shape_access(id) + variant];
}

enum {
    IROHA_MEMORY_OP   = 1,
    IROHA_REGISTER_OP = 2,
    IROHA_READ_OP     = 4,
    IROHA_WRITE_OP    = 8,
    IROHA_VECTOR_OP   = 16,
    IROHA_CLEAR_UPPER = 32,
    IROHA_SIGN_UPPER  = 64,
    IROHA_BOX_UPPER   = 128,
    IROHA_STACK_OP    = 256,
    IROHA_STACK_MEM   = 512,
    IROHA_PAIR_OP     = 1024,
    IROHA_ADDRESS_OP  = 2048,
    IROHA_IP_OP       = 4096,
    IROHA_MODE_IP     = 8192,
    IROHA_WIDE_IP     = 16384,
    IROHA_CSR_OP      = 32768,
    IROHA_SOURCE_OP   = 65536,
    IROHA_OPMASK_OP   = IROHA_SOURCE_OP << 2,
    IROHA_SCALABLE_OP = 1u << 19,
    IROHA_PREDICATE_OP = 1u << 20,
    IROHA_MATRIX_OP   = 1u << 21,
    IROHA_GROUP_SHIFT = 22,
    IROHA_GROUP_WRAP  = 25
};

static inline unsigned iroha_variant_bits(unsigned variants, unsigned column) {
    return (variants >> (column * IROHA_VARIANT_BITS)) & ((1u << IROHA_VARIANT_BITS) - 1);
}

static inline unsigned iroha_operand_bits(unsigned id, unsigned width) {
    unsigned format = iroha_shape_format(id);
    if (iroha_role_flags[iroha_shape_role(id)] & IROHA_STACK_OP) {
        return width;
    }
    uint32_t variants = iroha_width_variants[iroha_format_variants[format]];
    if (variants && (width == 16 || width == 32 || width == 64)) {
        return iroha_variant_bits(variants, width >> 5);
    }
    return iroha_width_bits[iroha_format_bits[format]];
}

static inline unsigned iroha_operand_register(unsigned id, unsigned binding, unsigned bits) {
    unsigned reg = iroha_binding_reg(binding);
    unsigned format = iroha_shape_format(id);
    if (reg && bits && iroha_width_variants[iroha_format_variants[format]] &&
        bits < iroha_view(reg).bits) {
        unsigned alias = IrohaDemoteRegister(reg, bits);
        if (alias) {
            return alias;
        }
    }
    return reg;
}

static inline unsigned iroha_operand_id(const Iroha_Instruction *inst, unsigned index) {
    unsigned form = IrohaBaseForm(inst);
    if (form >= IROHA_IFORM_COUNT) {
        return UINT32_MAX;
    }
    if (index >= iroha_header_operands[iroha_header(form)]) {
        return UINT32_MAX;
    }
    return iroha_shape_id(iroha_shape_offsets(form), index);
}

static inline unsigned iroha_type_tag(unsigned format, const Iroha_Step *step) {
    unsigned tag = iroha_format_variants[format];
#ifdef IROHA_CONVERSION_TYPES
    if (step) {
        unsigned row      = iroha_width_conversion(tag);
        unsigned selector = step->fields.mvex_sss;
        if (row && selector < 8) {
            unsigned choice = iroha_conversion_type[row][selector];
            if (choice) {
                return choice - 1;
            }
        }
    }
#else
    (void)step;
#endif
    return tag;
}

enum {
    IROHA_MASK_EXPLICIT     = 1 << 2,
    IROHA_FAULT_SUPPRESSION = 1 << 3,
    IROHA_MASK_CONTROL      = 1 << 4,
};

typedef struct Iroha_Shape {
    uint32_t bits;
    uint32_t stride;
    uint32_t flags;
    uint16_t reg;
    uint16_t upper_bits;
    uint32_t name;
    uint32_t slot;
    uint32_t variants;
    uint32_t pack;
} Iroha_Shape;

IROHA_HIDDEN extern const uint32_t iroha_space_widths_bits[256];

IROHA_HIDDEN extern const uint8_t iroha_space_widths_rank[256];

IROHA_HIDDEN extern const uint8_t iroha_space_widths_data[12];

enum {
    IROHA_EXPR_WORDS   = (sizeof(Iroha_Expression) + 7) / 8,
    IROHA_WORK_WORDS   = IROHA_EXPR_WORDS + 1,
    IROHA_EFFECT_WORDS = sizeof(Iroha_Memory_Effect) / 8,
    IROHA_HASH_SIZE    = 256,
    IROHA_LOCATION_MAX = 128,
    IROHA_GLOBAL_MAX   = 256,
    IROHA_LOCAL_MAX    = 256,
    IROHA_STACK_MAX    = 128,
    IROHA_PATH_MAX     = 32,
    IROHA_DEPTH_MAX    = 16,
    IROHA_STEP_MAX     = 16384,
    IROHA_WIDE_SUM     = UINT16_MAX,
    IROHA_LANE_SHIFT   = 19,
    IROHA_MAX_LANES    = 1u << (32 - IROHA_LANE_SHIFT),
    IROHA_LANE_OFFSET  = (1u << IROHA_LANE_SHIFT) - 1,
};

typedef struct Iroha_Slot {
    uint32_t value;
    uint32_t mask;
    uint32_t entry;
    uint32_t width;
    uint32_t lanes;
    uint32_t length;
    uint8_t  global;
    uint8_t  owned;
    uint16_t chunks;
} Iroha_Slot;

typedef struct Iroha_Term {
    Iroha_Slot *slot;
    uint32_t    value;
    uint32_t    width;
    uint32_t    lanes;
    uint32_t    offset;
    uint16_t    reg;
    uint16_t    flags;
    uint32_t    operand;
    uint32_t    space;
    uint32_t    address;
    uint32_t    segment;
    uint16_t    name;
    uint16_t    group;
    uint32_t    index;
    uint32_t    extent;
    uint32_t    stride;
    uint32_t    length;
    uint16_t    bank_index;
    uint16_t    bank_count;
} Iroha_Term;

typedef struct Iroha_Builder {
    const Iroha_Query *query;
    const Iroha_Step  *decoded;
    const Iroha_Step  *layout;
    uint64_t          *words;
    uint32_t           status;
    uint32_t           used;
    uint32_t           limit;
    uint32_t           steps;
    uint32_t           locations;
    uint16_t           allocated;
    uint16_t           top;
    uint32_t           arch;
    uint32_t           form;
    uint32_t           step;
    uint32_t           tables;
    uint32_t           yes;
    uint32_t           no;
    uint32_t           tail;
    uint32_t           physical;
    uint32_t           completion;
    uint32_t           effects;
    uint32_t           last_effect;
    uint32_t           last_store;
    uint32_t           regions;
    uint32_t           iteration;
    uint32_t           stateful;
    uint32_t           operands;
    uint32_t           facts;
    uint32_t           hash_mask;
    uint16_t           positions[IROHA_GLOBAL_MAX];
    uint16_t           integers[64 + 1];
    uint16_t           buckets[IROHA_HASH_SIZE];

    const Iroha_Operand_View *views[IROHA_MAX_OPERANDS];

    Iroha_Shape        shapes[IROHA_MAX_OPERANDS];
    uint16_t           branches[IROHA_GLOBAL_MAX][4];
    Iroha_Location     keys[IROHA_GLOBAL_MAX];
    Iroha_Slot         globals[IROHA_GLOBAL_MAX];
    Iroha_Slot         locals[IROHA_LOCAL_MAX];
    Iroha_Term         stack[IROHA_STACK_MAX];
} Iroha_Builder;

IROHA_HIDDEN Iroha_Value iroha_bound(const Iroha_Input *inputs, uint32_t count, Iroha_Location key);

IROHA_HIDDEN void iroha_chunks(uint32_t bits, uint32_t *width, uint32_t *lanes);
#ifdef IROHA_BYTE_ARCH

IROHA_HIDDEN int iroha_byte_fixed_field(unsigned form, unsigned symbol, unsigned width, uint64_t *out);

IROHA_HIDDEN void iroha_byte_shape_size(const Iroha_Builder *b, unsigned index, Iroha_Shape *shape);
#endif

IROHA_HIDDEN unsigned iroha_element_width(unsigned format, unsigned stride);

IROHA_HIDDEN unsigned iroha_tile_stride(unsigned reg, unsigned bits);

IROHA_HIDDEN unsigned iroha_math_op(uint64_t key);
#ifdef IROHA_WORD_STREAM

IROHA_HIDDEN void iroha_word_shape_size(const Iroha_Builder *b, unsigned base, unsigned index,
                                  Iroha_Shape *shape);
#endif

IROHA_HIDDEN extern const uint64_t iroha_lde_required[80];

IROHA_HIDDEN extern const uint32_t iroha_profile_blocks_pages[178];

IROHA_HIDDEN extern const uint32_t iroha_profile_blocks_packed[1034];

static inline unsigned iroha_profile_blocks(unsigned i) {
    unsigned page  = i / 32u;
    unsigned lane  = i % 32u;
    unsigned entry = iroha_profile_blocks_pages[page];
    unsigned width = entry & 15u;
    unsigned bit   = (entry >> 14) * 32u + lane * width;
    unsigned base  = ((entry >> 4) & 1023u);
    return base + iroha_bits_at(iroha_profile_blocks_packed, bit, width);
}

IROHA_HIDDEN extern const uint32_t iroha_form_profiles_pages[156];

IROHA_HIDDEN extern const uint32_t iroha_form_profiles_packed[915];

static inline unsigned iroha_form_profiles(unsigned i) {
    unsigned page  = i / 32u;
    unsigned lane  = i % 32u;
    unsigned entry = iroha_form_profiles_pages[page];
    unsigned width = entry & 15u;
    unsigned bit   = (entry >> 15) * 32u + lane * width;
    unsigned base  = ((entry >> 4) & 2047u);
    return base + iroha_bits_at(iroha_form_profiles_packed, bit, width);
}

#define IROHA_WORD_FORM_START 10620u

IROHA_HIDDEN extern const uint32_t iroha_word_support_data[183];

static inline unsigned iroha_word_support(unsigned i) {
    return iroha_packed(iroha_word_support_data, i, 5u);
}

IROHA_HIDDEN extern const uint8_t iroha_word_support_modes[24];

IROHA_HIDDEN extern const uint16_t iroha_word_support_first[24];

IROHA_HIDDEN extern const uint16_t iroha_word_support_second[24];

IROHA_HIDDEN extern const uint16_t iroha_word_support_third[24];

IROHA_HIDDEN extern const uint8_t iroha_byte_support_profiles[381];

IROHA_HIDDEN extern const uint64_t iroha_byte_support_masks[54];

static inline uint64_t iroha_byte_features(const uint64_t *words) {
    uint64_t bits = 0;
    bits |= words[0] & UINT64_C(2319353808095805440);
    bits |= words[1] & UINT64_C(36311228);
    bits |= words[3] & UINT64_C(287779586048);
    bits |= words[4] & UINT64_C(2456721293312);
    bits |= words[10] & UINT64_C(41231686041600);
    bits |= words[11] & UINT64_C(288230376151711744);
    bits |= words[13] & UINT64_C(2);
    bits |= words[23] & UINT64_C(205520896);
    return bits;
}

static inline unsigned iroha_bitness_mask(unsigned bitness) {
    if (bitness > 128 || (bitness & (bitness - 1))) {
        return 0;
    }
    return bitness >> 4;
}

#define IROHA_BYTE_FIRST 0u
#define IROHA_BYTE_COUNT 12776u

IROHA_HIDDEN extern const uint16_t iroha_op_low[771];

IROHA_HIDDEN extern const uint32_t iroha_op_low_id_pages[153];

IROHA_HIDDEN extern const uint32_t iroha_op_low_id_packed[2254];

static inline unsigned iroha_op_low_id(unsigned i) {
    unsigned page  = i / 64u;
    unsigned lane  = i % 64u;
    unsigned entry = iroha_op_low_id_pages[page];
    unsigned width = entry & 15u;
    unsigned bit   = (entry >> 14) * 64u + lane * width;
    unsigned base  = ((entry >> 4) & 1023u);
    return base + iroha_bits_at(iroha_op_low_id_packed, bit, width);
}

IROHA_HIDDEN extern const uint16_t iroha_op_high[1874];

IROHA_HIDDEN extern const uint32_t iroha_op_high_id_pages[305];

IROHA_HIDDEN extern const uint32_t iroha_op_high_id_packed[2349];

static inline unsigned iroha_op_high_id(unsigned i) {
    unsigned page  = i / 32u;
    unsigned lane  = i % 32u;
    unsigned entry = iroha_op_high_id_pages[page];
    unsigned width = entry & 15u;
    unsigned bit   = (entry >> 15) * 32u + lane * width;
    unsigned base  = ((entry >> 4) & 2047u);
    return base + iroha_bits_at(iroha_op_high_id_packed, bit, width);
}

IROHA_HIDDEN extern const uint32_t iroha_op_word_id_bits[305];

IROHA_HIDDEN extern const uint16_t iroha_op_word_id_rank[305];

IROHA_HIDDEN extern const uint32_t iroha_op_word_id_pages[178];

IROHA_HIDDEN extern const uint32_t iroha_op_word_id_packed[1040];

static inline unsigned iroha_op_word_id(unsigned i) {
    unsigned page  = i / 32u;
    unsigned lane  = i % 32u;
    unsigned entry = iroha_op_word_id_pages[page];
    unsigned width = entry & 15u;
    unsigned bit   = (entry >> 17) * 32u + lane * width;
    unsigned base  = ((entry >> 4) & 8191u);
    return base + iroha_bits_at(iroha_op_word_id_packed, bit, width);
}

IROHA_HIDDEN extern const uint32_t iroha_op_byte_bits[400];

IROHA_HIDDEN extern const uint16_t iroha_op_byte_rank[400];

IROHA_HIDDEN extern const uint8_t iroha_op_byte_data[3386];

static inline unsigned iroha_op_byte(unsigned i) {
    return iroha_op_byte_data[i];
}

IROHA_HIDDEN extern const uint32_t iroha_op_byte_id_pages[400];

IROHA_HIDDEN extern const uint32_t iroha_op_byte_id_packed[3879];

static inline unsigned iroha_op_byte_id(unsigned i) {
    unsigned page  = i / 32u;
    unsigned lane  = i % 32u;
    unsigned entry = iroha_op_byte_id_pages[page];
    unsigned width = entry & 15u;
    unsigned bit   = (entry >> 17) * 32u + lane * width;
    unsigned base  = ((entry >> 4) & 8191u) + (lane - 32u) * 1u;
    return base + iroha_bits_at(iroha_op_byte_id_packed, bit, width);
}

IROHA_HIDDEN extern const uint32_t iroha_op_desc_guard_pages[174];

IROHA_HIDDEN extern const uint32_t iroha_op_desc_guard_packed[1814];

IROHA_HIDDEN extern const uint32_t iroha_op_desc_shape_pages[174];

IROHA_HIDDEN extern const uint32_t iroha_op_desc_shape_packed[1203];

static inline unsigned iroha_op_desc_shape(unsigned i) {
    unsigned page  = i / 32u;
    unsigned lane  = i % 32u;
    unsigned entry = iroha_op_desc_shape_pages[page];
    unsigned width = entry & 15u;
    unsigned bit   = (entry >> 15) * 32u + lane * width;
    unsigned base  = ((entry >> 4) & 2047u);
    return base + iroha_bits_at(iroha_op_desc_shape_packed, bit, width);
}

IROHA_HIDDEN extern const uint32_t iroha_op_shape_mask_bits[49];

IROHA_HIDDEN extern const uint16_t iroha_op_shape_mask_rank[49];

IROHA_HIDDEN extern const uint32_t iroha_op_shape_mask_values_pages[32];

IROHA_HIDDEN extern const uint32_t iroha_op_shape_mask_values_packed[213];

static inline unsigned iroha_op_shape_mask_values(unsigned i) {
    unsigned page  = i / 32u;
    unsigned lane  = i % 32u;
    unsigned entry = iroha_op_shape_mask_values_pages[page];
    unsigned width = entry & 15u;
    unsigned bit   = (entry >> 14) * 32u + lane * width;
    unsigned base  = ((entry >> 4) & 1023u);
    return base + iroha_bits_at(iroha_op_shape_mask_values_packed, bit, width);
}

static inline unsigned iroha_op_shape_mask(unsigned i) {
    if (!IROHA_HAS(op_shape_mask, i)) {
        return 0u;
    }
    return iroha_op_shape_mask_values(IROHA_RANK(op_shape_mask, i));
}

IROHA_HIDDEN extern const uint32_t iroha_op_shape_preferred_bits[49];

IROHA_HIDDEN extern const uint8_t iroha_op_shape_preferred_rank[49];

IROHA_HIDDEN extern const uint32_t iroha_op_shape_preferred_values_data[24];

static inline unsigned iroha_op_shape_preferred_values(unsigned i) {
    return iroha_packed(iroha_op_shape_preferred_values_data, i, 6u);
}

static inline unsigned iroha_op_shape_preferred(unsigned i) {
    if (!IROHA_HAS(op_shape_preferred, i)) {
        return 0u;
    }
    return iroha_op_shape_preferred_values(IROHA_RANK(op_shape_preferred, i));
}

IROHA_HIDDEN extern const uint32_t iroha_op_shape_layout_bits[49];

IROHA_HIDDEN extern const uint16_t iroha_op_shape_layout_rank[49];

IROHA_HIDDEN extern const uint32_t iroha_op_shape_layout_values_pages[31];

IROHA_HIDDEN extern const uint32_t iroha_op_shape_layout_values_packed[91];

IROHA_HIDDEN extern const uint32_t iroha_op_shape_flags_bits[49];

IROHA_HIDDEN extern const uint16_t iroha_op_shape_flags_rank[49];

IROHA_HIDDEN extern const uint16_t iroha_op_shape_flags_values_pages[18];

IROHA_HIDDEN extern const uint32_t iroha_op_shape_flags_values_packed[49];

static inline unsigned iroha_op_shape_flags_values(unsigned i) {
    unsigned page  = i / 32u;
    unsigned lane  = i % 32u;
    unsigned entry = iroha_op_shape_flags_values_pages[page];
    unsigned width = entry & 7u;
    unsigned bit   = (entry >> 8) * 32u + lane * width;
    unsigned base  = ((entry >> 3) & 31u);
    return base + iroha_bits_at(iroha_op_shape_flags_values_packed, bit, width);
}

static inline unsigned iroha_op_shape_flags(unsigned i) {
    if (!IROHA_HAS(op_shape_flags, i)) {
        return 0u;
    }
    return iroha_op_shape_flags_values(IROHA_RANK(op_shape_flags, i));
}

IROHA_HIDDEN extern const uint32_t iroha_op_shape_attributes_bits[49];

IROHA_HIDDEN extern const uint16_t iroha_op_shape_attributes_rank[49];

IROHA_HIDDEN extern const uint32_t iroha_op_shape_attributes_values_pages[10];

IROHA_HIDDEN extern const uint32_t iroha_op_shape_attributes_values_packed[198];

static inline unsigned iroha_op_shape_attributes_values(unsigned i) {
    unsigned page  = i / 64u;
    unsigned lane  = i % 64u;
    unsigned entry = iroha_op_shape_attributes_values_pages[page];
    unsigned width = entry & 15u;
    unsigned bit   = (entry >> 20) * 64u + lane * width;
    unsigned base  = ((entry >> 4) & 65535u) + (lane - 64u) * 1u;
    return base + iroha_bits_at(iroha_op_shape_attributes_values_packed, bit, width);
}

static inline unsigned iroha_op_shape_attributes(unsigned i) {
    if (!IROHA_HAS(op_shape_attributes, i)) {
        return 36454u;
    }
    return iroha_op_shape_attributes_values(IROHA_RANK(op_shape_attributes, i));
}

IROHA_HIDDEN extern const uint32_t iroha_op_masks[591];

IROHA_HIDDEN extern const uint64_t iroha_op_preferred[63];

IROHA_HIDDEN extern const uint16_t iroha_op_layout[928];

IROHA_HIDDEN extern const uint32_t iroha_op_slices_pages[62];

IROHA_HIDDEN extern const uint32_t iroha_op_slices_packed[942];

IROHA_HIDDEN extern const uint16_t iroha_op_slice_field[754];

IROHA_HIDDEN extern const uint16_t iroha_op_slice_bits[754];

IROHA_HIDDEN extern const uint16_t iroha_op_slice_symbol[754];

IROHA_HIDDEN extern const uint32_t iroha_op_start_bits[705];

IROHA_HIDDEN extern const uint16_t iroha_op_start_rank[705];

#define IROHA_OP_STRIDE 14u

IROHA_HIDDEN extern const uint8_t iroha_op_pages[210];

IROHA_HIDDEN extern const uint32_t iroha_op_bucket_bits[313];

IROHA_HIDDEN extern const uint16_t iroha_op_bucket_rank[313];

#define IROHA_CANDIDATE_COUNT 19985u

IROHA_HIDDEN extern const uint32_t iroha_op_slots[6750];

#define IROHA_WORD_REFERENCE_START 8595u

IROHA_HIDDEN extern const uint32_t iroha_op_delta_bits[269];

IROHA_HIDDEN extern const uint16_t iroha_op_delta_rank[269];

IROHA_HIDDEN extern const uint32_t iroha_op_delta_pages[141];

IROHA_HIDDEN extern const uint32_t iroha_op_delta_packed[1651];

static inline unsigned iroha_op_delta(unsigned i) {
    unsigned page  = i / 32u;
    unsigned lane  = i % 32u;
    unsigned entry = iroha_op_delta_pages[page];
    unsigned width = entry & 15u;
    unsigned bit   = (entry >> 19) * 32u + lane * width;
    unsigned base  = ((entry >> 4) & 32767u);
    return base + iroha_bits_at(iroha_op_delta_packed, bit, width);
}

IROHA_HIDDEN extern const uint32_t iroha_word_reference_pages[178];

IROHA_HIDDEN extern const uint32_t iroha_word_reference_packed[3792];

static inline unsigned iroha_word_reference(unsigned i) {
    unsigned page  = i / 64u;
    unsigned lane  = i % 64u;
    unsigned entry = iroha_word_reference_pages[page];
    unsigned width = entry & 15u;
    unsigned bit   = (entry >> 19) * 64u + lane * width;
    unsigned base  = ((entry >> 4) & 32767u);
    return base + iroha_bits_at(iroha_word_reference_packed, bit, width);
}

IROHA_HIDDEN extern const uint32_t iroha_word_roots[168];

static inline uint32_t iroha_word_root(Iroha_Space space, uint32_t word) {
    switch (space) {
    case IROHA_SPACE_ARM_A64:
        return iroha_op_slots[2128u + ((word >> 26u) & 7u)];
    case IROHA_SPACE_ARM_A32:
        return iroha_op_slots[2120u + ((word >> 25u) & 7u)];
    case IROHA_SPACE_ARM_T16:
        return iroha_op_slots[2136u + ((word >> 13u) & 7u)];
    case IROHA_SPACE_ARM_T32:
        return iroha_word_roots[0u + ((word >> 29u) & 7u)];
    case IROHA_SPACE_RISCV_COMPRESSED:
        return iroha_word_roots[8u + ((word >> 0u) & 3u) * 8u + ((word >> 13u) & 7u)];
    case IROHA_SPACE_RISCV_BASE:
        return iroha_word_roots[40u + ((word >> 0u) & 127u)];
    default:
        return 0;
    }
}

static inline unsigned iroha_word_slot(unsigned id) {
    return id - (id >= IROHA_BYTE_FIRST + IROHA_BYTE_COUNT) * IROHA_BYTE_COUNT;
}

static inline uint32_t iroha_word_pattern(unsigned slot) {
    return iroha_op_low[iroha_op_low_id(slot)] | (uint32_t)iroha_op_high[iroha_op_high_id(slot)]
                                                     << 16;
}

static inline uint32_t iroha_cask_leaf(uint32_t entry, uint32_t key) {
    while (entry >> 31) {
        unsigned shift = (entry >> 22) & 31u;
        unsigned mask  = (entry >> 16) & 63u;
        entry          = iroha_op_slots[(uint16_t)entry + ((key >> shift) & mask)];
    }
    return entry;
}

static inline Iroha_Candidate_List iroha_candidates(uint32_t leaf) {
    unsigned count = ((leaf >> 16) & 15u) + (leaf != 0);
    return (Iroha_Candidate_List){(uint16_t)leaf, count, (leaf >> 20) & 1u};
}

static inline uint32_t iroha_word_leaf(Iroha_Space space, uint32_t word) {
    return iroha_cask_leaf(iroha_word_root(space, word), word);
}

static inline unsigned iroha_candidate_id(Iroha_Candidate_List list, unsigned index) {
    unsigned id = list.first + index;
    if (list.direct) {
        return id;
    }
    return id + iroha_op_delta(IROHA_RANK(op_delta, id)) - IROHA_CANDIDATE_COUNT;
}

static inline unsigned iroha_word_candidate_id(Iroha_Candidate_List list, unsigned index) {
    unsigned id = list.first + index;
    if (list.direct) {
        return id;
    }
    return iroha_word_reference(id - IROHA_WORD_REFERENCE_START);
}

static inline Iroha_Opcode_Candidate iroha_candidate(unsigned id) {
    unsigned form     = IROHA_RANK(op_start, id + 1) - 1;
    unsigned encoding = 0;
    if (!IROHA_HAS(op_start, id)) {
        encoding = id - iroha_op_first(form);
    }
    return (Iroha_Opcode_Candidate){(int)form, encoding};
}

enum {
    IROHA_FMT_TAG_BYTEOP          = 1,
    IROHA_FMT_TAG_FAR_XFER        = 2,
    IROHA_FMT_TAG_INDIRECT_BRANCH = 4,
    IROHA_FMT_TAG_MPX_PREFIX_ABLE = 8,
    IROHA_FMT_TAG_MVEX_IMM_ROUND  = 16,
    IROHA_FMT_TAG_REP             = 32,
    IROHA_FMT_TAG_HLE_ACQ_ABLE    = 64,
    IROHA_FMT_TAG_HLE_REL_ABLE    = 128,
};

IROHA_HIDDEN extern const uint32_t iroha_syntax_ends_bits[623];

IROHA_HIDDEN extern const uint16_t iroha_syntax_ends_rank[623];

IROHA_HIDDEN extern const uint32_t iroha_syntax_tags_bits[168];

IROHA_HIDDEN extern const uint16_t iroha_syntax_tags_rank[168];

IROHA_HIDDEN extern const uint16_t iroha_syntax_tags_values_pages[37];

IROHA_HIDDEN extern const uint32_t iroha_syntax_tags_values_packed[64];

static inline unsigned iroha_syntax_tags_values(unsigned i) {
    unsigned page  = i / 16u;
    unsigned lane  = i % 16u;
    unsigned entry = iroha_syntax_tags_values_pages[page];
    unsigned width = entry & 15u;
    unsigned bit   = (entry >> 8) * 16u + lane * width;
    unsigned base  = ((entry >> 4) & 15u);
    return base + iroha_bits_at(iroha_syntax_tags_values_packed, bit, width);
}

static inline unsigned iroha_syntax_tags(unsigned i) {
    if (!IROHA_HAS(syntax_tags, i)) {
        return 0u;
    }
    return iroha_syntax_tags_values(IROHA_RANK(syntax_tags, i));
}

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

IROHA_HIDDEN extern const uint32_t iroha_byte_policy_amd_branch_chip_data[9];

static inline unsigned iroha_byte_policy_amd_branch_chip(unsigned i) {
    return iroha_packed(iroha_byte_policy_amd_branch_chip_data, i, 1u);
}

static inline unsigned iroha_byte_policy_amd_branch(const Iroha_Context *ctx) {
    if ((ctx->known_policies & IROHA_X86_POLICY_NEAR_BRANCH_66_MASK) == IROHA_X86_POLICY_NEAR_BRANCH_66_MASK) {
        return (ctx->policies & IROHA_X86_POLICY_NEAR_BRANCH_66_MASK) >> 9;
    }
    unsigned index = ctx->chip - 1u;
    if (index < 248u) {
        return iroha_byte_policy_amd_branch_chip(index);
    }
    return 0u;
}

typedef struct Iroha_Byte_State {
    unsigned aaa;
    unsigned ext_b;
    unsigned drex_dest;
    unsigned oc0;
    unsigned b4;
    unsigned evex_b;
    unsigned mvex_sss;
    unsigned imm8_high;
    unsigned nesting_level;
    unsigned mvex_eh;
    unsigned mod;
    unsigned nd;
    unsigned nf;
    unsigned pp;
    unsigned r;
    unsigned r4;
    unsigned reg;
    unsigned rm;
    unsigned scc;
    unsigned opcode;
    unsigned srm;
    unsigned u;
    unsigned v4;
    unsigned vl;
    unsigned vvvv;
    unsigned w;
    unsigned z;
    unsigned x;
    unsigned map;
    unsigned x4;
    unsigned asz;
    unsigned lock;
    unsigned osz;
    unsigned rep;
    unsigned rex2;
    unsigned rex;
    unsigned space;
    unsigned segment;
    unsigned prefix_3e;
    unsigned ice286;
    unsigned ds2_prefix;
    unsigned ds3_prefix;
    unsigned iram_prefix;
    unsigned modrm;
    unsigned tuple;
    unsigned element;
    unsigned vector;
    unsigned default_size;
    unsigned payload;
    unsigned vsib;
    unsigned round;
    unsigned broadcast;
    unsigned convert;
    unsigned bitness;
    unsigned operand_size;
    unsigned address_size;
    unsigned emulation8080;
    unsigned rule;
    unsigned has_modrm;
    unsigned sib;
    unsigned sib_base;
    unsigned sib_index;
    unsigned opcode_last;
    unsigned extra_unit;
    unsigned segment_reg;
    unsigned nec_v55;
    unsigned altmovcr8;
    unsigned modrm_reg_partial;
    unsigned mvex_swizzle;
    unsigned mvex_sae;
    unsigned mvex_imm_round;
    unsigned mvex_evict;
} Iroha_Byte_State;

static inline int iroha_in_set(unsigned value, uint64_t members) {
    return value < 64 && (members & IROHA_BIT(value));
}

typedef struct Iroha_Byte_Local {
    uint8_t kind;
    uint8_t bank;
    uint8_t count;
    uint8_t group;
    uint8_t special;
    uint8_t fixed_segment;
    uint8_t overridable;
    uint8_t register_number;
} Iroha_Byte_Local;

typedef struct Iroha_Byte_Layout {
    uint32_t bits;
    uint16_t stride;
    uint8_t  file;
    uint8_t  pack;
} Iroha_Byte_Layout;

typedef struct Iroha_Byte_Operand {
    uint16_t layout;
    uint16_t reg;
    uint16_t index;
    uint16_t source;
    uint8_t  local;
    uint8_t  kind;
    uint8_t  by;
    uint8_t  base;
    uint8_t  scale;
    uint8_t  width_source;
    uint8_t  flags;
    uint8_t  visible;
} Iroha_Byte_Operand;

typedef struct Iroha_Byte_Broadcast {
    uint8_t from;
    uint8_t to;
} Iroha_Byte_Broadcast;

typedef struct Iroha_Byte_Unit {
    uint64_t value;
    uint8_t  bits;
    uint8_t  segment;
} Iroha_Byte_Unit;

typedef struct Iroha_Byte_Units {
    Iroha_Byte_Unit immediate[3];
    Iroha_Byte_Unit disp;
    unsigned        first;
} Iroha_Byte_Units;

IROHA_HIDDEN uint64_t iroha_byte_signed(uint64_t value, unsigned bits);

#define IROHA_BYTE_SHAPE_START 0u

IROHA_HIDDEN extern const uint32_t iroha_byte_shape_pages[45];

IROHA_HIDDEN extern const uint32_t iroha_byte_shape_packed[788];

static inline unsigned iroha_byte_shape(unsigned i) {
    unsigned page  = i / 64u;
    unsigned lane  = i % 64u;
    unsigned entry = iroha_byte_shape_pages[page];
    unsigned width = entry & 15u;
    unsigned bit   = (entry >> 12) * 64u + lane * width;
    unsigned base  = ((entry >> 4) & 255u);
    return base + iroha_bits_at(iroha_byte_shape_packed, bit, width);
}

IROHA_HIDDEN extern const Iroha_Byte_Layout iroha_byte_layouts[160];

IROHA_HIDDEN extern const Iroha_Byte_Operand iroha_byte_descriptors[549];

IROHA_HIDDEN extern const uint8_t iroha_byte_choices[297];

IROHA_HIDDEN extern const uint16_t iroha_byte_registers_starts[22];

IROHA_HIDDEN extern const uint16_t iroha_byte_registers[321];

static inline unsigned iroha_byte_register(unsigned file, unsigned number) {
    unsigned index = iroha_byte_registers_starts[file] + number;
    if (index >= iroha_byte_registers_starts[file + 1]) {
        return IROHA_REG_NONE;
    }
    return iroha_byte_registers[index];
}

IROHA_HIDDEN unsigned iroha_byte_base(const Iroha_Byte_State *state);

IROHA_HIDDEN unsigned iroha_byte_index(const Iroha_Byte_State *state);

IROHA_HIDDEN unsigned iroha_byte_memory_default_segment(const Iroha_Byte_State *state, unsigned base);

IROHA_HIDDEN unsigned iroha_byte_disp8_scale(const Iroha_Byte_State *state);

IROHA_HIDDEN unsigned iroha_byte_index_flags(unsigned form, unsigned vsib);

static inline unsigned iroha_byte_opsize_prefix(const Iroha_Byte_State *state) {
    if (((((state->space - IROHA_SPACE_X86_LEGACY) == 1u) && (state->map == 4u)) && (state->pp == 1u))) {
        return 1u;
    }
    return state->osz;
}

IROHA_HIDDEN extern const uint8_t iroha_byte_widths[84];

static inline unsigned iroha_byte_operand_size(const Iroha_Context *ctx,
                                                const Iroha_Byte_State *state) {
    if (state->default_size == 0u) {
        return iroha_byte_widths[0 + ((iroha_popcount32(iroha_bitness_mask(state->bitness) - 1) * 2u + iroha_byte_opsize_prefix(state)) * 2u + state->w)];
    }
    if (state->default_size == 1u) {
        return iroha_byte_widths[12 + ((iroha_popcount32(iroha_bitness_mask(state->bitness) - 1) * 2u + iroha_byte_opsize_prefix(state)) * 2u + state->w)];
    }
    if (state->default_size == 2u) {
        return iroha_byte_widths[24 + ((iroha_popcount32(iroha_bitness_mask(state->bitness) - 1) * 2u + iroha_byte_opsize_prefix(state)) * 2u + state->w)];
    }
    if (((state->default_size == 3u) || ((state->default_size == 7u) && (iroha_byte_policy_amd_branch(ctx) == 0u)))) {
        return iroha_byte_widths[36 + ((iroha_popcount32(iroha_bitness_mask(state->bitness) - 1) * 2u + iroha_byte_opsize_prefix(state)) * 2u + state->w)];
    }
    if (((state->default_size == 4u) || ((state->default_size == 7u) && (iroha_byte_policy_amd_branch(ctx) == 1u)))) {
        return iroha_byte_widths[48 + ((iroha_popcount32(iroha_bitness_mask(state->bitness) - 1) * 2u + iroha_byte_opsize_prefix(state)) * 2u + state->w)];
    }
    if (state->default_size == 5u) {
        return iroha_byte_widths[60 + ((iroha_popcount32(iroha_bitness_mask(state->bitness) - 1) * 2u + iroha_byte_opsize_prefix(state)) * 2u + state->w)];
    }
    if (state->default_size == 6u) {
        return iroha_byte_widths[72 + ((iroha_popcount32(iroha_bitness_mask(state->bitness) - 1) * 2u + iroha_byte_opsize_prefix(state)) * 2u + state->w)];
    }
    return 0;
}

#define IROHA_BYTE_DESCRIPTOR_START 0u
#define IROHA_BYTE_VALUE_BITS 9u

IROHA_HIDDEN extern const uint32_t iroha_byte_rule_data[2481];

static inline unsigned iroha_byte_rule(unsigned i) {
    return iroha_packed(iroha_byte_rule_data, i, 19u);
}

IROHA_HIDDEN extern const uint32_t iroha_byte_pattern_value[435];

IROHA_HIDDEN extern const uint16_t iroha_byte_plan_group[785];

IROHA_HIDDEN extern const uint8_t iroha_byte_plan_layout[785];

IROHA_HIDDEN extern const uint8_t iroha_layout_control[154];

IROHA_HIDDEN extern const uint32_t iroha_layout_data[154];

static inline unsigned iroha_byte_candidate_address(const Iroha_Byte_State *state,
                                                     unsigned form, unsigned encoding);

static inline void iroha_byte_layout_fields(Iroha_Byte_State *state, unsigned layout) {
    unsigned control       = iroha_layout_control[layout];
    uint32_t data          = iroha_layout_data[layout];
    state->rule            = control;
    state->modrm           = control & 3u;
    state->default_size    = (control >> 2) & 7u;
    state->tuple           = ((data >> 0) & 31u);
    state->vector          = ((data >> 5) & 7u) << 7;
    state->vsib            = ((data >> 8) & 3u);
    state->element         = ((data >> 10) & 63u) << 2;
    state->broadcast       = ((data >> 16) & 7u);
    state->convert         = ((data >> 19) & 7u);
    state->round           = ((data >> 22) & 3u);
    state->payload         = ((data >> 24) & 3u);
    state->mvex_swizzle    = ((data >> 26) & 1u);
    state->mvex_sae        = ((data >> 27) & 1u);
    state->mvex_imm_round  = ((data >> 28) & 1u);
    state->mvex_evict      = ((data >> 29) & 1u);
}

static inline unsigned iroha_byte_rule_at(unsigned pos) {
    return iroha_byte_rule(iroha_op_byte_id(pos) - IROHA_BYTE_DESCRIPTOR_START);
}

static inline unsigned iroha_byte_descriptor(unsigned form, unsigned encoding) {
    return iroha_byte_rule_at(iroha_op_first(form) + encoding - IROHA_BYTE_FIRST);
}

static inline unsigned iroha_byte_plan(unsigned rule) {
    return rule >> IROHA_BYTE_VALUE_BITS;
}

static inline uint32_t iroha_byte_expected(unsigned rule) {
    return iroha_byte_pattern_value[rule & ((1u << IROHA_BYTE_VALUE_BITS) - 1u)];
}

static inline void iroha_byte_apply_layout(const Iroha_Context *ctx, Iroha_Byte_State *state,
                                            unsigned layout) {
    iroha_byte_layout_fields(state, layout);
    state->operand_size = iroha_byte_operand_size(ctx, state);
}

IROHA_HIDDEN int iroha_byte_fixed_field(unsigned form, unsigned symbol, unsigned width, uint64_t *out);

IROHA_HIDDEN void iroha_byte_shape_size(const Iroha_Builder *b, unsigned index, Iroha_Shape *shape);

static inline Iroha_Truth iroha_byte_support_mask(const Iroha_Context *ctx, unsigned index) {
    uint64_t first   = iroha_byte_support_masks[index * 2];
    uint64_t second  = iroha_byte_support_masks[index * 2 + 1];
    uint64_t known   = iroha_byte_features(ctx->known.words);
    uint64_t present = iroha_byte_features(ctx->present.words);
    uint64_t missing = known & ~present;
    if ((missing & first) && (missing & second)) {
        return IROHA_NO;
    }
    uint64_t enabled = known & present;
    if ((enabled & first) == first || (enabled & second) == second) {
        return IROHA_YES;
    }
    return IROHA_UNKNOWN;
}

static inline Iroha_Truth iroha_byte_support(const Iroha_Context *ctx, unsigned form) {
    if (ctx->bitness != 64) {
        return IrohaSupports(ctx, (int)form);
    }
    unsigned block   = iroha_form_profiles(form >> 2);
    unsigned profile = iroha_profile_blocks(block * 4 + (form & 3u));
    unsigned index   = iroha_byte_support_profiles[profile];
    if (!index) {
        return IrohaSupports(ctx, (int)form);
    }
    return iroha_byte_support_mask(ctx, index);
}

IROHA_HIDDEN extern const uint8_t iroha_preset_width[271];

IROHA_HIDDEN extern const uint8_t iroha_preset_modes[19];

IROHA_HIDDEN extern const uint8_t iroha_preset_sizes[19];

IROHA_HIDDEN int iroha_byte_presets(Iroha_Byte_State *state, unsigned desc,
                              unsigned *sizes, unsigned *addresses);

IROHA_HIDDEN extern const uint8_t iroha_byte_segment_reg[7];

static inline void iroha_byte_read_sib(Iroha_Byte_State *state, unsigned byte) {
    state->sib            = byte;
    state->sib_base       = byte & 7u;
    state->sib_index      = (byte >> 3) & 7u;
}

static inline unsigned iroha_byte_extra(const Iroha_Byte_State *state) {
    return (state->space - IROHA_SPACE_X86_LEGACY) == 7u;
}

IROHA_HIDDEN extern const uint32_t iroha_byte_memory_rows[64];

static inline unsigned iroha_byte_memory_row(const Iroha_Byte_State *state) {
    if (state->modrm + 1 != IROHA_MODRM_YES) {
        return 0;
    }
    unsigned key = (state->mod << 3) | state->rm;
    return iroha_byte_memory_rows[key + 32u * (state->address_size == 16)];
}

static inline unsigned iroha_byte_disp_bytes(unsigned row, unsigned base) {
    return (row >> (1u + 3u * base)) & 7u;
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

IROHA_HIDDEN extern const uint8_t iroha_byte_addresses_0[3];

IROHA_HIDDEN extern const uint8_t iroha_byte_addresses_2[6];

static inline unsigned iroha_byte_address_size(const Iroha_Byte_State *state,
                                                unsigned profile) {
    unsigned mode = (state->bitness > 16) + (state->bitness > 32);
    if (profile == 0) {
        return iroha_byte_addresses_0[mode];
    }
    if (profile == 1 && (state->bitness == 64u)) {
        return 64;
    }
    return iroha_byte_addresses_2[(mode) * 2 + state->asz];
}

IROHA_HIDDEN extern const uint32_t iroha_stream_layout_bits[400];

IROHA_HIDDEN extern const uint16_t iroha_stream_layout_rank[400];

IROHA_HIDDEN extern const uint16_t iroha_stream_layout_pages[18];

IROHA_HIDDEN extern const uint32_t iroha_stream_layout_packed[124];

static inline unsigned iroha_stream_layout(unsigned i) {
    unsigned page  = i / 64u;
    unsigned lane  = i % 64u;
    unsigned entry = iroha_stream_layout_pages[page];
    unsigned width = entry & 7u;
    unsigned bit   = (entry >> 5) * 64u + lane * width;
    unsigned base  = ((entry >> 3) & 3u);
    return base + iroha_bits_at(iroha_stream_layout_packed, bit, width);
}

IROHA_HIDDEN extern const uint8_t iroha_stream_relative[20];

IROHA_HIDDEN extern const uint8_t iroha_stream_imm0[20];

IROHA_HIDDEN extern const uint8_t iroha_stream_imm1[20];

IROHA_HIDDEN extern const uint8_t iroha_stream_moffs[20];

IROHA_HIDDEN extern const uint8_t iroha_stream_address[20];

IROHA_HIDDEN extern const uint8_t iroha_stream_far[20];

IROHA_HIDDEN extern const uint8_t iroha_stream_widths[27];

static inline unsigned iroha_byte_field_bytes(unsigned code, unsigned operand_size) {
    unsigned column = (operand_size > 16) + (operand_size > 32);
    return iroha_stream_widths[3 * code + column];
}

static inline unsigned iroha_byte_stream_layout(unsigned form, unsigned encoding) {
    unsigned index = iroha_op_first(form) + encoding - IROHA_BYTE_FIRST;
    return iroha_stream_layout(IROHA_RANK(stream_layout, index));
}

#define IROHA_LDE_PREFIX 8192u
#define IROHA_LDE_INDIRECT 16384u
#define IROHA_LDE_ESCAPE 32768u
#define IROHA_LDE_BANK 15u
#define IROHA_LDE_386 512u
#define IROHA_LDE_W 32u
#define IROHA_LDE_66 64u
#define IROHA_LDE_PROTECTED 1024u
#define IROHA_LDE_OSZ(ctx) (iroha_byte_feature(ctx, IROHA_FEATURE_X86_I386, 1u) == 1u)
#define IROHA_LDE_MIN_LIMIT 10u

IROHA_HIDDEN extern const uint16_t iroha_lde_map[256];

IROHA_HIDDEN extern const uint16_t iroha_lde_blocked[2];

typedef uint16_t Iroha_Length_Row[8];

IROHA_HIDDEN extern const Iroha_Length_Row iroha_lde_refinements[5];

IROHA_HIDDEN extern const uint32_t iroha_lde_first[256];

IROHA_HIDDEN extern const uint32_t iroha_lde_pairs[2048];

IROHA_HIDDEN extern const uint32_t iroha_lde_selections[2081];

IROHA_HIDDEN extern const uint32_t iroha_lde_forms[624];

IROHA_HIDDEN extern const uint8_t iroha_lde_repeats[512];

static inline unsigned iroha_byte_candidate_address(const Iroha_Byte_State *state, unsigned form,
                                                    unsigned encoding) {
    unsigned layout = iroha_byte_stream_layout(form, encoding);
    return iroha_byte_address_size(state, iroha_stream_address[layout]);
}

IROHA_HIDDEN Iroha_Error iroha_decode_bytes(const Iroha_Context *ctx, const uint8_t *text, size_t length,
                                      Iroha_Match *match, Iroha_Decode_Info *info);

enum {
    IROHA_LDE_WINDOW       = IROHA_INLINE_BYTES,
    IROHA_LDE_MAX_PREFIXES = IROHA_LDE_WINDOW - 4,
};

static inline unsigned iroha_byte_pair(const uint8_t *text) {
    return iroha_lde_pairs[(text[0] | ((unsigned)text[1] << 8)) & 2047u];
}

typedef struct Iroha_Legacy_Head {
    uint16_t opcode;
    uint8_t  modrm;
    uint8_t  key;
    unsigned size;
} Iroha_Legacy_Head;

static inline Iroha_Legacy_Head iroha_byte_length_profile(const Iroha_Context *ctx,
                                                          const uint8_t *text, unsigned skip,
                                                          unsigned opcode, unsigned entry,
                                                          unsigned flags) {
    const Iroha_Legacy_Head miss = {0};
    unsigned blocked = (unsigned)!IROHA_LDE_OSZ(ctx) * IROHA_LDE_386;
    blocked |= (unsigned)(ctx->emulation8080 != 0) * IROHA_LDE_PROTECTED;
    if (flags & blocked) {
        return miss;
    }
    if (entry & IROHA_LDE_INDIRECT) {
        unsigned gate = iroha_lde_blocked[(entry & (IROHA_LDE_INDIRECT - 1u)) >> 8];
        if (gate && iroha_byte_gate(ctx, gate)) {
            return miss;
        }
        unsigned reg = (text[skip + 1] >> 3) & 7u;
        entry        = iroha_lde_refinements[(uint8_t)entry][reg];
    }
    static const uint8_t shifts[] = {0, 4, 8, 4};
    unsigned width = (flags & (IROHA_LDE_W | IROHA_LDE_66)) / IROHA_LDE_W;
    unsigned base  = (entry >> shifts[width]) & 15u;
    if (!base) {
        return miss;
    }
    unsigned suffix = iroha_byte_pair(text + skip + 1) >> 24;
    unsigned extra  = suffix & (7u * (entry >> 12));
    unsigned size   = skip + base + extra;
    if (size > IROHA_LDE_WINDOW) {
        return miss;
    }
    if (size > IROHA_LDE_MIN_LIMIT && size > iroha_byte_limit(ctx)) {
        return miss;
    }
    unsigned bank = flags & IROHA_LDE_BANK;
    if (bank) {
        unsigned offset = iroha_lde_repeats[opcode];
        if (offset) {
            opcode = 512u + (offset - 1u) + (bank - 1u);
        }
    }
    unsigned key = (suffix & ~7u) | ((flags >> 4) & 7u);
    return (Iroha_Legacy_Head){opcode, text[skip + 1], key, size};
}

IROHA_HIDDEN IROHA_NOINLINE
Iroha_Legacy_Head iroha_byte_length_extended(const Iroha_Context *ctx, const uint8_t *text,
                                                    unsigned entry);

static IROHA_INLINE Iroha_Legacy_Head iroha_byte_length_legacy(const Iroha_Context *ctx,
                                                               const uint8_t       *text) {
    unsigned lead     = iroha_lde_first[text[0]];
    unsigned next     = iroha_byte_pair(text + 1);
    unsigned first    = next >> 24;
    unsigned second   = iroha_byte_pair(text + 2) >> 24;
    unsigned selected = next >> ((lead >> 11) & 31u);
    unsigned base     = (lead + selected) >> 4;
    unsigned direct   = lead & first & 7u;
    unsigned prefixed = selected & second & 7u;
    unsigned size     = (base + direct + prefixed) & 15u;
    if (size - 1u >= IROHA_LDE_MIN_LIMIT || size > IROHA_LDE_WINDOW) {
        if (!(lead >> 16)) {
            return (Iroha_Legacy_Head){0};
        }
        if ((lead & (IROHA_LDE_PREFIX << 16)) &&
            (iroha_lde_first[text[1]] >> 16) == IROHA_LDE_ESCAPE) {
            unsigned opcode = text[2];
            return iroha_byte_length_profile(ctx, text, 2, 256u + opcode, iroha_lde_map[opcode],
                                             lead >> 16);
        }
        return iroha_byte_length_extended(ctx, text, lead >> 16);
    }
    uint32_t raw = (uint32_t)text[0] | ((uint32_t)text[1] << 8) | ((uint32_t)text[2] << 16) |
                   ((uint32_t)text[3] << 24);
    unsigned shift  = lead & 8u;
    unsigned key    = ((first | (second << 8)) >> shift) & 0x78u;
    unsigned opcode = ((raw >> shift) & 255u) | (lead & 256u);
    key |= (lead >> 9) & 3u;
    return (Iroha_Legacy_Head){opcode, (raw >> (8u + shift)) & 255u, key, size};
}

IROHA_HIDDEN IROHA_NOINLINE
unsigned iroha_byte_refine(const Iroha_Context *ctx, unsigned entry, unsigned modrm);

typedef struct Iroha_Byte_Projection {
    unsigned size;
    unsigned form;
} Iroha_Byte_Projection;

static inline void iroha_byte_store(const uint8_t *text, uint32_t ea, Iroha_Instruction *out,
                                    Iroha_Byte_Projection result) {
    static const uint8_t keep[2 * IROHA_LDE_WINDOW] = {
        255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
    };
    const uint8_t *mask = keep + IROHA_LDE_WINDOW - result.size;
    uint64_t       first;
    uint64_t       first_mask;
    uint32_t       last;
    uint32_t       last_mask;
    memcpy(&first, text, sizeof(first));
    memcpy(&last, text + sizeof(first), sizeof(last));
    memcpy(&first_mask, mask, sizeof(first_mask));
    memcpy(&last_mask, mask + sizeof(first), sizeof(last_mask));
    first &= first_mask;
    last &= last_mask;
    out->size = (uint16_t)result.size;
    out->form = (uint16_t)result.form;
    out->ea   = ea;
    memcpy(out->bytes, &first, sizeof(first));
    memcpy(out->bytes + sizeof(first), &last, sizeof(last));
}

IROHA_HIDDEN IROHA_NOINLINE
Iroha_Byte_Projection iroha_byte_vector(const Iroha_Context *ctx, const uint8_t *text);

static IROHA_INLINE Iroha_Byte_Projection iroha_byte_project(const Iroha_Context *ctx,
                                                             const uint8_t *text) {
    Iroha_Legacy_Head head = iroha_byte_length_legacy(ctx, text);
    unsigned          size = head.size;
    if (!size) {
        return iroha_byte_vector(ctx, text);
    }
    size_t   group = iroha_lde_forms[head.opcode];
    unsigned entry = iroha_lde_selections[(group >> 7) + (head.key & group)];
    if (!(entry & 0xff0000u)) {
        entry = iroha_byte_refine(ctx, entry, head.modrm);
        if (!entry) {
            return (Iroha_Byte_Projection){0};
        }
        --entry;
    }
    unsigned word    = entry >> 24;
    uint64_t missing = ctx->known.words[word] & ~ctx->present.words[word];
    if (missing & iroha_lde_required[(uint8_t)(entry >> 16)]) {
        return (Iroha_Byte_Projection){0};
    }
    return (Iroha_Byte_Projection){size, (uint16_t)entry};
}

IROHA_HIDDEN extern const uint16_t iroha_byte_vsib_register[4];

static inline uint64_t iroha_byte_target(uint64_t next, const Iroha_Operand_View *view) {
    uint64_t target = next + view->value;
    if (view->base == IROHA_REG_X86_EIP) {
        target = (uint32_t)target;
    }
    return target;
}

IROHA_HIDDEN extern const uint32_t iroha_wo_offset_bits[305];

IROHA_HIDDEN extern const uint16_t iroha_wo_offset_rank[305];

IROHA_HIDDEN extern const uint32_t iroha_wo_offset_pages[195];

IROHA_HIDDEN extern const uint32_t iroha_wo_offset_packed[1580];

static inline unsigned iroha_wo_offset(unsigned i) {
    unsigned page  = i / 32u;
    unsigned lane  = i % 32u;
    unsigned entry = iroha_wo_offset_pages[page];
    unsigned width = entry & 15u;
    unsigned bit   = (entry >> 17) * 32u + lane * width;
    unsigned base  = ((entry >> 4) & 8191u);
    return base + iroha_bits_at(iroha_wo_offset_packed, bit, width);
}

IROHA_HIDDEN extern const uint32_t iroha_wo_layout_pages[93];

IROHA_HIDDEN extern const uint32_t iroha_wo_layout_packed[1610];

static inline unsigned iroha_wo_layout(unsigned i) {
    unsigned page  = i / 64u;
    unsigned lane  = i % 64u;
    unsigned entry = iroha_wo_layout_pages[page];
    unsigned width = entry & 15u;
    unsigned bit   = (entry >> 14) * 64u + lane * width;
    unsigned base  = ((entry >> 4) & 1023u);
    return base + iroha_bits_at(iroha_wo_layout_packed, bit, width);
}

IROHA_HIDDEN extern const uint16_t iroha_wo_value_pages[9];

IROHA_HIDDEN extern const uint32_t iroha_wo_value_packed[330];

static inline unsigned iroha_wo_value(unsigned i) {
    unsigned page  = i / 128u;
    unsigned lane  = i % 128u;
    unsigned entry = iroha_wo_value_pages[page];
    unsigned width = entry & 15u;
    unsigned bit   = (entry >> 4) * 128u + lane * width;
    unsigned base  = ((entry >> 4) & 0u);
    return base + iroha_bits_at(iroha_wo_value_packed, bit, width);
}

IROHA_HIDDEN extern const uint32_t iroha_wo_base_bits[36];

IROHA_HIDDEN extern const uint8_t iroha_wo_base_rank[36];

IROHA_HIDDEN extern const uint16_t iroha_wo_base_values_pages[3];

IROHA_HIDDEN extern const uint32_t iroha_wo_base_values_packed[5];

static inline unsigned iroha_wo_base_values(unsigned i) {
    unsigned page  = i / 8u;
    unsigned lane  = i % 8u;
    unsigned entry = iroha_wo_base_values_pages[page];
    unsigned width = entry & 7u;
    unsigned bit   = (entry >> 13) * 8u + lane * width;
    unsigned base  = ((entry >> 3) & 1023u);
    return base + iroha_bits_at(iroha_wo_base_values_packed, bit, width);
}

static inline unsigned iroha_wo_base(unsigned i) {
    if (!IROHA_HAS(wo_base, i)) {
        return 0u;
    }
    return iroha_wo_base_values(IROHA_RANK(wo_base, i));
}

IROHA_HIDDEN extern const uint32_t iroha_wo_refs_bits[36];

IROHA_HIDDEN extern const uint8_t iroha_wo_refs_rank[36];

IROHA_HIDDEN extern const uint16_t iroha_wo_refs_values_pages[17];

IROHA_HIDDEN extern const uint32_t iroha_wo_refs_values_packed[30];

static inline unsigned iroha_wo_refs_values(unsigned i) {
    unsigned page  = i / 8u;
    unsigned lane  = i % 8u;
    unsigned entry = iroha_wo_refs_values_pages[page];
    unsigned width = entry & 15u;
    unsigned bit   = (entry >> 7) * 8u + lane * width;
    unsigned base  = ((entry >> 4) & 7u);
    return base + iroha_bits_at(iroha_wo_refs_values_packed, bit, width);
}

static inline unsigned iroha_wo_refs(unsigned i) {
    if (!IROHA_HAS(wo_refs, i)) {
        return 0u;
    }
    return iroha_wo_refs_values(IROHA_RANK(wo_refs, i));
}

IROHA_HIDDEN extern const uint32_t iroha_wo_scale_bits[36];

IROHA_HIDDEN extern const uint8_t iroha_wo_scale_rank[36];

IROHA_HIDDEN extern const uint32_t iroha_wo_scale_values_data[8];

static inline unsigned iroha_wo_scale_values(unsigned i) {
    return iroha_packed(iroha_wo_scale_values_data, i, 10u);
}

static inline unsigned iroha_wo_scale(unsigned i) {
    if (!IROHA_HAS(wo_scale, i)) {
        return 0u;
    }
    return iroha_wo_scale_values(IROHA_RANK(wo_scale, i));
}

IROHA_HIDDEN extern const uint32_t iroha_wo_flags_bits[36];

IROHA_HIDDEN extern const uint8_t iroha_wo_flags_rank[36];

IROHA_HIDDEN extern const uint8_t iroha_wo_flags_values_pages[5];

IROHA_HIDDEN extern const uint32_t iroha_wo_flags_values_packed[15];

static inline unsigned iroha_wo_flags_values(unsigned i) {
    unsigned page  = i / 32u;
    unsigned lane  = i % 32u;
    unsigned entry = iroha_wo_flags_values_pages[page];
    unsigned width = entry & 7u;
    unsigned bit   = (entry >> 4) * 32u + lane * width;
    unsigned base  = ((entry >> 3) & 1u);
    return base + iroha_bits_at(iroha_wo_flags_values_packed, bit, width);
}

static inline unsigned iroha_wo_flags(unsigned i) {
    if (!IROHA_HAS(wo_flags, i)) {
        return 0u;
    }
    return iroha_wo_flags_values(IROHA_RANK(wo_flags, i));
}

IROHA_HIDDEN extern const uint32_t iroha_wo_raw_bits[36];

IROHA_HIDDEN extern const uint8_t iroha_wo_raw_rank[36];

IROHA_HIDDEN extern const uint32_t iroha_wo_raw_values_data[10];

static inline unsigned iroha_wo_raw_values(unsigned i) {
    return iroha_packed(iroha_wo_raw_values_data, i, 9u);
}

static inline unsigned iroha_wo_raw(unsigned i) {
    if (!IROHA_HAS(wo_raw, i)) {
        return 0u;
    }
    return iroha_wo_raw_values(IROHA_RANK(wo_raw, i));
}

IROHA_HIDDEN extern const uint32_t iroha_wo_width_bits[36];

IROHA_HIDDEN extern const uint8_t iroha_wo_width_rank[36];

IROHA_HIDDEN extern const uint32_t iroha_wo_width_values_pages[8];

IROHA_HIDDEN extern const uint32_t iroha_wo_width_values_packed[53];

static inline unsigned iroha_wo_width_values(unsigned i) {
    unsigned page  = i / 32u;
    unsigned lane  = i % 32u;
    unsigned entry = iroha_wo_width_values_pages[page];
    unsigned width = entry & 15u;
    unsigned bit   = (entry >> 14) * 32u + lane * width;
    unsigned base  = ((entry >> 4) & 1023u) + (lane - 32u) * 2u;
    return base + iroha_bits_at(iroha_wo_width_values_packed, bit, width);
}

static inline unsigned iroha_wo_width(unsigned i) {
    if (!IROHA_HAS(wo_width, i)) {
        return 0u;
    }
    return iroha_wo_width_values(IROHA_RANK(wo_width, i));
}

IROHA_HIDDEN extern const uint32_t iroha_wo_stride_bits[36];

IROHA_HIDDEN extern const uint16_t iroha_wo_stride_rank[36];

IROHA_HIDDEN extern const uint32_t iroha_wo_stride_values_pages[21];

IROHA_HIDDEN extern const uint32_t iroha_wo_stride_values_packed[70];

static inline unsigned iroha_wo_stride_values(unsigned i) {
    unsigned page  = i / 16u;
    unsigned lane  = i % 16u;
    unsigned entry = iroha_wo_stride_values_pages[page];
    unsigned width = entry & 15u;
    unsigned bit   = (entry >> 14) * 16u + lane * width;
    unsigned base  = ((entry >> 4) & 1023u) + (lane - 16u) * 1u;
    return base + iroha_bits_at(iroha_wo_stride_values_packed, bit, width);
}

static inline unsigned iroha_wo_stride(unsigned i) {
    if (!IROHA_HAS(wo_stride, i)) {
        return 0u;
    }
    return iroha_wo_stride_values(IROHA_RANK(wo_stride, i));
}

IROHA_HIDDEN extern const uint32_t iroha_wo_vector_bits[36];

IROHA_HIDDEN extern const uint8_t iroha_wo_vector_rank[36];

IROHA_HIDDEN extern const uint32_t iroha_wo_vector_values_pages[15];

IROHA_HIDDEN extern const uint32_t iroha_wo_vector_values_packed[18];

static inline unsigned iroha_wo_vector_values(unsigned i) {
    unsigned page  = i / 16u;
    unsigned lane  = i % 16u;
    unsigned entry = iroha_wo_vector_values_pages[page];
    unsigned width = entry & 15u;
    unsigned bit   = (entry >> 12) * 16u + lane * width;
    unsigned base  = ((entry >> 4) & 255u);
    return base + iroha_bits_at(iroha_wo_vector_values_packed, bit, width);
}

static inline unsigned iroha_wo_vector(unsigned i) {
    if (!IROHA_HAS(wo_vector, i)) {
        return 0u;
    }
    return iroha_wo_vector_values(IROHA_RANK(wo_vector, i));
}

IROHA_HIDDEN extern const uint32_t iroha_wo_file_bits[36];

IROHA_HIDDEN extern const uint16_t iroha_wo_file_rank[36];

IROHA_HIDDEN extern const uint32_t iroha_wo_file_values_pages[38];

IROHA_HIDDEN extern const uint32_t iroha_wo_file_values_packed[95];

static inline unsigned iroha_wo_file_values(unsigned i) {
    unsigned page  = i / 16u;
    unsigned lane  = i % 16u;
    unsigned entry = iroha_wo_file_values_pages[page];
    unsigned width = entry & 15u;
    unsigned bit   = (entry >> 14) * 16u + lane * width;
    unsigned base  = ((entry >> 4) & 1023u);
    return base + iroha_bits_at(iroha_wo_file_values_packed, bit, width);
}

static inline unsigned iroha_wo_file(unsigned i) {
    if (!IROHA_HAS(wo_file, i)) {
        return 0u;
    }
    return iroha_wo_file_values(IROHA_RANK(wo_file, i));
}

IROHA_HIDDEN extern const uint8_t iroha_wo_memory_pages[36];

IROHA_HIDDEN extern const uint32_t iroha_wo_memory_packed[24];

static inline unsigned iroha_wo_memory(unsigned i) {
    unsigned page  = i / 32u;
    unsigned lane  = i % 32u;
    unsigned entry = iroha_wo_memory_pages[page];
    unsigned width = entry & 1u;
    unsigned bit   = (entry >> 1) * 32u + lane * width;
    unsigned base  = ((entry >> 1) & 0u);
    return base + iroha_bits_at(iroha_wo_memory_packed, bit, width);
}

IROHA_HIDDEN extern const uint32_t iroha_wo_group_bits[36];

IROHA_HIDDEN extern const uint8_t iroha_wo_group_rank[36];

IROHA_HIDDEN extern const uint16_t iroha_wo_group_values_pages[5];

IROHA_HIDDEN extern const uint32_t iroha_wo_group_values_packed[20];

static inline unsigned iroha_wo_group_values(unsigned i) {
    unsigned page  = i / 16u;
    unsigned lane  = i % 16u;
    unsigned entry = iroha_wo_group_values_pages[page];
    unsigned width = entry & 15u;
    unsigned bit   = (entry >> 11) * 16u + lane * width;
    unsigned base  = ((entry >> 4) & 127u);
    return base + iroha_bits_at(iroha_wo_group_values_packed, bit, width);
}

static inline unsigned iroha_wo_group(unsigned i) {
    if (!IROHA_HAS(wo_group, i)) {
        return 0u;
    }
    return iroha_wo_group_values(IROHA_RANK(wo_group, i));
}

IROHA_HIDDEN extern const uint16_t iroha_wo_step_bits[36];

IROHA_HIDDEN extern const uint8_t iroha_wo_step_rank[36];

IROHA_HIDDEN extern const uint32_t iroha_wo_step_values_data[4];

static inline unsigned iroha_wo_step_values(unsigned i) {
    return iroha_packed(iroha_wo_step_values_data, i, 10u);
}

static inline unsigned iroha_wo_step(unsigned i) {
    if (!IROHA_HAS(wo_step, i)) {
        return 0u;
    }
    return iroha_wo_step_values(IROHA_RANK(wo_step, i));
}

IROHA_HIDDEN extern const uint32_t iroha_wo_shift_bits[36];

IROHA_HIDDEN extern const uint8_t iroha_wo_shift_rank[36];

IROHA_HIDDEN extern const uint32_t iroha_wo_shift_values_data[5];

static inline unsigned iroha_wo_shift_values(unsigned i) {
    return iroha_packed(iroha_wo_shift_values_data, i, 9u);
}

static inline unsigned iroha_wo_shift(unsigned i) {
    if (!IROHA_HAS(wo_shift, i)) {
        return 0u;
    }
    return iroha_wo_shift_values(IROHA_RANK(wo_shift, i));
}

IROHA_HIDDEN extern const uint32_t iroha_wo_kind_bits[36];

IROHA_HIDDEN extern const uint8_t iroha_wo_kind_rank[36];

IROHA_HIDDEN extern const uint32_t iroha_wo_kind_values_data[2];

static inline unsigned iroha_wo_kind_values(unsigned i) {
    return iroha_packed(iroha_wo_kind_values_data, i, 9u);
}

static inline unsigned iroha_wo_kind(unsigned i) {
    if (!IROHA_HAS(wo_kind, i)) {
        return 0u;
    }
    return iroha_wo_kind_values(IROHA_RANK(wo_kind, i));
}

IROHA_HIDDEN extern const uint32_t iroha_wo_subtract_bits[36];

IROHA_HIDDEN extern const uint8_t iroha_wo_subtract_rank[36];

IROHA_HIDDEN extern const uint16_t iroha_wo_subtract_values_pages[1];

IROHA_HIDDEN extern const uint32_t iroha_wo_subtract_values_packed[2];

static inline unsigned iroha_wo_subtract_values(unsigned i) {
    unsigned page  = i / 8u;
    unsigned lane  = i % 8u;
    unsigned entry = iroha_wo_subtract_values_pages[page];
    unsigned width = entry & 1u;
    unsigned bit   = (entry >> 10) * 8u + lane * width;
    unsigned base  = ((entry >> 1) & 511u);
    return base + iroha_bits_at(iroha_wo_subtract_values_packed, bit, width);
}

static inline unsigned iroha_wo_subtract(unsigned i) {
    if (!IROHA_HAS(wo_subtract, i)) {
        return 0u;
    }
    return iroha_wo_subtract_values(IROHA_RANK(wo_subtract, i));
}

IROHA_HIDDEN extern const uint32_t iroha_wo_mask[835];

IROHA_HIDDEN extern const uint16_t iroha_wo_cuts_starts[414];

IROHA_HIDDEN extern const uint16_t iroha_wo_cuts[762];

IROHA_HIDDEN extern const uint16_t iroha_wo_lut[3586];

IROHA_HIDDEN extern const uint16_t iroha_wo_first[40];

IROHA_HIDDEN extern const uint16_t iroha_wo_span[40];

IROHA_HIDDEN extern const uint16_t iroha_wo_pages[40];

IROHA_HIDDEN extern const uint32_t iroha_wo_page_bits[195];

IROHA_HIDDEN extern const uint16_t iroha_wo_page_rank[195];

IROHA_HIDDEN extern const uint32_t iroha_wo_page_values_pages[22];

IROHA_HIDDEN extern const uint32_t iroha_wo_page_values_packed[26];

static inline unsigned iroha_wo_page_values(unsigned i) {
    unsigned page  = i / 32u;
    unsigned lane  = i % 32u;
    unsigned entry = iroha_wo_page_values_pages[page];
    unsigned width = entry & 15u;
    unsigned bit   = (entry >> 13) * 32u + lane * width;
    unsigned base  = ((entry >> 4) & 511u) + (lane - 32u) * 1u;
    return base + iroha_bits_at(iroha_wo_page_values_packed, bit, width);
}

static inline unsigned iroha_wo_page(unsigned i) {
    if (!IROHA_HAS(wo_page, i)) {
        return 37u;
    }
    return iroha_wo_page_values(IROHA_RANK(wo_page, i));
}

IROHA_HIDDEN extern const uint32_t iroha_wo_registers_bits[203];

IROHA_HIDDEN extern const uint16_t iroha_wo_registers_rank[203];

IROHA_HIDDEN extern const uint32_t iroha_wo_registers_values_pages[167];

IROHA_HIDDEN extern const uint32_t iroha_wo_registers_values_packed[642];

static inline unsigned iroha_wo_registers_values(unsigned i) {
    unsigned page  = i / 16u;
    unsigned lane  = i % 16u;
    unsigned entry = iroha_wo_registers_values_pages[page];
    unsigned width = entry & 15u;
    unsigned bit   = (entry >> 18) * 16u + lane * width;
    unsigned base  = ((entry >> 4) & 16383u) + (lane - 16u) * 1u;
    return base + iroha_bits_at(iroha_wo_registers_values_packed, bit, width);
}

static inline unsigned iroha_wo_registers(unsigned i) {
    if (!IROHA_HAS(wo_registers, i)) {
        return 0u;
    }
    return iroha_wo_registers_values(IROHA_RANK(wo_registers, i));
}

static inline uint64_t iroha_wo_choose(uint64_t condition, uint64_t yes, uint64_t no) {
    if (condition) {
        return yes;
    }
    return no;
}

static inline uint64_t iroha_wo_signed(uint64_t value, unsigned width) {
    uint64_t sign = UINT64_C(1) << (width - 1);
    return (value ^ sign) - sign;
}

static inline unsigned iroha_wo_lookup(unsigned start, unsigned count, uint64_t key) {
    if (key >= count) {
        return 0;
    }
    return iroha_wo_lut[start + key];
}

static inline unsigned iroha_word_operand(unsigned form, unsigned encoding, unsigned index) {
    unsigned id = iroha_word_slot(iroha_op_first(form) + encoding);
    return iroha_wo_layout(iroha_wo_offset(IROHA_RANK(wo_offset, id)) + index);
}

static inline unsigned iroha_wo_register(unsigned file, unsigned number) {
    number -= iroha_wo_first[file];
    if (number >= iroha_wo_span[file]) {
        return 0;
    }
    unsigned page = iroha_wo_page(iroha_wo_pages[file] + number / 16);
    return iroha_wo_registers(page * 16 + number % 16);
}

static inline uint64_t iroha_wo_repeat(uint64_t value, unsigned unit, unsigned bits) {
    for (; unit < bits; unit *= 2) {
        value |= value << unit;
    }
    return value;
}

static inline uint64_t iroha_wo_rotate(uint64_t value, unsigned count, unsigned width) {
    count &= width - 1;
    uint64_t mask = UINT64_MAX >> (64 - width);
    return ((value >> count) | (value << ((width - count) & (width - 1)))) & mask;
}

static inline uint64_t iroha_wo_bitmask(unsigned code, unsigned width) {
    unsigned ones = (code >> 6) & 63u;
    unsigned size = 64;
    if (!(code & 4096u)) {
        size = 32;
        while (size > 1 && (ones & size)) {
            size >>= 1;
        }
    }
    if (size == 1 || size > width || (ones & (size - 1)) == size - 1) {
        return 0;
    }
    uint64_t run = (UINT64_C(1) << ((ones & (size - 1)) + 1)) - 1;
    return iroha_wo_repeat(iroha_wo_rotate(run, code, size), size, width);
}

static inline uint64_t iroha_wo_bytes(unsigned bits) {
    uint64_t mask = 0;
    for (unsigned i = 0; i < 8; ++i) {
        mask |= (uint64_t)(((bits >> i) & 1) * 255) << (8 * i);
    }
    return mask;
}

static inline uint64_t iroha_wo_float(unsigned code, unsigned bits) {
    unsigned exponent = 8;
    if (bits == 16) {
        exponent = 5;
    } else if (bits == 64) {
        exponent = 11;
    }
    unsigned fraction = bits - exponent - 1;
    unsigned power    = 1u << (exponent - 1);
    if (code & 64) {
        power -= 4;
    }
    return ((uint64_t)(code >> 7) << (bits - 1)) | ((uint64_t)power << fraction) |
           ((uint64_t)(code & 63u) << (fraction - 4));
}

static inline uint64_t iroha_wo_simd(unsigned code) {
    unsigned mode = code >> 8;
    uint64_t byte = code & 255;
    if (mode < 8) {
        return iroha_wo_repeat(byte << (8 * (mode >> 1)), 32, 64);
    }
    if (mode < 12) {
        return iroha_wo_repeat(byte << (8 * ((mode >> 1) & 1)), 16, 64);
    }
    if (mode < 14) {
        unsigned shift = 8 * (mode - 11);
        return iroha_wo_repeat(((byte + 1) << shift) - 1, 32, 64);
    }
    if (mode == 14) {
        return iroha_wo_repeat(byte, 8, 64);
    }
    if (mode == 15) {
        return iroha_wo_repeat(iroha_wo_float((unsigned)byte, 32), 32, 64);
    }
    return iroha_wo_bytes((unsigned)byte);
}

static inline int iroha_wo_valid_replication(unsigned code) {
    unsigned mode = code >> 8;
    return !mode || mode > 3 || (code & 255);
}

static inline uint64_t iroha_wo_modified(unsigned code, unsigned thumb) {
    unsigned byte = code & 255;
    if (!thumb) {
        return iroha_wo_rotate(byte, (code >> 8) * 2, 32);
    }
    switch (code >> 8) {
    case 0:
        return byte;
    case 1:
        return byte * 0x00010001u;
    case 2:
        return byte * 0x01000100u;
    case 3:
        return byte * 0x01010101u;
    default:
        return iroha_wo_rotate(byte | 128u, code >> 7, 32);
    }
}

static inline int iroha_wo_encode_mask(uint64_t value, unsigned width, unsigned *code) {
    if (!value || (width == 32 && value >> 32)) {
        return 0;
    }
    unsigned size = width;
    while (size > 2 && iroha_wo_rotate(value, size / 2, width) == value) {
        size /= 2;
    }
    uint64_t element = value & (UINT64_MAX >> (64 - size));
    unsigned ones    = 0;
    for (uint64_t bits = element; bits; bits &= bits - 1) {
        ++ones;
    }
    if (ones == size) {
        return 0;
    }
    uint64_t run = (UINT64_C(1) << ones) - 1;
    for (unsigned rotation = 0; rotation < size; ++rotation) {
        if (iroha_wo_rotate(run, rotation, size) == element) {
            unsigned imms = ((0u - 2 * size) & 63u) | (ones - 1);
            *code         = ((size == 64) << 12) | (imms << 6) | rotation;
            return 1;
        }
    }
    return 0;
}

static inline int iroha_wo_encode_modified(uint64_t value, unsigned thumb, unsigned *code) {
    if (value >> 32) {
        return 0;
    }
    if (thumb) {
        for (unsigned mode = 0; mode < 4; ++mode) {
            unsigned byte = value & 255;
            if (mode == 2) {
                byte = (value >> 8) & 255;
            }
            *code = (mode << 8) | byte;
            if (iroha_wo_modified(*code, 1) == value) {
                return 1;
            }
        }
        for (unsigned shift = 8; shift < 32; ++shift) {
            uint64_t byte = iroha_wo_rotate(value, 32 - shift, 32);
            if (byte >= 128 && byte < 256) {
                *code = (shift << 7) | (unsigned)(byte & 127);
                return 1;
            }
        }
        return 0;
    }
    for (unsigned shift = 0; shift < 32; shift += 2) {
        uint64_t byte = iroha_wo_rotate(value, 32 - shift, 32);
        if (byte < 256) {
            *code = (shift << 7) | (unsigned)byte;
            return 1;
        }
    }
    return 0;
}

static inline int iroha_wo_encode_simd(uint64_t value, unsigned modes, unsigned *code) {
    for (; modes; modes &= modes - 1) {
        unsigned mode  = iroha_first_bit(modes);
        unsigned shift = 0;
        if (mode < 8) {
            shift = 8 * (mode >> 1);
        } else if (mode < 12) {
            shift = 8 * ((mode >> 1) & 1);
        } else if (mode < 14) {
            shift = 8 * (mode - 11);
        }
        unsigned byte = (value >> shift) & 255;
        if (mode == 15) {
            byte = ((value >> 24) & 128) | ((value >> 24) & 64) | ((value >> 19) & 63);
            byte ^= 64;
        }
        *code = (mode << 8) | byte;
        if (iroha_wo_simd(*code) == value) {
            return 1;
        }
    }
    return 0;
}

IROHA_HIDDEN extern const uint16_t iroha_wo_table_start[146];

static inline uint64_t iroha_wo_cut(unsigned cut, uint64_t word) {
    uint64_t mask = UINT32_MAX >> (31u - (cut >> 11));
    return ((word >> (cut & 31u)) & mask) << ((cut >> 5) & 63u);
}

static inline uint64_t iroha_wo_gather(unsigned list, uint64_t word) {
    uint64_t value = 0;
    for (unsigned i = iroha_wo_cuts_starts[list]; i < iroha_wo_cuts_starts[list + 1]; ++i) {
        value |= iroha_wo_cut(iroha_wo_cuts[i], word);
    }
    return value;
}

static inline unsigned iroha_wo_table(unsigned table, uint64_t key) {
    unsigned start = iroha_wo_table_start[table];
    return iroha_wo_lookup(start, iroha_wo_table_start[table + 1] - start, key);
}

IROHA_HIDDEN uint64_t iroha_word_value(const Iroha_Context *ctx, unsigned expr, uint64_t word);

IROHA_HIDDEN void iroha_word_shape_size(const Iroha_Builder *b, unsigned base, unsigned index,
                                  Iroha_Shape *shape);

IROHA_HIDDEN int iroha_word_scatter(const Iroha_Context *ctx, unsigned expr, uint64_t value,
                              uint32_t *word, uint32_t *taken);

IROHA_HIDDEN Iroha_Error iroha_word_operands(const Iroha_Context *ctx, unsigned form, unsigned slot,
                                       uint64_t word, Iroha_Decode_Info *info);

static inline unsigned iroha_word_store(Iroha_Space space, uint32_t word, uint8_t *bytes) {
    switch (space) {
    case IROHA_SPACE_ARM_A64:
        bytes[0] = (uint8_t)(word >> 0);
        bytes[1] = (uint8_t)(word >> 8);
        bytes[2] = (uint8_t)(word >> 16);
        bytes[3] = (uint8_t)(word >> 24);
        return 4u;
    case IROHA_SPACE_ARM_A32:
        bytes[0] = (uint8_t)(word >> 0);
        bytes[1] = (uint8_t)(word >> 8);
        bytes[2] = (uint8_t)(word >> 16);
        bytes[3] = (uint8_t)(word >> 24);
        return 4u;
    case IROHA_SPACE_ARM_T16:
        bytes[0] = (uint8_t)(word >> 0);
        bytes[1] = (uint8_t)(word >> 8);
        return 2u;
    case IROHA_SPACE_ARM_T32:
        bytes[0] = (uint8_t)(word >> 16);
        bytes[1] = (uint8_t)(word >> 24);
        bytes[2] = (uint8_t)(word >> 0);
        bytes[3] = (uint8_t)(word >> 8);
        return 4u;
    case IROHA_SPACE_RISCV_COMPRESSED:
        bytes[0] = (uint8_t)(word >> 0);
        bytes[1] = (uint8_t)(word >> 8);
        return 2u;
    case IROHA_SPACE_RISCV_BASE:
        bytes[0] = (uint8_t)(word >> 0);
        bytes[1] = (uint8_t)(word >> 8);
        bytes[2] = (uint8_t)(word >> 16);
        bytes[3] = (uint8_t)(word >> 24);
        return 4u;
    default:
        return 0;
    }
}

#define IROHA_WORD_MAX_CHECKS 14u

IROHA_HIDDEN extern const uint32_t iroha_word_selector_masks[217];

IROHA_HIDDEN extern const uint8_t iroha_word_selector[569];

IROHA_HIDDEN uint32_t iroha_word_inputs_value(unsigned program, const Iroha_Fields *fields);

IROHA_HIDDEN extern const uint32_t iroha_word_program_bits[305];

IROHA_HIDDEN extern const uint16_t iroha_word_program_rank[305];

IROHA_HIDDEN extern const uint32_t iroha_word_program_pages[70];

IROHA_HIDDEN extern const uint32_t iroha_word_program_packed[828];

static inline unsigned iroha_word_program(unsigned i) {
    unsigned page  = i / 64u;
    unsigned lane  = i % 64u;
    unsigned entry = iroha_word_program_pages[page];
    unsigned width = entry & 15u;
    unsigned bit   = (entry >> 14) * 64u + lane * width;
    unsigned base  = ((entry >> 4) & 1023u);
    return base + iroha_bits_at(iroha_word_program_packed, bit, width);
}

static inline unsigned iroha_guard_bits(uint32_t word, unsigned cut) {
    return (word >> (cut & 31u)) & (UINT32_MAX >> (31u - (cut >> 5)));
}

IROHA_HIDDEN Iroha_Error iroha_word_check(const Iroha_Context *ctx, unsigned slot,
                                    uint32_t word, Iroha_Fields *fields);

static inline int iroha_word_allowed(const Iroha_Context *ctx, unsigned bit) {
    unsigned index  = IROHA_WORD(bit);
    uint64_t denied = ctx->known.words[index] & ~ctx->present.words[index];
    return (denied & IROHA_BIT(bit)) == 0;
}

static inline int iroha_word_supported(const Iroha_Context *ctx, unsigned form) {
    unsigned rule = iroha_word_support((form - IROHA_WORD_FORM_START) >> 3);
    if (!rule) {
        return IrohaSupports(ctx, (int)form) != IROHA_NO;
    }
    unsigned modes = iroha_word_support_modes[rule];
    if (!(modes & iroha_bitness_mask(ctx->bitness))) {
        return 0;
    }
    unsigned first  = iroha_word_support_first[rule];
    unsigned second = iroha_word_support_second[rule];
    unsigned third  = iroha_word_support_third[rule];
    if (modes & 16u) {
        return iroha_word_allowed(ctx, first) || iroha_word_allowed(ctx, second) ||
               (third && iroha_word_allowed(ctx, third));
    }
    return iroha_word_allowed(ctx, first) && (!second || iroha_word_allowed(ctx, second)) &&
           (!third || iroha_word_allowed(ctx, third));
}

IROHA_HIDDEN Iroha_Error iroha_decode_word(const Iroha_Context *ctx, const uint8_t *text, size_t length,
                                     Iroha_Match *match, Iroha_Decode_Info *info);

IROHA_HIDDEN extern const uint8_t iroha_direct_arm[2048];

typedef struct Iroha_ARM_Row {
    uint32_t mask;
    uint32_t match;
    uint16_t form;
    uint16_t choice;
} Iroha_ARM_Row;

IROHA_HIDDEN extern const Iroha_ARM_Row iroha_direct_arm_rows[181];

IROHA_HIDDEN extern const uint16_t iroha_direct_arm_selector[41];

IROHA_HIDDEN extern const uint16_t iroha_direct_arm_alternate[41];

IROHA_HIDDEN extern const uint8_t iroha_direct_arm_low_guard[41];

IROHA_HIDDEN extern const uint8_t iroha_direct_arm_high_guard[41];

IROHA_HIDDEN extern const uint8_t iroha_direct_riscv[2048];

typedef struct Iroha_RISCV_Row {
    uint32_t forms;
    uint32_t mask;
    uint32_t selector;
    uint32_t exclude;
} Iroha_RISCV_Row;

IROHA_HIDDEN extern const Iroha_RISCV_Row iroha_direct_riscv_rows[82];

static IROHA_INLINE unsigned iroha_direct_form(const Iroha_Context *ctx, uint32_t word,
                                                  unsigned *size) {
    switch (ctx->arch) {
    case IROHA_ARM: {
        if (!(iroha_word_allowed(ctx, 868u))) {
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
        if (!(iroha_word_allowed(ctx, 1412u))) {
            return 0;
        }
        if (!(iroha_word_allowed(ctx, 1277u) | iroha_word_allowed(ctx, 1272u))) {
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

IROHA_HIDDEN uint64_t iroha_word_pc(const Iroha_Context *ctx, const Iroha_Instruction *inst);

IROHA_HIDDEN uint32_t iroha_word_defaults(unsigned space);

IROHA_HIDDEN unsigned iroha_fmt_hle(unsigned tags, unsigned rep);

enum {
    IROHA_FMT_REP_F2      = 3,
    IROHA_FMT_SHIFT_TABLE = 26,
    IROHA_FMT_ROR         = 1196,
    IROHA_FMT_RRX         = 1200,
    IROHA_FMT_UXTX        = 1204,
};

typedef struct Iroha_Format_Dialect {
    uint16_t arch;
    uint16_t key;
    uint16_t fallback;
    uint8_t  standard;
    uint8_t  reverse;
    uint8_t  aliases;
    uint8_t  segments;
    uint8_t  literal;
    uint8_t  spelling;
} Iroha_Format_Dialect;

IROHA_HIDDEN extern const uint16_t iroha_detail_roots[27];

IROHA_HIDDEN extern const uint32_t iroha_attributes_bits[623];

IROHA_HIDDEN extern const uint16_t iroha_attributes_rank[623];

IROHA_HIDDEN extern const uint32_t iroha_attributes_pages[319];

IROHA_HIDDEN extern const uint32_t iroha_attributes_packed[2105];

enum {
    IROHA_NUMBER_START = 4,
    IROHA_WORD_START   = 1024,
    IROHA_TEST_START   = 16384,
    IROHA_LIST_START   = 32768,
};

IROHA_HIDDEN extern const uint32_t iroha_detail_numbers[544];

#define IROHA_SYNTAX_TEXT_START 9337u
#define IROHA_SYNTAX_TEXT_COUNT 2953u

IROHA_HIDDEN extern const uint8_t iroha_test_shape_data[3837];

IROHA_HIDDEN extern const uint16_t iroha_test_op[131];

IROHA_HIDDEN extern const uint16_t iroha_test_x[131];

IROHA_HIDDEN extern const uint16_t iroha_test_y[131];

IROHA_HIDDEN extern const uint16_t iroha_test_z[131];

IROHA_HIDDEN extern const uint8_t iroha_test_relative[131];

IROHA_HIDDEN extern const uint32_t iroha_test_x_extra_bits[120];

IROHA_HIDDEN extern const uint16_t iroha_test_x_extra_rank[120];

IROHA_HIDDEN extern const uint32_t iroha_test_x_extra_data[969];

IROHA_HIDDEN extern const uint32_t iroha_test_y_extra_bits[120];

IROHA_HIDDEN extern const uint16_t iroha_test_y_extra_rank[120];

IROHA_HIDDEN extern const uint16_t iroha_test_y_extra_data[1109];

IROHA_HIDDEN extern const uint32_t iroha_detail_keys_pages[175];

IROHA_HIDDEN extern const uint32_t iroha_detail_keys_packed[1541];

IROHA_HIDDEN extern const uint32_t iroha_detail_keys_start_pages[34];

IROHA_HIDDEN extern const uint32_t iroha_detail_keys_start_packed[99];

IROHA_HIDDEN extern const uint16_t iroha_page_group_pages[12];

IROHA_HIDDEN extern const uint32_t iroha_page_group_packed[434];

IROHA_HIDDEN extern const uint16_t iroha_page_row_pages[47];

IROHA_HIDDEN extern const uint32_t iroha_page_row_packed[246];

IROHA_HIDDEN extern const uint32_t iroha_group_schema_pages[38];

IROHA_HIDDEN extern const uint32_t iroha_group_schema_packed[88];

IROHA_HIDDEN extern const uint16_t iroha_group_width_pages[38];

IROHA_HIDDEN extern const uint32_t iroha_group_width_packed[104];

IROHA_HIDDEN extern const uint16_t iroha_group_rows_pages[38];

IROHA_HIDDEN extern const uint32_t iroha_group_rows_packed[127];

IROHA_HIDDEN extern const uint32_t iroha_group_first_pages[38];

IROHA_HIDDEN extern const uint32_t iroha_group_first_packed[88];

IROHA_HIDDEN extern const uint16_t iroha_column_base[1117];

IROHA_HIDDEN extern const uint32_t iroha_column_layout[1117];

IROHA_HIDDEN extern const uint32_t iroha_record_runs_bits[1978];

IROHA_HIDDEN extern const uint32_t iroha_record_runs_rank_data[1176];

IROHA_HIDDEN extern const uint16_t iroha_record_values[4895];

IROHA_HIDDEN extern const uint32_t iroha_record_bits[12801];

IROHA_HIDDEN int iroha_mode(const Iroha_Context *ctx);

IROHA_HIDDEN Iroha_Error iroha_segments(const Iroha_Segment *segments, unsigned count, size_t size);
#ifdef IROHA_BYTE_ARCH

#define iroha_byte_stream(ctx) ((ctx)->arch == IROHA_BYTE_ARCH)
#else
#define iroha_byte_stream(ctx) 0
#endif

static inline Iroha_Error iroha_match(const Iroha_Context *ctx, const uint8_t *text, size_t length,
                                      Iroha_Match *match, Iroha_Decode_Info *info) {
#ifdef IROHA_BYTE_ARCH
    if (iroha_byte_stream(ctx)) {
        return iroha_decode_bytes(ctx, text, length, match, info);
    }
#endif
#ifdef IROHA_WORD_STREAM
    return iroha_decode_word(ctx, text, length, match, info);
#else
    return IROHA_ERROR_MODE;
#endif
}
#ifdef IROHA_WORD_STREAM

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
#endif

IROHA_HIDDEN Iroha_Error iroha_check_step(const Iroha_Context *ctx, const Iroha_Step *step);

typedef struct Iroha_Format_Item {
    const Iroha_Operand_View *view;
    uint16_t                  id;
    uint16_t                  binding;
    uint16_t                  source;
    uint16_t                  type;
    uint16_t                  element;
    uint8_t                   kind;
    uint8_t                   role;
    uint8_t                   extra;
    uint8_t                   post;
    uint8_t                   writeback;
    uint8_t                   base;
    uint8_t                   index;
    uint8_t                   lanes;
} Iroha_Format_Item;

typedef struct Iroha_Format_State {
    const Iroha_Context        *ctx;
    const Iroha_Step           *step;
    const Iroha_Format_Dialect *dialect;
    Iroha_Text                 *out;
    Iroha_Error                 error;
    unsigned                    programs;
    unsigned                    count;
    unsigned                    hidden;
    unsigned                    ordered;
    unsigned                    prefixes;
    unsigned                    tags;
    unsigned                    memory;
    unsigned                    assembly;
    unsigned                    alias;
    unsigned                    bound;
    unsigned                    size;
    unsigned                    immediate;
    unsigned                    dfv;
    unsigned                    condition;
    unsigned                    arm;
    unsigned                    index;
    unsigned                    reg;
    unsigned                    base;
    unsigned                    scale;
    unsigned                    segment;
    unsigned                    bits;
    unsigned                    position;
    unsigned                    negative;
    unsigned                    absolute;
    unsigned                    mask;
    unsigned                    broadcast;
    unsigned                    rounding;
    uint64_t                    value;
    const Iroha_Operand_View   *view;
    const Iroha_Format_Item    *vector;
    size_t                      length;
    char                        mnemonic[128];
    Iroha_Format_Item           items[IROHA_MAX_OPERANDS];
} Iroha_Format_State;

#endif
