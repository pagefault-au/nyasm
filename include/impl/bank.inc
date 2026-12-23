// Iroha instruction database
// The generator compiled me from the Iroha Instruction Database!
// Please don't edit me directly!  >//w//<
// Copyright (c) 2026 pushfq, anakatt, and contributors
// Database tables adapted for C by the Iroha generator.
// SPDX-License-Identifier: CC-BY-4.0
// https://creativecommons.org/licenses/by/4.0/


typedef enum Iroha_Bank {
    IROHA_BANK_NONE           = 0,
    IROHA_BANK_X86_BRANCH_IP  = 1,
    IROHA_BANK_X86_GPR        = 2,
    IROHA_BANK_X86_GPR8       = 3,
    IROHA_BANK_X86_IP         = 4,
    IROHA_BANK_X86_XMM        = 5,
    IROHA_BANK_X86_YMM        = 6,
    IROHA_BANK_X86_ZMM        = 7,
    IROHA_BANK_X86_MASK       = 8,
    IROHA_BANK_X86_SEG        = 9,
    IROHA_BANK_X86_TMM        = 10,
    IROHA_BANK_X86_IP32_OR_64 = 11,
    IROHA_BANK_X86_CR         = 12,
    IROHA_BANK_X86_DR         = 13,
    IROHA_BANK_X86_TEST       = 14,
    IROHA_BANK_X86_BND        = 15,
    IROHA_BANK_X86_MMX        = 16,
    IROHA_BANK_X86_X87        = 17,
    IROHA_BANK_ARM_GPR        = 18,
    IROHA_BANK_ARM_GPRSP      = 19,
    IROHA_BANK_ARM_FPR        = 20,
    IROHA_BANK_ARM_VEC        = 21,
    IROHA_BANK_ARM_Z          = 22,
    IROHA_BANK_ARM_PN         = 23,
    IROHA_BANK_ARM_ZATILE     = 24,
    IROHA_BANK_ARM_P          = 25,
    IROHA_BANK_ARM_SYSREG     = 26,
    IROHA_BANK_ARM_CORE       = 27,
    IROHA_BANK_ARM_DREG       = 28,
    IROHA_BANK_ARM_QREG       = 29,
    IROHA_BANK_ARM_SREG       = 30,
    IROHA_BANK_RISCV_GPR      = 31,
    IROHA_BANK_RISCV_PAIR     = 32,
    IROHA_BANK_RISCV_CSR      = 33,
    IROHA_BANK_RISCV_FPR      = 34,
    IROHA_BANK_RISCV_VR       = 35,
    IROHA_BANK_RISCV_MR       = 36,
    IROHA_BANK_RISCV_QR       = 37,
    IROHA_BANK_COUNT          = 38,
} Iroha_Bank;
