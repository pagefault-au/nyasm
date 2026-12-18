// Iroha instruction database
// The generator compiled me from the Iroha Instruction Database!
// Please don't edit me directly!  >//w//<
// Copyright (c) 2026 pushfq, anakatt, and contributors
// Database tables adapted for C by the Iroha generator.
// SPDX-License-Identifier: CC-BY-4.0
// https://creativecommons.org/licenses/by/4.0/

#ifndef IROHA_REGISTERS_H
#define IROHA_REGISTERS_H

#include "pipeline.h"

#ifdef __cplusplus
extern "C" {
#endif

enum {
    IROHA_X86_REG_START   = 1,
    IROHA_X86_REG_COUNT   = 1098,
    IROHA_ARM_REG_START   = 1099,
    IROHA_ARM_REG_COUNT   = 12372,
    IROHA_RISCV_REG_START = 13471,
    IROHA_RISCV_REG_COUNT = 1292,
};

typedef enum Iroha_Register_Flag {
    IROHA_REG_ZERO_EXTEND  = 1,
    IROHA_REG_IGNORE_WRITE = 2,
    IROHA_REG_STATE        = 4,
    IROHA_REG_PSEUDO       = 8,
    IROHA_REG_DYNAMIC      = 16,
    IROHA_REG_SCALABLE     = 32,
} Iroha_Register_Flag;

typedef struct Iroha_Register {
    uint32_t bits;
    uint32_t number;
    uint16_t base;
    uint16_t offset;
    uint8_t  arch;
    uint8_t  reg_class;
    uint8_t  file;
    uint8_t  flags;
} Iroha_Register;

Iroha_Register IrohaRegister(uint32_t reg);
unsigned       IrohaRegisterWidth(uint32_t reg);
int            IrohaRegistersOverlap(uint32_t left, uint32_t right);

Iroha_Physical IrohaRegisterAlias(uint32_t reg, unsigned width, unsigned offset);
Iroha_Physical IrohaPromoteRegister(uint32_t reg, unsigned width);
Iroha_Physical IrohaDemoteRegister(uint32_t reg, unsigned width);

#ifdef __cplusplus
}
#endif

#endif
