// Iroha instruction database
// The generator compiled me from the Iroha Instruction Database!
// Please don't edit me directly!  >//w//<
// Copyright (c) 2026 pushfq, anakatt, and contributors
// Database tables adapted for C by the Iroha generator.
// SPDX-License-Identifier: CC-BY-4.0
// https://creativecommons.org/licenses/by/4.0/

#include "internal.h"
#include "ir.inc"

#define IROHA_WIDE_LITERAL 69u
#define IROHA_FRAGMENT_FAR 200u
#define IROHA_FRAGMENT_SHORT 224u
#define IROHA_FRAGMENT_NEAR 240u
#define IROHA_FRAGMENT_FAR_EXT 8u
#define IROHA_FRAGMENT_NEAR_EXT 19u

static inline unsigned iroha_next_byte(Iroha_Cursor *c) {
    unsigned at = c->at;
    for (;;) {
        unsigned start = at;
        unsigned code  = iroha_ir[at++];
        if (code < IROHA_FRAGMENT_FAR || code == 255) {
            unsigned value;
            if (code == 255) {
                value = iroha_ir[at++];
            } else {
                value = iroha_ir_literals[code];
            }
            ++c->pc;
            if (c->depth && c->pc == c->end[c->depth - 1]) {
                at = c->resume[--c->depth];
            }
            c->at = at;
            return value;
        }
        unsigned distance = iroha_ir[at++];
        unsigned length;
        if (code < IROHA_FRAGMENT_SHORT) {
            distance |= (unsigned)iroha_ir[at++] << 8 | (code & 3) << 16;
            length   = 3 + (code - IROHA_FRAGMENT_FAR) / 4;
            if (length == IROHA_FRAGMENT_FAR_EXT) {
                length += iroha_ir[at++];
            }
        } else if (code < IROHA_FRAGMENT_NEAR) {
            distance |= ((code - IROHA_FRAGMENT_SHORT) >> 1) << 8;
            length    = 3 + (code & 1);
        } else {
            length = 5 + code - IROHA_FRAGMENT_NEAR;
            if (length == IROHA_FRAGMENT_NEAR_EXT) {
                length += iroha_ir[at++];
            }
        }
        unsigned end = c->pc + length;
        if (!c->depth || end < c->end[c->depth - 1]) {
            c->resume[c->depth] = at;
            c->end[c->depth++]  = (uint16_t)end;
        }
        at = start - distance - 1;
    }
}

static int iroha_valid_op(unsigned op) {
    return op >= IROHA_OP_ADD && op <= IROHA_OP_EFFECT && op != IROHA_WIDE_LITERAL;
}

int iroha_is_branch(unsigned op) {
    return op >= IROHA_OP_BRANCH && op <= IROHA_OP_LOOP;
}

static inline uint32_t iroha_node_capacity(const Iroha_Routine *routine) {
    if (!routine || !routine->kind) {
        return 0;
    }

    return 1u + routine->node_count;
}

static int iroha_read_integer(Iroha_Cursor *cursor, uint32_t end, uint64_t *value) {
    uint64_t bits  = 0;
    unsigned shift = 0;
    while (cursor->pc < end) {
        unsigned byte = iroha_next_byte(cursor);
        unsigned part = byte & 127u;
        if (shift > 63 || (shift == 63 && part > 1)) {
            return 0;
        }
        bits |= (uint64_t)part << shift;

        if (byte < 128) {
            *value = bits;
            return 1;
        }

        shift += 7;
    }

    return 0;
}

int iroha_decode_node(Iroha_Cursor *pc, uint32_t end, Iroha_Node *n, uint64_t *components) {
    uint32_t start = pc->pc;
    uint32_t index = pc->index++;
    n->op          = iroha_next_byte(pc);
    if (n->op > IROHA_OP_EFFECT) {
        Iroha_IR_Token token = iroha_tokens[n->op - IROHA_OP_EFFECT - 1];
        n->op                = token.op;
        n->a                 = token.a;
        n->b                 = token.b;
        n->offset            = (uint16_t)start;
        n->length            = 1;
        return 1;
    }

    if (n->op == IROHA_WIDE_LITERAL) {
        uint64_t width;
        if (!iroha_read_integer(pc, end, &width) || !width || width > 64 * IROHA_LITERAL_COMPONENTS) {
            return 0;
        }
        unsigned size = (unsigned)(width + 7) / 8;
        if (size > end - pc->pc) {
            return 0;
        }

        for (unsigned i = 0; i < size; ++i) {
            if (!(i % 8)) {
                components[i / 8] = 0;
            }
            components[i / 8] |= (uint64_t)iroha_next_byte(pc) << (8 * (i % 8));
        }
        n->op = IROHA_OP_LITERAL;
        n->a  = components[0];
        if (width > 64) {
            n->b     = (uint32_t)width;
            n->flags = IROHA_NODE_WIDE;
        }
    } else if (!iroha_valid_op(n->op)) {
        return 0;
    } else if (n->op >= IROHA_OP_LITERAL) {
        if (!iroha_read_integer(pc, end, &n->a)) {
            return 0;
        }

        if (n->op >= IROHA_OP_DECLARE) {
            uint64_t arg;
            if (iroha_read_integer(pc, end, &arg) != 1 || arg > UINT32_MAX) {
                return 0;
            }

            n->b = (uint32_t)arg;
        }
    } else if (n->op >= IROHA_OP_BRANCH) {
        if (iroha_read_integer(pc, end, &n->a) != 1) {
            return 0;
        }
        n->a += index;
        n->target = (uint32_t)n->a + 1;
    }

    n->offset = (uint16_t)start;
    n->length = (uint16_t)(pc->pc - start);
    return 1;
}

int iroha_describe(Iroha_Node *n) {
    Iroha_Rule rule   = iroha_rules[n->op];
    uint64_t   inputs = rule.inputs;
    unsigned   result = rule.result;

    switch (n->op) {
    case IROHA_OP_ARRAY:
    case IROHA_OP_SET:
        inputs = n->a;
        break;
    case IROHA_OP_CALL:
    case IROHA_OP_ADDRESS: {
        if (!n->a || n->a >= IROHA_ROUTINE_COUNT) {
            return 0;
        }

        Iroha_Profile callee = iroha_profiles[iroha_routine_profile((unsigned)n->a)];
        inputs               = callee.arity;
        result               = n->op == IROHA_OP_ADDRESS || (callee.kind & IROHA_RESULT);
        break;
    }

    case IROHA_OP_INTRINSIC:
    case IROHA_OP_EFFECT:
        inputs = n->b;
        break;
    case IROHA_OP_DECLARE:
        inputs = !(n->b & IROHA_INTEGER) + !!(n->b & IROHA_ARRAY);
        break;
    }

    if (inputs > UINT16_MAX) {
        return 0;
    }

    n->arity = (uint16_t)inputs;
    if (result) {
        n->flags |= IROHA_NODE_VALUE;
    }

    return 1;
}

static int iroha_link_node(Iroha_Node *nodes, uint32_t id, uint32_t *depth) {
    Iroha_Node *n = &nodes[id];
    if (!iroha_describe(n) || n->arity > *depth) {
        return 0;
    }

    n->begin = (uint16_t)id;
    for (unsigned i = 0; i < n->arity; ++i) {
        uint16_t child      = n->begin - 1;
        nodes[child].parent = (uint16_t)id;
        nodes[child].next   = n->first;
        n->first            = child;
        n->begin            = nodes[child].begin;
    }

    *depth -= n->arity;
    if (n->flags & IROHA_NODE_VALUE) {
        ++*depth;
        return 1;
    }

    return !*depth;
}

static inline Iroha_Graph iroha_decode(const Iroha_Routine *routine, Iroha_Node *nodes,
                                       uint32_t capacity) {
    Iroha_Graph invalid = {0};
    uint32_t    needed  = iroha_node_capacity(routine);
    if (!needed || !nodes || capacity < needed) {
        return invalid;
    }

    Iroha_Cursor pc    = {.at = routine->offset};
    uint32_t     count = 0;
    uint32_t     depth = 0;
    nodes[0]           = (Iroha_Node){0};

    while (pc.pc < routine->size) {
        if (count + 1 >= needed) {
            return invalid;
        }

        Iroha_Node *n = &nodes[++count];
        *n            = (Iroha_Node){0};
        uint64_t components[IROHA_LITERAL_COMPONENTS];
        if (!iroha_decode_node(&pc, routine->size, n, components)) {
            return invalid;
        }

        if (!iroha_link_node(nodes, count, &depth)) {
            return invalid;
        }
    }

    if (depth || count != routine->node_count) {
        return invalid;
    }

    return (Iroha_Graph){*routine, nodes, count};
}

Iroha_Decoded iroha_graph(Iroha_Routine_Info info, Iroha_Node *nodes, uint32_t capacity) {
    Iroha_Decoded result = {.status = info.status};
    if (info.status != IROHA_OK) {
        return result;
    }

    result.required = 1u + info.routine.node_count;
    if (!nodes || capacity < result.required) {
        result.status = IROHA_NEED_RESULT;
        return result;
    }

    result.graph = iroha_decode(&info.routine, nodes, capacity);
    if (!result.graph.routine.kind) {
        result.status = IROHA_INVALID;
    }

    return result;
}

Iroha_Decoded IrohaRoutine(uint32_t id, Iroha_Node *nodes, uint32_t capacity) {
    return iroha_graph(iroha_routine_by_id(id), nodes, capacity);
}
#if defined(IROHA_AVX2) || defined(IROHA_SSE2)
#if defined(IROHA_AVX2)

typedef __m256i Iroha_Vector;

#define IROHA_X86(name)         _mm256_##name
#define IROHA_SIMD_LOAD(p)      _mm256_loadu_si256((const void *)(p))
#define IROHA_SIMD_STORE(p, v)  _mm256_storeu_si256((void *)(p), (v))
#define IROHA_SIMD_AND          _mm256_and_si256
#define IROHA_SIMD_OR           _mm256_or_si256
#define IROHA_SIMD_XOR          _mm256_xor_si256
#else

typedef __m128i Iroha_Vector;

#define IROHA_X86(name)         _mm_##name
#define IROHA_SIMD_LOAD(p)      _mm_loadu_si128((const void *)(p))
#define IROHA_SIMD_STORE(p, v)  _mm_storeu_si128((void *)(p), (v))
#define IROHA_SIMD_AND          _mm_and_si128
#define IROHA_SIMD_OR           _mm_or_si128
#define IROHA_SIMD_XOR          _mm_xor_si128
#endif
#define IROHA_SIMD_SPLAT(v) IROHA_X86(set1_epi64x)((int64_t)(v))
#define IROHA_SIMD_ADD      IROHA_X86(add_epi64)
#define IROHA_SIMD_SUB      IROHA_X86(sub_epi64)
#if defined(IROHA_AVX2) && defined(__AVX512DQ__) && defined(__AVX512VL__)
#define IROHA_SIMD_MUL      IROHA_X86(mullo_epi64)
#else
#define IROHA_SIMD_MUL_LOW  IROHA_X86(mul_epu32)
#define IROHA_SIMD_MUL      iroha_simd_mul

static inline Iroha_Vector iroha_simd_mul(Iroha_Vector a, Iroha_Vector b) {
    Iroha_Vector low = IROHA_X86(mul_epu32)(a, b);
    Iroha_Vector ab  = IROHA_X86(mul_epu32)(a, IROHA_X86(srli_epi64)(b, 32));
    Iroha_Vector ba  = IROHA_X86(mul_epu32)(b, IROHA_X86(srli_epi64)(a, 32));
    return IROHA_SIMD_ADD(low, IROHA_X86(slli_epi64)(IROHA_SIMD_ADD(ab, ba), 32));
}
#endif
#elif defined(IROHA_NEON)

typedef uint64x2_t Iroha_Vector;

#define IROHA_SIMD_LOAD  vld1q_u64
#define IROHA_SIMD_STORE vst1q_u64
#define IROHA_SIMD_SPLAT vdupq_n_u64
#define IROHA_SIMD_ADD   vaddq_u64
#define IROHA_SIMD_SUB   vsubq_u64
#define IROHA_SIMD_MUL   iroha_simd_mul
#define IROHA_SIMD_MUL_LOW(a, b) vmull_u32(vmovn_u64(a), vmovn_u64(b))
#define IROHA_SIMD_AND   vandq_u64
#define IROHA_SIMD_OR    vorrq_u64
#define IROHA_SIMD_XOR   veorq_u64

static inline Iroha_Vector iroha_simd_mul(Iroha_Vector a, Iroha_Vector b) {
    uint32x2_t   x     = vmovn_u64(a);
    uint32x2_t   y     = vmovn_u64(b);
    Iroha_Vector low   = vmull_u32(x, y);
    Iroha_Vector cross = vmull_u32(x, vshrn_n_u64(b, 32));
    cross = vmlal_u32(cross, y, vshrn_n_u64(a, 32));
    return vaddq_u64(low, vshlq_n_u64(cross, 32));
}
#elif defined(IROHA_WASM_SIMD)

typedef v128_t Iroha_Vector;

#define IROHA_SIMD_LOAD  wasm_v128_load
#define IROHA_SIMD_STORE wasm_v128_store
#define IROHA_SIMD_SPLAT wasm_u64x2_splat
#define IROHA_SIMD_ADD   wasm_i64x2_add
#define IROHA_SIMD_SUB   wasm_i64x2_sub
#define IROHA_SIMD_MUL   wasm_i64x2_mul
#define IROHA_SIMD_AND   wasm_v128_and
#define IROHA_SIMD_OR    wasm_v128_or
#define IROHA_SIMD_XOR   wasm_v128_xor
#else

typedef uint64_t Iroha_Vector;

#define IROHA_SIMD_LOAD(p)     (*(p))
#define IROHA_SIMD_STORE(p, v) (*(p) = (v))
#define IROHA_SIMD_SPLAT(v)    (v)
#define IROHA_SIMD_ADD         iroha_eval_add
#define IROHA_SIMD_SUB         iroha_eval_sub
#define IROHA_SIMD_MUL         iroha_eval_mul
#define IROHA_SIMD_AND         iroha_eval_and
#define IROHA_SIMD_OR          iroha_eval_or
#define IROHA_SIMD_XOR         iroha_eval_xor
#endif

enum { IROHA_SIMD_LANES = sizeof(Iroha_Vector) / sizeof(uint64_t) };

typedef uint64_t (*Iroha_Binary)(uint64_t, uint64_t);

typedef void (*Iroha_Lane_Op)(uint64_t *, const uint64_t *, const uint64_t *, uint32_t, uint64_t);

#define IROHA_BINARY(name, op)                                          \
    static inline uint64_t iroha_eval_##name(uint64_t a, uint64_t b) {  \
        return a op b;                                                  \
    }
#define IROHA_LANES(name, op) IROHA_LANE_KERNEL(name, op, iroha_eval_##name)
#define IROHA_LANE_KERNEL(name, op, scalar)                                              \
    static void iroha_lanes_##name(uint64_t *out, const uint64_t *x, const uint64_t *y,  \
                                   uint32_t count, uint64_t mask) {                      \
        uint32_t i   = 0;                                                                \
        uint32_t end = count - count % IROHA_SIMD_LANES;                                 \
        if (mask == UINT64_MAX) {                                                        \
            for (; i < end; i += IROHA_SIMD_LANES) {                                     \
                Iroha_Vector a = IROHA_SIMD_LOAD(x + i);                                 \
                Iroha_Vector b = IROHA_SIMD_LOAD(y + i);                                 \
                IROHA_SIMD_STORE(out + i, op(a, b));                                     \
            }                                                                            \
        } else {                                                                         \
            Iroha_Vector bits = IROHA_SIMD_SPLAT(mask);                                  \
            for (; i < end; i += IROHA_SIMD_LANES) {                                     \
                Iroha_Vector a = IROHA_SIMD_LOAD(x + i);                                 \
                Iroha_Vector b = IROHA_SIMD_LOAD(y + i);                                 \
                IROHA_SIMD_STORE(out + i, IROHA_SIMD_AND(op(a, b), bits));               \
            }                                                                            \
        }                                                                                \
        for (; i < count; ++i) {                                                         \
            out[i] = scalar(x[i], y[i]) & mask;                                          \
        }                                                                                \
    }

IROHA_BINARY(add, +)

IROHA_BINARY(sub, -)

IROHA_BINARY(mul, *)

IROHA_BINARY(and, &)

IROHA_BINARY(or, |)

IROHA_BINARY(xor, ^)

IROHA_BINARY(shl, <<)

IROHA_BINARY(shr, >>)

IROHA_BINARY(div, /)

IROHA_BINARY(mod, %)

IROHA_BINARY(eq, ==)

IROHA_BINARY(ne, !=)

IROHA_BINARY(lt, <)

IROHA_BINARY(le, <=)

IROHA_BINARY(gt, >)

IROHA_BINARY(ge, >=)

IROHA_LANES(add, IROHA_SIMD_ADD)

IROHA_LANES(sub, IROHA_SIMD_SUB)

IROHA_LANES(mul, IROHA_SIMD_MUL)

IROHA_LANES(and, IROHA_SIMD_AND)

IROHA_LANES(or, IROHA_SIMD_OR)

IROHA_LANES(xor, IROHA_SIMD_XOR)

#undef IROHA_BINARY

#undef IROHA_LANES

static const Iroha_Binary iroha_binary_ops[] = {
    NULL,
    iroha_eval_add,
    iroha_eval_sub,
    iroha_eval_mul,
    iroha_eval_and,
    iroha_eval_or,
    iroha_eval_xor,
    iroha_eval_shl,
    iroha_eval_shr,
    iroha_eval_div,
    iroha_eval_mod,
    NULL,
    NULL,
    NULL,
    iroha_eval_eq,
    iroha_eval_ne,
    iroha_eval_lt,
    iroha_eval_le,
    iroha_eval_gt,
    iroha_eval_ge,
    iroha_eval_lt,
    iroha_eval_le,
    iroha_eval_gt,
    iroha_eval_ge,
    iroha_eval_lt,
    iroha_eval_le,
    iroha_eval_gt,
    iroha_eval_ge,
};

static const Iroha_Lane_Op iroha_lane_ops[] = {
    NULL,
    iroha_lanes_add,
    iroha_lanes_sub,
    iroha_lanes_mul,
    iroha_lanes_and,
    iroha_lanes_or,
    iroha_lanes_xor,
};
#ifdef IROHA_SIMD_MUL_LOW

IROHA_LANE_KERNEL(mul_low, IROHA_SIMD_MUL_LOW, iroha_eval_mul)
#endif

#undef IROHA_LANE_KERNEL

int IrohaEvaluateLanes(Iroha_Op op, unsigned width, uint64_t *out, const uint64_t *x,
                       const uint64_t *y, uint32_t count) {
    if ((unsigned)op >= IROHA_COUNT(iroha_lane_ops) || !width || width > 64) {
        return 0;
    }

    Iroha_Lane_Op evaluate = iroha_lane_ops[op];
    if (!evaluate || (count && (!out || !x || !y))) {
        return 0;
    }

#ifdef IROHA_SIMD_MUL_LOW
    if (op == IROHA_OP_MUL && width <= 32) {
        evaluate = iroha_lanes_mul_low;
    }
#endif

    evaluate(out, x, y, count, iroha_low_mask(width));
    return 1;
}

static uint64_t iroha_sign(unsigned width) {
    if (width == IROHA_UNSIZED) {
        width = 64;
    }

    return IROHA_BIT(width - 1);
}

static uint64_t iroha_signed_bits(Iroha_Value value) {
    uint64_t sign = iroha_sign(value.width);
    return (value.bits ^ sign) - sign;
}

unsigned iroha_scalar_kind(unsigned op) {
    if (op < IROHA_COUNT(iroha_rules)) {
        return iroha_rules[op].scalar;
    }

    switch (op) {
    case IROHA_EXPR_POPCNT:
    case IROHA_EXPR_LEADZ:
    case IROHA_EXPR_TRAILZ:
        return IROHA_SCALAR_UNARY;
    case IROHA_EXPR_ROL:
    case IROHA_EXPR_ROR:
    case IROHA_EXPR_SAR:
        return IROHA_SCALAR_SHIFT;
    case IROHA_EXPR_SDIV:
    case IROHA_EXPR_SREM:
    case IROHA_EXPR_DIVSTEP:
    case IROHA_EXPR_REMSTEP:
        return IROHA_SCALAR_DIVIDE;
    case IROHA_EXPR_PARITY:
        return IROHA_SCALAR_PREDICATE;
    case IROHA_EXPR_INSERT:
        return IROHA_SCALAR_INSERT;
    default:
        return IROHA_SCALAR_NONE;
    }
}

static unsigned iroha_common_width(unsigned x, unsigned y) {
    if (x == IROHA_UNSIZED) {
        return y;
    }

    return x;
}

unsigned iroha_result_width(unsigned kind, unsigned x, unsigned y) {
    switch (kind) {
    case IROHA_SCALAR_COMPARE:
    case IROHA_SCALAR_SIGNED:
    case IROHA_SCALAR_PREDICATE:
        return 1;
    case IROHA_SCALAR_INTEGER:
        return IROHA_UNSIZED;
    case IROHA_SCALAR_WORD:
    case IROHA_SCALAR_DIVIDE:
    case IROHA_SCALAR_MERGE:
        return iroha_common_width(x, y);
    default:
        return x;
    }
}

unsigned iroha_slice_width(Iroha_Value high, Iroha_Value low) {
    if (!high.width || !low.width || high.bits >= 64 || low.bits > high.bits) {
        return 0;
    }

    return (unsigned)(high.bits - low.bits + 1);
}

unsigned iroha_cast_width(Iroha_Value size) {
    if (!size.width || size.bits > 64) {
        return 0;
    }

    return (unsigned)size.bits;
}

Iroha_Value iroha_bit_count(unsigned op, Iroha_Value x) {
    unsigned width = x.width;
    if (width == IROHA_UNSIZED) {
        width = 64;
    }
    uint64_t bits = x.bits;
    if (op != IROHA_EXPR_POPCNT && !bits) {
        return iroha_value(width, x.width);
    }
    if (op == IROHA_EXPR_TRAILZ) {
        return iroha_value(iroha_first_bit(bits), x.width);
    }
    if (op == IROHA_EXPR_LEADZ) {
#if defined(__GNUC__) || defined(__clang__)
        return iroha_value(width - (64u - (unsigned)__builtin_clzll(bits)), x.width);
#else
        for (unsigned shift = 1; shift < 64; shift *= 2) {
            bits |= bits >> shift;
        }
        bits = ~bits & iroha_low_mask(width);
#endif
    }
    unsigned count = iroha_popcount32((uint32_t)bits) + iroha_popcount32((uint32_t)(bits >> 32));
    return iroha_value(count, x.width);
}

static Iroha_Value iroha_shift_value(unsigned op, Iroha_Value x, uint64_t count) {
    if (op == IROHA_OP_SHL || op == IROHA_OP_SHR) {
        if (count >= 64) {
            return iroha_value(0, x.width);
        }
        return iroha_value(iroha_binary_ops[op](x.bits, count), x.width);
    }
    unsigned width = x.width;
    if (width == IROHA_UNSIZED) {
        width = 64;
    }
    if (op == IROHA_EXPR_SAR) {
        if (count >= width) {
            count = width - 1;
        }
        uint64_t fill = 0 - (x.bits >> (width - 1));
        uint64_t high = fill & ~iroha_low_mask(width - (unsigned)count);
        return iroha_value((x.bits >> count) | high, x.width);
    }

    unsigned shift = (unsigned)(count % width);
    if (!shift) {
        return x;
    }
    if (op == IROHA_EXPR_ROL) {
        shift = width - shift;
    }
    return iroha_value((x.bits >> shift) | (x.bits << (width - shift)), x.width);
}

static Iroha_Value iroha_divide_step(unsigned op, uint64_t word, uint64_t d, Iroha_Value high) {
    if (!high.width || !d || high.bits >= d) {
        return (Iroha_Value){0};
    }
    uint64_t r = high.bits;
    if (!r) {
        if (op == IROHA_EXPR_DIVSTEP) {
            return iroha_value(word / d, 64);
        }
        return iroha_value(word % d, 64);
    }
    uint64_t q = 0;
    for (unsigned i = 64; i; --i) {
        uint64_t carry = r >> 63;
        r              = (r << 1) | ((word >> (i - 1)) & 1);
        if (carry || r >= d) {
            r -= d;
            q |= IROHA_BIT(i - 1);
        }
    }
    if (op == IROHA_EXPR_DIVSTEP) {
        return iroha_value(q, 64);
    }
    return iroha_value(r, 64);
}

static Iroha_Value iroha_signed_divide(unsigned op, uint64_t a, uint64_t b, unsigned width) {
    uint64_t sign = iroha_sign(width);
    uint64_t mask = iroha_low_mask(width);
    uint64_t neg  = a & sign;
    if (neg) {
        a = (0 - a) & mask;
    }
    if (b & sign) {
        b = (0 - b) & mask;
        if (op == IROHA_EXPR_SDIV) {
            neg ^= sign;
        }
    }
    uint64_t result;
    if (op == IROHA_EXPR_SREM) {
        result = a % b;
    } else {
        result = a / b;
    }
    if (neg) {
        result = 0 - result;
    }
    return iroha_value(result, width);
}

Iroha_Value iroha_binary(unsigned op, unsigned kind, Iroha_Value x, Iroha_Value y) {
    if (kind == IROHA_SCALAR_SHIFT) {
        return iroha_shift_value(op, x, y.bits);
    }

    unsigned width = iroha_common_width(x.width, y.width);
    if (y.width != IROHA_UNSIZED && y.width != width) {
        return (Iroha_Value){0};
    }

    if (kind == IROHA_SCALAR_WORD) {
        return iroha_value(iroha_binary_ops[op](x.bits, y.bits), width);
    }

    uint64_t mask = iroha_low_mask(width);
    uint64_t a    = x.bits & mask;
    uint64_t b    = y.bits & mask;
    if (kind == IROHA_SCALAR_DIVIDE) {
        if (!b) {
            return (Iroha_Value){0};
        }
        if (op == IROHA_EXPR_SDIV || op == IROHA_EXPR_SREM) {
            return iroha_signed_divide(op, a, b, width);
        }
        if (width == IROHA_UNSIZED && ((a | b) >> 63)) {
            return (Iroha_Value){0};
        }

        return iroha_value(iroha_binary_ops[op](a, b), width);
    }

    if (kind == IROHA_SCALAR_SIGNED) {
        uint64_t sign = iroha_sign(width);
        a ^= sign;
        b ^= sign;
    }

    return iroha_value(iroha_binary_ops[op](a, b), 1);
}

static Iroha_Value iroha_select(Iroha_Value x, Iroha_Value y, Iroha_Value condition) {
    if (!condition.width || condition.bits > 1) {
        return (Iroha_Value){0};
    }

    if (condition.bits) {
        return x;
    }

    return y;
}

static Iroha_Value iroha_integer_value(unsigned op, Iroha_Value x) {
    if (op == IROHA_OP_WIDTH) {
        if (x.width == IROHA_UNSIZED) {
            return (Iroha_Value){0};
        }

        return iroha_value(x.width, IROHA_UNSIZED);
    }

    if (op == IROHA_OP_SINT) {
        return iroha_value(iroha_signed_bits(x), IROHA_UNSIZED);
    }

    return iroha_value(x.bits, IROHA_UNSIZED);
}

static Iroha_Value iroha_extract_bits(Iroha_Value x, Iroha_Value high, Iroha_Value low) {
    unsigned width = iroha_slice_width(high, low);
    if (!width || high.bits >= x.width) {
        return (Iroha_Value){0};
    }

    return iroha_value(x.bits >> low.bits, width);
}

static Iroha_Value iroha_insert_bits(Iroha_Value x, Iroha_Value y, Iroha_Value low) {
    if (!y.width || !low.width || low.bits >= 64) {
        return (Iroha_Value){0};
    }

    uint64_t mask = iroha_low_mask(y.width) << low.bits;
    return iroha_value((x.bits & ~mask) | (y.bits << low.bits), x.width);
}

static Iroha_Value iroha_predicate(unsigned op, Iroha_Value x, Iroha_Value y) {
    if (op == IROHA_OP_NOT) {
        return iroha_value(!x.bits, 1);
    }

    if (op == IROHA_OP_BIT) {
        return iroha_extract_bits(x, y, y);
    }

    uint32_t folded = (uint32_t)(x.bits ^ (x.bits >> 32));
    return iroha_value(iroha_popcount32(folded), 1);
}

static Iroha_Value iroha_absorbing_value(unsigned op, Iroha_Value known) {
    if (!known.width || known.width > 64) {
        return (Iroha_Value){0};
    }

    if (op == IROHA_OP_AND && !known.bits) {
        return known;
    }

    if (op == IROHA_OP_OR && known.bits == iroha_low_mask(known.width)) {
        return known;
    }

    return (Iroha_Value){0};
}

Iroha_Value iroha_scalar_eval(unsigned op, unsigned kind, const Iroha_Value *x,
                                     const Iroha_Value *y, const Iroha_Value *z) {
    if (kind == IROHA_SCALAR_MERGE) {
        return iroha_select(*x, *y, *z);
    }

    if (!x->width) {
        return iroha_absorbing_value(op, *y);
    }

    switch (kind) {
    case IROHA_SCALAR_INTEGER:
        return iroha_integer_value(op, *x);
    case IROHA_SCALAR_UNARY:
        if (op == IROHA_OP_NEG) {
            return iroha_value(-x->bits, x->width);
        }

        if (op == IROHA_OP_INV) {
            return iroha_value(~x->bits, x->width);
        }
        return iroha_bit_count(op, *x);
    case IROHA_SCALAR_PREDICATE:
        return iroha_predicate(op, *x, *y);
    case IROHA_SCALAR_SLICE:
        return iroha_extract_bits(*x, *y, *z);
    case IROHA_SCALAR_INSERT:
        return iroha_insert_bits(*x, *y, *z);
    case IROHA_SCALAR_RESIZE:
        if (op == IROHA_OP_SEXT) {
            return iroha_value(iroha_signed_bits(*x), iroha_cast_width(*y));
        }

        return iroha_value(x->bits, iroha_cast_width(*y));
    case IROHA_SCALAR_NONE:
        return (Iroha_Value){0};
    }

    if (!y->width) {
        return iroha_absorbing_value(op, *x);
    }

    if (op == IROHA_EXPR_DIVSTEP || op == IROHA_EXPR_REMSTEP) {
        return iroha_divide_step(op, x->bits, y->bits, *z);
    }
    return iroha_binary(op, kind, *x, *y);
}

Iroha_Value iroha_compute(unsigned op, const Iroha_Value *values, uint32_t x, uint32_t y,
                                 uint32_t z) {
    return iroha_scalar_eval(op, iroha_scalar_kind(op), values + x, values + y, values + z);
}

static int iroha_valid_children(const Iroha_Node *nodes, uint32_t i) {
    const Iroha_Node *n     = &nodes[i];
    uint32_t          child = n->first;
    uint32_t          start = n->begin;
    for (unsigned k = 0; k < n->arity; ++k) {
        if (child < start || child >= i) {
            return 0;
        }

        if (nodes[child].parent != i || nodes[child].begin != start) {
            return 0;
        }

        start = child + 1;
        child = nodes[child].next;
    }

    return start == i && !child;
}

static int iroha_valid_target(const Iroha_Graph *graph, uint32_t i) {
    const Iroha_Node *n = &graph->nodes[i];
    if (!iroha_is_branch(n->op)) {
        return !n->target;
    }

    if (n->target <= i || n->target > graph->count + 1) {
        return 0;
    }

    return n->a == n->target - 1;
}

int IrohaValidIR(const Iroha_Graph *graph, uint32_t capacity) {
    if (!graph || !graph->nodes || !graph->routine.kind) {
        return 0;
    }

    if (graph->count >= capacity || graph->count != graph->routine.node_count) {
        return 0;
    }

    if (graph->nodes[0].next) {
        return 0;
    }

    const Iroha_Node *nodes       = graph->nodes;
    uint32_t          expressions = 0;
    for (uint32_t i = 1; i <= graph->count; ++i) {
        const Iroha_Node *n = &nodes[i];
        if (!iroha_valid_op(n->op) || !n->begin || n->begin > i) {
            return 0;
        }

        if (n->parent > graph->count || n->next > graph->count) {
            return 0;
        }

        Iroha_Node expected = {
            .op = n->op,
            .a  = n->a,
            .b  = n->b,
        };
        if (!iroha_describe(&expected) || expected.arity != n->arity) {
            return 0;
        }

        if (n->op == IROHA_OP_LITERAL) {
            expected.flags |= n->flags & IROHA_NODE_WIDE;
        }

        if (n->flags != expected.flags || n->arity > expressions) {
            return 0;
        }

        expressions -= n->arity;
        if (n->flags & IROHA_NODE_VALUE) {
            if (n->parent <= i) {
                return 0;
            }
            ++expressions;
        } else if (n->parent || n->next || expressions) {
            return 0;
        }

        if (!n->length || (uint32_t)n->offset + n->length > graph->routine.size) {
            return 0;
        }

        if (!iroha_valid_target(graph, i) || !iroha_valid_children(nodes, i)) {
            return 0;
        }
    }

    return !expressions;
}

static Iroha_Value iroha_eval_node(const Iroha_Node *n, uint32_t i, const Iroha_Value *values,
                                   const uint16_t *children) {
    unsigned op = n->op;
    switch (op) {
    case IROHA_OP_LOCAL:
    case IROHA_OP_STATE:
    case IROHA_OP_FIELD:
    case IROHA_OP_CONSTANT:
    case IROHA_OP_SRC0:
    case IROHA_OP_SRC1:
    case IROHA_OP_DST0:
        return iroha_value(values[i].bits, values[i].width);
    case IROHA_OP_ZERO:
    case IROHA_OP_ONE:
        return iroha_value(op == IROHA_OP_ONE, IROHA_UNSIZED);
    case IROHA_OP_LITERAL:
        if (n->flags & IROHA_NODE_WIDE) {
            return (Iroha_Value){0};
        }

        return iroha_value(n->a, IROHA_UNSIZED);
    case IROHA_OP_INTRINSIC:
        op = iroha_math_op(n->a);
        if (op == IROHA_OP_OR) {
            return values[children[0]];
        }
        if (!op) {
            return (Iroha_Value){0};
        }
        break;
    }

    return iroha_compute(op, values, children[0], children[1], children[2]);
}

Iroha_Value IrohaEvaluateIR(const Iroha_Graph *graph, uint32_t root, Iroha_Value *values,
                            uint32_t capacity) {
    Iroha_Value unknown = {0};
    if (!graph || !graph->nodes || !values) {
        return unknown;
    }

    if (!root || root > graph->count || root >= capacity) {
        return unknown;
    }

    const Iroha_Node *nodes = graph->nodes;
    if (root > UINT16_MAX || nodes[0].next) {
        return unknown;
    }

    if (!(nodes[root].flags & IROHA_NODE_VALUE)) {
        return unknown;
    }

    uint32_t start = nodes[root].begin;
    if (!start || start > root) {
        return unknown;
    }

    values[0] = unknown;
    for (uint32_t i = start; i <= root; ++i) {
        uint16_t children[3] = {0};
        uint16_t child       = nodes[i].first;
        for (unsigned k = 0; child && k < IROHA_COUNT(children); ++k) {
            children[k] = child;
            if (child >= i || child < start) {
                return unknown;
            }

            child = nodes[child].next;
        }

        values[i] = iroha_eval_node(&nodes[i], i, values, children);
    }

    return values[root];
}
