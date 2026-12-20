// Iroha instruction database
// The generator compiled me from the Iroha Instruction Database!
// Please don't edit me directly!  >//w//<
// Copyright (c) 2026 pushfq, anakatt, and contributors
// Database tables adapted for C by the Iroha generator.
// SPDX-License-Identifier: CC-BY-4.0
// https://creativecommons.org/licenses/by/4.0/

#ifndef IROHA_INSTRUCTION_H
#define IROHA_INSTRUCTION_H

#include "details.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct Iroha_Forms {
    uint16_t first;
    uint16_t count;
} Iroha_Forms;

typedef struct Iroha_Template {
    Iroha_Encoding_Info encoding;
    Iroha_Map           map;
    Iroha_Access_Map    operands;
} Iroha_Template;

typedef struct Iroha_Step {
    Iroha_Instruction         instruction;
    const Iroha_Operand_View *operands;
    uint32_t                  count;
    uint32_t                  width;
    uint32_t                  address_width;
    uint32_t                  stack_width;
    Iroha_Fields              fields;
    uint32_t                  total_count;
} Iroha_Step;

enum {
    IROHA_OPERAND_SIGNED      = 1,
    IROHA_OPERAND_RELATIVE    = 2,
    IROHA_OPERAND_ABSOLUTE    = 4,
    IROHA_OPERAND_TRANSFORMED = 8,
    IROHA_OPERAND_SUBTRACT    = 16,
    IROHA_OPERAND_MIB         = 32,
    IROHA_OPERAND_VSIB        = 64,
    IROHA_OPERAND_QWORD_INDEX = 128
};

typedef struct Iroha_Encode_Request {
    Iroha_Step     step;
    Iroha_Mnemonic mnemonic;
    Iroha_Detail   attributes;
    Iroha_Space    space;
} Iroha_Encode_Request;

typedef struct Iroha_Encoded {
    uint8_t      *bytes;
    size_t        capacity;
    size_t        size;
    uint16_t      form;
    uint8_t       segment_count;
    Iroha_Segment segments[16];
} Iroha_Encoded;

typedef enum Iroha_Token {
    IROHA_TOKEN_TEXT,
    IROHA_TOKEN_MNEMONIC,
    IROHA_TOKEN_PREFIX,
    IROHA_TOKEN_REGISTER,
    IROHA_TOKEN_NUMBER,
    IROHA_TOKEN_ADDRESS,
    IROHA_TOKEN_SYMBOL,
    IROHA_TOKEN_PUNCTUATION,
    IROHA_TOKEN_DECORATOR
} Iroha_Token;

typedef void (*Iroha_Token_Sink)(void *user, Iroha_Token kind, const char *text, size_t length);
typedef size_t (*Iroha_Resolver)(void *user, uint64_t address, char *text, size_t capacity);

typedef struct Iroha_Text {
    char            *buffer;
    size_t           capacity;
    size_t           size;
    Iroha_Token_Sink token;
    void            *user;
} Iroha_Text;

typedef struct Iroha_Context Iroha_Context;

typedef Iroha_Error (*Iroha_Encoder)(const Iroha_Context *ctx, const Iroha_Encode_Request *request,
                                     const Iroha_Template *layout, Iroha_Encoded *out);
typedef Iroha_Error (*Iroha_Formatter)(const Iroha_Context *ctx, const Iroha_Step *step,
                                       int operand, Iroha_Text *out);

struct Iroha_Context {
    Iroha_Architecture arch;
    unsigned           chip;
    unsigned           bitness;
    unsigned           stack_width;
    Iroha_Features     present;
    Iroha_Features     known;
    uint32_t           policies;
    uint32_t           known_policies;

    unsigned emulation8080;
    unsigned thumb;
    unsigned itstate;

    unsigned custom;
    unsigned frm;
    unsigned vsew;
    unsigned vlmul;
    unsigned altfmt;
    unsigned has_vtype;
    uint64_t vl;
    uint64_t vstart;

    uint64_t       image_base;
    uint8_t        has_address;
    Iroha_Detail   dialect;
    Iroha_Resolver resolve;

    Iroha_Decoder   decode;
    Iroha_Encoder   encode;
    Iroha_Formatter format;
    void           *user;
};

Iroha_Status IrohaSetChip(Iroha_Context *ctx, Iroha_Chip chip, unsigned bitness);
Iroha_Status IrohaSetFeature(Iroha_Context *ctx, Iroha_Feature feature, uint32_t value);
Iroha_Truth  IrohaSupports(const Iroha_Context *ctx, int iform);

Iroha_Error IrohaLength(const Iroha_Context *ctx, const uint8_t *text, size_t length,
                        uint16_t *size);
Iroha_Error IrohaDecode(const Iroha_Context *ctx, uint32_t ea, const uint8_t *text, size_t length,
                        Iroha_Instruction *out);
Iroha_Error IrohaDecodeEx(const Iroha_Context *ctx, uint32_t ea, const uint8_t *text, size_t length,
                          Iroha_Instruction *out, Iroha_Decode_Info *info);

/* Decodes consecutive instructions from text into out, up to capacity. *count receives the
 * number decoded. Instruction i has ea + (offset of instruction i); the bytes consumed are
 * out[*count - 1].ea + out[*count - 1].size - ea. Returns IROHA_ERROR_NONE when the text is
 * exhausted or out is full; otherwise the error of the first instruction that failed to
 * decode, with the instructions before it still valid. */
Iroha_Error IrohaDecodeStream(const Iroha_Context *ctx, uint32_t ea, const uint8_t *text,
                              size_t length, Iroha_Instruction *out, size_t capacity,
                              size_t *count);

Iroha_Step  IrohaDecodedStep(const Iroha_Instruction *inst, const Iroha_Decode_Info *info);
int         IrohaReadField(const Iroha_Step *step, Iroha_Symbol symbol, uint64_t *value);

Iroha_Error IrohaEncode(const Iroha_Context *ctx, const Iroha_Encode_Request *request,
                        Iroha_Encoded *out);

Iroha_Error IrohaFormat(const Iroha_Context *ctx, const Iroha_Step *step, Iroha_Text *out);
Iroha_Error IrohaFormatOperand(const Iroha_Context *ctx, const Iroha_Step *step, unsigned index,
                               Iroha_Text *out);
Iroha_Error IrohaWriteToken(Iroha_Text *out, Iroha_Token kind, const char *text, size_t length);

const uint8_t *IrohaBytes(const Iroha_Instruction *inst);
Iroha_Mnemonic IrohaMnemonic(const Iroha_Instruction *inst);
size_t         IrohaMnemonicName(Iroha_Mnemonic mnemonic, char *buffer, size_t capacity);
Iroha_Forms    IrohaForms(Iroha_Mnemonic mnemonic);
int            IrohaBaseForm(const Iroha_Instruction *inst);
int            IrohaSelectForm(int form, unsigned encoding, const Iroha_Fields *fields);
unsigned       IrohaEncodingIndex(const Iroha_Instruction *inst);
Iroha_Template IrohaTemplate(const Iroha_Instruction *inst);

Iroha_Access_Map   IrohaAccess(const Iroha_Instruction *inst);
Iroha_Operand_Info IrohaOperand(const Iroha_Instruction *inst, unsigned index, unsigned width);
Iroha_Type         IrohaOperandType(const Iroha_Instruction *inst, unsigned index, unsigned width);
Iroha_Type         IrohaDecodedType(const Iroha_Step *step, unsigned index);
int                IrohaOperandIndex(const Iroha_Instruction *inst, unsigned visible);

Iroha_Map         IrohaMap(const Iroha_Instruction *inst, unsigned encoding);
Iroha_Reject      IrohaRule(const Iroha_Instruction *inst, unsigned encoding, unsigned index);
Iroha_Constraint  IrohaConstraint(Iroha_Reject rule);
Iroha_Escape_Info IrohaEscape(Iroha_Escape id);
unsigned          IrohaErrorFlags(unsigned arch, Iroha_Error error);

Iroha_Function IrohaSymbolic(const Iroha_Step *steps, uint32_t length, const Iroha_Query *query,
                             const Iroha_Location *requested, uint32_t count,
                             const Iroha_Workspace *workspace);

#ifdef __cplusplus
}
#endif

#endif
