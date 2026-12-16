#include <iroha.h>
#include <stdio.h>

#define X86(name) IROHA_REG_X86_##name
#define REG(name) {.reg = X86(name)}
#define IMM(n) {.immediate = 1, .value = UINT64_C(n)}
#define MEM(b, i, s, d) {.address = 1, .base = X86(b), .index = X86(i), .scale = (s), .value = (uint64_t)(d)}
#define SEG(seg, b) {.address = 1, .segment_reg = X86(seg), .base = X86(b)}
#define OP(form, bits, a, b) {IROHA_IFORM_X86_##form, bits, {a, b}}

typedef struct {
    uint16_t           form;
    unsigned           width;
    Iroha_Operand_View args[2];
} Instruction;

static const Instruction program[] = {
    OP(MOV_GPRV_MEMV, 64, REG(RAX), MEM(RDI, RSI, 4, 16)),
    OP(LEA_GPRV_AGEN, 64, REG(R8), MEM(RAX, RAX, 2, -8)),
    OP(ADD_LOCK_MEMV_GPRV, 32, SEG(FS, RBX), REG(ECX)),
    OP(XOR_GPRV_GPRV_31, 32, REG(EAX), REG(EAX)),
    OP(MOV_GPRV_IMMV, 64, REG(R15), IMM(0x1122334455667788)),
};

int main(void) {
    Iroha_Context ctx = {.arch = IROHA_X86, .bitness = 64};
    uint8_t       code[128];
    size_t        used = 0;
    for (size_t i = 0; i < sizeof program / sizeof *program; ++i) {
        const Instruction   *op      = &program[i];
        Iroha_Encode_Request request = {
            .step = {.instruction.form = op->form, .operands = op->args, .count = 2, .width = op->width},
        };
        Iroha_Encoded out   = {.bytes = code + used, .capacity = sizeof code - used};
        Iroha_Error   error = IrohaEncode(&ctx, &request, &out);
        if (error) {
            fprintf(stderr, "Encoding form %u failed with error %d\n", op->form, error);
            return 1;
        }

        Iroha_Instruction inst;
        Iroha_Decode_Info info;
        if (IrohaDecodeEx(&ctx, (uint32_t)used, out.bytes, out.size, &inst, &info) ||
            inst.size != out.size) {
            return 1;
        }
        Iroha_Step step = IrohaDecodedStep(&inst, &info);
        char       buffer[128];
        Iroha_Text text = {.buffer = buffer, .capacity = sizeof buffer};
        if (IrohaFormat(&ctx, &step, &text)) {
            return 1;
        }
        printf("%-38s", buffer);
        for (size_t j = 0; j < out.size; ++j) {
            printf(" %02x", out.bytes[j]);
        }
        putchar('\n');
        used += out.size;
    }
    printf("%zu bytes\n", used);
    return 0;
}
