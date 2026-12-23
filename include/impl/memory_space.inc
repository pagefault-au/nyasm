// Iroha instruction database
// The generator compiled me from the Iroha Instruction Database!
// Please don't edit me directly!  >//w//<
// Copyright (c) 2026 pushfq, anakatt, and contributors
// Database tables adapted for C by the Iroha generator.
// SPDX-License-Identifier: CC-BY-4.0
// https://creativecommons.org/licenses/by/4.0/


typedef enum Iroha_Memory_Space {
    IROHA_MEMORY_DEFAULT                   = 0,
    IROHA_MEMORY_X86_RMP                   = 3202,
    IROHA_MEMORY_X86_MEM                   = 3540,
    IROHA_MEMORY_X86_PORT                  = 3541,
    IROHA_MEMORY_X86_MSR                   = 3542,
    IROHA_MEMORY_X86_CPUID                 = 3543,
    IROHA_MEMORY_X86_LINEAR                = 3544,
    IROHA_MEMORY_X86_PHYSICAL              = 3545,
    IROHA_MEMORY_X86_PERFORMANCE_COUNTER   = 3721,
    IROHA_MEMORY_ARM_MEM                   = 8639,
    IROHA_MEMORY_ARM_TAG                   = 8640,
    IROHA_MEMORY_RISCV_MEM                 = 9036,
    IROHA_MEMORY_RISCV_CODE                = 9037,
    IROHA_MEMORY_RISCV_CTRSOURCE           = 9048,
    IROHA_MEMORY_RISCV_CTRTARGET           = 9049,
    IROHA_MEMORY_RISCV_CTRDATA             = 9050,
    IROHA_MEMORY_RISCV_ET_SHIRE_L2         = 9410,
    IROHA_MEMORY_RISCV_ET_GLOBAL_COHERENCE = 9411,
} Iroha_Memory_Space;
