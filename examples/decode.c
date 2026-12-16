#include <inttypes.h>
#include <iroha.h>
#include <stdio.h>

static int listing(Iroha_Context ctx, const uint8_t *code, uint32_t size) {
    ctx.image_base  = 0x401000;
    ctx.has_address = 1;
    ctx.vl          = 8;
    unsigned count  = 0;
    for (uint32_t at = 0; at < size; ++count) {
        Iroha_Instruction inst;
        Iroha_Decode_Info info;
        Iroha_Error       error = IrohaDecodeEx(&ctx, at, code + at, size - at, &inst, &info);
        if (error) {
            fprintf(stderr, "Decode failed at offset %u with error %d\n", at, error);
            return 1;
        }

        Iroha_Step step = IrohaDecodedStep(&inst, &info);
        char       buffer[256];
        Iroha_Text text = {.buffer = buffer, .capacity = sizeof buffer};
        if (IrohaFormat(&ctx, &step, &text)) {
            return 1;
        }
        printf("%08" PRIx64 "  %s\n", ctx.image_base + at, buffer);
        at += inst.size;
    }
    printf("%u instructions in %u bytes\n\n", count, size);
    return 0;
}

int main(void) {
    static const uint8_t x86[] = {
        0x55, 0x48, 0x89, 0xe5, 0x48, 0x8b, 0x44, 0xb7, 0x10, 0xf0, 0x48,
        0x0f, 0xb1, 0x0a, 0xc5, 0xfc, 0x58, 0xc1, 0x62, 0xf1, 0x7c, 0xc9,
        0x58, 0x02, 0x74, 0x05, 0xe8, 0x10, 0x00, 0x00, 0x00, 0x5d, 0xc3,
    };
    static const uint8_t arm[] = {0x00, 0x04, 0x00, 0x91, 0xc0, 0x03, 0x5f, 0xd6};
    static const uint8_t rv[]  = {0x13, 0x05, 0x15, 0x00, 0x67, 0x80, 0x00, 0x00};

    puts("x86-64");
    Iroha_Context ctx = {.arch = IROHA_X86, .bitness = 64, .dialect = IROHA_DIALECT_X86_INTEL};
    if (listing(ctx, x86, sizeof x86)) {
        return 1;
    }
    ctx.dialect = IROHA_DIALECT_X86_ATT;
    if (listing(ctx, x86, sizeof x86)) {
        return 1;
    }
    puts("AArch64");
    if (listing((Iroha_Context){.arch = IROHA_ARM, .bitness = 64}, arm, sizeof arm)) {
        return 1;
    }
    puts("RV64");
    return listing((Iroha_Context){.arch = IROHA_RISCV, .bitness = 64}, rv, sizeof rv);
}
