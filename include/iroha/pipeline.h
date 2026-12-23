// Iroha instruction database
// The generator compiled me from the Iroha Instruction Database!
// Please don't edit me directly!  >//w//<
// Copyright (c) 2026 pushfq, anakatt, and contributors
// Database tables adapted for C by the Iroha generator.
// SPDX-License-Identifier: CC-BY-4.0
// https://creativecommons.org/licenses/by/4.0/

#ifndef IROHA_PIPELINE_H
#define IROHA_PIPELINE_H

#include "ir.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum Iroha_Operand_Kind {
    IROHA_OPERAND_KIND_NONE  = 0,
    IROHA_OPERAND_KIND_REL   = 1,
    IROHA_OPERAND_KIND_REG   = 2,
    IROHA_OPERAND_KIND_MEM   = 3,
    IROHA_OPERAND_KIND_ABS   = 4,
    IROHA_OPERAND_KIND_PTR   = 5,
    IROHA_OPERAND_KIND_IMM   = 6,
    IROHA_OPERAND_KIND_DFV   = 7,
    IROHA_OPERAND_KIND_AGEN  = 8,
    IROHA_OPERAND_KIND_COUNT = 9,
} Iroha_Operand_Kind;

typedef enum Iroha_Visibility {
    IROHA_VISIBILITY_NONE       = 0,
    IROHA_VISIBILITY_EXPLICIT   = 1,
    IROHA_VISIBILITY_SUPPRESSED = 2,
    IROHA_VISIBILITY_IMPLICIT   = 3,
    IROHA_VISIBILITY_COUNT      = 4,
} Iroha_Visibility;

#define IROHA_MAX_OPERANDS 12u

typedef struct Iroha_Fields {
    uint32_t bitness;
    uint32_t aaa;
    uint32_t z;
    uint32_t operand_size;
    uint32_t nesting_level;
    uint32_t Q;
    uint32_t W;
    uint32_t Rt;
    uint32_t rd;
    uint32_t rs1;
    uint32_t uimm;
    uint32_t vm;
    uint32_t wd;
    uint32_t word;
    uint16_t segment_reg;
    uint8_t  lock;
    uint8_t  osz;
    uint8_t  asz;
    uint8_t  rex;
    uint8_t  rex2;
    uint8_t  mod;
    uint8_t  reg;
    uint8_t  rm;
    uint8_t  pp;
    uint8_t  vl;
    uint8_t  nd;
    uint8_t  nf;
    uint8_t  rep;
    uint8_t  w;
    uint8_t  evex_b;
    uint8_t  mvex_sss;
    uint8_t  mvex_eh;
    uint8_t  scc;
    uint8_t  branch_hint;
    uint8_t  no_track;
    uint32_t vlen;
    uint32_t not_guest;
    uint32_t itstate;
    uint32_t stage_known;
    uint32_t stage_present;
} Iroha_Fields;

typedef enum Iroha_Segment_Kind {
    IROHA_SEGMENT_PREFIX,
    IROHA_SEGMENT_REX,
    IROHA_SEGMENT_REX2,
    IROHA_SEGMENT_VEX,
    IROHA_SEGMENT_EVEX,
    IROHA_SEGMENT_XOP,
    IROHA_SEGMENT_MVEX,
    IROHA_SEGMENT_ESCAPE,
    IROHA_SEGMENT_OPCODE,
    IROHA_SEGMENT_MODRM,
    IROHA_SEGMENT_SIB,
    IROHA_SEGMENT_DISPLACEMENT,
    IROHA_SEGMENT_IMMEDIATE,
    IROHA_SEGMENT_WORD,
    IROHA_SEGMENT_COUNT
} Iroha_Segment_Kind;

typedef struct Iroha_Segment {
    uint8_t kind;
    uint8_t offset;
    uint8_t size;
} Iroha_Segment;

typedef struct Iroha_Decode_Info {
    Iroha_Operand_View operands[IROHA_MAX_OPERANDS];
    Iroha_Segment      segments[16];
    uint8_t            operand_count;
    uint8_t            total_count;
    uint8_t            segment_count;
    uint16_t           width;
    uint16_t           address_width;
    uint16_t           stack_width;
    Iroha_Fields       fields;
} Iroha_Decode_Info;

typedef struct Iroha_Match {
    uint16_t     form;
    uint16_t     size;
    uint16_t     encoding;
    Iroha_Fields fields;
} Iroha_Match;

struct Iroha_Context;
typedef Iroha_Error (*Iroha_Decoder)(const struct Iroha_Context *ctx, uint32_t ea,
                                     const uint8_t *text, size_t length, Iroha_Match *match,
                                     Iroha_Decode_Info *info);

enum {
    IROHA_READ              = 1,
    IROHA_WRITE             = 2,
    IROHA_CONDITIONAL_READ  = 4,
    IROHA_CONDITIONAL_WRITE = 8,
    IROHA_ESCAPE_IMPLIED    = 1,
    IROHA_ESCAPE_LAST       = 2,
    IROHA_ESCAPE_FIXED_MAP  = 4,
    IROHA_ERROR_WEAK        = 1,
    IROHA_ERROR_ENCODABLE   = 2
};

typedef struct Iroha_Operand_Info {
    uint32_t     bits;
    uint32_t     stride;
    uint16_t     reg;
    uint16_t     reg_class;
    uint16_t     bank;
    uint16_t     source;
    uint32_t     count;
    uint8_t      kind;
    uint8_t      visibility;
    uint8_t      access;
    Iroha_Detail attributes;
    uint16_t     name;
    uint16_t     slot;
} Iroha_Operand_Info;

typedef enum Iroha_Memory_Order {
    IROHA_ORDER_NONE,
    IROHA_ORDER_RELAXED,
    IROHA_ORDER_ACQUIRE,
    IROHA_ORDER_RELEASE,
    IROHA_ORDER_ACQ_REL,
    IROHA_ORDER_SEQ_CST
} Iroha_Memory_Order;

typedef struct Iroha_Memory_Info {
    Iroha_Memory_Order order;
    uint32_t           atomic_bytes;
    uint32_t           alignment;
    uint8_t            exclusive;
    uint8_t            misalignable;
    uint8_t            nontemporal;
} Iroha_Memory_Info;

struct Iroha_Step;
Iroha_Memory_Info IrohaOperandMemory(const struct Iroha_Step *step, unsigned index);

typedef struct Iroha_Access_Map {
    uint16_t read;
    uint16_t write;
    uint16_t conditional_read;
    uint16_t conditional_write;
    uint16_t visible;
    uint8_t  count;
    uint8_t  visible_count;
} Iroha_Access_Map;

typedef struct Iroha_Map {
    uint16_t space;
    uint16_t selector;
    uint16_t encodings;
    uint16_t rules;
} Iroha_Map;

typedef struct Iroha_Constraint {
    unsigned     arch;
    unsigned     error;
    unsigned     stage;
    unsigned     attached;
    Iroha_Detail when;
} Iroha_Constraint;

typedef struct Iroha_Escape_Info {
    unsigned     arch;
    unsigned     code;
    unsigned     size;
    unsigned     space;
    unsigned     map;
    unsigned     flags;
    unsigned     units;
    unsigned     mask;
    unsigned     next;
    Iroha_Detail when;
} Iroha_Escape_Info;

#ifdef __cplusplus
}
#endif

#endif
