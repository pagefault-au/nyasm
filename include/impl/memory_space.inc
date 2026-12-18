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
    IROHA_MEMORY_X86_MEM                   = 2979,
    IROHA_MEMORY_X86_PORT                  = 2980,
    IROHA_MEMORY_X86_MSR                   = 2981,
    IROHA_MEMORY_X86_CPUID                 = 2982,
    IROHA_MEMORY_X86_LINEAR                = 2983,
    IROHA_MEMORY_X86_PHYSICAL              = 2984,
    IROHA_MEMORY_X86_PERFORMANCE_COUNTER   = 3161,
    IROHA_MEMORY_ARM_MEM                   = 8044,
    IROHA_MEMORY_ARM_TAG                   = 8045,
    IROHA_MEMORY_RISCV_MEM                 = 8441,
    IROHA_MEMORY_RISCV_CODE                = 8442,
    IROHA_MEMORY_RISCV_CTRSOURCE           = 8453,
    IROHA_MEMORY_RISCV_CTRTARGET           = 8454,
    IROHA_MEMORY_RISCV_CTRDATA             = 8455,
    IROHA_MEMORY_RISCV_ET_SHIRE_L2         = 8820,
    IROHA_MEMORY_RISCV_ET_GLOBAL_COHERENCE = 8821,
} Iroha_Memory_Space;
