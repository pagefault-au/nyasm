// Iroha instruction database
// The generator compiled me from the Iroha Instruction Database!
// Please don't edit me directly!  >//w//<
// Copyright (c) 2026 pushfq, anakatt, and contributors
// Database tables adapted for C by the Iroha generator.
// SPDX-License-Identifier: CC-BY-4.0
// https://creativecommons.org/licenses/by/4.0/

#ifndef IROHA_DETAILS_H
#define IROHA_DETAILS_H

#include "syntax.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum Iroha_Table {
    IROHA_TABLE_STREAM     = 0,
    IROHA_TABLE_FIELDS     = 1,
    IROHA_TABLE_RELATIONS  = 2,
    IROHA_TABLE_VALIDITY   = 3,
    IROHA_TABLE_MODES      = 4,
    IROHA_TABLE_POLICIES   = 5,
    IROHA_TABLE_CHOICES    = 6,
    IROHA_TABLE_TYPES      = 7,
    IROHA_TABLE_EXCEPTIONS = 8,
    IROHA_TABLE_STAGES     = 9,
    IROHA_TABLE_COUNT      = 10,
} Iroha_Table;

typedef enum Iroha_Test {
    IROHA_TEST_REGISTER    = 256,
    IROHA_TEST_FIELD       = 257,
    IROHA_TEST_RELATION    = 258,
    IROHA_TEST_FEATURE     = 259,
    IROHA_TEST_REQUIREMENT = 260,
    IROHA_TEST_PLACE       = 261,
    IROHA_TEST_SELECTOR    = 262,
    IROHA_TEST_NONZERO     = 263,
} Iroha_Test;

typedef enum Iroha_Detail_Kind {
    IROHA_NONE,
    IROHA_NULL,
    IROHA_BOOLEAN,
    IROHA_NUMBER,
    IROHA_WORD_VALUE,
    IROHA_TEST,
    IROHA_LIST,
    IROHA_RECORD
} Iroha_Detail_Kind;

typedef struct Iroha_Detail_Info {
    Iroha_Detail_Kind kind;
    uint32_t          count;
    uint64_t          number;
    uint16_t          op;
    Iroha_Detail      x;
    Iroha_Detail      y;
    Iroha_Detail      z;
} Iroha_Detail_Info;

typedef struct Iroha_Pair {
    Iroha_Detail key;
    Iroha_Detail value;
} Iroha_Pair;

typedef struct Iroha_Metadata {
    Iroha_Detail category;
    Iroha_Detail extension;
    Iroha_Detail tags;
    Iroha_Detail group;
    Iroha_Detail events;
} Iroha_Metadata;

typedef struct Iroha_Feature_Info {
    Iroha_Detail vendor;
    Iroha_Detail withdrawn;
    Iroha_Chip   since;
} Iroha_Feature_Info;

Iroha_Detail      IrohaPipeline(unsigned arch, Iroha_Table table);
Iroha_Detail_Info IrohaDetail(Iroha_Detail id);
Iroha_Detail      IrohaAttributes(const Iroha_Instruction *inst);
Iroha_Metadata    IrohaMetadata(const Iroha_Instruction *inst);
Iroha_Pair        IrohaItem(Iroha_Detail id, unsigned index);
Iroha_Feature_Info IrohaFeature(Iroha_Feature feature);
Iroha_Detail      IrohaChipVendor(Iroha_Chip chip);
size_t            IrohaDetailName(Iroha_Detail id, char *buffer, size_t capacity);

#ifdef __cplusplus
}
#endif

#endif
