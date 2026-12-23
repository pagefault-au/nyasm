// Iroha instruction database
// The generator compiled me from the Iroha Instruction Database!
// Please don't edit me directly!  >//w//<
// Copyright (c) 2026 pushfq, anakatt, and contributors
// Database tables adapted for C by the Iroha generator.
// SPDX-License-Identifier: CC-BY-4.0
// https://creativecommons.org/licenses/by/4.0/


typedef enum Iroha_Space {
    IROHA_SPACE_NONE             = 0,
    IROHA_SPACE_X86_LEGACY       = 1,
    IROHA_SPACE_X86_EVEX         = 2,
    IROHA_SPACE_X86_VEX          = 3,
    IROHA_SPACE_X86_XOP          = 4,
    IROHA_SPACE_X86_3DNOW        = 5,
    IROHA_SPACE_X86_MVEX         = 6,
    IROHA_SPACE_X86_NEC8080      = 7,
    IROHA_SPACE_X86_DREX         = 8,
    IROHA_SPACE_ARM_A64          = 9,
    IROHA_SPACE_ARM_A32          = 10,
    IROHA_SPACE_ARM_T16          = 11,
    IROHA_SPACE_ARM_T32          = 12,
    IROHA_SPACE_RISCV_COMPRESSED = 13,
    IROHA_SPACE_RISCV_BASE       = 14,
    IROHA_SPACE_COUNT            = 15,
} Iroha_Space;
