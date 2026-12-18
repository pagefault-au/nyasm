// Iroha instruction database
// The generator compiled me from the Iroha Instruction Database!
// Please don't edit me directly!  >//w//<
// Copyright (c) 2026 pushfq, anakatt, and contributors
// Database tables adapted for C by the Iroha generator.
// SPDX-License-Identifier: CC-BY-4.0
// https://creativecommons.org/licenses/by/4.0/

#include "internal.h"

Iroha_Register IrohaRegister(uint32_t reg) {
    if (reg >= IROHA_REG_COUNT) {
        reg = IROHA_REG_NONE;
    }
    Iroha_View v = iroha_view(reg);
    return (Iroha_Register){v.bits, iroha_reg_number(reg), iroha_reg_base(reg), v.offset,
                            v.arch, v.reg_class, v.file, v.flags};
}

unsigned IrohaRegisterWidth(uint32_t reg) {
    if (reg >= IROHA_REG_COUNT) {
        return 0;
    }
    Iroha_View v = iroha_view(reg);
    if (!(v.flags & IROHA_REG_STATE)) {
        return 0;
    }
    return v.bits;
}

int IrohaRegistersOverlap(uint32_t left, uint32_t right) {
    if (left >= IROHA_REG_COUNT || right >= IROHA_REG_COUNT) {
        return 0;
    }
    Iroha_View a = iroha_view(left);
    Iroha_View b = iroha_view(right);
    if (!(a.flags & b.flags & IROHA_REG_STATE)) {
        return 0;
    }
    if (left == right) {
        return 1;
    }
    uint16_t base = iroha_reg_base(left);
    return base && base == iroha_reg_base(right) &&
           a.offset < b.offset + b.bits && b.offset < a.offset + a.bits;
}

static Iroha_Physical iroha_register_alias(uint32_t reg, unsigned width, unsigned offset,
                                           int promote, int demote) {
    if (reg >= IROHA_REG_COUNT || !width) {
        return IROHA_REG_NONE;
    }
    Iroha_View src = iroha_view(reg);
    if (!src.file || !(src.flags & IROHA_REG_STATE)) {
        return IROHA_REG_NONE;
    }
    if (width == src.bits && !offset) {
        return (Iroha_Physical)reg;
    }
    if (width >= src.bits) {
        if (!promote || offset) {
            return IROHA_REG_NONE;
        }
    } else if (!demote) {
        return IROHA_REG_NONE;
    }
    if (width > IROHA_REG_MAX_WIDTH || offset >= IROHA_COUNT(iroha_reg_offset_key)) {
        return IROHA_REG_NONE;
    }
    unsigned key    = iroha_reg_width_key(width) + iroha_reg_offset_key[offset];
    unsigned slot   = iroha_reg_slot[key];
    unsigned family = iroha_reg_family(reg);
    unsigned index  = family * IROHA_REG_STRIDE + slot;
    unsigned change = iroha_reg_change[iroha_reg_layout(index)];
    if (!change) {
        return IROHA_REG_NONE;
    }
    return (Iroha_Physical)(uint16_t)(reg + change);
}

Iroha_Physical IrohaRegisterAlias(uint32_t reg, unsigned width, unsigned offset) {
    return iroha_register_alias(reg, width, offset, 1, 1);
}

Iroha_Physical IrohaPromoteRegister(uint32_t reg, unsigned width) {
    return iroha_register_alias(reg, width, 0, 1, 0);
}

Iroha_Physical IrohaDemoteRegister(uint32_t reg, unsigned width) {
    return iroha_register_alias(reg, width, 0, 0, 1);
}
