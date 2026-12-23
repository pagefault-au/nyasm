// Iroha instruction database
// The generator compiled me from the Iroha Instruction Database!
// Please don't edit me directly!  >//w//<
// Copyright (c) 2026 pushfq, anakatt, and contributors
// Database tables adapted for C by the Iroha generator.
// SPDX-License-Identifier: CC-BY-4.0
// https://creativecommons.org/licenses/by/4.0/


typedef enum Iroha_Memory_Space {
    IROHA_MEMORY_DEFAULT                   = 0,
    IROHA_MEMORY_X86_RMP                   = 3194,
    IROHA_MEMORY_X86_MEM                   = 3532,
    IROHA_MEMORY_X86_PORT                  = 3533,
    IROHA_MEMORY_X86_MSR                   = 3534,
    IROHA_MEMORY_X86_CPUID                 = 3535,
    IROHA_MEMORY_X86_LINEAR                = 3536,
    IROHA_MEMORY_X86_PHYSICAL              = 3537,
    IROHA_MEMORY_X86_PERFORMANCE_COUNTER   = 3713,
    IROHA_MEMORY_ARM_MEM                   = 8631,
    IROHA_MEMORY_ARM_TAG                   = 8632,
    IROHA_MEMORY_RISCV_MEM                 = 9028,
    IROHA_MEMORY_RISCV_CODE                = 9029,
    IROHA_MEMORY_RISCV_CTRSOURCE           = 9040,
    IROHA_MEMORY_RISCV_CTRTARGET           = 9041,
    IROHA_MEMORY_RISCV_CTRDATA             = 9042,
    IROHA_MEMORY_RISCV_ET_SHIRE_L2         = 9402,
    IROHA_MEMORY_RISCV_ET_GLOBAL_COHERENCE = 9403,
} Iroha_Memory_Space;
