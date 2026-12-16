#include <inttypes.h>
#include <iroha.h>
#include <stdio.h>

#define COUNT(a) (sizeof(a) / sizeof *(a))

int main(void) {
    const uint8_t     code[] = {0x48, 0x01, 0xd8};
    Iroha_Context     ctx    = {.arch = IROHA_X86, .bitness = 64};
    Iroha_Instruction inst;
    Iroha_Decode_Info info;
    if (IrohaDecodeEx(&ctx, 0, code, sizeof code, &inst, &info)) {
        return 1;
    }

    Iroha_Step step = IrohaDecodedStep(&inst, &info);
    char       buffer[64];
    Iroha_Text text = {.buffer = buffer, .capacity = sizeof buffer};
    if (IrohaFormat(&ctx, &step, &text)) {
        return 1;
    }

    Iroha_Node    nodes[64];
    Iroha_Decoded ir = IrohaIR(&inst, nodes, COUNT(nodes));
    if (ir.status != IROHA_OK || !IrohaValidIR(&ir.graph, COUNT(nodes))) {
        return 1;
    }
    uint64_t        scratch[512], result[64];
    Iroha_Workspace work      = {{scratch, COUNT(scratch)}, {result, COUNT(result)}};
    Iroha_Location  outputs[] = {IrohaPhysical(IROHA_REG_X86_RAX), IrohaFlagState(IROHA_FLAG_X86_CF)};
    Iroha_Function  fn        = IrohaSymbolic(&step, 1, NULL, outputs, COUNT(outputs), &work);
    if (fn.status != IROHA_OK) {
        fprintf(stderr, "Symbolic evaluation failed with status %u\n", fn.status);
        return 1;
    }
    printf("%s\n%u IR nodes, %u inputs, %u expressions\n", buffer, ir.graph.count, fn.inputs, fn.count);
    Iroha_Output sum      = IrohaOutput(&fn, 0);
    Iroha_Output carry    = IrohaOutput(&fn, 1);
    Iroha_Input  inputs[] = {
        {IrohaPhysical(IROHA_REG_X86_RAX), {0, 64}},
        {IrohaPhysical(IROHA_REG_X86_RBX), {1, 64}},
    };
    Iroha_Value    values[16];
    const uint64_t cases[] = {41, UINT64_MAX};
    for (unsigned i = 0; i < COUNT(cases); ++i) {
        inputs[0].value.bits = cases[i];
        if (IrohaEvaluate(&fn, inputs, COUNT(inputs), values, COUNT(values)) != IROHA_OK ||
            !values[sum.value].width || !values[carry.value].width) {
            return 1;
        }
        printf("%" PRIu64 " + %" PRIu64 " = %" PRIu64 "  CF=%" PRIu64 "\n", inputs[0].value.bits,
               inputs[1].value.bits, values[sum.value].bits, values[carry.value].bits);
    }
    return 0;
}
