// Iroha instruction database
// The generator compiled me from the Iroha Instruction Database!
// Please don't edit me directly!  >//w//<
// Copyright (c) 2026 pushfq, anakatt, and contributors
// Database tables adapted for C by the Iroha generator.
// SPDX-License-Identifier: CC-BY-4.0
// https://creativecommons.org/licenses/by/4.0/


typedef enum Iroha_Flag_Scope {
    IROHA_FLAG_SCOPE_DEFAULT                   = 0,
    IROHA_FLAG_SCOPE_X86_INTERRUPT_GATE        = 1,
    IROHA_FLAG_SCOPE_X86_TRAP_GATE             = 2,
    IROHA_FLAG_SCOPE_X86_FRED                  = 3,
    IROHA_FLAG_SCOPE_X86_AMD                   = 4,
    IROHA_FLAG_SCOPE_X86_LEGACY_SYSCALL        = 5,
    IROHA_FLAG_SCOPE_X86_BIT_SCAN_FLAGS        = 6,
    IROHA_FLAG_SCOPE_X86_BIT_SCAN_KEEPS_FLAGS  = 7,
    IROHA_FLAG_SCOPE_X86_INTEL                 = 8,
    IROHA_FLAG_SCOPE_X86_BIT_TEST_KEEPS_ZF     = 9,
    IROHA_FLAG_SCOPE_X86_BIT_TEST_UNDEFINED_ZF = 10,
    IROHA_FLAG_SCOPE_X86_BIT_TEST_KEEPS_FLAGS  = 11,
    IROHA_FLAG_SCOPE_X86_NOT_I186              = 12,
    IROHA_FLAG_SCOPE_X86_NEC                   = 13,
    IROHA_FLAG_SCOPE_X86_VIRTUAL_INTERRUPT     = 14,
    IROHA_FLAG_SCOPE_X86_X87_FLOATING_POINT    = 15,
    IROHA_FLAG_SCOPE_RISCV_XAIFET              = 16,
} Iroha_Flag_Scope;
