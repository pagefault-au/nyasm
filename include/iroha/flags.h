// Iroha instruction database
// The generator compiled me from the Iroha Instruction Database!
// Please don't edit me directly!  >//w//<
// Copyright (c) 2026 pushfq, anakatt, and contributors
// Database tables adapted for C by the Iroha generator.
// SPDX-License-Identifier: CC-BY-4.0
// https://creativecommons.org/licenses/by/4.0/

#ifndef IROHA_FLAGS_H
#define IROHA_FLAGS_H

#include "registers.h"

#ifdef __cplusplus
extern "C" {
#endif

#define IROHA_FLAG_X86_CF UINT64_C(0x1)
#define IROHA_FLAG_X86_PF UINT64_C(0x4)
#define IROHA_FLAG_X86_AF UINT64_C(0x10)
#define IROHA_FLAG_X86_ZF UINT64_C(0x40)
#define IROHA_FLAG_X86_SF UINT64_C(0x80)
#define IROHA_FLAG_X86_OF UINT64_C(0x800)
#define IROHA_FLAG_X86_DF UINT64_C(0x400)
#define IROHA_FLAG_X86_TF UINT64_C(0x100)
#define IROHA_FLAG_X86_IF UINT64_C(0x200)
#define IROHA_FLAG_X86_IOPL UINT64_C(0x3000)
#define IROHA_FLAG_X86_NT UINT64_C(0x4000)
#define IROHA_FLAG_X86_RF UINT64_C(0x10000)
#define IROHA_FLAG_X86_VM UINT64_C(0x20000)
#define IROHA_FLAG_X86_AC UINT64_C(0x40000)
#define IROHA_FLAG_X86_ID UINT64_C(0x200000)
#define IROHA_FLAG_X86_MD UINT64_C(0x8000)
#define IROHA_FLAG_X86_PADLOCK_LOADED UINT64_C(0x40000000)
#define IROHA_FLAG_X86_VIF UINT64_C(0x80000)
#define IROHA_FLAG_X86_VIP UINT64_C(0x100000)

#define IROHA_FLAG_ARM_C UINT64_C(0x80000000)
#define IROHA_FLAG_ARM_N UINT64_C(0x100000000)
#define IROHA_FLAG_ARM_V UINT64_C(0x200000000)
#define IROHA_FLAG_ARM_Z UINT64_C(0x400000000)
#define IROHA_FLAG_ARM_GE UINT64_C(0x7800000000)
#define IROHA_FLAG_ARM_Q UINT64_C(0x8000000000)

#define IROHA_FLAG_RISCV_NV UINT64_C(0x10000000000)
#define IROHA_FLAG_RISCV_OF UINT64_C(0x20000000000)
#define IROHA_FLAG_RISCV_UF UINT64_C(0x40000000000)
#define IROHA_FLAG_RISCV_NX UINT64_C(0x80000000000)
#define IROHA_FLAG_RISCV_INPUTDENORM UINT64_C(0x100000000000)
#define IROHA_FLAG_RISCV_DZ UINT64_C(0x200000000000)
#define IROHA_FLAG_RISCV_VXSAT UINT64_C(0x400000000000)
#define IROHA_FLAG_RISCV_TH_VXSAT UINT64_C(0x800000000000)

typedef struct Iroha_Flags {
    uint64_t read;
    uint64_t write;
    uint64_t tested;
    uint64_t set;
    uint64_t cleared;
    uint64_t undefined;
    uint64_t modified;
    uint64_t unspecified;
    uint64_t conditional_read;
    uint64_t conditional_write;
} Iroha_Flags;

Iroha_Flags    IrohaFlags(const Iroha_Instruction *inst);
Iroha_Flags    IrohaFlagsFor(const Iroha_Instruction *inst, Iroha_Flag_Scope scope, unsigned width,
                             uint64_t count);
int            IrohaFlagsSuppressed(const Iroha_Instruction *inst);
Iroha_Location IrohaFlagState(uint64_t flag);

#ifdef __cplusplus
}
#endif

#endif
