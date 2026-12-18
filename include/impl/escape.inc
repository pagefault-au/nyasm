// Iroha instruction database
// The generator compiled me from the Iroha Instruction Database!
// Please don't edit me directly!  >//w//<
// Copyright (c) 2026 pushfq, anakatt, and contributors
// Database tables adapted for C by the Iroha generator.
// SPDX-License-Identifier: CC-BY-4.0
// https://creativecommons.org/licenses/by/4.0/


typedef enum Iroha_Escape {
    IROHA_ESCAPE_NONE           = 0,
    IROHA_ESCAPE_X86_MAP1       = 1,
    IROHA_ESCAPE_X86_MAP2       = 2,
    IROHA_ESCAPE_X86_MAP3       = 3,
    IROHA_ESCAPE_X86_3DNOW      = 4,
    IROHA_ESCAPE_X86_NEC        = 5,
    IROHA_ESCAPE_X86_NEC8080    = 6,
    IROHA_ESCAPE_X86_NEC8080_ED = 7,
    IROHA_ESCAPE_X86_DREX24     = 8,
    IROHA_ESCAPE_X86_DREX25     = 9,
    IROHA_ESCAPE_X86_SSE5_7A    = 10,
    IROHA_ESCAPE_X86_SSE5_7B    = 11,
    IROHA_ESCAPE_X86_REX2       = 12,
    IROHA_ESCAPE_X86_VEX2       = 13,
    IROHA_ESCAPE_X86_VEX3       = 14,
    IROHA_ESCAPE_X86_XOP        = 15,
    IROHA_ESCAPE_X86_EVEX       = 16,
    IROHA_ESCAPE_X86_MVEX       = 17,
    IROHA_ESCAPE_COUNT          = 18,
} Iroha_Escape;
