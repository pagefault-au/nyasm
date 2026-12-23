// Iroha instruction database
// The generator compiled me from the Iroha Instruction Database!
// Please don't edit me directly!  >//w//<
// Copyright (c) 2026 pushfq, anakatt, and contributors
// Database tables adapted for C by the Iroha generator.
// SPDX-License-Identifier: CC-BY-4.0
// https://creativecommons.org/licenses/by/4.0/

#include "internal.h"
#include "format.inc"
#include "format_emit.inc"

Iroha_Detail IrohaDialects(unsigned arch) {
    if (arch >= IROHA_ARCH_COUNT) {
        return 0;
    }
    return iroha_dialects[arch];
}

Iroha_Syntax IrohaSyntax(const Iroha_Instruction *inst, unsigned index) {
    unsigned form = IrohaBaseForm(inst);
    if (form >= IROHA_IFORM_COUNT) {
        return (Iroha_Syntax){0};
    }
    unsigned run   = iroha_syntax_runs(IROHA_RANK(syntax_ends, form));
    unsigned count = iroha_syntax_counts[run / IROHA_COUNT(iroha_syntax_value)];
    if (index >= count) {
        return (Iroha_Syntax){0};
    }
    unsigned row   = run % IROHA_COUNT(iroha_syntax_value) + index;
    unsigned shape = iroha_syntax_shape[row];
    return (Iroha_Syntax){count,
                          (Iroha_Syntax_Kind)iroha_syntax_kind[shape],
                          iroha_syntax_when[shape],
                          {iroha_syntax_key[shape], iroha_syntax_key2[shape]},
                          {iroha_syntax_value[row], iroha_syntax_value2[shape]}};
}

static inline void iroha_print_letter(Iroha_Text *out, size_t size, unsigned ch, unsigned lower) {
    if (size + 1 < out->capacity) {
        out->buffer[size] = (char)(ch + (lower & -(ch - 'A' < 26u)));
    }
}

static size_t iroha_print_token(Iroha_Text *out, size_t size, unsigned token, unsigned lower) {
    while (token >= IROHA_WORD_END_3) {
        unsigned pair = iroha_word_rule(token - IROHA_WORD_LITERALS);
        size = iroha_print_token(out, size, pair & 4095u, lower);
        token = pair >> 12;
    }
    if (token < IROHA_WORD_LITERALS) {
        iroha_print_letter(out, size, token, lower);
        return size + 1;
    }
    unsigned bytes = iroha_word_rule(token - IROHA_WORD_LITERALS);
    iroha_print_letter(out, size, bytes & 255u, lower);
    iroha_print_letter(out, size + 1, (bytes >> 8) & 255u, lower);
    if (token < IROHA_WORD_END_2) {
        return size + 2;
    }
    iroha_print_letter(out, size + 2, bytes >> 16, lower);
    return size + 3;
}

static void iroha_print_word(Iroha_Text *out, unsigned word, unsigned lower) {
    unsigned end = iroha_word_start(word + 1);
    lower |= ((iroha_word_lower[iroha_word_case[word >> 5]] >> (word & 31)) & 1u) << 5;
    size_t   size  = out->size;
    for (unsigned i = iroha_word_start(word); i < end; ++i) {
        size = iroha_print_token(out, size, iroha_word_token(i), lower);
    }
    out->size = size;
}

static size_t iroha_end_text(Iroha_Text *out) {
    if (out->capacity) {
        size_t end = out->size;
        if (end >= out->capacity) {
            end = out->capacity - 1;
        }
        out->buffer[end] = 0;
    }
    return out->size;
}

size_t IrohaMnemonicName(Iroha_Mnemonic mnemonic, char *buffer, size_t capacity) {
    Iroha_Text out = {
        .buffer   = buffer,
        .capacity = capacity,
    };
    if (mnemonic && (unsigned)mnemonic < IROHA_MNEMONIC_COUNT) {
        iroha_print_word(&out, (unsigned)mnemonic - 1, 0);
    }
    return iroha_end_text(&out);
}

size_t IrohaDetailName(Iroha_Detail id, char *buffer, size_t capacity) {
    Iroha_Text out = {
        .buffer   = buffer,
        .capacity = capacity,
    };
    unsigned index = (unsigned)id - IROHA_WORD_START;
    if (index < IROHA_SYNTAX_TEXT_COUNT) {
        iroha_print_word(&out, IROHA_SYNTAX_TEXT_START + index, 0);
    }
    return iroha_end_text(&out);
}

static void iroha_print_register(Iroha_Text *out, uint32_t reg, int abi) {
    if (reg >= IROHA_REG_COUNT || !IROHA_HAS(spelling, reg)) {
        return;
    }
    unsigned index = IROHA_RANK(spelling, reg);
    unsigned code  = iroha_spelling_codes[IROHA_RANK(spelling_codes, index)] + index - IROHA_REG_COUNT;
    unsigned base  = IROHA_MNEMONIC_COUNT - 1;
    if (code >= IROHA_SPELLING_LIMIT) {
        iroha_print_word(out, base + code - IROHA_SPELLING_LIMIT, 0);
    } else {
        unsigned pattern = code / IROHA_SPELLING_DIGITS;
        if (abi) {
            unsigned alias = iroha_spelling_abi(pattern);
            if (alias) {
                iroha_print_word(out, base + alias, 0);
                return;
            }
        }
        unsigned suffix = iroha_spelling_suffixes[iroha_spelling_suffix[pattern]];
        iroha_print_word(out, base + iroha_spelling_prefix(pattern), 0);
        unsigned number = code % IROHA_SPELLING_DIGITS;
        unsigned end    = iroha_spelling_offsets[number + 1];
        for (unsigned i = iroha_spelling_offsets[number]; i < end; ++i) {
            iroha_print_letter(out, out->size, iroha_spelling_digits[i], 0);
            ++out->size;
        }
        if (suffix) {
            iroha_print_word(out, base + suffix, 0);
        }
    }
}

size_t IrohaRegisterName(uint32_t reg, int abi, char *buffer, size_t capacity) {
    Iroha_Text out = {
        .buffer   = buffer,
        .capacity = capacity,
    };
    iroha_print_register(&out, reg, abi);
    return iroha_end_text(&out);
}

Iroha_Detail IrohaDefaultDialect(unsigned arch) {
    for (unsigned i = 0; i < IROHA_COUNT(iroha_fmt_dialects); ++i) {
        if (iroha_fmt_dialects[i].arch == arch) {
            return iroha_fmt_dialects[i].key;
        }
    }
    return 0;
}

static unsigned iroha_fmt_program_at(const Iroha_Format_State *f, unsigned code) {
    return iroha_fmt_program[f->programs + code];
}

static unsigned iroha_fmt_lookup(const Iroha_Format_State *f, unsigned code, uint64_t value) {
    return iroha_fmt_term(iroha_fmt_table(f->ctx->arch, code), value);
}

static Iroha_Detail iroha_fmt_get(Iroha_Detail record, Iroha_Detail key) {
    unsigned count = IrohaDetail(record).count;
    for (unsigned i = 0; i < count; ++i) {
        Iroha_Pair item = IrohaItem(record, i);
        if (item.key == key) {
            return item.value;
        }
    }
    return 0;
}

static Iroha_Detail iroha_fmt_attributes(const Iroha_Format_Item *item) {
    return iroha_format_detail[iroha_shape_format(item->id)];
}

static unsigned iroha_fmt_find(const Iroha_Format_State *f, unsigned key) {
    if (!key) {
        return f->count;
    }
    for (unsigned i = 0; i < f->count; ++i) {
        if (iroha_binding_name(f->items[i].binding) == key) {
            return i;
        }
    }
    return f->count;
}

static Iroha_Error iroha_fmt_write(Iroha_Text *out, Iroha_Token kind, const char *text,
                                   size_t length) {
    if (length > SIZE_MAX - out->size) {
        return IROHA_ERROR_INVALID;
    }
    if (out->token) {
        out->token(out->user, kind, text, length);
    }
    if (length && out->size < out->capacity) {
        size_t room = out->capacity - out->size - 1;
        if (room > length) {
            room = length;
        }
        if (room == 1) {
            out->buffer[out->size] = *text;
        } else if (room) {
            memcpy(out->buffer + out->size, text, room);
        }
    }
    out->size += length;
    return IROHA_ERROR_NONE;
}

static void iroha_fmt_put(Iroha_Format_State *f, Iroha_Token kind, const char *text,
                          size_t length) {
    if (length && !f->error) {
        f->error = iroha_fmt_write(f->out, kind, text, length);
    }
}

static void iroha_fmt_punct(Iroha_Format_State *f, const char *text) {
    iroha_fmt_put(f, IROHA_TOKEN_PUNCTUATION, text, 1);
}

static void iroha_fmt_space(Iroha_Format_State *f) {
    iroha_fmt_put(f, IROHA_TOKEN_TEXT, " ", 1);
}

static void iroha_fmt_separator(Iroha_Format_State *f) {
    iroha_fmt_punct(f, ",");
    iroha_fmt_space(f);
}

static void iroha_fmt_digit(Iroha_Format_State *f, uint64_t value, unsigned radix,
                            Iroha_Token kind) {
    char   number[20];
    size_t first = sizeof(number);
    if (radix == 16) {
        do {
            number[--first] = "0123456789abcdef"[value & 15];
            value >>= 4;
        } while (value);
        if (kind == IROHA_TOKEN_ADDRESS) {
            number[--first] = 'x';
            number[--first] = '0';
        }
    } else {
        do {
            number[--first] = (char)('0' + value % 10);
            value /= 10;
        } while (value);
    }
    iroha_fmt_put(f, kind, number + first, sizeof(number) - first);
}

static void iroha_fmt_detail(Iroha_Format_State *f, unsigned detail, Iroha_Token kind) {
    char   text[128];
    size_t length = IrohaDetailName((Iroha_Detail)detail, text, sizeof(text));
    if (length >= sizeof(text)) {
        f->error = IROHA_ERROR_CAPACITY;
        return;
    }
    iroha_fmt_put(f, kind, text, length);
}

static unsigned iroha_fmt_width(const Iroha_Format_State *f, const Iroha_Format_Item *item) {
    if (item->view && item->view->width) {
        unsigned width = item->view->width;
        if (item->view->lanes > 1) {
            width *= item->view->lanes;
        }
        return width;
    }
    unsigned width = f->step->width;
    if (!width) {
        width = f->ctx->bitness;
    }
    return iroha_operand_bits(item->id, width);
}

static uint64_t iroha_fmt_narrow(uint64_t value, unsigned bits) {
    if (bits && bits < 64) {
        return value & ((UINT64_C(1) << bits) - 1);
    }
    return value;
}

static uint64_t iroha_fmt_signed(uint64_t value, unsigned bits) {
    if (bits && bits < 64) {
        uint64_t sign = UINT64_C(1) << (bits - 1);
        return (iroha_fmt_narrow(value, bits) ^ sign) - sign;
    }
    return value;
}

static int iroha_fmt_symbol(Iroha_Format_State *f, uint64_t address) {
    if (!f->ctx->resolve) {
        return 0;
    }
    char        local[256];
    Iroha_Text *out   = f->out;
    char       *text  = local;
    size_t      space = sizeof(local);
    if (out->size < out->capacity && out->capacity - out->size > space) {
        space = out->capacity - out->size;
        text  = out->buffer + out->size;
    }
    size_t length = f->ctx->resolve(f->ctx->user, address, text, space);
    if (!length) {
        return 0;
    }
    if (length > SIZE_MAX - out->size) {
        f->error = IROHA_ERROR_INVALID;
        return 1;
    }
    if (length >= space) {
        if (out->token) {
            f->error = IROHA_ERROR_CAPACITY;
        } else if (text == local) {
            iroha_fmt_put(f, IROHA_TOKEN_SYMBOL, text, space - 1);
            length -= space - 1;
        }
        out->size += length;
    } else if (text == local) {
        iroha_fmt_put(f, IROHA_TOKEN_SYMBOL, text, length);
    } else {
        if (out->token) {
            out->token(out->user, IROHA_TOKEN_SYMBOL, text, length);
        }
        out->size += length;
    }
    return 1;
}

static void iroha_fmt_address(Iroha_Format_State *f, uint64_t address) {
    if (!iroha_fmt_symbol(f, address)) {
        iroha_fmt_digit(f, address, 16, IROHA_TOKEN_ADDRESS);
    }
}

static uint64_t iroha_fmt_origin(const Iroha_Format_State *f) {
    const Iroha_Instruction *inst = &f->step->instruction;
    if (!f->dialect->literal) {
        return iroha_word_pc(f->ctx, inst);
    }
    return f->ctx->image_base + inst->ea + inst->size;
}

static void iroha_fmt_run(Iroha_Format_State *f, unsigned program, Iroha_Token kind);

static void iroha_fmt_projection(Iroha_Format_State *f, unsigned code);

static void iroha_fmt_body(Iroha_Format_State *f);

static void iroha_fmt_decorations(Iroha_Format_State *f);

static void iroha_fmt_print_operand(Iroha_Format_State *f, unsigned index, int whole);

static void iroha_fmt_render(Iroha_Format_State *f, unsigned code, Iroha_Token kind) {
    iroha_fmt_run(f, iroha_fmt_program_at(f, code), kind);
}

static void iroha_fmt_spelling(Iroha_Format_State *f, unsigned reg, int abi) {
    char        name[128];
    Iroha_Text *out = f->out;
    if (!out->token && out->size <= SIZE_MAX - sizeof(name)) {
        size_t start = out->size;
        iroha_print_register(out, reg, abi);
        if (out->size == start) {
            iroha_fmt_render(f, IROHA_FMT_INVALID, IROHA_TOKEN_REGISTER);
        }
        return;
    }

    size_t length = IrohaRegisterName(reg, abi, name, sizeof(name));
    if (!length || length >= sizeof(name)) {
        iroha_fmt_render(f, IROHA_FMT_INVALID, IROHA_TOKEN_REGISTER);
        return;
    }
    iroha_fmt_put(f, IROHA_TOKEN_REGISTER, name, length);
}

static void iroha_fmt_register(Iroha_Format_State *f, unsigned reg) {
    unsigned program = iroha_fmt_program_at(f, IROHA_FMT_REGISTER);
    if (!reg) {
        program = iroha_fmt_program_at(f, IROHA_FMT_INVALID);
    } else if (iroha_fmt_program_at(f, IROHA_FMT_X87) && iroha_fmt_x87(reg)) {
        program = iroha_fmt_program_at(f, IROHA_FMT_X87);
    } else if (!program) {
        unsigned spelling = f->dialect->spelling;
        int abi = spelling == IROHA_FMT_ABI ||
                  (!spelling && f->dialect->standard && f->ctx->bitness == 32);
        iroha_fmt_spelling(f, reg, abi);
        return;
    }
    unsigned saved = f->reg;
    f->reg         = reg;
    iroha_fmt_run(f, program, IROHA_TOKEN_REGISTER);
    f->reg = saved;
}

static void iroha_fmt_bound_register(Iroha_Format_State *f, unsigned reg, unsigned ref) {
    iroha_fmt_register(f, reg);
    if (!ref) {
        return;
    }
    const Iroha_Format_Item *item = f->items + ref - 1;
    if (item->element) {
        f->vector = item;
        iroha_fmt_render(f, IROHA_FMT_VECTOR, IROHA_TOKEN_TEXT);
    } else if (item->role == IROHA_FMT_ZERO_PREDICATE) {
        iroha_fmt_render(f, IROHA_FMT_ZEROING, IROHA_TOKEN_DECORATOR);
    } else if (item->role == IROHA_FMT_MERGE_PREDICATE) {
        iroha_fmt_render(f, IROHA_FMT_MERGING, IROHA_TOKEN_DECORATOR);
    }
}

static void iroha_fmt_number(Iroha_Format_State *f, uint64_t value, int negative) {
    uint64_t saved = f->value;
    f->value       = value;
    if (f->dialect->literal) {
        if (negative) {
            iroha_fmt_render(f, IROHA_FMT_NEGATIVE, IROHA_TOKEN_NUMBER);
        } else {
            iroha_fmt_render(f, IROHA_FMT_LITERAL, IROHA_TOKEN_NUMBER);
        }
    } else {
        if (negative) {
            iroha_fmt_punct(f, "-");
        }
        iroha_fmt_digit(f, value, 10, IROHA_TOKEN_NUMBER);
    }
    f->value = saved;
}

static void iroha_fmt_prefix(Iroha_Format_State *f, unsigned key) {
    unsigned program;
    if (key == IROHA_FMT_ID_REPEATS) {
        program = iroha_fmt_lookup(f, IROHA_FMT_REPEATS, f->step->fields.rep);
    } else {
        program = iroha_fmt_term(iroha_fmt_program_at(f, IROHA_FMT_PREFIXES), key);
    }
    if (program) {
        iroha_fmt_run(f, program, IROHA_TOKEN_PREFIX);
        iroha_fmt_space(f);
    }
}

static void iroha_fmt_prefixes(Iroha_Format_State *f) {
    const Iroha_Fields *fields = &f->step->fields;
    if (fields->rep) {
        unsigned key = iroha_fmt_hle(f->tags, fields->rep);
        if (key) {
            iroha_fmt_prefix(f, key);
        } else if (fields->rep == IROHA_FMT_REP_F2 && (f->tags & IROHA_FMT_TAG_MPX_PREFIX_ABLE)) {
            iroha_fmt_put(f, IROHA_TOKEN_PREFIX, "bnd", 3);
            iroha_fmt_space(f);
        } else if ((f->tags & IROHA_FMT_TAG_REP) && !f->prefixes) {
            iroha_fmt_prefix(f, IROHA_FMT_ID_REPEATS);
        }
    }
    if (fields->lock) {
        iroha_fmt_prefix(f, IROHA_FMT_ID_LOCK);
    }
    if (fields->no_track) {
        iroha_fmt_prefix(f, IROHA_FMT_ID_NOTRACK);
    }
    if (!f->prefixes) {
        if (fields->nf) {
            iroha_fmt_prefix(f, IROHA_FMT_ID_NO_FLAGS);
        }
        return;
    }
    unsigned count = IrohaDetail((Iroha_Detail)f->prefixes).count;
    for (unsigned i = 0; i < count; ++i) {
        iroha_fmt_prefix(f, IrohaItem((Iroha_Detail)f->prefixes, i).value);
    }
}

static unsigned iroha_fmt_size(const Iroha_Format_State *f) {
    if (f->memory) {
        return f->memory != IROHA_FMT_ID_DASH;
    }
    return iroha_fmt_term(iroha_fmt_program_at(f, IROHA_FMT_MEMORY_SIZE), f->bits);
}

static int iroha_fmt_present(const Iroha_Format_State *f, unsigned code) {
    switch (code) {
    case IROHA_FMT_SIZE:
        return iroha_fmt_size(f) != 0;
    case IROHA_FMT_DFV:
        return f->dfv < f->count;
    case IROHA_FMT_SEGMENT:
        return f->segment != 0;
    case IROHA_FMT_BASE:
        return f->base != 0;
    case IROHA_FMT_INDEX:
        return f->index != 0;
    case IROHA_FMT_COMPONENTS:
        return f->base || f->index;
    case IROHA_FMT_SCALE:
        return f->scale > 1;
    case IROHA_FMT_DISP:
    case IROHA_FMT_MAGNITUDE:
        return f->value || f->absolute;
    case IROHA_FMT_LANES:
        return f->vector->lanes != 0;
    case IROHA_FMT_LANE:
        return f->vector->extra != 0;
    case IROHA_FMT_ZEROING:
        return f->view->zeroing;
    case IROHA_FMT_ROUNDING:
        return f->rounding;
    case IROHA_FMT_SAE:
        return f->view->sae && !f->rounding;
    }
    return 1;
}

static void iroha_fmt_displacement(Iroha_Format_State *f, int sign) {
    if (f->absolute) {
        iroha_fmt_address(f, f->value);
    } else if (f->value) {
        iroha_fmt_number(f, f->value, sign && f->negative);
    }
}

static void iroha_fmt_mnemonic_term(Iroha_Format_State *f, unsigned code, Iroha_Token kind) {
    uint64_t value;
    if (code >= IROHA_FMT_ORDERING) {
        value = iroha_fmt_selector(f->ctx->arch, code, f->step);
        if (code != IROHA_FMT_ORDERING) {
            iroha_fmt_digit(f, value, 10, kind);
            return;
        }
    } else if (code >= IROHA_FMT_PREDICATES_SSE) {
        if (f->immediate >= f->count) {
            return;
        }
        value = f->items[f->immediate].view->value;
    } else {
        value = f->size;
        if (code == IROHA_FMT_VECTORS) {
            value = f->step->fields.vl;
        }
    }
    unsigned program = iroha_fmt_lookup(f, code, value);
    if (program) {
        if (code >= IROHA_FMT_PREDICATES_SSE && code <= IROHA_FMT_PREDICATES_XOP) {
            f->hidden |= 1u << f->immediate;
        }
        iroha_fmt_run(f, program, kind);
    }
}

static const Iroha_Format_Item *iroha_fmt_input(Iroha_Format_State *f, unsigned code) {
    unsigned key = iroha_fmt_operands[code - IROHA_FMT_REG0];
    unsigned i   = iroha_fmt_find(f, key);
    if (i == f->count || !f->items[i].view) {
        f->error = IROHA_ERROR_OPERAND;
        return NULL;
    }
    return f->items + i;
}

static void iroha_fmt_operand_term(Iroha_Format_State *f, unsigned code) {
    const Iroha_Format_Item *item = iroha_fmt_input(f, code);
    if (!item) {
        return;
    }
    if (code <= IROHA_FMT_REG5) {
        iroha_fmt_print_operand(f, (unsigned)(item - f->items), 1);
    } else {
        uint64_t value = item->view->value;
        if (value >> 63) {
            value = 0 - value;
        }
        iroha_fmt_digit(f, value, 10, IROHA_TOKEN_NUMBER);
    }
}

static void iroha_fmt_term_part(Iroha_Format_State *f, unsigned code, Iroha_Token kind) {
    unsigned program;
    switch (code) {
    case IROHA_FMT_PREFIXES:
        iroha_fmt_prefixes(f);
        break;
    case IROHA_FMT_MNEMONIC:
    case IROHA_FMT_INSTRUCTION:
        iroha_fmt_put(f, IROHA_TOKEN_MNEMONIC, f->mnemonic, f->length);
        break;
    case IROHA_FMT_SIZE:
        if (kind == IROHA_TOKEN_MNEMONIC) {
            unsigned table = iroha_fmt_program_at(f, IROHA_FMT_SIZE);
            iroha_fmt_run(f, iroha_fmt_term(table, f->size), kind);
        } else if (f->memory) {
            iroha_fmt_detail(f, f->memory, IROHA_TOKEN_TEXT);
        } else {
            iroha_fmt_run(f, iroha_fmt_size(f), IROHA_TOKEN_TEXT);
        }
        break;
    case IROHA_FMT_DECORATIONS:
        iroha_fmt_decorations(f);
        break;
    case IROHA_FMT_OPERAND:
        iroha_fmt_body(f);
        break;
    case IROHA_FMT_ADDRESS:
        iroha_fmt_render(f, code, IROHA_TOKEN_TEXT);
        break;
    case IROHA_FMT_SEGMENT:
        iroha_fmt_spelling(f, f->segment, 0);
        break;
    case IROHA_FMT_BASE:
        iroha_fmt_bound_register(f, f->base, f->items[f->position].base);
        break;
    case IROHA_FMT_INDEX:
        iroha_fmt_register(f, f->index);
        break;
    case IROHA_FMT_SCALE:
        program = iroha_fmt_term(iroha_fmt_program_at(f, code), f->scale);
        if (program) {
            iroha_fmt_run(f, program, IROHA_TOKEN_NUMBER);
        } else {
            iroha_fmt_digit(f, f->scale, 10, IROHA_TOKEN_NUMBER);
        }
        break;
    case IROHA_FMT_DISP:
        iroha_fmt_displacement(f, 1);
        break;
    case IROHA_FMT_MAGNITUDE:
        if (kind == IROHA_TOKEN_ADDRESS) {
            iroha_fmt_number(f, f->value, 0);
        } else {
            iroha_fmt_displacement(f, !f->base && !f->index);
        }
        break;
    case IROHA_FMT_SIGN:
        if (f->negative) {
            iroha_fmt_punct(f, "-");
        } else {
            iroha_fmt_punct(f, "+");
        }
        break;
    case IROHA_FMT_LITERAL:
        if (f->negative && kind != IROHA_TOKEN_NUMBER) {
            iroha_fmt_render(f, IROHA_FMT_NEGATIVE, IROHA_TOKEN_NUMBER);
        } else {
            iroha_fmt_render(f, code, IROHA_TOKEN_NUMBER);
        }
        break;
    case IROHA_FMT_HEX:
        iroha_fmt_digit(f, f->value, 16, IROHA_TOKEN_NUMBER);
        break;
    case IROHA_FMT_DECIMAL:
        if (f->negative) {
            iroha_fmt_punct(f, "-");
        }
        iroha_fmt_digit(f, f->value, 10, IROHA_TOKEN_NUMBER);
        break;
    case IROHA_FMT_SELECTOR:
        iroha_fmt_number(f, f->view->selector, 0);
        break;
    case IROHA_FMT_OFFSET:
        if (kind == IROHA_TOKEN_ADDRESS && !f->negative) {
            iroha_fmt_punct(f, "+");
        }
        iroha_fmt_number(f, f->value, f->negative);
        break;
    case IROHA_FMT_BITS:
        iroha_fmt_digit(f, f->bits, 10, IROHA_TOKEN_NUMBER);
        break;
    case IROHA_FMT_ELEMENT:
        iroha_fmt_run(f, f->vector->element, IROHA_TOKEN_REGISTER);
        break;
    case IROHA_FMT_LANES:
        iroha_fmt_digit(f, f->vector->lanes, 10, IROHA_TOKEN_NUMBER);
        break;
    case IROHA_FMT_LANE:
        iroha_fmt_digit(f, f->items[f->vector->extra - 1].view->value, 10, IROHA_TOKEN_NUMBER);
        break;
    case IROHA_FMT_ABI:
    case IROHA_FMT_NAME:
        iroha_fmt_spelling(f, f->reg, code == IROHA_FMT_ABI);
        break;
    case IROHA_FMT_N:
        iroha_fmt_digit(f, IrohaRegister(f->reg).number, 10, IROHA_TOKEN_REGISTER);
        break;
    case IROHA_FMT_REGISTER:
        iroha_fmt_register(f, f->mask);
        break;
    case IROHA_FMT_ZEROING:
    case IROHA_FMT_DFV:
    case IROHA_FMT_SAE:
        iroha_fmt_render(f, code, IROHA_TOKEN_DECORATOR);
        break;
    case IROHA_FMT_DEFAULT_FLAGS:
        iroha_fmt_run(f, iroha_fmt_lookup(f, code, f->items[f->dfv].view->value),
                      IROHA_TOKEN_DECORATOR);
        break;
    case IROHA_FMT_COUNT:
        iroha_fmt_digit(f, f->broadcast, 10, IROHA_TOKEN_DECORATOR);
        break;
    case IROHA_FMT_ROUNDING: {
        unsigned key = f->rounding;
        if (!f->view->sae) {
            key += 4;
        }
        iroha_fmt_run(f, iroha_fmt_lookup(f, code, key), IROHA_TOKEN_DECORATOR);
        break;
    }
    case IROHA_FMT_CONDITIONS:
        iroha_fmt_run(f, f->condition, IROHA_TOKEN_MNEMONIC);
        break;
    case IROHA_FMT_ADD_SIGN:
        iroha_fmt_run(f, iroha_fmt_lookup(f, code, iroha_fmt_field(f->step, IROHA_FMT_ID_ADD)),
                      IROHA_TOKEN_PUNCTUATION);
        break;
    default:
        if (code >= IROHA_FMT_LETTERS && code <= IROHA_FMT_MOP_C) {
            iroha_fmt_mnemonic_term(f, code, kind);
        } else if (code >= IROHA_FMT_REG0 && code <= IROHA_FMT_MEM0_DISPLACEMENT) {
            iroha_fmt_operand_term(f, code);
        } else if (code >= IROHA_FMT_LIMIT) {
            iroha_fmt_projection(f, code);
        }
        break;
    }
}

static void iroha_fmt_run(Iroha_Format_State *f, unsigned program, Iroha_Token kind) {
    const uint8_t *pc = iroha_fmt_code + program;
    while (*pc && !f->error) {
        unsigned op = *pc++;
        if (op == 254) {
            unsigned trigger = *pc++;
            unsigned length  = *pc++;
            if (!iroha_fmt_present(f, trigger)) {
                pc += length;
            } else if ((trigger == IROHA_FMT_INDEX && !f->base) ||
                       (trigger == IROHA_FMT_MAGNITUDE && !f->base && !f->index)) {
                const uint8_t *end = pc + length;
                const uint8_t *sep = pc;
                while (sep < end && *sep != 253) {
                    ++sep;
                }
                if (sep < end) {
                    pc = sep + 1;
                }
            }
        } else if (op == 253) {
            continue;
        } else if (op >= 128) {
            iroha_fmt_term_part(f, op - 128, kind);
        } else {
            const uint8_t *first = pc - 1;
            Iroha_Token    token = kind;
            if (op == ' ') {
                token = IROHA_TOKEN_TEXT;
            } else if (kind == IROHA_TOKEN_TEXT || kind == IROHA_TOKEN_ADDRESS) {
                if ((op >= 'a' && op <= 'z') || (op >= 'A' && op <= 'Z')) {
                    token = IROHA_TOKEN_TEXT;
                    while (*pc >= 'a' && *pc <= 'z') {
                        ++pc;
                    }
                } else {
                    token = IROHA_TOKEN_PUNCTUATION;
                }
            } else {
                while (*pc && *pc < 128 && *pc != ' ') {
                    ++pc;
                }
            }
            iroha_fmt_put(f, token, (const char *)first, (size_t)(pc - first));
        }
    }
}

Iroha_Error IrohaWriteToken(Iroha_Text *out, Iroha_Token kind, const char *text, size_t length) {
    if (!out || (length && !text) || (out->capacity && !out->buffer)) {
        return IROHA_ERROR_INVALID;
    }
    return iroha_fmt_write(out, kind, text, length);
}

static void iroha_fmt_named(Iroha_Format_State *f, unsigned program, int braces) {
    if (program) {
        if (braces) {
            iroha_fmt_punct(f, "{");
        }
        iroha_fmt_run(f, program, IROHA_TOKEN_DECORATOR);
        if (braces) {
            iroha_fmt_punct(f, "}");
        }
    }
}

static void iroha_fmt_decorations(Iroha_Format_State *f) {
    const Iroha_Operand_View *view = f->view;
    if (f->mask) {
        iroha_fmt_render(f, IROHA_FMT_AAA, IROHA_TOKEN_DECORATOR);
    }
    if (f->broadcast) {
        if (view->broadcast_from > 1) {
            iroha_fmt_punct(f, "{");
            iroha_fmt_digit(f, view->broadcast_from, 10, IROHA_TOKEN_DECORATOR);
            iroha_fmt_put(f, IROHA_TOKEN_DECORATOR, "to", 2);
            iroha_fmt_digit(f, f->broadcast, 10, IROHA_TOKEN_DECORATOR);
            iroha_fmt_punct(f, "}");
        } else {
            iroha_fmt_render(f, IROHA_FMT_BROADCAST, IROHA_TOKEN_DECORATOR);
        }
    }
    if (view->swizzle > 1) {
        iroha_fmt_named(f, iroha_fmt_lookup(f, IROHA_FMT_SWIZZLE, view->swizzle - 1), 1);
    }
    if (view->conversion) {
        iroha_fmt_named(f, iroha_fmt_lookup(f, IROHA_FMT_CONVERSION, view->conversion), 1);
    }
    if (view->eviction_hint) {
        iroha_fmt_put(f, IROHA_TOKEN_DECORATOR, "{eh}", 4);
    }
}

static void iroha_fmt_shift(Iroha_Format_State *f, unsigned i, unsigned implicit) {
    const Iroha_Format_Item *item  = &f->items[i];
    unsigned                 names = iroha_fmt_names(f->step, item->source);
    uint64_t                 count = implicit;
    unsigned                 op    = (unsigned)item->view->value;
    if (item->role == IROHA_FMT_LSL) {
        count = op;
        op    = 0;
        names = IROHA_FMT_SHIFT_TABLE;
    } else if (item->extra) {
        count = f->items[item->extra - 1].view->value;
    }
    unsigned name   = iroha_fmt_term(names, op);
    unsigned amount = 0;
    if (item->role == IROHA_FMT_SHIFT && item->extra && f->arm && f->ctx->bitness == 32) {
        amount = f->items[item->extra - 1].view->reg;
        if (!amount && !count && name == IROHA_FMT_ROR) {
            iroha_fmt_named(f, IROHA_FMT_RRX, 0);
            return;
        }
        if (!count) {
            count = 32;
        }
    }
    if (name) {
        iroha_fmt_named(f, name, 0);
    } else {
        iroha_fmt_number(f, op, 0);
    }
    if (amount) {
        iroha_fmt_space(f);
        iroha_fmt_register(f, amount);
    } else if (count || item->role == IROHA_FMT_SHIFT || item->role == IROHA_FMT_LSL) {
        iroha_fmt_space(f);
        iroha_fmt_punct(f, "#");
        iroha_fmt_digit(f, count, 10, IROHA_TOKEN_NUMBER);
    }
}

static void iroha_fmt_offset_register(Iroha_Format_State *f, unsigned reg) {
    const Iroha_Format_Item  *item = f->items + f->position;
    const Iroha_Operand_View *view = f->view;
    if (view->flags & IROHA_OPERAND_SUBTRACT) {
        iroha_fmt_punct(f, "-");
    }
    iroha_fmt_bound_register(f, reg, item->index);
    unsigned count = view->index_shift;
    unsigned op    = view->index_kind;
    unsigned name  = iroha_fmt_term(IROHA_FMT_SHIFT_TABLE, op);
    if (!op && !count && view->scale > 1) {
        count = iroha_first_bit(view->scale);
    }
    if (item->extra) {
        const Iroha_Format_Item *extra = &f->items[item->extra - 1];
        if (extra->role == IROHA_FMT_EXTEND) {
            unsigned table  = iroha_fmt_names(f->step, extra->source);
            unsigned extend = iroha_fmt_term(table, extra->view->value);
            if (extend != IROHA_FMT_UXTX) {
                iroha_fmt_separator(f);
                iroha_fmt_shift(f, item->extra - 1, count);
                return;
            }
        }
    }
    if (!op && !count) {
        return;
    }
    iroha_fmt_separator(f);
    if (!count && name == IROHA_FMT_ROR) {
        iroha_fmt_named(f, IROHA_FMT_RRX, 0);
        return;
    }
    if (!count) {
        count = f->ctx->bitness;
    }
    iroha_fmt_named(f, name, 0);
    iroha_fmt_space(f);
    iroha_fmt_punct(f, "#");
    iroha_fmt_digit(f, count, 10, IROHA_TOKEN_NUMBER);
}

static void iroha_fmt_memory(Iroha_Format_State *f, int agen) {
    const Iroha_Operand_View *view  = f->view;
    const Iroha_Format_Item  *item  = f->items + f->position;
    unsigned                  width = f->step->address_width;
    unsigned                  code  = IROHA_FMT_MEMORY;
    if (!width) {
        width = f->ctx->bitness;
    }
    if (agen && iroha_fmt_program_at(f, IROHA_FMT_AGEN)) {
        code = IROHA_FMT_AGEN;
    }
    f->base     = view->base;
    f->index    = view->index;
    f->scale    = view->scale;
    f->negative = 0;
    f->value    = view->value;
    f->segment  = 0;
    if (view->flags & IROHA_OPERAND_MIB) {
        f->scale = 1;
    }
    if (!agen && !f->step->fields.no_track) {
        if (f->step->fields.segment_reg) {
            f->segment = f->step->fields.segment_reg;
        }
        if (!item->view && f->dialect->segments) {
            f->segment = view->segment_reg;
        }
    }
    f->absolute = !f->base && !f->index;
    if (f->ctx->has_address && !f->index &&
        (iroha_fmt_pc(f->base) || (view->flags & IROHA_OPERAND_RELATIVE))) {
        if (f->ctx->arch == IROHA_BYTE_ARCH) {
            f->value = iroha_byte_target(iroha_fmt_origin(f), view);
        } else {
            f->value += iroha_fmt_origin(f);
        }
        f->base     = 0;
        f->absolute = 1;
    }
    if (f->absolute) {
        f->value = iroha_fmt_narrow(f->value, width);
    } else if (f->value >> 63) {
        f->negative = 1;
        f->value    = 0 - f->value;
    }
    if (f->arm && f->dialect->standard) {
        if (f->absolute) {
            iroha_fmt_address(f, f->value);
        } else if (f->index) {
            iroha_fmt_punct(f, "[");
            iroha_fmt_bound_register(f, f->base, item->base);
            iroha_fmt_separator(f);
            iroha_fmt_offset_register(f, f->index);
            iroha_fmt_punct(f, "]");
        } else {
            unsigned program = iroha_fmt_term(iroha_fmt_program_at(f, code), f->ctx->bitness);
            if (program) {
                iroha_fmt_run(f, program, IROHA_TOKEN_TEXT);
            } else {
                iroha_fmt_punct(f, "[");
                iroha_fmt_register(f, f->base);
                if (f->value) {
                    iroha_fmt_separator(f);
                    iroha_fmt_punct(f, "#");
                    iroha_fmt_displacement(f, 1);
                }
                iroha_fmt_punct(f, "]");
            }
        }
        if (item->writeback) {
            iroha_fmt_punct(f, "!");
        } else if (item->post) {
            iroha_fmt_separator(f);
            iroha_fmt_offset_register(f, f->items[item->post - 1].view->reg);
        }
    } else if (agen && f->alias && !f->value && f->base && !f->index) {
        iroha_fmt_register(f, f->base);
    } else if (iroha_fmt_program_at(f, code)) {
        iroha_fmt_render(f, code, IROHA_TOKEN_TEXT);
    } else {
        iroha_fmt_punct(f, "[");
        if (f->base) {
            iroha_fmt_register(f, f->base);
        }
        if (f->index) {
            if (f->base) {
                iroha_fmt_punct(f, "+");
            }
            iroha_fmt_register(f, f->index);
        }
        if (!f->negative && !f->absolute && f->value) {
            iroha_fmt_punct(f, "+");
        }
        iroha_fmt_displacement(f, 1);
        iroha_fmt_punct(f, "]");
    }
}

static void iroha_fmt_relative(Iroha_Format_State *f) {
    const Iroha_Operand_View *view  = f->view;
    uint64_t                  value = view->value;
    if (f->dialect->literal) {
        value = iroha_fmt_signed(value, view->encoded_bits);
    }
    if ((view->flags & IROHA_OPERAND_ABSOLUTE) || f->ctx->has_address) {
        if (!(view->flags & IROHA_OPERAND_ABSOLUTE)) {
            value += iroha_fmt_origin(f);
        }
        iroha_fmt_address(f, iroha_fmt_narrow(value, f->ctx->bitness));
        return;
    }
    if (f->dialect->literal) {
        value += f->step->instruction.size;
    }
    f->negative = (unsigned)(value >> 63);
    f->value    = value;
    if (f->negative) {
        f->value = 0 - value;
    }
    if (iroha_fmt_program_at(f, IROHA_FMT_RELATIVE)) {
        iroha_fmt_render(f, IROHA_FMT_RELATIVE, IROHA_TOKEN_ADDRESS);
    } else {
        iroha_fmt_number(f, f->value, f->negative);
    }
}

static void iroha_fmt_immediate(Iroha_Format_State *f) {
    const Iroha_Format_Item  *item = &f->items[f->position];
    const Iroha_Operand_View *view = f->view;
    if (item->role == IROHA_FMT_REGISTER_LIST) {
        iroha_fmt_punct(f, "{");
        int first = 1;
        for (unsigned i = 0; i < IROHA_COUNT(iroha_fmt_core); ++i) {
            if (view->value & (1u << i)) {
                if (!first) {
                    iroha_fmt_separator(f);
                }
                iroha_fmt_register(f, iroha_fmt_core[i]);
                first = 0;
            }
        }
        iroha_fmt_punct(f, "}");
        return;
    }
    if (f->dialect->standard) {
        if (item->role == IROHA_FMT_SHIFT || item->role == IROHA_FMT_EXTEND ||
            item->role == IROHA_FMT_LSL) {
            iroha_fmt_shift(f, f->position, 0);
            return;
        }
        unsigned table = iroha_fmt_names(f->step, item->source);
        unsigned name  = iroha_fmt_term(table, view->value);
        if (name) {
            iroha_fmt_named(f, name, item->role == IROHA_FMT_REGISTER_SET);
            return;
        }
    }
    f->value = iroha_fmt_written(item->id, f->value);
    if (view->flags & IROHA_OPERAND_SIGNED) {
        if (f->dialect->literal) {
            f->value = iroha_fmt_signed(f->value, view->encoded_bits);
        }
        if (f->value >> 63) {
            f->value    = 0 - f->value;
            f->negative = 1;
        }
    }
    unsigned program = iroha_fmt_program_at(f, IROHA_FMT_IMMEDIATE);
    if (f->arm && f->dialect->standard) {
        program = iroha_fmt_term(program, f->ctx->bitness);
        if (!program) {
            iroha_fmt_punct(f, "#");
        }
    }
    if (program) {
        iroha_fmt_run(f, program, IROHA_TOKEN_TEXT);
    } else {
        iroha_fmt_number(f, f->value, f->negative);
    }
}

static void iroha_fmt_register_group(Iroha_Format_State *f, unsigned reg) {
    if (f->arm && f->dialect->standard) {
        const Iroha_Instruction *inst = &f->step->instruction;
        unsigned row = iroha_word_operand((unsigned)IrohaBaseForm(inst), IrohaEncodingIndex(inst),
                                          f->position);
        if (iroha_wo_group(row)) {
            unsigned word  = f->step->fields.word;
            unsigned count = (unsigned)iroha_word_value(f->ctx, iroha_wo_group(row), word);
            unsigned file  = (unsigned)iroha_word_value(f->ctx, iroha_wo_file(row), word);
            unsigned delta = 1;
            if (iroha_wo_step(row)) {
                delta = (unsigned)iroha_word_value(f->ctx, iroha_wo_step(row), word);
            }
            unsigned first  = IrohaRegister(reg).number;
            unsigned banks  = iroha_fmt_program_at(f, IROHA_FMT_BRACES);
            unsigned bank   = iroha_role_bank[f->items[f->position].type];
            int      braces = !banks || iroha_fmt_term(banks, bank);
            if (braces) {
                iroha_fmt_punct(f, "{");
            }
            for (unsigned i = 0; i < count; ++i) {
                if (i) {
                    iroha_fmt_separator(f);
                }
                unsigned n = first + i * delta;
                if (iroha_wo_span[file]) {
                    n %= iroha_wo_span[file];
                }
                iroha_fmt_bound_register(f, iroha_wo_register(file, n), f->position + 1);
            }
            if (braces) {
                iroha_fmt_punct(f, "}");
            }
            return;
        }
    }
    const Iroha_Format_Item *item = f->items + f->position;
    int                      list = item->role == IROHA_FMT_TRANSFER && item->element;
    if (list) {
        iroha_fmt_punct(f, "{");
    }
    iroha_fmt_bound_register(f, reg, f->position + 1);
    if (list) {
        iroha_fmt_punct(f, "}");
    }
}

static void iroha_fmt_body(Iroha_Format_State *f) {
    const Iroha_Format_Item  *item = &f->items[f->position];
    const Iroha_Operand_View *view = f->view;
    unsigned                  kind = item->kind;
    if (kind == IROHA_FMT_KIND_REG) {
        unsigned reg = view->reg;
        if (!reg) {
            reg = iroha_binding_reg(item->binding);
        }
        if (f->dialect->key == IROHA_DIALECT_X86_INTEL && f->position == 1 &&
            iroha_role_bank[f->items[0].type] == IROHA_BANK_X86_SEG &&
            iroha_role_bank[item->type] == IROHA_BANK_X86_GPR) {
            reg = IrohaRegisterAlias(reg, iroha_fmt_width(f, f->items), 0);
        }
        if (iroha_fmt_vector_mask(iroha_role_class[item->type]) &&
            iroha_fmt_program_at(f, IROHA_FMT_MASK)) {
            Iroha_Format_Field vm = iroha_fmt_read(f->step, IROHA_FMT_ID_VM);
            if (vm.width && !vm.value) {
                f->reg = reg;
                iroha_fmt_render(f, IROHA_FMT_MASK, IROHA_TOKEN_REGISTER);
                return;
            }
        }
        if (!reg && view->value) {
            iroha_fmt_number(f, view->value, 0);
        } else {
            iroha_fmt_register_group(f, reg);
        }
    } else if (kind == IROHA_FMT_KIND_MEM || kind == IROHA_FMT_KIND_AGEN) {
        iroha_fmt_memory(f, kind == IROHA_FMT_KIND_AGEN);
    } else if (kind == IROHA_FMT_KIND_PTR) {
        iroha_fmt_render(f, IROHA_FMT_FAR, IROHA_TOKEN_TEXT);
    } else if (kind == IROHA_FMT_KIND_REL || (view->flags & IROHA_OPERAND_RELATIVE)) {
        iroha_fmt_relative(f);
    } else if (kind == IROHA_FMT_KIND_ABS || (view->flags & IROHA_OPERAND_ABSOLUTE)) {
        iroha_fmt_address(f, view->value);
    } else if (kind == IROHA_FMT_KIND_DFV && iroha_fmt_program_at(f, IROHA_FMT_DFV)) {
        iroha_fmt_render(f, IROHA_FMT_DFV, IROHA_TOKEN_DECORATOR);
    } else {
        iroha_fmt_immediate(f);
    }
}

static void iroha_fmt_print_operand(Iroha_Format_State *f, unsigned index, int whole) {
    const Iroha_Format_Item  *item = &f->items[index];
    const Iroha_Operand_View *view = item->view;
    Iroha_Operand_View        implicit;
    if (!view) {
        implicit = (Iroha_Operand_View){0};
        if (item->kind == IROHA_FMT_KIND_MEM) {
            unsigned          key   = iroha_fmt_implicit(iroha_fmt_attributes(item));
            Iroha_Format_Base base  = iroha_fmt_bases[key];
            unsigned          width = f->step->address_width;
            if (!width) {
                width = f->ctx->bitness;
            }
            implicit.segment_reg = base.segment;
            implicit.base        = (uint16_t)IrohaRegisterAlias(base.reg, width, 0);
            if (base.override && f->step->fields.segment_reg) {
                implicit.segment_reg = f->step->fields.segment_reg;
            }
        }
        view = &implicit;
    }
    f->view     = view;
    f->position = index;
    f->value    = view->value;
    if (item->kind == IROHA_FMT_KIND_MEM) {
        f->bits = iroha_fmt_width(f, item);
    }
    f->negative  = 0;
    f->mask      = view->mask;
    f->broadcast = view->broadcast;
    if (f->broadcast) {
        unsigned layout = iroha_fmt_get(iroha_fmt_attributes(item), IROHA_FMT_ID_LAYOUT);
        if (iroha_fmt_fixed_broadcast(layout)) {
            f->broadcast = 0;
        }
    }
    f->rounding = view->rounding;
    if (f->tags & IROHA_FMT_TAG_MVEX_IMM_ROUND) {
        f->rounding = 0;
    }
    int embedded = (f->rounding || view->sae) && iroha_fmt_program_at(f, IROHA_FMT_EMBEDDED);
    int before   = 0;
    if (embedded && whole) {
        unsigned banks = iroha_fmt_program_at(f, IROHA_FMT_EMBEDDED_AFTER);
        int      after = iroha_fmt_term(banks, iroha_role_bank[item->type]) != 0;
        before         = after == f->dialect->reverse;
        if (before) {
            iroha_fmt_render(f, IROHA_FMT_EMBEDDED, IROHA_TOKEN_DECORATOR);
            iroha_fmt_separator(f);
        }
    }
    int decorated = f->mask || f->broadcast || view->swizzle > 1;
    decorated |= view->conversion || view->eviction_hint;
    if ((f->tags & IROHA_FMT_TAG_INDIRECT_BRANCH) && iroha_fmt_program_at(f, IROHA_FMT_BRANCH_IP)) {
        iroha_fmt_render(f, IROHA_FMT_BRANCH_IP, IROHA_TOKEN_TEXT);
    } else if (decorated && iroha_fmt_program_at(f, IROHA_FMT_DECORATED)) {
        iroha_fmt_render(f, IROHA_FMT_DECORATED, IROHA_TOKEN_TEXT);
    } else {
        iroha_fmt_body(f);
    }
    if (embedded && !before) {
        iroha_fmt_separator(f);
        iroha_fmt_render(f, IROHA_FMT_EMBEDDED, IROHA_TOKEN_DECORATOR);
    }
    f->view = NULL;
}

static unsigned iroha_fmt_rules(Iroha_Format_State *f, unsigned run, uint64_t immediate, int whole) {
    unsigned fallback = 0;
    unsigned spelling = 0;
    unsigned assembly = 0;
    unsigned first    = run % IROHA_COUNT(iroha_syntax_value);
    unsigned count    = iroha_syntax_counts[run / IROHA_COUNT(iroha_syntax_value)];
    for (unsigned i = first; i < first + count; ++i) {
        unsigned shape = iroha_syntax_shape[i];
        unsigned kind  = iroha_syntax_kind[shape];
        if (kind == IROHA_SYNTAX_KIND_ALIAS) {
            if (!f->dialect->aliases || f->alias) {
                break;
            }
        } else if (kind != IROHA_SYNTAX_KIND_VARIANT) {
            break;
        }
        if (iroha_syntax_when[shape] && !iroha_fmt_when(f->ctx, f->step, shape, immediate)) {
            continue;
        }
        unsigned key   = iroha_syntax_key[shape];
        unsigned value = iroha_syntax_value[i];
        for (;;) {
            if (kind == IROHA_SYNTAX_KIND_ALIAS) {
                if (key == IROHA_FMT_ID_NAME) {
                    f->alias = value;
                    f->bound = iroha_fmt_guard_bound[shape];
                } else if (key == IROHA_FMT_ID_ASSEMBLY) {
                    assembly = value;
                }
            } else if (key == f->dialect->key && !spelling) {
                spelling = value;
            } else if (key == f->dialect->fallback && !fallback) {
                fallback = value;
            } else if (key == IROHA_FMT_ID_ASSEMBLY && !assembly) {
                assembly = value;
            } else if (key == IROHA_FMT_ID_PREFIX && !f->prefixes) {
                f->prefixes = value;
            } else if (key == IROHA_FMT_ID_MEM && !f->memory) {
                f->memory = value;
            } else if (key == IROHA_FMT_ID_OPERANDS && !f->ordered) {
                unsigned owner = iroha_syntax_key[shape];
                if (owner == f->dialect->key || owner == IROHA_FMT_ID_OPERANDS) {
                    f->ordered = value;
                }
            }
            if (!iroha_syntax_key2[shape] || key == iroha_syntax_key2[shape]) {
                break;
            }
            key   = iroha_syntax_key2[shape];
            value = iroha_syntax_value2[shape];
        }
    }
    if (!whole) {
        return 0;
    }
    if (!spelling) {
        spelling = fallback;
    }
    if (f->alias) {
        spelling = f->alias;
    }
    if (assembly) {
        f->assembly = iroha_fmt_term(iroha_fmt_program_at(f, IROHA_FMT_ASSEMBLY), assembly);
    }
    return spelling;
}

static int iroha_fmt_att_size(const Iroha_Format_State *f, unsigned *spelling) {
    const Iroha_Format_Item *dst = f->items;
    const Iroha_Format_Item *src = f->items + 1;
    if (f->step->count == 1 && dst->kind == IROHA_FMT_KIND_MEM) {
        if (f->tags & IROHA_FMT_TAG_BYTEOP) {
            return IrohaMetadata(&f->step->instruction).category == IROHA_ATOM_CONDITIONAL;
        }
        if (*spelling || iroha_fmt_width(f, dst) != 16) {
            return 0;
        }
        unsigned category = IrohaMetadata(&f->step->instruction).category;
        return category == IROHA_ATOM_SYSTEM || category == IROHA_ATOM_SYSTEM_REGISTER ||
               category == IROHA_ATOM_CONFIGURATION;
    }
    if (f->step->count != 2 || !dst->view || !src->view) {
        return 0;
    }
    int gpr   = iroha_role_bank[dst->type] == IROHA_BANK_X86_GPR;
    int store = dst->kind == IROHA_FMT_KIND_MEM && iroha_role_bank[src->type] == IROHA_BANK_X86_GPR;
    if ((!gpr && !store) || iroha_fmt_width(f, dst) != iroha_fmt_width(f, src)) {
        return 0;
    }
    unsigned category = IrohaMetadata(&f->step->instruction).category;
    if (gpr && category == IROHA_ATOM_CONVERT) {
        unsigned variant = iroha_fmt_variant(*spelling);
        *spelling        = 0;
        return variant != 0;
    }
    return !*spelling && (store || src->kind == IROHA_FMT_KIND_MEM) &&
           (category == IROHA_ATOM_SYSTEM || category == IROHA_ATOM_STORE);
}

static void iroha_fmt_mnemonic(Iroha_Format_State *f, unsigned form, unsigned spelling) {
    unsigned program = 0;
    if (f->dialect->key == IROHA_DIALECT_X86_ATT && iroha_fmt_att_size(f, &spelling)) {
        program = iroha_fmt_term(iroha_fmt_program_at(f, IROHA_FMT_SIZE), f->size);
    }
    if (spelling) {
        f->length = IrohaDetailName((Iroha_Detail)spelling, f->mnemonic, sizeof(f->mnemonic));
        unsigned suffix = iroha_fmt_variant(spelling);
        if (suffix) {
            f->length -= iroha_fmt_suffix_size[suffix];
            program    = iroha_fmt_suffix_program[suffix];
        }
    } else {
        Iroha_Text name = {
            .buffer   = f->mnemonic,
            .capacity = sizeof(f->mnemonic),
        };
        unsigned word = IROHA_RANK(mnemonic, form + 1) - 1;
        iroha_print_word(&name, word, (unsigned)f->dialect->standard << 5);
        f->length = name.size;
    }
    if (program) {
        Iroha_Text *saved = f->out;
        Iroha_Text  text  = {
            .buffer   = f->mnemonic,
            .capacity = sizeof(f->mnemonic),
            .size     = f->length,
        };
        f->out = &text;
        iroha_fmt_run(f, program, IROHA_TOKEN_MNEMONIC);
        f->out    = saved;
        f->length = text.size;
    }
}

static void iroha_fmt_attach(Iroha_Format_State *f, unsigned index) {
    Iroha_Format_Item *item = f->items + index;
    unsigned           next = index + 1;
    if (next >= f->count || !f->items[next].view) {
        return;
    }
    int by_register = item->role == IROHA_FMT_SHIFT && f->arm && f->ctx->bitness == 32 &&
                      f->items[next].kind == IROHA_FMT_KIND_REG && !(f->hidden & 1u << index);
    if (!by_register && f->items[next].kind != IROHA_FMT_KIND_IMM) {
        return;
    }
    item->extra = next + 1;
    f->hidden |= 1u << next;
    if (item->role == IROHA_FMT_SHIFT && !by_register && !item->view->value &&
        !f->items[next].view->value) {
        f->hidden |= 1u << index;
    }
}

static void iroha_fmt_memory_register(Iroha_Format_State *f, unsigned index) {
    Iroha_Format_Item *item = f->items + index;
    if (item->view && (iroha_role_flags[item->type] & IROHA_SCALABLE_OP)) {
        item->element = iroha_fmt_term(iroha_fmt_program_at(f, IROHA_FMT_ELEMENT), item->view->width);
    }
}

static void iroha_fmt_join_memory(Iroha_Format_State *f, unsigned index) {
    Iroha_Format_Item *item = f->items + index;
    Iroha_Detail       attr = iroha_fmt_attributes(item);
    unsigned           base =
        iroha_fmt_find(f, iroha_fmt_operand_key(iroha_fmt_get(attr, IROHA_FMT_ID_BASE)));
    unsigned reg =
        iroha_fmt_find(f, iroha_fmt_operand_key(iroha_fmt_get(attr, IROHA_FMT_ID_INDEX)));
    int      writeback = 0;
    unsigned variant   = iroha_variant(f->step->instruction.form);
    for (unsigned i = 0; i < index; ++i) {
        Iroha_Format_Item *data = f->items + i;
        if (data->role == IROHA_FMT_TRANSFER) {
            iroha_fmt_memory_register(f, i);
        } else if (data->role == IROHA_FMT_PREDICATE &&
                   (iroha_access_code(item->id, variant) & IROHA_READ)) {
            data->role = IROHA_FMT_ZERO_PREDICATE;
        }
    }
    if (base < f->count) {
        item->base = base + 1;
        iroha_fmt_memory_register(f, base);
        writeback = iroha_access_code(f->items[base].id, variant) & IROHA_WRITE;
        f->hidden |= 1u << base;
        if (writeback && (reg < f->count || iroha_fmt_get(attr, IROHA_FMT_ID_DISPLACEMENT))) {
            item->writeback = 1;
        }
    }
    for (unsigned i = index + 1; i < f->count; ++i) {
        if (f->items[i].role == IROHA_FMT_DIRECTION) {
            f->hidden |= 1u << i;
            if (writeback && reg == f->count && i + 1 < f->count && f->items[i + 1].view &&
                f->items[i + 1].kind == IROHA_FMT_KIND_REG) {
                reg        = i + 1;
                item->post = reg + 1;
            }
            break;
        }
    }
    if (reg < f->count) {
        item->index = reg + 1;
        iroha_fmt_memory_register(f, reg);
        f->hidden |= 1u << reg;
        for (unsigned i = reg + 1; i < f->count; ++i) {
            if (f->items[i].role == IROHA_FMT_SHIFT || f->items[i].role == IROHA_FMT_EXTEND) {
                item->extra = i + 1;
                f->hidden |= 1u << i;
                break;
            }
        }
    }
}

static void iroha_fmt_predication(Iroha_Format_State *f) {
    const Iroha_Format_Item *dst = f->items;
    if (!iroha_fmt_program_at(f, IROHA_FMT_MERGING) || !f->count || !dst->view) {
        return;
    }
    unsigned access = iroha_access_code(dst->id, iroha_variant(f->step->instruction.form));
    unsigned role   = IROHA_FMT_PREDICATE;
    if ((access & IROHA_WRITE) && (iroha_role_flags[dst->type] & IROHA_SCALABLE_OP)) {
        role = IROHA_FMT_ZERO_PREDICATE;
        if (access & IROHA_READ) {
            role = IROHA_FMT_MERGE_PREDICATE;
        }
    }
    for (unsigned i = 1; i < f->count; ++i) {
        Iroha_Format_Item *item = f->items + i;
        if (f->assembly && item->role == IROHA_FMT_ZERO_PREDICATE) {
            item->role = IROHA_FMT_PREDICATE;
        } else if (!f->assembly && item->role == IROHA_FMT_PREDICATE) {
            item->role = role;
        }
    }
}

static void iroha_fmt_prepare(Iroha_Format_State *f, unsigned form, int operand) {
    const Iroha_Instruction *inst      = &f->step->instruction;
    unsigned                 shape     = iroha_shape_offsets(form);
    unsigned                 header    = iroha_header(form);
    unsigned                 visible   = iroha_header_visible[header];
    unsigned                 position  = 0;
    unsigned                 run       = 0;
    unsigned                 arranged  = 0;
    uint64_t                 immediate = 0;
    if (f->step->count != iroha_popcount32(visible)) {
        f->error = IROHA_ERROR_OPERAND;
        return;
    }

    f->count     = iroha_header_operands[header];
    f->immediate = f->count;
    f->dfv       = f->count;
    f->arm       = iroha_fmt_table(f->ctx->arch, IROHA_FMT_CONDITIONS);
    f->size      = f->step->width;
    if (!f->size) {
        f->size = f->ctx->bitness;
    }
    unsigned widths = iroha_fmt_program_at(f, IROHA_FMT_WIDTH);
    if (f->dialect->standard) {
        run     = IROHA_RANK(syntax_ends, form);
        f->tags = iroha_syntax_tags(run);
        if (f->tags & IROHA_FMT_TAG_BYTEOP) {
            f->size = 8;
            widths  = 0;
        } else if (f->tags & IROHA_FMT_TAG_FAR_XFER) {
            widths = 0;
        }
        arranged = iroha_fmt_program_at(f, IROHA_FMT_ARRANGED);
    }
    for (unsigned i = 0; i < f->count; ++i) {
        Iroha_Format_Item *item = f->items + i;
        unsigned           id   = iroha_shape_id(shape, i);
        unsigned           type = iroha_shape_role(id);
        item->id                = id;
        item->type              = type;
        item->kind              = iroha_role_kind[type];
        item->binding           = iroha_shape_binding(id);
        if (!(visible & (1u << i))) {
            continue;
        }
        if (position == (unsigned)operand) {
            f->position = i;
        }
        item->view   = &f->step->operands[position++];
        item->source = iroha_binding_source(item->binding);
        item->role   = iroha_fmt_source(item->source);
        if (item->kind == IROHA_FMT_KIND_IMM && f->immediate == f->count) {
            f->immediate = i;
            immediate    = item->view->value;
        }
        if (item->kind == IROHA_FMT_KIND_DFV) {
            f->dfv = i;
            f->hidden |= 1u << i;
        }
        if (item->role == IROHA_FMT_PREDICATE && iroha_fmt_program_at(f, IROHA_FMT_AAA)) {
            f->hidden |= 1u << i;
        }
        if (f->dialect->standard) {
            if (item->role == IROHA_FMT_LANE_INDEX && i && f->items[i - 1].view &&
                iroha_fmt_term(arranged, iroha_role_bank[f->items[i - 1].type])) {
                iroha_fmt_attach(f, i - 1);
            }
            if (!f->dialect->reverse && iroha_fmt_implicit_vector(id)) {
                f->hidden |= 1u << i;
            }
            if (iroha_fmt_vector_mask(iroha_role_class[type]) &&
                !iroha_access_code(id, iroha_variant(inst->form))) {
                f->hidden |= 1u << i;
            }
        }
        if (widths) {
            unsigned bank = iroha_role_bank[type];
            if ((bank || item->kind == IROHA_FMT_KIND_MEM) && iroha_fmt_term(widths, bank)) {
                unsigned width = iroha_fmt_width(f, item);
                if (iroha_fmt_term(iroha_fmt_program_at(f, IROHA_FMT_SIZE), width)) {
                    f->size = width;
                }
                widths = 0;
            }
        }
    }
    unsigned spelling = 0;
    if (f->dialect->standard) {
        spelling = iroha_fmt_rules(f, iroha_syntax_runs(run), immediate, operand < 0);
    }
    if (operand < 0) {
        iroha_fmt_mnemonic(f, form, spelling);
    }
    if (f->length >= sizeof(f->mnemonic)) {
        f->error = IROHA_ERROR_CAPACITY;
        return;
    }
    if (!f->dialect->standard || f->dialect->literal) {
        return;
    }
    if (f->arm && f->ctx->bitness == 32) {
        Iroha_Format_Field cond = iroha_fmt_read(f->step, IROHA_FMT_ID_COND);
        if (cond.width) {
            f->condition = iroha_fmt_term(f->arm, cond.value);
        } else if (f->ctx->thumb && f->ctx->itstate) {
            f->condition = iroha_fmt_term(f->arm, f->ctx->itstate >> 4);
        }
    }
    for (unsigned i = 0; i < f->count; ++i) {
        Iroha_Format_Item *item = f->items + i;
        if (!item->view) {
            continue;
        }
        if (f->bound && iroha_fmt_member(f->bound - 1, item->source)) {
            f->hidden |= 1u << i;
        }
        if (arranged && iroha_fmt_term(arranged, iroha_role_bank[item->type])) {
            const Iroha_Operand_View *view  = item->view;
            unsigned                  flags = iroha_role_flags[item->type];
            int scalable = (IrohaRegister(view->reg).flags & IROHA_REG_SCALABLE) != 0;
            int      shaped = !scalable || (flags & IROHA_VECTOR_OP);
            unsigned width  = view->width;
            if (flags & IROHA_PREDICATE_OP) {
                shaped = width <= 8;
                width *= 8;
            }
            if (shaped) {
                item->element = iroha_fmt_term(iroha_fmt_program_at(f, IROHA_FMT_ELEMENT), width);
            }
            if (!scalable && (!item->extra ||
                              view->lanes * view->width < IrohaRegisterWidth(view->reg))) {
                item->lanes = view->lanes;
            }
        }
        if (item->role == IROHA_FMT_SHIFT || item->role == IROHA_FMT_EXTEND) {
            iroha_fmt_attach(f, i);
        } else if (item->role == IROHA_FMT_LSL && !item->view->value) {
            f->hidden |= 1u << i;
        } else if (item->role == IROHA_FMT_CONDITION && i + 1 < f->count &&
                   f->items[i + 1].kind == IROHA_FMT_KIND_REL) {
            unsigned names = iroha_fmt_names(f->step, item->source);
            f->condition   = iroha_fmt_term(names, item->view->value);
            f->hidden |= 1u << i;
        }
        if (f->arm && (item->kind == IROHA_FMT_KIND_MEM || item->kind == IROHA_FMT_KIND_AGEN)) {
            iroha_fmt_join_memory(f, i);
        }
    }
    iroha_fmt_predication(f);
}

static void iroha_fmt_instruction(Iroha_Format_State *f) {
    if (f->assembly) {
        iroha_fmt_run(f, f->assembly, IROHA_TOKEN_TEXT);
        return;
    }
    iroha_fmt_render(f, IROHA_FMT_MNEMONIC, IROHA_TOKEN_TEXT);
    if (f->condition) {
        if (f->ctx->bitness == 64) {
            iroha_fmt_punct(f, ".");
        }
        iroha_fmt_run(f, f->condition, IROHA_TOKEN_MNEMONIC);
    }
    unsigned count = f->count;
    if (f->ordered) {
        count = IrohaDetail((Iroha_Detail)f->ordered).count;
    }
    int first = 1;
    for (unsigned i = 0; i < count; ++i) {
        unsigned index = i;
        if (f->dialect->reverse) {
            index = count - i - 1;
        }
        if (f->ordered) {
            Iroha_Detail name = IrohaItem((Iroha_Detail)f->ordered, index).value;
            index             = iroha_fmt_find(f, iroha_fmt_operand_key(name));
            if (index == f->count) {
                f->error = IROHA_ERROR_OPERAND;
                return;
            }
        } else if (!f->items[index].view) {
            continue;
        }
        if (f->hidden & (1u << index)) {
            continue;
        }
        if (first) {
            iroha_fmt_space(f);
            first = 0;
        } else {
            iroha_fmt_separator(f);
        }
        iroha_fmt_print_operand(f, index, 1);
    }
}

static Iroha_Error iroha_fmt_builtin(const Iroha_Context *ctx, const Iroha_Step *step, int operand,
                                     unsigned form, Iroha_Text *out) {
    Iroha_Format_State state = {
        .ctx  = ctx,
        .step = step,
        .out  = out,
    };
    for (unsigned i = 0; i < IROHA_COUNT(iroha_fmt_dialects); ++i) {
        const Iroha_Format_Dialect *dialect = &iroha_fmt_dialects[i];
        if (dialect->arch == ctx->arch && (!ctx->dialect || dialect->key == ctx->dialect)) {
            state.dialect  = dialect;
            state.programs = i * (IROHA_FMT_PREFIXES + 1);
            break;
        }
    }
    if (!state.dialect) {
        return IROHA_ERROR_NO_FORMATTER;
    }
    iroha_fmt_prepare(&state, form, operand);
    if (state.error) {
        return state.error;
    }
    if (operand < 0) {
        iroha_fmt_instruction(&state);
    } else {
        iroha_fmt_print_operand(&state, state.position, 0);
    }
    return state.error;
}

static Iroha_Error iroha_format(const Iroha_Context *ctx, const Iroha_Step *step, int operand,
                                Iroha_Text *out) {
    if (!out || (out->capacity && !out->buffer)) {
        return IROHA_ERROR_INVALID;
    }
    Iroha_Error error = iroha_check_step(ctx, step);
    if (error) {
        return error;
    }
    unsigned          form = IrohaBaseForm(&step->instruction);
    const Iroha_Arch *arch = &iroha_arches[ctx->arch];
    if (!iroha_in_range(form, arch->start, arch->count)) {
        return IROHA_ERROR_INVALID;
    }
    if (ctx->format && step->count != iroha_popcount32(iroha_header_visible[iroha_header(form)])) {
        return IROHA_ERROR_OPERAND;
    }
    out->size = 0;
    if (ctx->format) {
        error = ctx->format(ctx, step, operand, out);
    } else {
        error = iroha_fmt_builtin(ctx, step, operand, form, out);
    }
    iroha_end_text(out);
    if (error) {
        return error;
    }
    if (out->buffer && out->size >= out->capacity) {
        return IROHA_ERROR_CAPACITY;
    }
    return IROHA_ERROR_NONE;
}

Iroha_Error IrohaFormat(const Iroha_Context *ctx, const Iroha_Step *step, Iroha_Text *out) {
    return iroha_format(ctx, step, -1, out);
}

Iroha_Error IrohaFormatOperand(const Iroha_Context *ctx, const Iroha_Step *step, unsigned index,
                               Iroha_Text *out) {
    if (!step || index >= step->count) {
        return IROHA_ERROR_OPERAND;
    }
    return iroha_format(ctx, step, (int)index, out);
}
