// Iroha instruction database
// The generator compiled me from the Iroha Instruction Database!
// Please don't edit me directly!  >//w//<
// Copyright (c) 2026 pushfq, anakatt, and contributors
// Database tables adapted for C by the Iroha generator.
// SPDX-License-Identifier: CC-BY-4.0
// https://creativecommons.org/licenses/by/4.0/

static inline unsigned iroha_syntax_runs(unsigned i) {
    unsigned page  = i / 32u;
    unsigned lane  = i % 32u;
    unsigned entry = iroha_syntax_runs_pages[page];
    unsigned width = entry & 31u;
    unsigned bit   = (entry >> 20) * 32u + lane * width;
    unsigned base  = ((entry >> 5) & 32767u) + (lane - 32u) * 1u;
    return base + iroha_bits_at(iroha_syntax_runs_packed, bit, width);
}

typedef struct Iroha_Format_Field {
    unsigned value;
    unsigned width;
} Iroha_Format_Field;

static Iroha_Format_Field iroha_fmt_read(const Iroha_Step *step, unsigned field) {
    const Iroha_Instruction *inst = &step->instruction;
    Iroha_Encoding_Info encoding  = IrohaEncoding(inst, IrohaEncodingIndex(inst));
    Iroha_Format_Field  result    = {0};
    for (unsigned i = 0; i < encoding.slices; ++i) {
        Iroha_Field_Slice slice = IrohaSlice(&encoding, i);
        if (slice.field == field) {
            uint32_t mask = UINT32_MAX >> (32 - slice.width);
            unsigned end  = (unsigned)slice.width + slice.shift;
            result.value |= ((step->fields.word >> slice.low) & mask) << slice.shift;
            if (end > result.width) {
                result.width = end;
            }
        }
    }
    return result;
}

static unsigned iroha_fmt_field(const Iroha_Step *step, unsigned field) {
    return iroha_fmt_read(step, field).value;
}

static unsigned iroha_fmt_lut(unsigned base, unsigned index) {
    unsigned block = iroha_fmt_lut_blocks[base + index / 256];
    unsigned page  = iroha_fmt_lut_pages[block * 16 + index / 16 % 16];
    return (iroha_fmt_lut_bits[page] >> (index % 16)) & 1u;
}

static int iroha_fmt_truth(unsigned word, unsigned table) {
    unsigned index = (word >> iroha_fmt_truth_low[table]) & iroha_fmt_truth_mask[table];
    return iroha_fmt_lut(iroha_fmt_truth_base[table], index);
}

static int iroha_fmt_equal(unsigned word, unsigned pair) {
    unsigned left  = word >> iroha_fmt_pair_left[pair];
    unsigned right = word >> iroha_fmt_pair_right[pair];
    return ((left ^ right) & iroha_fmt_pair_mask[pair]) == 0;
}

static int iroha_fmt_member(unsigned set, unsigned value) {
    unsigned word = value / 32;
    unsigned slot = iroha_fmt_set_base[set];
    unsigned size = iroha_fmt_set_size[set];
    if (size > 1) {
        slot += word % size;
    }
    unsigned mask = iroha_fmt_words[iroha_fmt_set_masks[slot]];
    return iroha_fmt_set_keys[slot] == word && ((mask >> (value % 32)) & 1u);
}

static int iroha_fmt_contains(unsigned word, unsigned test) {
    unsigned input = iroha_fmt_member_input[test];
    unsigned value = (word >> iroha_fmt_input_low[input]) & iroha_fmt_input_mask[input];
    value |= iroha_fmt_input_prefix[input];
    return iroha_fmt_member(iroha_fmt_member_set[test], value) != iroha_fmt_member_negated[test];
}

static int iroha_fmt_matches(unsigned word, unsigned match) {
    unsigned mask  = iroha_fmt_words[iroha_fmt_match_mask[match]];
    unsigned value = iroha_fmt_words[iroha_fmt_match_value[match]];
    return (word & mask) == value;
}

static int iroha_fmt_when(const Iroha_Context *ctx, const Iroha_Step *step,
                          unsigned shape, uint64_t immediate) {
    unsigned word = step->fields.word;
    if (!iroha_fmt_matches(word, iroha_fmt_guard_match[shape])) {
        return 0;
    }
    unsigned rule      = iroha_fmt_guard_rule[shape];
    unsigned choice    = iroha_fmt_rule_choice[rule];
    unsigned parameter = iroha_fmt_rule_parameter[rule];
    (void)immediate;
    (void)parameter;
    if (choice) {
        unsigned first = iroha_fmt_choice_first[choice];
        unsigned end   = iroha_fmt_choice_end[choice];
        unsigned key   = 0;
        for (unsigned i = first; i < end; ++i) {
            unsigned bits = iroha_fmt_check_bitness[i];
            unsigned pass = (!bits || bits == ctx->bitness) &&
                            iroha_fmt_matches(word, iroha_fmt_check_match[i]);
            key |= pass << (i - first);
        }
        if (!(iroha_fmt_choice_accept[choice] & (1u << key))) {
            return 0;
        }
    }
    switch (iroha_fmt_rule_test[rule]) {
    case 1: return (step->width != 32u);
    case 2: return step->width == parameter;
    case 3: return ctx->bitness == parameter;
    case 4: return step->address_width == parameter;
    case 5: return immediate == parameter;
    case 6: return step->fields.osz == parameter;
    case 7: return step->fields.evex_b == parameter;
    case 8: return iroha_fmt_equal(word, parameter);
    case 9: return iroha_fmt_truth(word, parameter);
    case 10: return (((step->fields.word >> 10) & 63u) < ((step->fields.word >> 16) & 63u));
    case 11: return (((step->fields.word >> 10) & 63u) >= ((step->fields.word >> 16) & 63u));
    case 12: return (((step->fields.word >> 16) & 63u) == (((step->fields.word >> 10) & 63u) + 1u));
    case 13: return iroha_fmt_field(step, iroha_fmt_read_id[parameter]) == iroha_fmt_read_value[parameter];
    case 14: return iroha_fmt_contains(word, parameter);
    case 15: return ((iroha_fmt_field(step, 4859) >> 1) & 3u) == parameter;
    case 16: return ((((step->fields.word >> 12) & 15u) >> 1) & 1u) == parameter;
    case 17: return iroha_fmt_lut(0, ((step->fields.word >> 5) & 8191u)) == parameter;
    case 18: return iroha_fmt_equal(word, parameter) && iroha_fmt_equal(word, parameter + 1);
    case 19: return ((((step->fields.word >> 4) & 15u) >> 0) & 1u) == parameter;
    case 20: return ((((step->fields.word >> 4) & 15u) >> 0) & 3u) == parameter;
    case 21: return iroha_fmt_field(step, 5413) == parameter;
    }
    return 1;
}

#define IROHA_SPELLING_DIGITS 90u
#define IROHA_SPELLING_LIMIT 47790u

static inline unsigned iroha_spelling_prefix(unsigned i) {
    return iroha_packed(iroha_spelling_prefix_data, i, 11u);
}

static inline unsigned iroha_spelling_abi_values(unsigned i) {
    unsigned page  = i / 8u;
    unsigned lane  = i % 8u;
    unsigned entry = iroha_spelling_abi_values_pages[page];
    unsigned width = entry & 15u;
    unsigned bit   = (entry >> 15) * 8u + lane * width;
    unsigned base  = ((entry >> 4) & 2047u) + (lane - 8u) * 1u;
    return base + iroha_bits_at(iroha_spelling_abi_values_packed, bit, width);
}

static inline unsigned iroha_spelling_abi(unsigned i) {
    if (!IROHA_HAS(spelling_abi, i)) {
        return 0u;
    }
    return iroha_spelling_abi_values(IROHA_RANK(spelling_abi, i));
}

typedef enum Iroha_Fmt {
    IROHA_FMT_NONE              = 0,
    IROHA_FMT_MNEMONIC          = 1,
    IROHA_FMT_INVALID           = 2,
    IROHA_FMT_REGISTER          = 3,
    IROHA_FMT_X87               = 4,
    IROHA_FMT_LITERAL           = 5,
    IROHA_FMT_NEGATIVE          = 6,
    IROHA_FMT_IMMEDIATE         = 7,
    IROHA_FMT_RELATIVE          = 8,
    IROHA_FMT_FAR               = 9,
    IROHA_FMT_MEMORY            = 10,
    IROHA_FMT_AGEN              = 11,
    IROHA_FMT_ADDRESS           = 12,
    IROHA_FMT_BRANCH_IP         = 13,
    IROHA_FMT_AAA               = 14,
    IROHA_FMT_ZEROING           = 15,
    IROHA_FMT_MERGING           = 16,
    IROHA_FMT_DFV               = 17,
    IROHA_FMT_BROADCAST         = 18,
    IROHA_FMT_EMBEDDED          = 19,
    IROHA_FMT_SAE               = 20,
    IROHA_FMT_DECORATED         = 21,
    IROHA_FMT_MASK              = 22,
    IROHA_FMT_ASSEMBLY          = 23,
    IROHA_FMT_SIZE              = 24,
    IROHA_FMT_MEMORY_SIZE       = 25,
    IROHA_FMT_SCALE             = 26,
    IROHA_FMT_WIDTH             = 27,
    IROHA_FMT_EMBEDDED_AFTER    = 28,
    IROHA_FMT_ARRANGED          = 29,
    IROHA_FMT_BRACES            = 30,
    IROHA_FMT_VECTOR            = 31,
    IROHA_FMT_ELEMENT           = 32,
    IROHA_FMT_PREFIXES          = 33,
    IROHA_FMT_INSTRUCTION       = 34,
    IROHA_FMT_NAME              = 35,
    IROHA_FMT_ABI               = 36,
    IROHA_FMT_N                 = 37,
    IROHA_FMT_HEX               = 38,
    IROHA_FMT_DECIMAL           = 39,
    IROHA_FMT_SIGN              = 40,
    IROHA_FMT_MAGNITUDE         = 41,
    IROHA_FMT_SELECTOR          = 42,
    IROHA_FMT_OFFSET            = 43,
    IROHA_FMT_SEGMENT           = 44,
    IROHA_FMT_BASE              = 45,
    IROHA_FMT_INDEX             = 46,
    IROHA_FMT_DISP              = 47,
    IROHA_FMT_BITS              = 48,
    IROHA_FMT_COUNT             = 49,
    IROHA_FMT_LANES             = 50,
    IROHA_FMT_LANE              = 51,
    IROHA_FMT_DEFAULT_FLAGS     = 52,
    IROHA_FMT_ROUNDING          = 53,
    IROHA_FMT_OPERAND           = 54,
    IROHA_FMT_DECORATIONS       = 55,
    IROHA_FMT_CONDITIONS        = 56,
    IROHA_FMT_ADD_SIGN          = 57,
    IROHA_FMT_REG0              = 58,
    IROHA_FMT_REG1              = 59,
    IROHA_FMT_REG2              = 60,
    IROHA_FMT_REG3              = 61,
    IROHA_FMT_REG4              = 62,
    IROHA_FMT_REG5              = 63,
    IROHA_FMT_IMM0              = 64,
    IROHA_FMT_IMM1              = 65,
    IROHA_FMT_IMM2              = 66,
    IROHA_FMT_IMM3              = 67,
    IROHA_FMT_IMM4              = 68,
    IROHA_FMT_IMM5              = 69,
    IROHA_FMT_MEM0_DISPLACEMENT = 70,
    IROHA_FMT_LETTERS           = 71,
    IROHA_FMT_VECTORS           = 72,
    IROHA_FMT_PREDICATES_SSE    = 73,
    IROHA_FMT_PREDICATES_AVX    = 74,
    IROHA_FMT_PREDICATES_INT    = 75,
    IROHA_FMT_PREDICATES_XOP    = 76,
    IROHA_FMT_ORDERING          = 77,
    IROHA_FMT_SEGMENT_FIELDS    = 78,
    IROHA_FMT_MOP               = 79,
    IROHA_FMT_MOP_C             = 80,
    IROHA_FMT_REPEATS           = 81,
    IROHA_FMT_COMPONENTS        = 82,
    IROHA_FMT_SWIZZLE           = 83,
    IROHA_FMT_CONVERSION        = 84,
    IROHA_FMT_LIMIT             = 85,
} Iroha_Fmt;

enum {
    IROHA_FMT_ID_NAME         = 5408,
    IROHA_FMT_ID_ASSEMBLY     = 1615,
    IROHA_FMT_ID_OPERANDS     = 1302,
    IROHA_FMT_ID_MEM          = 1304,
    IROHA_FMT_ID_PREFIX       = 1306,
    IROHA_FMT_ID_LOCK         = 1119,
    IROHA_FMT_ID_NO_FLAGS     = 1120,
    IROHA_FMT_ID_REPEATS      = 1060,
    IROHA_FMT_ID_NOTRACK      = 1122,
    IROHA_FMT_ID_BASE         = 1365,
    IROHA_FMT_ID_INDEX        = 3280,
    IROHA_FMT_ID_DISPLACEMENT = 1297,
    IROHA_FMT_ID_COND         = 4279,
    IROHA_FMT_ID_ADD          = 1610,
    IROHA_FMT_ID_VM           = 4312,
    IROHA_FMT_ID_LAYOUT       = 4331,
    IROHA_FMT_ID_DASH         = 1053,
    IROHA_FMT_KIND_REG        = 2,
    IROHA_FMT_KIND_IMM        = 6,
    IROHA_FMT_KIND_MEM        = 3,
    IROHA_FMT_KIND_AGEN       = 8,
    IROHA_FMT_KIND_REL        = 1,
    IROHA_FMT_KIND_ABS        = 4,
    IROHA_FMT_KIND_DFV        = 7,
    IROHA_FMT_KIND_PTR        = 5,
};

static unsigned iroha_fmt_operand_key(unsigned id) {
    switch (id) {
    case 3155: return 98;
    case 1823: return 99;
    case 3154: return 123;
    case 4366: return 138;
    case 1824: return 141;
    case 1851: return 995;
    case 1852: return 100;
    case 4413: return 170;
    case 4414: return 2195;
    case 1861: return 97;
    case 1862: return 116;
    case 4623: return 131;
    case 4627: return 139;
    case 4761: return 130;
    }
    return 0;
}

static unsigned iroha_fmt_selector(unsigned arch, unsigned code, const Iroha_Step *step) {
    (void)step;
    switch (arch * IROHA_FMT_LIMIT + code) {
    case 247: return ((iroha_fmt_field(step, 5331)) | (iroha_fmt_field(step, 5330) << 1));
    case 248: return (iroha_fmt_field(step, 5040) + 1u);
    case 249: return iroha_fmt_field(step, 5218);
    case 250: return ((1u) | (iroha_fmt_field(step, 5223) << 1));
    }
    return 0;
}

unsigned iroha_fmt_hle(unsigned tags, unsigned rep) {
    (void)tags;
    switch (rep) {
    case 3:
        if (tags & IROHA_FMT_TAG_HLE_ACQ_ABLE) {
            return 1115;
        }
        break;
    case 2:
        if (tags & IROHA_FMT_TAG_HLE_REL_ABLE) {
            return 1117;
        }
        break;
    }
    return 0;
}

static int iroha_fmt_fixed_broadcast(unsigned layout) {
    switch (layout) {
    case 4506:
    case 4503:
    case 4508:
    case 4510:
    case 4492:
    case 4496:
    case 4498:
    case 4501:
        return 1;
    }
    return 0;
}

static inline unsigned iroha_fmt_variant_program_values(unsigned i) {
    unsigned page  = i / 32u;
    unsigned lane  = i % 32u;
    unsigned entry = iroha_fmt_variant_program_values_pages[page];
    unsigned width = entry & 7u;
    unsigned bit   = (entry >> 9) * 32u + lane * width;
    unsigned base  = ((entry >> 3) & 63u);
    return base + iroha_bits_at(iroha_fmt_variant_program_values_packed, bit, width);
}

static inline unsigned iroha_fmt_variant_program(unsigned i) {
    if (!IROHA_HAS(fmt_variant_program, i)) {
        return 0u;
    }
    return iroha_fmt_variant_program_values(IROHA_RANK(fmt_variant_program, i));
}

static unsigned iroha_fmt_variant(unsigned id) {
    unsigned index = id - 1632u;
    if (index >= 2577u) {
        return 0;
    }
    return iroha_fmt_variant_program(index);
}

enum {
    IROHA_FMT_PLAIN           = 0,
    IROHA_FMT_PREDICATE       = 1,
    IROHA_FMT_CONDITION       = 2,
    IROHA_FMT_SHIFT           = 3,
    IROHA_FMT_EXTEND          = 4,
    IROHA_FMT_LSL             = 5,
    IROHA_FMT_REGISTER_LIST   = 6,
    IROHA_FMT_DIRECTION       = 7,
    IROHA_FMT_REGISTER_SET    = 8,
    IROHA_FMT_TRANSFER        = 9,
    IROHA_FMT_ZERO_PREDICATE  = 10,
    IROHA_FMT_MERGE_PREDICATE = 11,
    IROHA_FMT_LANE_INDEX      = 12,
};

static inline uint64_t iroha_fmt_written(unsigned id, uint64_t value) {
    switch (id) {
    case 4783:
        return (value >> 12) & iroha_low_mask(20);
    case 4841:
        return (value >> 12) & iroha_low_mask(20);
    default:
        return value;
    }
}

static inline unsigned iroha_fmt_source(unsigned i) {
    return iroha_packed(iroha_fmt_source_data, i, 4u);
}

static inline unsigned iroha_fmt_source_names_values(unsigned i) {
    unsigned page  = i / 8u;
    unsigned lane  = i % 8u;
    unsigned entry = iroha_fmt_source_names_values_pages[page];
    unsigned width = entry & 7u;
    unsigned bit   = (entry >> 10) * 8u + lane * width;
    unsigned base  = ((entry >> 3) & 127u) + (lane - 8u) * 1u;
    return base + iroha_bits_at(iroha_fmt_source_names_values_packed, bit, width);
}

static inline unsigned iroha_fmt_source_names(unsigned i) {
    if (!IROHA_HAS(fmt_source_names, i)) {
        return 0u;
    }
    return iroha_fmt_source_names_values(IROHA_RANK(fmt_source_names, i));
}

static unsigned iroha_fmt_names(const Iroha_Step *step, unsigned source) {
    (void)step;
    if (source == 224u) {
        if (((iroha_fmt_field(step, 5191) == 1u) && (iroha_fmt_field(step, 5189) == 0u))) {
            return 46;
        }
        if (((iroha_fmt_field(step, 5191) == 3u) && (iroha_fmt_field(step, 5189) == 3u))) {
            return 47;
        }
    }
    return iroha_fmt_source_names(source);
}

static int iroha_fmt_vector_mask(unsigned reg_class) {
    (void)reg_class;
    return reg_class == 59;
}

static int iroha_fmt_pc(unsigned id) {
    switch (id) {
    case 762:
    case 1130:
    case 1131:
    case 1132:
    case 1180:
    case 13619:
        return 1;
    }
    return 0;
}

static int iroha_fmt_x87(unsigned id) {
    switch (id) {
    case 308:
    case 309:
    case 310:
    case 311:
    case 312:
    case 313:
    case 314:
    case 315:
        return 1;
    }
    return 0;
}

static int iroha_fmt_implicit_vector(unsigned id) {
    switch (id) {
    case 183:
    case 184:
    case 2255:
    case 2257:
    case 2258:
    case 2260:
    case 2261:
    case 2262:
        return 1;
    }
    return 0;
}

static unsigned iroha_fmt_implicit(unsigned attributes) {
    switch (attributes) {
    case 34273: return 1;
    case 33775: return 2;
    case 34274: return 1;
    case 34288: return 2;
    case 34275: return 1;
    case 34289: return 2;
    case 34276: return 1;
    case 34290: return 2;
    case 34277: return 1;
    case 34278: return 1;
    case 34279: return 1;
    case 34280: return 1;
    case 34291: return 2;
    case 34292: return 2;
    case 34293: return 2;
    case 34294: return 2;
    }
    return 0;
}

static unsigned iroha_fmt_table(unsigned arch, unsigned code) {
    unsigned stride = IROHA_FMT_LIMIT - IROHA_FMT_DEFAULT_FLAGS;
    return iroha_fmt_tables[arch * stride + code - IROHA_FMT_DEFAULT_FLAGS];
}

static unsigned iroha_fmt_term(unsigned table, uint64_t value) {
    if (!table || table >= IROHA_COUNT(iroha_fmt_term_base)) {
        return 0;
    }
    unsigned base = iroha_fmt_term_base[table];
    unsigned size = iroha_fmt_term_size[table];
    uint64_t slot = value - iroha_fmt_term_low[table];
    if (base < IROHA_COUNT(iroha_fmt_term_keys) && size) {
        slot = (unsigned)slot % size;
        if (iroha_fmt_term_keys[base + slot] != value) {
            return 0;
        }
    }
    if (slot >= size) {
        return 0;
    }
    return iroha_fmt_values[base + slot];
}

#define IROHA_WORD_END_2 590u
#define IROHA_WORD_END_3 1292u
#define IROHA_WORD_LITERALS 128u

static inline unsigned iroha_word_start(unsigned i) {
    unsigned page  = i / 32u;
    unsigned lane  = i % 32u;
    unsigned entry = iroha_word_start_pages[page];
    unsigned width = entry & 7u;
    unsigned bit   = (entry >> 18) * 32u + lane * width;
    unsigned base  = ((entry >> 3) & 32767u) + (lane - 32u) * 2u;
    return base + iroha_bits_at(iroha_word_start_packed, bit, width);
}

static inline unsigned iroha_word_token(unsigned i) {
    return iroha_packed(iroha_word_token_data, i, 12u);
}

static inline unsigned iroha_word_rule(unsigned i) {
    return iroha_packed(iroha_word_rule_data, i, 24u);
}

static const Iroha_Format_Item *iroha_fmt_input(Iroha_Format_State *f, unsigned code);

static void iroha_fmt_run(Iroha_Format_State *f, unsigned program, Iroha_Token kind);

static void iroha_fmt_register(Iroha_Format_State *f, unsigned reg);

static void iroha_fmt_digit(Iroha_Format_State *f, uint64_t value, unsigned radix,
                            Iroha_Token kind);

static unsigned iroha_fmt_width(const Iroha_Format_State *f, const Iroha_Format_Item *item);

static uint64_t iroha_fmt_signed(uint64_t value, unsigned bits);

static void iroha_fmt_number(Iroha_Format_State *f, uint64_t value, int negative);

static void iroha_fmt_projection(Iroha_Format_State *f, unsigned code) {
    switch (code - IROHA_FMT_LIMIT) {
    case 0: {
        const Iroha_Format_Item *imm0 = iroha_fmt_input(f, IROHA_FMT_IMM0);
        if (f->error) {
            return;
        }
        unsigned table = iroha_fmt_names(f->step, imm0->source);
        unsigned name  = iroha_fmt_term(table, imm0->view->value ^ 1u);
        iroha_fmt_run(f, name, IROHA_TOKEN_DECORATOR);
        return;
    }
    case 1: {
        const Iroha_Format_Item *reg1 = iroha_fmt_input(f, IROHA_FMT_REG1);
        if (f->error) {
            return;
        }
        iroha_fmt_register(f, IrohaRegisterAlias(reg1->view->reg, 32, 0));
        return;
    }
    case 2: {
        const Iroha_Format_Item *reg0 = iroha_fmt_input(f, IROHA_FMT_REG0);
        const Iroha_Format_Item *imm0 = iroha_fmt_input(f, IROHA_FMT_IMM0);
        if (f->error) {
            return;
        }
        iroha_fmt_digit(f, (iroha_fmt_width(f, reg0) - imm0->view->value), 10, IROHA_TOKEN_NUMBER);
        return;
    }
    case 3: {
        const Iroha_Format_Item *imm1 = iroha_fmt_input(f, IROHA_FMT_IMM1);
        if (f->error) {
            return;
        }
        iroha_fmt_digit(f, (imm1->view->value + UINT64_C(1)), 10, IROHA_TOKEN_NUMBER);
        return;
    }
    case 4: {
        const Iroha_Format_Item *imm1 = iroha_fmt_input(f, IROHA_FMT_IMM1);
        const Iroha_Format_Item *imm0 = iroha_fmt_input(f, IROHA_FMT_IMM0);
        if (f->error) {
            return;
        }
        iroha_fmt_digit(f, ((imm1->view->value - imm0->view->value) + UINT64_C(1)), 10, IROHA_TOKEN_NUMBER);
        return;
    }
    case 5: {
        const Iroha_Format_Item *reg0 = iroha_fmt_input(f, IROHA_FMT_REG0);
        const Iroha_Format_Item *imm0 = iroha_fmt_input(f, IROHA_FMT_IMM0);
        const Iroha_Format_Item *imm1 = iroha_fmt_input(f, IROHA_FMT_IMM1);
        if (f->error) {
            return;
        }
        uint64_t value = iroha_fmt_signed((imm0->view->value << (imm1->view->value & 63)), iroha_fmt_width(f, reg0));
        if (value >> 63) {
            iroha_fmt_number(f, 0 - value, 1);
        } else {
            iroha_fmt_number(f, value, 0);
        }
        return;
    }
    case 6: {
        const Iroha_Format_Item *reg0 = iroha_fmt_input(f, IROHA_FMT_REG0);
        const Iroha_Format_Item *imm0 = iroha_fmt_input(f, IROHA_FMT_IMM0);
        const Iroha_Format_Item *imm1 = iroha_fmt_input(f, IROHA_FMT_IMM1);
        if (f->error) {
            return;
        }
        uint64_t value = iroha_fmt_signed(~(imm0->view->value << (imm1->view->value & 63)), iroha_fmt_width(f, reg0));
        if (value >> 63) {
            iroha_fmt_number(f, 0 - value, 1);
        } else {
            iroha_fmt_number(f, value, 0);
        }
        return;
    }
    case 7: {
        const Iroha_Format_Item *imm0 = iroha_fmt_input(f, IROHA_FMT_IMM0);
        if (f->error) {
            return;
        }
        iroha_fmt_digit(f, (imm0->view->value << (UINT64_C(3) & 63)), 10, IROHA_TOKEN_NUMBER);
        return;
    }
    case 8: {
        const Iroha_Format_Item *imm1 = iroha_fmt_input(f, IROHA_FMT_IMM1);
        if (f->error) {
            return;
        }
        iroha_fmt_digit(f, (imm1->view->value << (UINT64_C(3) & 63)), 10, IROHA_TOKEN_NUMBER);
        return;
    }
    case 9: {
        const Iroha_Format_Item *reg0 = iroha_fmt_input(f, IROHA_FMT_REG0);
        const Iroha_Format_Item *imm0 = iroha_fmt_input(f, IROHA_FMT_IMM0);
        if (f->error) {
            return;
        }
        uint64_t value = iroha_fmt_signed(imm0->view->value, iroha_fmt_width(f, reg0));
        if (value >> 63) {
            iroha_fmt_number(f, 0 - value, 1);
        } else {
            iroha_fmt_number(f, value, 0);
        }
        return;
    }
    }
    f->error = IROHA_ERROR_OPERAND;
}
