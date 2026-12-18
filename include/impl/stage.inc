// Iroha instruction database
// The generator compiled me from the Iroha Instruction Database!
// Please don't edit me directly!  >//w//<
// Copyright (c) 2026 pushfq, anakatt, and contributors
// Database tables adapted for C by the Iroha generator.
// SPDX-License-Identifier: CC-BY-4.0
// https://creativecommons.org/licenses/by/4.0/


typedef enum Iroha_Stage {
    IROHA_STAGE_NONE         = 0,
    IROHA_STAGE_PREFIX       = 1,
    IROHA_STAGE_ESCAPE       = 2,
    IROHA_STAGE_OPCODE       = 3,
    IROHA_STAGE_MODRM        = 4,
    IROHA_STAGE_SIB          = 5,
    IROHA_STAGE_CHOSEN       = 6,
    IROHA_STAGE_DISPLACEMENT = 7,
    IROHA_STAGE_IMMEDIATE    = 8,
    IROHA_STAGE_OPERANDS     = 9,
    IROHA_STAGE_LENGTH       = 10,
    IROHA_STAGE_INSTRUCTION  = 11,
    IROHA_STAGE_COUNT        = 12,
} Iroha_Stage;
