// Iroha instruction database
// The generator compiled me from the Iroha Instruction Database!
// Please don't edit me directly!  >//w//<
// Copyright (c) 2026 pushfq, anakatt, and contributors
// Database tables adapted for C by the Iroha generator.
// SPDX-License-Identifier: CC-BY-4.0
// https://creativecommons.org/licenses/by/4.0/

#ifndef IROHA_BASE_H
#define IROHA_BASE_H

#include <stddef.h>
#include <stdint.h>
#include "enums.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum Iroha_Status {
    IROHA_UNAVAILABLE       = 0,
    IROHA_OK                = 1,
    IROHA_INVALID           = 2,
    IROHA_MISSING_SEMANTICS = 3,
    IROHA_NEED_SCRATCH      = 4,
    IROHA_NEED_RESULT       = 5,
    IROHA_LIMIT             = 6,
    IROHA_PARTIAL           = 7,
    IROHA_NO_EXIT           = 8,
    IROHA_UNASSIGNED        = 9,
} Iroha_Status;

enum { IROHA_UNSIZED = 255 };

typedef struct Iroha_Value {
    uint64_t bits;
    uint8_t  width;
} Iroha_Value;

typedef struct Iroha_Buffer {
    uint64_t *words;
    size_t    capacity;
} Iroha_Buffer;

typedef struct Iroha_Workspace {
    Iroha_Buffer scratch;
    Iroha_Buffer result;
} Iroha_Workspace;

#ifdef __cplusplus
}
#endif

#endif
