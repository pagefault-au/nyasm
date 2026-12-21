// Iroha instruction database
// The generator compiled me from the Iroha Instruction Database!
// Please don't edit me directly!  >//w//<
// Copyright (c) 2026 pushfq, anakatt, and contributors
// Database tables adapted for C by the Iroha generator.
// SPDX-License-Identifier: CC-BY-4.0
// https://creativecommons.org/licenses/by/4.0/


typedef enum Iroha_Memory_Space {
    IROHA_MEMORY_DEFAULT                   = 0,
    IROHA_MEMORY_X86_RMP                   = 2777,
    IROHA_MEMORY_X86_MEM                   = 3005,
    IROHA_MEMORY_X86_PORT                  = 3006,
    IROHA_MEMORY_X86_MSR                   = 3007,
    IROHA_MEMORY_X86_CPUID                 = 3008,
    IROHA_MEMORY_X86_LINEAR                = 3009,
    IROHA_MEMORY_X86_PHYSICAL              = 3010,
    IROHA_MEMORY_X86_PERFORMANCE_COUNTER   = 3187,
    IROHA_MEMORY_ARM_MEM                   = 8069,
    IROHA_MEMORY_ARM_TAG                   = 8070,
    IROHA_MEMORY_RISCV_MEM                 = 8466,
    IROHA_MEMORY_RISCV_CODE                = 8467,
    IROHA_MEMORY_RISCV_CTRSOURCE           = 8478,
    IROHA_MEMORY_RISCV_CTRTARGET           = 8479,
    IROHA_MEMORY_RISCV_CTRDATA             = 8480,
    IROHA_MEMORY_RISCV_ET_SHIRE_L2         = 8845,
    IROHA_MEMORY_RISCV_ET_GLOBAL_COHERENCE = 8846,
} Iroha_Memory_Space;
