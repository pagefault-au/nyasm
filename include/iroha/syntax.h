// Iroha instruction database
// The generator compiled me from the Iroha Instruction Database!
// Please don't edit me directly!  >//w//<
// Copyright (c) 2026 pushfq, anakatt, and contributors
// Database tables adapted for C by the Iroha generator.
// SPDX-License-Identifier: CC-BY-4.0
// https://creativecommons.org/licenses/by/4.0/

#ifndef IROHA_SYNTAX_H
#define IROHA_SYNTAX_H

#include "encoding.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum Iroha_Syntax_Kind {
    IROHA_SYNTAX_KIND_NONE    = 0,
    IROHA_SYNTAX_KIND_VARIANT = 1,
    IROHA_SYNTAX_KIND_ALIAS   = 2,
    IROHA_SYNTAX_KIND_ACCEPT  = 3,
    IROHA_SYNTAX_KIND_HINT    = 4,
    IROHA_SYNTAX_KIND_UNSEEN  = 5,
} Iroha_Syntax_Kind;

typedef struct Iroha_Syntax {
    unsigned          count;
    Iroha_Syntax_Kind kind;
    Iroha_Detail      when;
    Iroha_Detail      key[2];
    Iroha_Detail      value[2];
} Iroha_Syntax;

Iroha_Detail IrohaDialects(unsigned arch);
Iroha_Detail IrohaDefaultDialect(unsigned arch);
Iroha_Syntax IrohaSyntax(const Iroha_Instruction *inst, unsigned index);
size_t       IrohaRegisterName(uint32_t reg, int abi, char *buffer, size_t capacity);

typedef enum Iroha_Custom {
    IROHA_CUSTOM_NONE      = 0,
    IROHA_CUSTOM_THEAD     = 1,
    IROHA_CUSTOM_ANDES     = 2,
    IROHA_CUSTOM_SIFIVE    = 3,
    IROHA_CUSTOM_VENTANA   = 4,
    IROHA_CUSTOM_MIPS      = 5,
    IROHA_CUSTOM_SPACEMIT  = 6,
    IROHA_CUSTOM_ESPRESSIF = 7,
    IROHA_CUSTOM_OPENHW    = 8,
    IROHA_CUSTOM_PULP      = 9,
    IROHA_CUSTOM_ESPERANTO = 10,
    IROHA_CUSTOM_COUNT     = 11,
} Iroha_Custom;

typedef enum Iroha_Dialect {
    IROHA_DIALECT_DEFAULT     = 0,
    IROHA_DIALECT_X86_INTEL   = 1241,
    IROHA_DIALECT_X86_ATT     = 1309,
    IROHA_DIALECT_X86_IROHA   = 1323,
    IROHA_DIALECT_ARM_ARM     = 1611,
    IROHA_DIALECT_ARM_IROHA   = 1323,
    IROHA_DIALECT_RISCV_GNU   = 1621,
    IROHA_DIALECT_RISCV_IROHA = 1323,
} Iroha_Dialect;

#ifdef __cplusplus
}
#endif

#endif
