// Iroha instruction database
// The generator compiled me from the Iroha Instruction Database!
// Please don't edit me directly!  >//w//<
// Copyright (c) 2026 pushfq, anakatt, and contributors
// Database tables adapted for C by the Iroha generator.
// SPDX-License-Identifier: CC-BY-4.0
// https://creativecommons.org/licenses/by/4.0/

#ifndef IROHA_ENCODING_H
#define IROHA_ENCODING_H

#include "features.h"

#ifdef __cplusplus
extern "C" {
#endif

enum {
    IROHA_ENCODING_ALTERNATE  = 1,
    IROHA_ENCODING_OPCODE     = 2,
    IROHA_ENCODING_OPCODE_REG = 4,
    IROHA_MODRM_NONE          = 0,
    IROHA_MODRM_NO            = 1,
    IROHA_MODRM_YES           = 2,
    IROHA_MODRM_IGNORE_MOD    = 3,
};

typedef struct Iroha_Encoding_Info {
    uint32_t     mask;
    uint32_t     match;
    uint32_t     should_mask;
    uint32_t     should_match;
    Iroha_Detail guard;
    Iroha_Detail attributes;
    unsigned     first_slice;
    unsigned     slices;
    unsigned     modrm;
    unsigned     flags;
} Iroha_Encoding_Info;

typedef struct Iroha_Field_Slice {
    Iroha_Detail field;
    uint8_t      low;
    uint8_t      shift;
    uint8_t      width;
    uint16_t     symbol;
} Iroha_Field_Slice;

typedef struct Iroha_Candidate_List {
    uint16_t first;
    uint8_t  count;
    uint8_t  direct;
} Iroha_Candidate_List;

typedef struct Iroha_Opcode_Candidate {
    int      form;
    unsigned encoding;
} Iroha_Opcode_Candidate;

Iroha_Encoding_Info IrohaEncoding(const Iroha_Instruction *inst, unsigned index);
Iroha_Field_Slice   IrohaSlice(const Iroha_Encoding_Info *encoding, unsigned index);

Iroha_Candidate_List   IrohaWordCandidates(Iroha_Space space, uint32_t word);
Iroha_Candidate_List   IrohaCandidates(Iroha_Space space, unsigned selector, unsigned opcode,
                                       const Iroha_Fields *fields);
Iroha_Opcode_Candidate IrohaCandidate(Iroha_Candidate_List list, unsigned index);

#define IROHA_MAX_CANDIDATES 16u

#ifdef __cplusplus
}
#endif

#endif
