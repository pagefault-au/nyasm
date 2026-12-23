// Iroha instruction database
// The generator compiled me from the Iroha Instruction Database!
// Please don't edit me directly!  >//w//<
// Copyright (c) 2026 pushfq, anakatt, and contributors
// Database tables adapted for C by the Iroha generator.
// SPDX-License-Identifier: CC-BY-4.0
// https://creativecommons.org/licenses/by/4.0/

static const uint16_t iroha_register_starts[] = {
        1,  1180, 13523, 14815,
};

static const uint8_t iroha_stream_relative[] = {
    1, 2, 3, 0, 4, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 6, 1,
};

static const uint8_t iroha_stream_imm0[] = {
    0, 0, 0, 0, 0, 0, 6, 1, 0, 1, 3, 0, 7, 6, 2, 1,
    3, 0, 0, 1,
};

static const uint8_t iroha_stream_imm1[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 1,
    0, 0, 0, 1,
};

static const uint8_t iroha_stream_far[] = {
    0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0,
};

static const uint8_t iroha_stream_signed[] = {
    1, 1, 1, 0, 0, 0, 0, 0, 0, 2, 2, 0, 2, 0, 0, 0,
    0, 0, 0, 1,
};

const uint16_t iroha_byte_vsib_register[] = {
    0,
    IROHA_REG_X86_XMM0,
    IROHA_REG_X86_YMM0,
    IROHA_REG_X86_ZMM0,
};
