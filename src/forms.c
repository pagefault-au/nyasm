// Iroha instruction database
// The generator compiled me from the Iroha Instruction Database!
// Please don't edit me directly!  >//w//<
// Copyright (c) 2026 pushfq, anakatt, and contributors
// Database tables adapted for C by the Iroha generator.
// SPDX-License-Identifier: CC-BY-4.0
// https://creativecommons.org/licenses/by/4.0/

#include "internal.h"

static inline unsigned iroha_guard_key(const Iroha_Fields *fields) {
    uint32_t key = (fields->mod == 3);
    key |= (fields->reg & 7u) << 1;
    key |= (fields->rm & 7u) << 4;
    key |= (fields->pp & 3u) << 7;
    key |= (fields->vl & 3u) << 9;
    key |= (fields->nd & 1u) << 11;
    key |= (fields->nf & 1u) << 12;
    key |= (fields->rep & 7u) << 13;
    key |= (fields->w & 1u) << 16;
    key |= (fields->evex_b & 1u) << 17;
    return key;
}

#define IROHA_WIDE_FIELDS 14u

static int iroha_byte_field(const Iroha_Fields *fields, Iroha_Symbol symbol, uint64_t *value) {
    unsigned slot = (unsigned)symbol % IROHA_COUNT(iroha_field_slots);
    unsigned id   = iroha_field_slots[slot] - 1u;
    if (id >= IROHA_COUNT(iroha_field_symbols) || iroha_field_symbols[id] != (unsigned)symbol) {
        return 0;
    }
    const unsigned char *field = (const unsigned char *)fields + iroha_access_offsets[id];
    if (id < IROHA_WIDE_FIELDS) {
        *value = *(const uint32_t *)field;
    } else {
        *value = *field;
    }
    return 1;
}

static unsigned iroha_access_variant(unsigned tests, const Iroha_Fields *fields) {
    if (!tests) {
        return 0;
    }
    unsigned first = iroha_access_starts[tests];
    unsigned end   = iroha_access_starts[tests + 1];
    unsigned key   = 0;
    for (unsigned i = first; i < end; ++i) {
        size_t   offset = iroha_access_offsets[iroha_access_field[i]];
        uint32_t field  = *(const uint32_t *)((const unsigned char *)fields + offset);
        unsigned value  = iroha_access_value[i];
        unsigned order  = (field >= value) + (field > value);
        unsigned match  = (iroha_access_accept[i] >> order) & 1u;
        key |= match << (i - first);
    }
    return iroha_access_variants[iroha_access_bases[tests] + key];
}

static inline unsigned iroha_first_form_delta(unsigned i) {
    unsigned page  = i / 16u;
    unsigned lane  = i % 16u;
    unsigned entry = iroha_first_form_delta_pages[page];
    unsigned width = entry & 15u;
    unsigned bit   = (entry >> 18) * 16u + lane * width;
    unsigned base  = ((entry >> 4) & 16383u) + (lane - 16u) * 1u;
    return base + iroha_bits_at(iroha_first_form_delta_packed, bit, width);
}

static inline unsigned iroha_first_form(unsigned i) {
    return i + iroha_first_form_delta(IROHA_RANK(first_form_delta, i));
}

unsigned IrohaEncodingIndex(const Iroha_Instruction *inst) {
    if (!inst) {
        return 0;
    }
    return iroha_form_encoding(inst->form).encoding;
}

int IrohaBaseForm(const Iroha_Instruction *inst) {
    if (!inst) {
        return IROHA_IFORM_INVALID;
    }
    unsigned form = iroha_base_form(inst->form);
    if (form >= IROHA_IFORM_COUNT) {
        return IROHA_IFORM_INVALID;
    }
    return (int)form;
}

int IrohaSelectForm(int form, unsigned encoding, const Iroha_Fields *fields) {
    if ((unsigned)form >= IROHA_IFORM_COUNT || !fields) {
        return IROHA_IFORM_INVALID;
    }
    unsigned id = (unsigned)form;
    if (encoding) {
        unsigned first = iroha_op_first(form);
        if (encoding >= iroha_op_first(form + 1) - first) {
            return IROHA_IFORM_INVALID;
        }
        id = IROHA_IFORM_COUNT + first - form + encoding - 1;
    }
    if (!IROHA_HAS(conditional, id)) {
        return (int)id;
    }
    unsigned mask = iroha_access_variant(iroha_header_tests[iroha_header(form)], fields);
    if (!mask) {
        return (int)id;
    }

    return (int)(IROHA_ACTIVE_START + IROHA_RANK(conditional, id) * 7 + mask - 1);
}

static inline unsigned iroha_shape_visibility(unsigned id) {
    return (iroha_role_flags[iroha_shape_role(id)] >> 2) & 3u;
}

static Iroha_Type iroha_operand_type(unsigned id, unsigned width, const Iroha_Step *step) {
    if (id == UINT32_MAX) {
        return (Iroha_Type){0};
    }
    unsigned   format = iroha_shape_format(id);
    unsigned   tag    = iroha_type_tag(format, step);
    Iroha_Type type   = {iroha_width_kind[tag], iroha_width_element[tag], iroha_width_lanes[tag]};
    if (!type.width) {
        type.width = iroha_format_stride[format];
    }
    if (!type.width && type.lanes == 1) {
        type.width = iroha_operand_bits(id, width);
        if (!type.width && type.kind == IROHA_TYPE_ADDRESS) {
            type.width = width;
        }
    }
    if (!type.width && type.lanes > 1 && iroha_width_variants[tag]) {
        type.width = iroha_operand_bits(id, width) / type.lanes;
    }
    return type;
}

Iroha_Type IrohaOperandType(const Iroha_Instruction *inst, unsigned index, unsigned width) {
    return iroha_operand_type(iroha_operand_id(inst, index), width, NULL);
}

Iroha_Type IrohaDecodedType(const Iroha_Step *step, unsigned index) {
    if (!step) {
        return (Iroha_Type){0};
    }
    unsigned id = iroha_operand_id(&step->instruction, index);
    if (id == UINT32_MAX) {
        return (Iroha_Type){0};
    }
    unsigned flags = iroha_role_flags[iroha_shape_role(id)];
    unsigned width = step->width;
    if (flags & IROHA_STACK_OP) {
        width = step->stack_width;
    } else if (flags & IROHA_ADDRESS_OP) {
        width = step->address_width;
    }
    Iroha_Type type = iroha_operand_type(id, width, step);
    if (!step->operands) {
        return type;
    }

    unsigned mask    = iroha_header_visible[iroha_header(IrohaBaseForm(&step->instruction))];
    unsigned visible = iroha_popcount32(mask & ((1u << index) - 1));
    unsigned slot    = visible;
    unsigned count   = step->count;
    if (!(mask & (1u << index))) {
        slot  = step->count + index - visible;
        count = step->total_count;
    }
    if (slot >= count) {
        return type;
    }
    const Iroha_Operand_View *view = step->operands + slot;
    if (!type.width || view->broadcast) {
        type.width = view->width;
    }
    if (!type.lanes || view->broadcast) {
        type.lanes = view->lanes;
    }
    return type;
}

Iroha_Operand_Info IrohaOperand(const Iroha_Instruction *inst, unsigned index, unsigned width) {
    unsigned id = iroha_operand_id(inst, index);
    if (id == UINT32_MAX) {
        return (Iroha_Operand_Info){0};
    }
    unsigned role    = iroha_shape_role(id);
    unsigned binding = iroha_shape_binding(id);
    unsigned format  = iroha_shape_format(id);
    unsigned bits    = iroha_operand_bits(id, width);
    unsigned reg     = iroha_operand_register(id, binding, bits);
    return (Iroha_Operand_Info){
        bits,                          iroha_format_stride[format],
        reg,                           iroha_role_class[role],
        iroha_role_bank[role],         iroha_binding_source(binding),
        iroha_role_count[role],        iroha_role_kind[role],
        iroha_shape_visibility(id),    iroha_access_code(id, iroha_variant(inst->form)),
        iroha_format_detail[format],   iroha_binding_name(binding),
        iroha_binding_slot(binding)};
}

Iroha_Memory_Info IrohaOperandMemory(const Iroha_Step *step, unsigned index) {
    if (!step) {
        return (Iroha_Memory_Info){0};
    }
    unsigned id = iroha_operand_id(&step->instruction, index);
    if (id == UINT32_MAX) {
        return (Iroha_Memory_Info){0};
    }
    unsigned profile = iroha_format_memory(iroha_shape_format(id));
    if (!profile) {
        return (Iroha_Memory_Info){0};
    }
    unsigned bytes = iroha_memory_atomic_bytes[profile];
    if (iroha_memory_whole[profile]) {
        bytes = iroha_operand_bits(id, step->width) / 8;
    }
    unsigned key = (step->fields.word >> iroha_memory_shift[profile]) & iroha_memory_mask[profile];
    unsigned order = iroha_memory_orders[iroha_memory_start[profile] + key];
    return (Iroha_Memory_Info){(Iroha_Memory_Order)order, bytes, iroha_memory_alignment[profile],
                               iroha_memory_exclusive[profile], iroha_memory_misalignable[profile],
                               iroha_memory_nontemporal[profile]};
}

Iroha_Access_Map IrohaAccess(const Iroha_Instruction *inst) {
    Iroha_Access_Map map  = {0};
    unsigned         form = IrohaBaseForm(inst);
    if (form >= IROHA_IFORM_COUNT) {
        return map;
    }

    unsigned header   = iroha_header(form);
    unsigned shape    = iroha_shape_offsets(form);
    unsigned variant  = iroha_variant(inst->form);
    map.count         = iroha_header_operands[header];
    map.visible       = iroha_header_visible[header];
    map.visible_count = iroha_popcount32(map.visible);
    for (unsigned i = 0; i < map.count; ++i) {
        unsigned id   = iroha_shape_id(shape, i);
        unsigned code = iroha_access_code(id, variant);
        map.read |= (code & 1) << i;
        map.write |= ((code >> 1) & 1) << i;
        map.conditional_read |= ((code >> 2) & 1) << i;
        map.conditional_write |= ((code >> 3) & 1) << i;
    }
    return map;
}

static inline unsigned iroha_op_desc_guard(unsigned i) {
    unsigned page  = i / 32u;
    unsigned lane  = i % 32u;
    unsigned entry = iroha_op_desc_guard_pages[page];
    unsigned width = entry & 15u;
    unsigned bit   = (entry >> 20) * 32u + lane * width;
    unsigned base  = ((entry >> 4) & 65535u);
    return base + iroha_bits_at(iroha_op_desc_guard_packed, bit, width);
}

static inline unsigned iroha_op_shape_layout_values(unsigned i) {
    unsigned page  = i / 32u;
    unsigned lane  = i % 32u;
    unsigned entry = iroha_op_shape_layout_values_pages[page];
    unsigned width = entry & 15u;
    unsigned bit   = (entry >> 14) * 32u + lane * width;
    unsigned base  = ((entry >> 4) & 1023u) + (lane - 32u) * 1u;
    return base + iroha_bits_at(iroha_op_shape_layout_values_packed, bit, width);
}

static inline unsigned iroha_op_shape_layout(unsigned i) {
    if (!IROHA_HAS(op_shape_layout, i)) {
        return 0u;
    }
    return iroha_op_shape_layout_values(IROHA_RANK(op_shape_layout, i));
}

static inline unsigned iroha_op_slices(unsigned i) {
    unsigned page  = i / 64u;
    unsigned lane  = i % 64u;
    unsigned entry = iroha_op_slices_pages[page];
    unsigned width = entry & 15u;
    unsigned bit   = (entry >> 14) * 64u + lane * width;
    unsigned base  = ((entry >> 4) & 1023u);
    return base + iroha_bits_at(iroha_op_slices_packed, bit, width);
}

Iroha_Encoding_Info IrohaEncoding(const Iroha_Instruction *inst, unsigned index) {
    unsigned form = IrohaBaseForm(inst);
    if (form >= IROHA_IFORM_COUNT) {
        return (Iroha_Encoding_Info){0};
    }
    unsigned first = iroha_op_first(form);
    if (index >= iroha_op_first(form + 1) - first) {
        return (Iroha_Encoding_Info){0};
    }

    unsigned id = first + index;
    unsigned desc;
    uint32_t match;
    if (!iroha_in_range(id, IROHA_BYTE_FIRST, IROHA_BYTE_COUNT)) {
        unsigned word = iroha_word_slot(id);
        desc          = iroha_op_word_id(IROHA_RANK(op_word_id, word));
        match         = iroha_word_pattern(word);
    } else {
        unsigned pos = id - IROHA_BYTE_FIRST;
        desc         = iroha_op_byte_id(pos);
        match        = iroha_op_byte(IROHA_RANK(op_byte, pos));
    }

    unsigned shape     = iroha_op_desc_shape(desc);
    unsigned flags     = iroha_op_shape_flags(shape);
    uint64_t preferred = iroha_op_preferred[iroha_op_shape_preferred(shape)];
    unsigned layout    = iroha_op_shape_layout(shape);
    unsigned start     = iroha_op_layout[layout];
    return (Iroha_Encoding_Info){iroha_op_masks[iroha_op_shape_mask(shape)],
                                 match,
                                 (uint32_t)(preferred >> 32),
                                 (uint32_t)preferred,
                                 iroha_op_desc_guard(desc),
                                 iroha_op_shape_attributes(shape),
                                 start,
                                 iroha_op_layout[layout + 1] - start,
                                 flags >> 3,
                                 flags & 7u};
}

Iroha_Field_Slice IrohaSlice(const Iroha_Encoding_Info *encoding, unsigned index) {
    unsigned count = iroha_op_layout[IROHA_COUNT(iroha_op_layout) - 1];
    if (!encoding || index >= encoding->slices || index >= count ||
        encoding->first_slice >= count - index) {
        return (Iroha_Field_Slice){0};
    }
    unsigned id   = iroha_op_slices(encoding->first_slice + index);
    unsigned bits = iroha_op_slice_bits[id];
    return (Iroha_Field_Slice){iroha_op_slice_field[id], bits & 31u, (bits >> 5) & 63u,
                               (bits >> 11) + 1, iroha_op_slice_symbol[id]};
}

int IrohaReadField(const Iroha_Step *step, Iroha_Symbol symbol, uint64_t *value) {
    if (!step || !value || !symbol || (unsigned)symbol >= IROHA_SYMBOL_COUNT) {
        return 0;
    }

    if (symbol == IROHA_SYM_VLEN && step->fields.vlen) {
        *value = step->fields.vlen;
        return 1;
    }

    const Iroha_Instruction *inst     = &step->instruction;
    Iroha_Encoding_Info      encoding = IrohaEncoding(inst, IrohaEncodingIndex(inst));
    if (encoding.flags & IROHA_ENCODING_OPCODE) {
        return iroha_byte_field(&step->fields, symbol, value);
    }

    uint64_t result = 0;
    int      found  = 0;
    for (unsigned i = 0; i < encoding.slices; ++i) {
        Iroha_Field_Slice part = IrohaSlice(&encoding, i);
        if (part.symbol == symbol) {
            uint64_t bits = step->fields.word >> part.low;
            result |= (bits & iroha_low_mask(part.width)) << part.shift;
            found = 1;
        }
    }

    if (found) {
        *value = result;
    }
    return found;
}

static inline Iroha_Candidate_List iroha_project(uint32_t entry, uint32_t key) {
    return iroha_candidates(iroha_cask_leaf(entry, key));
}

Iroha_Candidate_List IrohaWordCandidates(Iroha_Space space, uint32_t word) {
    if ((unsigned)space >= IROHA_SPACE_COUNT) {
        return (Iroha_Candidate_List){0};
    }
    return iroha_candidates(iroha_word_leaf(space, word));
}

Iroha_Candidate_List IrohaCandidates(Iroha_Space space, unsigned selector, unsigned opcode,
                                     const Iroha_Fields *fields) {
    if (!fields || (unsigned)space >= IROHA_SPACE_COUNT || selector >= IROHA_OP_STRIDE ||
        opcode > 255) {
        return (Iroha_Candidate_List){0};
    }
    unsigned page = iroha_op_pages[space * IROHA_OP_STRIDE + selector];
    if (!page) {
        return (Iroha_Candidate_List){0};
    }
    unsigned slot = (page - 1) * 256 + opcode;
    if (!IROHA_HAS(op_bucket, slot)) {
        return (Iroha_Candidate_List){0};
    }
    uint32_t entry = iroha_op_slots[IROHA_RANK(op_bucket, slot)];
    uint32_t key   = fields->word;
    if ((entry >> 30) == 3u) {
        key = iroha_guard_key(fields);
    }
    return iroha_project(entry, key);
}

Iroha_Opcode_Candidate IrohaCandidate(Iroha_Candidate_List list, unsigned index) {
    const Iroha_Opcode_Candidate invalid = {IROHA_IFORM_INVALID, 0};
    if (index >= list.count) {
        return invalid;
    }
    if (!list.direct && list.first + index >= IROHA_CANDIDATE_COUNT) {
        return invalid;
    }
    unsigned id;
    if (iroha_in_range(list.first + index, IROHA_WORD_REFERENCE_START,
                       IROHA_CANDIDATE_COUNT - IROHA_WORD_REFERENCE_START)) {
        id = iroha_word_candidate_id(list, index);
    } else {
        id = iroha_candidate_id(list, index);
    }
    if (id >= IROHA_ACTIVE_START) {
        return invalid;
    }
    return iroha_candidate(id);
}

static inline unsigned iroha_attributes(unsigned i) {
    unsigned page  = i / 32u;
    unsigned lane  = i % 32u;
    unsigned entry = iroha_attributes_pages[page];
    unsigned width = entry & 15u;
    unsigned bit   = (entry >> 20) * 32u + lane * width;
    unsigned base  = ((entry >> 4) & 65535u);
    return base + iroha_bits_at(iroha_attributes_packed, bit, width);
}

static inline unsigned iroha_feature_info(unsigned i) {
    unsigned page  = i / 128u;
    unsigned lane  = i % 128u;
    unsigned entry = iroha_feature_info_pages[page];
    unsigned width = entry & 7u;
    unsigned bit   = (entry >> 3) * 128u + lane * width;
    unsigned base  = ((entry >> 3) & 0u);
    return base + iroha_bits_at(iroha_feature_info_packed, bit, width);
}

static inline unsigned iroha_chip_vendor(unsigned i) {
    unsigned page  = i / 8u;
    unsigned lane  = i % 8u;
    unsigned entry = iroha_chip_vendor_pages[page];
    unsigned width = entry & 15u;
    unsigned bit   = (entry >> 18) * 8u + lane * width;
    unsigned base  = ((entry >> 4) & 16383u);
    return base + iroha_bits_at(iroha_chip_vendor_packed, bit, width);
}

#define IROHA_ATOM_LIMIT 10647u
#define IROHA_TEST_COUNT 4297u

static inline unsigned iroha_test_shape(unsigned i) {
    return iroha_test_shape_data[i];
}

static inline unsigned iroha_test_x_extra(unsigned i) {
    return iroha_packed(iroha_test_x_extra_data, i, 15u);
}

static inline unsigned iroha_test_y_extra(unsigned i) {
    return iroha_test_y_extra_data[i];
}

static inline unsigned iroha_detail_keys(unsigned i) {
    unsigned page  = i / 32u;
    unsigned lane  = i % 32u;
    unsigned entry = iroha_detail_keys_pages[page];
    unsigned width = entry & 15u;
    unsigned bit   = (entry >> 18) * 32u + lane * width;
    unsigned base  = ((entry >> 4) & 16383u) + (lane - 32u) * 1u;
    return base + iroha_bits_at(iroha_detail_keys_packed, bit, width);
}

static inline unsigned iroha_detail_keys_start(unsigned i) {
    unsigned page  = i / 16u;
    unsigned lane  = i % 16u;
    unsigned entry = iroha_detail_keys_start_pages[page];
    unsigned width = entry & 15u;
    unsigned bit   = (entry >> 17) * 16u + lane * width;
    unsigned base  = ((entry >> 4) & 8191u) + (lane - 16u) * 4u;
    return base + iroha_bits_at(iroha_detail_keys_start_packed, bit, width);
}

#define IROHA_LIST_COUNT 25056u

static inline unsigned iroha_page_group(unsigned i) {
    unsigned page  = i / 64u;
    unsigned lane  = i % 64u;
    unsigned entry = iroha_page_group_pages[page];
    unsigned width = entry & 15u;
    unsigned bit   = (entry >> 9) * 64u + lane * width;
    unsigned base  = ((entry >> 4) & 31u);
    return base + iroha_bits_at(iroha_page_group_packed, bit, width);
}

static inline unsigned iroha_page_row(unsigned i) {
    unsigned page  = i / 32u;
    unsigned lane  = i % 32u;
    unsigned entry = iroha_page_row_pages[page];
    unsigned width = entry & 15u;
    unsigned bit   = (entry >> 4) * 32u + lane * width;
    unsigned base  = ((entry >> 4) & 0u);
    return base + iroha_bits_at(iroha_page_row_packed, bit, width);
}

static inline unsigned iroha_group_schema(unsigned i) {
    unsigned page  = i / 16u;
    unsigned lane  = i % 16u;
    unsigned entry = iroha_group_schema_pages[page];
    unsigned width = entry & 15u;
    unsigned bit   = (entry >> 14) * 16u + lane * width;
    unsigned base  = ((entry >> 4) & 1023u) + (lane - 16u) * 1u;
    return base + iroha_bits_at(iroha_group_schema_packed, bit, width);
}

static inline unsigned iroha_group_width(unsigned i) {
    unsigned page  = i / 16u;
    unsigned lane  = i % 16u;
    unsigned entry = iroha_group_width_pages[page];
    unsigned width = entry & 15u;
    unsigned bit   = (entry >> 7) * 16u + lane * width;
    unsigned base  = ((entry >> 4) & 7u);
    return base + iroha_bits_at(iroha_group_width_packed, bit, width);
}

static inline unsigned iroha_group_rows(unsigned i) {
    unsigned page  = i / 16u;
    unsigned lane  = i % 16u;
    unsigned entry = iroha_group_rows_pages[page];
    unsigned width = entry & 15u;
    unsigned bit   = (entry >> 6) * 16u + lane * width;
    unsigned base  = ((entry >> 4) & 3u);
    return base + iroha_bits_at(iroha_group_rows_packed, bit, width);
}

static inline unsigned iroha_group_first(unsigned i) {
    unsigned page  = i / 16u;
    unsigned lane  = i % 16u;
    unsigned entry = iroha_group_first_pages[page];
    unsigned width = entry & 7u;
    unsigned bit   = (entry >> 15) * 16u + lane * width;
    unsigned base  = ((entry >> 3) & 4095u) + (lane - 16u) * 2u;
    return base + iroha_bits_at(iroha_group_first_packed, bit, width);
}

static inline unsigned iroha_record_runs_rank(unsigned i) {
    return iroha_packed(iroha_record_runs_rank_data, i, 19u);
}

Iroha_Detail IrohaAttributes(const Iroha_Instruction *inst) {
    unsigned form = IrohaBaseForm(inst);
    if (form >= IROHA_IFORM_COUNT) {
        return 0;
    }
    return iroha_attributes(IROHA_RANK(attributes, form));
}

Iroha_Feature_Info IrohaFeature(Iroha_Feature feature) {
    if ((unsigned)feature >= IROHA_FEATURE_COUNT) {
        feature = IROHA_FEATURE_NONE;
    }
    unsigned row = iroha_feature_info((unsigned)feature);
    return (Iroha_Feature_Info){iroha_feature_row_vendor[row], iroha_feature_row_withdrawn[row],
                                (Iroha_Chip)iroha_feature_row_since[row]};
}

Iroha_Detail IrohaChipVendor(Iroha_Chip chip) {
    return (unsigned)chip < IROHA_CHIP_COUNT ? (Iroha_Detail)iroha_chip_vendor((unsigned)chip) : 0;
}

Iroha_Detail IrohaPipeline(unsigned arch, Iroha_Table table) {
    if (arch >= IROHA_ARCH_COUNT || (unsigned)table >= IROHA_TABLE_COUNT) {
        return 0;
    }
    return iroha_detail_roots[arch * IROHA_TABLE_COUNT + table];
}

static unsigned iroha_detail_row(unsigned n) {
    return iroha_page_row(n >> 4) * 16u + (n & 15u);
}

static Iroha_Detail iroha_detail_value(unsigned group, unsigned row, unsigned index) {
    unsigned first  = iroha_group_first(group);
    unsigned column = first >> 1;
    if (first & 1) {
        row = row * iroha_group_width(group) + index;
    } else {
        column += index;
    }
    unsigned layout = iroha_column_layout[column];
    unsigned width  = layout & 31;
    unsigned value  = iroha_column_base[column];
    if (width) {
        unsigned start = layout >> 12;
        unsigned high  = (layout >> 6) & 31;
        unsigned bit   = start + row * width;
        if (layout & 2048) {
            unsigned pos  = start + (row >> 5);
            unsigned mask = iroha_record_runs_bits[pos] & ((1u << (row & 31)) - 1);
            bit = iroha_record_runs_rank(pos) + iroha_popcount32(mask) * width;
        }
        unsigned code = iroha_bits_at(iroha_record_bits, bit, width);
        if (high) {
            unsigned low = 16 - high;
            value = iroha_record_values[value + (code >> low)] | (code & ((1u << low) - 1));
        } else {
            value += code;
        }
    }
    return (Iroha_Detail)(value + row * ((layout >> 5) & 1));
}

Iroha_Metadata IrohaMetadata(const Iroha_Instruction *inst) {
    Iroha_Detail attributes = IrohaAttributes(inst);
    if (!attributes) {
        return (Iroha_Metadata){0};
    }
    unsigned       n      = attributes - IROHA_LIST_START;
    unsigned       group  = iroha_page_group(n >> 4);
    unsigned       row    = iroha_detail_row(n);
    unsigned       schema = iroha_group_schema(group);
    Iroha_Metadata meta   = {0};
    meta.category         = iroha_detail_value(group, row, 0);
    meta.extension        = iroha_detail_value(group, row, 1);
    meta.tags             = iroha_detail_value(group, row, 2);
    unsigned width = iroha_group_width(group);
    unsigned first = iroha_detail_keys_start(schema - 1);
    unsigned field = 3;
    if (field < width && iroha_detail_keys(first + field) == IROHA_ATOM_GROUP) {
        meta.group = iroha_detail_value(group, row, field++);
    }
    if (field < width && iroha_detail_keys(first + field) == IROHA_ATOM_EVENTS) {
        meta.events = iroha_detail_value(group, row, field);
    }
    return meta;
}

Iroha_Detail_Info IrohaDetail(Iroha_Detail id) {
    Iroha_Detail_Info info = {0};
    unsigned          n    = id;
    if (n < IROHA_NUMBER_START) {
        info.kind = (Iroha_Detail_Kind)n;
        if (n >= 2) {
            info.kind = IROHA_BOOLEAN;
        }
        info.number = n == 3;
    } else if (n - IROHA_NUMBER_START < IROHA_COUNT(iroha_detail_numbers)) {
        info.kind   = IROHA_NUMBER;
        info.number = iroha_detail_numbers[n - IROHA_NUMBER_START];
    } else if (n >= IROHA_WORD_START && n < IROHA_ATOM_LIMIT) {
        info.kind = IROHA_WORD_VALUE;
    } else if (n - IROHA_TEST_START < IROHA_TEST_COUNT) {
        n -= IROHA_TEST_START;
        unsigned shape = iroha_test_shape(n);
        unsigned flags = iroha_test_relative[shape];
        info.kind      = IROHA_TEST;
        info.op        = iroha_test_op[shape];
        info.z         = iroha_test_z[shape];
        info.x         = (Iroha_Detail)(iroha_test_x[shape] + n * (flags & 1));
        info.y         = (Iroha_Detail)(iroha_test_y[shape] + n * (flags >> 1));
        if (IROHA_HAS(test_x_extra, n)) {
            info.x = iroha_test_x_extra(IROHA_RANK(test_x_extra, n));
        }
        if (IROHA_HAS(test_y_extra, n)) {
            info.y = iroha_test_y_extra(IROHA_RANK(test_y_extra, n));
        }
    } else if (n - IROHA_LIST_START < IROHA_LIST_COUNT) {
        n -= IROHA_LIST_START;
        unsigned group = iroha_page_group(n >> 4);
        if (iroha_detail_row(n) < iroha_group_rows(group)) {
            info.kind = IROHA_LIST;
            if (iroha_group_schema(group)) {
                info.kind = IROHA_RECORD;
            }
            info.count = iroha_group_width(group);
        }
    }
    return info;
}

Iroha_Pair IrohaItem(Iroha_Detail id, unsigned index) {
    Iroha_Pair pair = {0};
    unsigned   n    = (unsigned)id - IROHA_LIST_START;
    if (n >= IROHA_LIST_COUNT) {
        return pair;
    }
    unsigned group = iroha_page_group(n >> 4);
    unsigned row   = iroha_detail_row(n);
    if (row < iroha_group_rows(group) && index < iroha_group_width(group)) {
        unsigned schema = iroha_group_schema(group);
        if (schema) {
            pair.key = iroha_detail_keys(iroha_detail_keys_start(schema - 1) + index);
        }
        pair.value = iroha_detail_value(group, row, index);
    }
    return pair;
}

const uint8_t *IrohaBytes(const Iroha_Instruction *inst) {
    if (!inst || !inst->size) {
        return NULL;
    }
    if (inst->size <= sizeof(inst->bytes)) {
        return inst->bytes;
    }
    const uint8_t *text;
    memcpy(&text, inst->view, sizeof(text));
    return text;
}

Iroha_Forms IrohaForms(Iroha_Mnemonic mnemonic) {
    if (!mnemonic || (unsigned)mnemonic >= IROHA_MNEMONIC_COUNT) {
        return (Iroha_Forms){0};
    }
    unsigned start = iroha_first_form(mnemonic - 1);
    return (Iroha_Forms){start, iroha_first_form(mnemonic) - start};
}

Iroha_Mnemonic IrohaMnemonic(const Iroha_Instruction *inst) {
    unsigned form = IrohaBaseForm(inst);
    if (form >= IROHA_IFORM_COUNT) {
        return IROHA_MNEMONIC_NONE;
    }
    return (Iroha_Mnemonic)IROHA_RANK(mnemonic, form + 1);
}

Iroha_Constraint IrohaConstraint(Iroha_Reject rule) {
    if ((unsigned)rule >= IROHA_REJECT_COUNT || !rule) {
        return (Iroha_Constraint){0};
    }
    return (Iroha_Constraint){iroha_reject_arch[rule], iroha_reject_error[rule],
                              iroha_reject_stage[rule], iroha_reject_attached[rule],
                              iroha_reject_guard[rule]};
}

Iroha_Escape_Info IrohaEscape(Iroha_Escape id) {
    if ((unsigned)id >= IROHA_ESCAPE_COUNT || !id) {
        return (Iroha_Escape_Info){0};
    }
    return (Iroha_Escape_Info){iroha_escape_arch[id],  iroha_escape_code[id],
                               iroha_escape_size[id],  iroha_escape_space[id],
                               iroha_escape_map[id],   iroha_escape_flags[id],
                               iroha_escape_units[id], iroha_escape_mask[id],
                               iroha_escape_next[id],  iroha_escape_guard[id]};
}

unsigned IrohaErrorFlags(unsigned arch, Iroha_Error error) {
    if (arch >= IROHA_ARCH_COUNT || (unsigned)error >= IROHA_ERROR_COUNT) {
        return 0;
    }
    return iroha_error_flags[arch * IROHA_ERROR_COUNT + error];
}

static unsigned iroha_map_index(const Iroha_Instruction *inst, unsigned encoding, unsigned *n) {
    unsigned form = IrohaBaseForm(inst);
    if (form >= IROHA_IFORM_COUNT) {
        return 0;
    }
    unsigned list  = iroha_header_layout[iroha_header(form)];
    unsigned start = iroha_map_lists_starts[list];
    unsigned count = iroha_map_lists_starts[list + 1] - start;
    if (encoding >= count) {
        return 0;
    }
    *n = count;
    return iroha_map_lists[start + encoding];
}

Iroha_Map IrohaMap(const Iroha_Instruction *inst, unsigned encoding) {
    unsigned count = 0;
    unsigned id    = iroha_map_index(inst, encoding, &count);
    if (!count) {
        return (Iroha_Map){0};
    }
    unsigned list = iroha_map_checks[id];
    return (Iroha_Map){iroha_map_space[id], iroha_map_selector[id], count,
                       iroha_checks_starts[list + 1] - iroha_checks_starts[list]};
}

Iroha_Reject IrohaRule(const Iroha_Instruction *inst, unsigned encoding, unsigned index) {
    unsigned count = 0;
    unsigned id    = iroha_map_index(inst, encoding, &count);
    if (count) {
        unsigned list  = iroha_map_checks[id];
        unsigned start = iroha_checks_starts[list];
        if (index < (unsigned)iroha_checks_starts[list + 1] - start) {
            return (Iroha_Reject)iroha_checks[start + index];
        }
    }
    return IROHA_REJECT_NONE;
}

Iroha_Decoded IrohaIR(const Iroha_Instruction *inst, Iroha_Node *nodes, uint32_t capacity) {
    return iroha_graph(iroha_routine(IrohaBaseForm(inst)), nodes, capacity);
}

Iroha_Template IrohaTemplate(const Iroha_Instruction *inst) {
    unsigned n = IrohaEncodingIndex(inst);
    return (Iroha_Template){IrohaEncoding(inst, n), IrohaMap(inst, n), IrohaAccess(inst)};
}

int IrohaOperandIndex(const Iroha_Instruction *inst, unsigned visible) {
    unsigned form = IrohaBaseForm(inst);
    if (form >= IROHA_IFORM_COUNT) {
        return -1;
    }
    unsigned mask = iroha_header_visible[iroha_header(form)];
    if (visible >= iroha_popcount32(mask)) {
        return -1;
    }
    for (unsigned i = 0; i < visible; ++i) {
        mask &= mask - 1;
    }
    return (int)iroha_first_bit(mask);
}
