#include <ctype.h>
#include <iroha.h>
#include <stdio.h>
#include <string.h>

static size_t resolve(void *user, uint64_t address, char *text, size_t capacity) {
    if (address != 0x402000) {
        return 0;
    }
    const char *name   = user;
    size_t      length = strlen(name);
    if (length < capacity) {
        memcpy(text, name, length + 1);
    }
    return length;
}

static void render(void *user, Iroha_Token kind, const char *text, size_t length) {
    FILE *out = user;
    if (kind == IROHA_TOKEN_REGISTER) {
        fputc('%', out);
    }
    for (size_t i = 0; i < length; ++i) {
        int c = (unsigned char)text[i];
        if (kind == IROHA_TOKEN_MNEMONIC || kind == IROHA_TOKEN_REGISTER) {
            c = toupper(c);
        }
        fputc(c, out);
    }
}

int main(void) {
    const uint8_t code[] = {0x48, 0x8b, 0x05, 0x10, 0, 0, 0, 0xe8, 0xf4, 0x0f, 0, 0, 0xc3};
    Iroha_Context ctx    = {
        .arch        = IROHA_X86,
        .bitness     = 64,
        .dialect     = IROHA_DIALECT_X86_INTEL,
        .image_base  = 0x401000,
        .has_address = 1,
        .resolve     = resolve,
        .user        = "process_request",
    };
    for (uint32_t at = 0; at < sizeof code;) {
        Iroha_Instruction inst;
        Iroha_Decode_Info info;
        if (IrohaDecodeEx(&ctx, at, code + at, sizeof code - at, &inst, &info)) {
            return 1;
        }
        Iroha_Step step = IrohaDecodedStep(&inst, &info);
        Iroha_Text text = {.token = render, .user = stdout};
        if (IrohaFormat(&ctx, &step, &text)) {
            return 1;
        }
        putchar('\n');
        at += inst.size;
    }
    return 0;
}
