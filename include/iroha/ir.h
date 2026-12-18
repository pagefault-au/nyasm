// Iroha instruction database
// The generator compiled me from the Iroha Instruction Database!
// Please don't edit me directly!  >//w//<
// Copyright (c) 2026 pushfq, anakatt, and contributors
// Database tables adapted for C by the Iroha generator.
// SPDX-License-Identifier: CC-BY-4.0
// https://creativecommons.org/licenses/by/4.0/

#ifndef IROHA_IR_H
#define IROHA_IR_H

#include "arch.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct Iroha_Routine {
    uint32_t offset;
    uint16_t size;
    uint16_t slots;
    uint8_t  arity;
    uint8_t  kind;
    uint16_t node_count;
} Iroha_Routine;

enum {
    IROHA_NODE_VALUE = 1,
    IROHA_NODE_WIDE  = 2,
};

typedef struct Iroha_Node {
    uint64_t a;
    uint32_t b;
    uint32_t target;
    uint16_t offset;
    uint16_t length;
    uint16_t begin;
    uint16_t first;
    uint16_t next;
    uint16_t parent;
    uint16_t arity;
    uint8_t  op;
    uint8_t  flags;
} Iroha_Node;

typedef struct Iroha_Graph {
    Iroha_Routine     routine;
    const Iroha_Node *nodes;
    uint32_t          count;
} Iroha_Graph;

typedef struct Iroha_Decoded {
    uint32_t    status;
    uint32_t    required;
    Iroha_Graph graph;
} Iroha_Decoded;

Iroha_Decoded IrohaIR(const Iroha_Instruction *inst, Iroha_Node *nodes, uint32_t capacity);
Iroha_Decoded IrohaRoutine(uint32_t id, Iroha_Node *nodes, uint32_t capacity);
int           IrohaValidIR(const Iroha_Graph *graph, uint32_t capacity);

Iroha_Value IrohaEvaluateIR(const Iroha_Graph *graph, uint32_t root, Iroha_Value *values,
                            uint32_t capacity);

int IrohaEvaluateLanes(Iroha_Op op, unsigned width, uint64_t *out, const uint64_t *x,
                       const uint64_t *y, uint32_t count);

#ifdef __cplusplus
}
#endif

#endif
