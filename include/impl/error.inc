// Iroha instruction database
// The generator compiled me from the Iroha Instruction Database!
// Please don't edit me directly!  >//w//<
// Copyright (c) 2026 pushfq, anakatt, and contributors
// Database tables adapted for C by the Iroha generator.
// SPDX-License-Identifier: CC-BY-4.0
// https://creativecommons.org/licenses/by/4.0/


typedef enum Iroha_Error {
    IROHA_ERROR_NONE          = 0,
    IROHA_ERROR_NO_DECODER    = 1,
    IROHA_ERROR_INVALID       = 2,
    IROHA_ERROR_CAPACITY      = 3,
    IROHA_ERROR_TRUNCATED     = 4,
    IROHA_ERROR_FEATURE       = 5,
    IROHA_ERROR_MODE          = 6,
    IROHA_ERROR_NO_ENCODER    = 7,
    IROHA_ERROR_NO_FORMATTER  = 8,
    IROHA_ERROR_OPERAND       = 9,
    IROHA_ERROR_RANGE         = 10,
    IROHA_ERROR_UNALLOCATED   = 11,
    IROHA_ERROR_RESERVED      = 12,
    IROHA_ERROR_REGISTER      = 13,
    IROHA_ERROR_SAME_REGISTER = 14,
    IROHA_ERROR_TOO_LONG      = 15,
    IROHA_ERROR_PREFIX        = 16,
    IROHA_ERROR_LEGACY_PREFIX = 17,
    IROHA_ERROR_REX_PREFIX    = 18,
    IROHA_ERROR_LOCK          = 19,
    IROHA_ERROR_EVEX_Z        = 20,
    IROHA_ERROR_EVEX_V        = 21,
    IROHA_ERROR_EVEX_LL       = 22,
    IROHA_ERROR_MAP           = 23,
    IROHA_ERROR_UNPREDICTABLE = 24,
    IROHA_ERROR_LENGTH        = 25,
    IROHA_ERROR_COUNT         = 26,
} Iroha_Error;
