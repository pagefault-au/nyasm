// Iroha instruction database
// The generator compiled me from the Iroha Instruction Database!
// Please don't edit me directly!  >//w//<
// Copyright (c) 2026 pushfq, anakatt, and contributors
// Database tables adapted for C by the Iroha generator.
// SPDX-License-Identifier: CC-BY-4.0
// https://creativecommons.org/licenses/by/4.0/

#ifndef IROHA_ARCH_H
#define IROHA_ARCH_H

#include "symbolic.h"

#ifdef __cplusplus
extern "C" {
#endif

#define IROHA_INLINE_BYTES 12u

typedef uint16_t Iroha_Detail;

typedef struct Iroha_Instruction {
    uint32_t ea;
    uint16_t size;
    uint16_t form;
    union {
        uint8_t bytes[IROHA_INLINE_BYTES];
        uint8_t view[sizeof(const uint8_t *)];
    };
} Iroha_Instruction;

typedef enum Iroha_Truth {
    IROHA_UNKNOWN = 0,
    IROHA_NO      = 1,
    IROHA_YES     = 2,
} Iroha_Truth;

enum {
    IROHA_BITS_16  = 1,
    IROHA_BITS_32  = 2,
    IROHA_BITS_64  = 4,
    IROHA_BITS_128 = 8,
};

typedef enum Iroha_Architecture {
    IROHA_X86        = 0,
    IROHA_ARM        = 1,
    IROHA_RISCV      = 2,
    IROHA_ARCH_COUNT = 3,
} Iroha_Architecture;

enum {
    IROHA_X86_IFORM_START   = 0,
    IROHA_X86_IFORM_COUNT   = 10625,
    IROHA_ARM_IFORM_START   = 10625,
    IROHA_ARM_IFORM_COUNT   = 6248,
    IROHA_RISCV_IFORM_START = 16873,
    IROHA_RISCV_IFORM_COUNT = 3090,
    IROHA_IFORM_COUNT       = 19963,
    IROHA_IFORM_INVALID     = -1,
};

#ifdef __cplusplus
}
#endif

#endif
