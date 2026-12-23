// Iroha instruction database
// The generator compiled me from the Iroha Instruction Database!
// Please don't edit me directly!  >//w//<
// Copyright (c) 2026 pushfq, anakatt, and contributors
// Database tables adapted for C by the Iroha generator.
// SPDX-License-Identifier: CC-BY-4.0
// https://creativecommons.org/licenses/by/4.0/

#ifndef IROHA_SYMBOLIC_H
#define IROHA_SYMBOLIC_H

#include "base.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum Iroha_Type_Kind {
    IROHA_TYPE_UNKNOWN  = 0,
    IROHA_TYPE_BITS     = 1,
    IROHA_TYPE_BOOL     = 2,
    IROHA_TYPE_UNSIGNED = 3,
    IROHA_TYPE_SIGNED   = 4,
    IROHA_TYPE_FLOAT    = 5,
    IROHA_TYPE_ADDRESS  = 6,
} Iroha_Type_Kind;

typedef struct Iroha_Type {
    uint32_t kind;
    uint32_t width;
    uint32_t lanes;
} Iroha_Type;

typedef enum Iroha_Location_Kind {
    IROHA_LOCATION_NONE        = 0,
    IROHA_LOCATION_SOURCE      = 1,
    IROHA_LOCATION_DESTINATION = 2,
    IROHA_LOCATION_STATE       = 3,
    IROHA_LOCATION_REGISTER    = 4,
    IROHA_LOCATION_ADDRESS     = 5,
    IROHA_LOCATION_MEMORY      = 6,
    IROHA_LOCATION_FAULT       = 7,
    IROHA_LOCATION_FIELD       = 8,
    IROHA_LOCATION_EXPRESSION  = 9,
    IROHA_LOCATION_MEMBER      = 10,
} Iroha_Location_Kind;

typedef struct Iroha_Location {
    uint32_t kind;
    uint32_t index;
    uint32_t lane;
} Iroha_Location;

typedef struct Iroha_Input {
    Iroha_Location location;
    Iroha_Value    value;
} Iroha_Input;

typedef struct Iroha_Read {
    Iroha_Location location;
    uint32_t       width;
    uint32_t       space;
    Iroha_Service  service;
    Iroha_Value    address;
    Iroha_Value    segment;
    uint64_t       iteration;
} Iroha_Read;

typedef Iroha_Value (*Iroha_Reader)(void *context, const Iroha_Read *request);

typedef enum Iroha_Mask_Mode {
    IROHA_MASK_MODE_NONE            = 0,
    IROHA_MASK_MODE_MERGING         = 1,
    IROHA_MASK_MODE_ZEROING         = 2,
    IROHA_MASK_MODE_CONTROL         = 3,
    IROHA_MASK_MODE_CONTROL_ZEROING = 4,
} Iroha_Mask_Mode;

typedef struct Iroha_Operand_View {
    uint32_t reg;
    uint32_t width;
    uint32_t lanes;
    uint16_t base;
    uint16_t index;
    uint16_t segment_reg;
    uint16_t selector;
    uint16_t mask;
    uint8_t  scale;
    uint8_t  index_shift;
    uint8_t  index_kind;
    uint8_t  address;
    uint8_t  immediate;
    uint8_t  flags;
    uint8_t  encoded_bits;
    uint8_t  segment;
    uint8_t  broadcast;
    uint8_t  broadcast_from;
    uint8_t  rounding;
    uint8_t  sae;
    uint8_t  zeroing;
    uint8_t  swizzle;
    uint8_t  conversion;
    uint8_t  eviction_hint;
    uint8_t  pack;
    uint8_t  static_broadcast;
    uint8_t  mask_mode;
    uint64_t value;
    uint64_t raw;
} Iroha_Operand_View;

typedef struct Iroha_Query {
    uint32_t                  width;
    const Iroha_Input        *inputs;
    uint32_t                  count;
    uint32_t                  limit;
    uint32_t                  lanes;
    uint32_t                  address_width;
    uint32_t                  stack_width;
    const Iroha_Operand_View *operands;
    uint32_t                  operand_count;
} Iroha_Query;

enum {
    IROHA_EXPR_INPUT       = 256,
    IROHA_EXPR_UNKNOWN     = 257,
    IROHA_EXPR_PARITY      = 258,
    IROHA_EXPR_INSERT      = 259,
    IROHA_EXPR_LOAD        = 260,
    IROHA_EXPR_POPCNT      = 272,
    IROHA_EXPR_LEADZ       = 273,
    IROHA_EXPR_TRAILZ      = 274,
    IROHA_EXPR_ROL         = 275,
    IROHA_EXPR_ROR         = 276,
    IROHA_EXPR_SAR         = 277,
    IROHA_EXPR_SDIV        = 278,
    IROHA_EXPR_SREM        = 279,
    IROHA_EXPR_DIVSTEP     = 280,
    IROHA_EXPR_REMSTEP     = 281,
    IROHA_EXPR_ARGUMENT    = 282,
    IROHA_EXPR_PROJECT     = 283,
    IROHA_EXPR_TABLE       = 284,
    IROHA_EXPR_LOOKUP      = 285,
    IROHA_EXPR_UPDATE      = 286,
    IROHA_EXPR_DEFINED     = 287,
    IROHA_EXPR_ITERATION   = 288,
    IROHA_EXPR_PARAMETER   = 289,
    IROHA_EXPR_EXIT        = 290,
    IROHA_EXPR_END         = 291,
    IROHA_EXPR_CELL        = 292,
    IROHA_EXPR_BUFFER      = 293,
    IROHA_EXPR_DEPOSIT     = 294,
    IROHA_EXPR_FINISH      = 295,
    IROHA_EXPR_WINDOW      = 296,
    IROHA_EXPR_PRODUCT     = 300,
    IROHA_EXPR_UREM        = 301,
    IROHA_EXPR_ACCUMULATOR = 302,
    IROHA_EXPR_MODULUS     = 303,
    IROHA_EXPR_POWMOD      = 304,
    IROHA_EXPR_MONTGOMERY  = 305,
};

typedef struct Iroha_Expression {
    uint32_t op;
    uint32_t width;
    uint32_t x;
    uint32_t y;
    uint32_t z;
    uint32_t kind;
    uint64_t bits;
} Iroha_Expression;

typedef struct Iroha_Output {
    uint32_t status;
    uint32_t value;
    uint32_t written;
    uint32_t defined;
    uint32_t completion;
    uint32_t mask;
    uint32_t lanes;
} Iroha_Output;

typedef enum Iroha_Effect_Kind {
    IROHA_LOAD        = 1,
    IROHA_STORE       = 2,
    IROHA_TOUCH_READ  = 3,
    IROHA_TOUCH_WRITE = 4,
    IROHA_COMMIT      = 5,
    IROHA_EVENT       = 6,
} Iroha_Effect_Kind;

typedef struct Iroha_Memory_Effect {
    uint32_t space;
    uint32_t value;
    uint16_t address;
    uint16_t segment;
    uint16_t guard;
    uint16_t fault;
    uint16_t lanes;
    uint16_t operand;
    uint16_t last_expression;
    uint8_t  width;
    uint8_t  kind;
} Iroha_Memory_Effect;

typedef struct Iroha_Form_Layout {
    uint32_t word;
    uint8_t  width;
    uint8_t  vl;
    uint8_t  vsew;
    uint8_t  bound;
} Iroha_Form_Layout;

typedef struct Iroha_Function {
    uint32_t        status;
    uint32_t        count;
    uint32_t        outputs;
    uint32_t        inputs;
    uint32_t        rows;
    uint32_t        effects;
    uint32_t        completion;
    size_t          scratch_words;
    size_t          result_words;
    const uint64_t *words;
    uint32_t        regions;
    Iroha_Form_Layout layout;
} Iroha_Function;

typedef struct Iroha_Region {
    uint32_t guard;
    uint32_t first;
    uint32_t last;
    uint32_t index;
    uint32_t completion;
    uint32_t end;
    uint32_t first_effect;
    uint32_t effects;
    uint32_t carries;
} Iroha_Region;

typedef struct Iroha_Phi {
    uint32_t initial;
    uint32_t parameter;
    uint32_t next;
    uint32_t exit;
} Iroha_Phi;

typedef struct Iroha_Carry {
    Iroha_Location location;
    Iroha_Phi      value;
    Iroha_Phi      mask;
} Iroha_Carry;

typedef void (*Iroha_Sink)(void *context, uint32_t effect, uint64_t iteration,
                           const Iroha_Value *slots);

typedef struct Iroha_Evaluation {
    const Iroha_Input *inputs;
    uint32_t           count;
    Iroha_Value       *slots;
    uint32_t           capacity;
    Iroha_Reader       read;
    Iroha_Sink         sink;
    void              *context;
    uint32_t           region;
    uint64_t           iteration;
} Iroha_Evaluation;

static inline Iroha_Location IrohaSource(uint32_t index) {
    Iroha_Location location = {IROHA_LOCATION_SOURCE, index, 0};
    return location;
}

static inline Iroha_Location IrohaDestination(uint32_t index) {
    Iroha_Location location = {IROHA_LOCATION_DESTINATION, index, 0};
    return location;
}

static inline Iroha_Location IrohaState(uint32_t symbol) {
    Iroha_Location location = {IROHA_LOCATION_STATE, symbol, 0};
    return location;
}

static inline Iroha_Location IrohaField(uint32_t step, uint32_t symbol) {
    Iroha_Location location = {IROHA_LOCATION_FIELD, step * IROHA_SYMBOL_COUNT + symbol, 0};
    return location;
}

static inline Iroha_Location IrohaPhysical(uint32_t reg) {
    Iroha_Location location = {IROHA_LOCATION_REGISTER, reg, 0};
    return location;
}

static inline Iroha_Location IrohaAddress(uint32_t operand) {
    Iroha_Location location = {IROHA_LOCATION_ADDRESS, operand, 0};
    return location;
}

static inline Iroha_Location IrohaMember(uint32_t operand, uint32_t symbol) {
    Iroha_Location location = {0, 0, 0};
    if (symbol < IROHA_SYMBOL_COUNT && operand <= (UINT32_MAX - symbol) / IROHA_SYMBOL_COUNT) {
        location.kind  = IROHA_LOCATION_MEMBER;
        location.index = operand * IROHA_SYMBOL_COUNT + symbol;
    }
    return location;
}

static inline Iroha_Location IrohaMemory(uint32_t effect) {
    Iroha_Location location = {IROHA_LOCATION_MEMORY, effect, 0};
    return location;
}

static inline Iroha_Location IrohaFault(uint32_t effect) {
    Iroha_Location location = {IROHA_LOCATION_FAULT, effect, 0};
    return location;
}

static inline Iroha_Location IrohaLane(Iroha_Location location, uint32_t lane) {
    location.lane = lane;
    return location;
}

Iroha_Function IrohaSymbolicForm(int iform, const Iroha_Query *query,
                                 const Iroha_Location *requested, uint32_t count,
                                 const Iroha_Workspace *workspace);

Iroha_Output        IrohaOutputLane(const Iroha_Function *fn, uint32_t index, uint32_t lane);
Iroha_Memory_Effect IrohaEffectLane(const Iroha_Function *fn, uint32_t index, uint32_t lane);
Iroha_Expression    IrohaExpression(const Iroha_Function *fn, uint32_t id);
uint32_t            IrohaTableEntry(const Iroha_Function *fn, uint32_t id, uint32_t lane);
Iroha_Type          IrohaExpressionType(const Iroha_Function *fn, uint32_t id);
Iroha_Location      IrohaInput(const Iroha_Function *fn, uint32_t index);
Iroha_Region        IrohaRegion(const Iroha_Function *fn, uint32_t region);
Iroha_Carry         IrohaCarry(const Iroha_Function *fn, uint32_t region, uint32_t index);

uint32_t IrohaEvaluateSteps(const Iroha_Function *fn, Iroha_Evaluation *eval, uint64_t iterations);
uint32_t IrohaEvaluate(const Iroha_Function *fn, const Iroha_Input *inputs, uint32_t count,
                       Iroha_Value *slots, uint32_t capacity);
uint32_t IrohaEvaluateWith(const Iroha_Function *fn, const Iroha_Input *inputs, uint32_t count,
                           Iroha_Value *slots, uint32_t capacity, Iroha_Reader read, void *context);

static inline Iroha_Output IrohaOutput(const Iroha_Function *fn, uint32_t index) {
    return IrohaOutputLane(fn, index, 0);
}

static inline Iroha_Memory_Effect IrohaEffect(const Iroha_Function *fn, uint32_t index) {
    return IrohaEffectLane(fn, index, 0);
}

#ifdef __cplusplus
}
#endif

#endif
