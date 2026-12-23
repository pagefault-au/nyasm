// Iroha instruction database
// The generator compiled me from the Iroha Instruction Database!
// Please don't edit me directly!  >//w//<
// Copyright (c) 2026 pushfq, anakatt, and contributors
// Database tables adapted for C by the Iroha generator.
// SPDX-License-Identifier: CC-BY-4.0
// https://creativecommons.org/licenses/by/4.0/

#ifndef IROHA_FEATURES_H
#define IROHA_FEATURES_H

#include "flags.h"

#ifdef __cplusplus
extern "C" {
#endif

#define IROHA_FEATURE_WORDS 24

typedef struct Iroha_Features {
    uint64_t words[IROHA_FEATURE_WORDS];
} Iroha_Features;

#ifdef __cplusplus
}
#endif

#endif
