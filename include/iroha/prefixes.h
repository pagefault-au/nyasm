// Iroha instruction database
// The generator compiled me from the Iroha Instruction Database!
// Please don't edit me directly!  >//w//<
// Copyright (c) 2026 pushfq, anakatt, and contributors
// Database tables adapted for C by the Iroha generator.
// SPDX-License-Identifier: CC-BY-4.0
// https://creativecommons.org/licenses/by/4.0/

#ifndef IROHA_PREFIXES_H
#define IROHA_PREFIXES_H

#include "instruction.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum Iroha_Prefix_Use {
    IROHA_PREFIX_IGNORED,
    IROHA_PREFIX_EFFECTIVE,
    IROHA_PREFIX_MANDATORY
} Iroha_Prefix_Use;

unsigned IrohaPrefixes(const Iroha_Context *ctx, const Iroha_Instruction *inst,
                       const Iroha_Decode_Info *info, Iroha_Prefix_Use *uses, unsigned capacity);

#ifdef __cplusplus
}
#endif

#endif
