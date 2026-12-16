#include <ctype.h>
#include <errno.h>
#include <inttypes.h>
#include <iroha.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#include <io.h>
#define TERMINAL() _isatty(_fileno(stdout))
#else
#include <unistd.h>
#define TERMINAL() isatty(STDOUT_FILENO)
#endif

#include "names.inc"

#define COUNT(a)         (sizeof(a) / sizeof *(a))
#define FLAG(arch, name) {#name, IROHA_FLAG_##arch##_##name}

static const struct {
    const char *name;
    uint64_t    bit;
} flags[] = {
    FLAG(X86, CF),   FLAG(X86, PF),   FLAG(X86, AF),   FLAG(X86, ZF),   FLAG(X86, SF),   FLAG(X86, OF),
    FLAG(X86, DF),   FLAG(X86, IF),   FLAG(X86, TF),   FLAG(X86, AC),   FLAG(X86, RF),   FLAG(X86, VM),
    FLAG(ARM, N),    FLAG(ARM, Z),    FLAG(ARM, C),    FLAG(ARM, V),    FLAG(ARM, Q),    FLAG(ARM, GE),
    FLAG(RISCV, NV), FLAG(RISCV, OF), FLAG(RISCV, UF), FLAG(RISCV, NX), FLAG(RISCV, DZ), FLAG(RISCV, VXSAT),
};

typedef struct {
    char     name[48];
    uint64_t words[8];
} Binding;

typedef struct {
    Iroha_Step      step;
    Iroha_Function  fn;
    Iroha_Workspace work;
    Iroha_Value    *values;
    unsigned        capacity;
    char            names[IROHA_MAX_OPERANDS + 32 + COUNT(flags)][48];
    Binding         bindings[128];
    unsigned        bound;
} Session;

static int color;

static void token(void *user, Iroha_Token kind, const char *text, size_t length) {
    static const unsigned palette[] = {
        [IROHA_TOKEN_PREFIX] = 213, [IROHA_TOKEN_MNEMONIC] = 81, [IROHA_TOKEN_REGISTER] = 156,
        [IROHA_TOKEN_NUMBER] = 222, [IROHA_TOKEN_ADDRESS] = 215, [IROHA_TOKEN_DECORATOR] = 177,
    };
    FILE *out = user;
    if (palette[kind]) {
        fprintf(out, "\033[38;5;%um", palette[kind]);
    }
    fwrite(text, 1, length, out);
    if (palette[kind]) {
        fputs("\033[0m", out);
    }
}

static void section(const char *title) {
    putchar('\n');
    if (color) {
        fputs("\033[1;36m", stdout);
    }
    fputs(title, stdout);
    if (color) {
        fputs("\033[0m", stdout);
    }
}

static int equal(const char *a, const char *b) {
    while (*a && tolower((unsigned char)*a) == tolower((unsigned char)*b)) {
        ++a;
        ++b;
    }
    return !*a && !*b;
}

static int number(const char *text, uint64_t *value) {
    char *end;
    errno  = 0;
    *value = strtoull(text, &end, 0);
    return !errno && end != text && !*end;
}

static int feature(Iroha_Context *ctx, char *key, char *equals) {
    *equals = 0;
    uint64_t id, value;
    if (!number(equals + 1, &value) || value > UINT32_MAX) {
        return 0;
    }
    static const char *const prefixes[] = {"X86_", "ARM_", "RISCV_"};
    const char              *prefix     = prefixes[ctx->arch];
    size_t                   length     = strlen(prefix);
    for (unsigned i = 1; i < IROHA_FEATURE_COUNT; ++i) {
        const char *name = feature_names[i];
        if (!strncmp(name, prefix, length) && (equal(key, name + length) || equal(key, name))) {
            return IrohaSetFeature(ctx, (Iroha_Feature)i, (uint32_t)value) == IROHA_OK;
        }
    }
    return number(key, &id) && id < IROHA_FEATURE_COUNT &&
           IrohaSetFeature(ctx, (Iroha_Feature)id, (uint32_t)value) == IROHA_OK;
}

static int hex(int c) {
    if (c >= '0' && c <= '9') {
        return c - '0';
    }
    c = tolower((unsigned char)c);
    if (c >= 'a' && c <= 'f') {
        return c - 'a' + 10;
    }
    return -1;
}

static const Iroha_Operand_View *operand(const Iroha_Step *step, unsigned index) {
    unsigned mask    = IrohaAccess(&step->instruction).visible;
    unsigned visible = 0;
    unsigned hidden  = step->count;
    for (unsigned i = 0; i < index; ++i) {
        if (mask & (1u << i)) {
            ++visible;
        } else {
            ++hidden;
        }
    }
    if (mask & (1u << index)) {
        return step->operands + visible;
    }
    return step->operands + hidden;
}

static void location(const Session *s, Iroha_Location key, char *name, size_t size) {
    static const char *const kinds[] = {
        "none", "src", "dst", "state", "reg", "address", "mem", "fault", "field", "expr", "member",
    };
    if (key.kind == IROHA_LOCATION_REGISTER) {
        unsigned reg = key.index;
        for (unsigned i = 0; i < s->step.total_count; ++i) {
            const Iroha_Operand_View *op           = s->step.operands + i;
            unsigned                  candidates[] = {op->reg, op->base, op->index, op->mask};
            for (unsigned j = 0; j < COUNT(candidates); ++j) {
                if (candidates[j] && IrohaRegister(candidates[j]).base == reg) {
                    reg = candidates[j];
                    break;
                }
            }
        }
        if (IrohaRegisterName(reg, 1, name, size)) {
            return;
        }
    }
    if (key.kind == IROHA_LOCATION_STATE || key.kind == IROHA_LOCATION_FIELD) {
        unsigned symbol = key.index % IROHA_SYMBOL_COUNT;
        if (sym_names[symbol]) {
            snprintf(name, size, "%s", sym_names[symbol]);
            return;
        }
    }
    if (key.kind == IROHA_LOCATION_SOURCE) {
        Iroha_Access_Map map     = IrohaAccess(&s->step.instruction);
        unsigned         ordinal = 0, memory = 0;
        for (unsigned i = 0; i < map.count; ++i) {
            const Iroha_Operand_View *op = operand(&s->step, i);
            if ((map.read & (1u << i)) && ordinal++ == key.index && op->address) {
                snprintf(name, size, "mem%u", memory);
                return;
            }
            memory += op->address != 0;
        }
    }
    if (key.kind < COUNT(kinds)) {
        snprintf(name, size, "%s%u", kinds[key.kind], key.index);
    } else {
        snprintf(name, size, "input%u", key.index);
    }
}

static int reserve(Iroha_Buffer *buffer, size_t words) {
    if (words <= buffer->capacity || words > SIZE_MAX / sizeof *buffer->words) {
        return 0;
    }
    uint64_t *data = realloc(buffer->words, words * sizeof *data);
    if (!data) {
        return 0;
    }
    buffer->words    = data;
    buffer->capacity = words;
    return 1;
}

static unsigned attribute(Iroha_Detail attributes, Iroha_Detail key) {
    unsigned count = IrohaDetail(attributes).count;
    for (unsigned i = 0; i < count; ++i) {
        Iroha_Pair pair = IrohaItem(attributes, i);
        if (pair.key == key) {
            return pair.value;
        }
    }
    return 0;
}

static void add_register(Session *s, Iroha_Location *outputs, unsigned *count, unsigned reg) {
    if (*count < COUNT(s->names)) {
        IrohaRegisterName(reg, 1, s->names[*count], sizeof s->names[0]);
        outputs[(*count)++] = IrohaPhysical(reg);
    }
}

static int lift(Session *s) {
    const Iroha_Instruction *inst = &s->step.instruction;
    Iroha_Access_Map         map  = IrohaAccess(inst);
    Iroha_Flags              used = IrohaFlags(inst);
    Iroha_Location           outputs[COUNT(s->names)];
    Iroha_Instruction        base   = {.form = (uint16_t)IrohaBaseForm(inst)};
    unsigned                 writes = IrohaAccess(&base).write;
    unsigned                 count = 0, memory = 0, ordinal = 0;
    for (unsigned i = 0; i < map.count; ++i) {
        const Iroha_Operand_View *op          = operand(&s->step, i);
        unsigned                  destination = ordinal;
        ordinal += (writes >> i) & 1u;
        unsigned mem = memory;
        memory += op->address != 0;
        if (!(map.write & (1u << i))) {
            continue;
        }
        Iroha_Operand_Info desc = IrohaOperand(inst, i, s->step.width);
        if (op->immediate && attribute(desc.attributes, IROHA_ATOM_LAYOUT) == IROHA_ATOM_REGLIST) {
            for (unsigned r = 0; r < 15; ++r) {
                if (op->value & (1u << r)) {
                    add_register(s, outputs, &count, IROHA_REG_ARM_R0 + r);
                }
            }
            continue;
        }
        if (op->reg >= IROHA_REG_ARM_Z0 && op->reg <= IROHA_REG_ARM_Z31) {
            unsigned group = IrohaDetail(attribute(desc.attributes, IROHA_ATOM_GROUP)).number;
            if (group > 1) {
                unsigned first = op->reg - IROHA_REG_ARM_Z0;
                for (unsigned j = 0; j < group; ++j) {
                    add_register(s, outputs, &count, IROHA_REG_ARM_Z0 + (first + j) % 32);
                }
                continue;
            }
        }
        if (op->address && !(map.visible & (1u << i))) {
            continue;
        }
        if (!(writes & (1u << i))) {
            if (op->reg) {
                add_register(s, outputs, &count, op->reg);
            }
            continue;
        }
        char  *name = s->names[count];
        size_t size = sizeof s->names[count];
        if (op->address) {
            snprintf(name, size, "mem%u", mem);
        } else if (!op->reg || !IrohaRegisterName(op->reg, 1, name, size)) {
            snprintf(name, size, "dst%u", destination);
        }
        outputs[count++] = IrohaDestination(destination);
    }
    for (unsigned i = 0; i < COUNT(flags); ++i) {
        if (used.write & flags[i].bit) {
            Iroha_Location key = IrohaFlagState(flags[i].bit);
            if (!key.kind) {
                continue;
            }
            outputs[count] = key;
            snprintf(s->names[count], sizeof s->names[count], "%s", flags[i].name);
            ++count;
        }
    }
    Iroha_Workspace *work = &s->work;
    for (;;) {
        s->fn = IrohaSymbolic(&s->step, 1, NULL, outputs, count, work);
        if (s->fn.status == IROHA_NEED_SCRATCH) {
            size_t words = work->scratch.capacity * 2;
            if (!words) {
                words = 256;
            }
            if (words > s->fn.scratch_words) {
                words = s->fn.scratch_words;
            }
            if (!reserve(&work->scratch, words)) {
                return 0;
            }
        } else if (s->fn.status == IROHA_NEED_RESULT) {
            if (!reserve(&work->result, s->fn.result_words)) {
                return 0;
            }
        } else {
            break;
        }
    }
    if (s->fn.status == IROHA_OK && s->fn.count >= s->capacity) {
        unsigned     capacity = s->fn.count + 1;
        Iroha_Value *values   = realloc(s->values, capacity * sizeof *values);
        if (!values) {
            return 0;
        }
        s->values   = values;
        s->capacity = capacity;
    }
    return 1;
}

static Binding *binding(Session *s, const char *name) {
    for (unsigned i = 0; i < s->bound; ++i) {
        if (equal(s->bindings[i].name, name)) {
            return s->bindings + i;
        }
    }
    return NULL;
}

static Iroha_Value read_input(void *user, const Iroha_Read *request) {
    Session       *s   = user;
    Iroha_Location key = request->location;
    if (key.kind == IROHA_LOCATION_FAULT) {
        return (Iroha_Value){0, 1};
    }
    char name[48];
    location(s, key, name, sizeof name);
    Binding *b      = binding(s, name);
    unsigned offset = key.lane * request->width;
    if (!b || offset >= 512) {
        return (Iroha_Value){0};
    }
    return (Iroha_Value){b->words[offset / 64] >> (offset % 64), request->width};
}

static void expression(const Session *s, unsigned id, unsigned depth) {
    static const char *const binary[] = {
        [IROHA_OP_ADD] = "+", [IROHA_OP_SUB] = "-", [IROHA_OP_MUL] = "*",  [IROHA_OP_AND] = "&",
        [IROHA_OP_OR] = "|",  [IROHA_OP_XOR] = "^", [IROHA_OP_SHL] = "<<", [IROHA_OP_SHR] = ">>",
        [IROHA_OP_EQ] = "==", [IROHA_OP_NE] = "!=", [IROHA_OP_ULT] = "<",  [IROHA_OP_LT] = "<",
    };
    const Iroha_Value *values = s->values;
    Iroha_Expression   e      = IrohaExpression(&s->fn, id);
    if (values[id].width) {
        printf("0x%" PRIx64, values[id].bits);
    } else if (e.op == IROHA_OP_LITERAL) {
        printf("0x%" PRIx64, e.bits);
    } else if (e.op == IROHA_EXPR_INPUT) {
        char name[48];
        location(s, (Iroha_Location){e.kind, (uint32_t)e.bits, 0}, name, sizeof name);
        printf("%s", name);
        if (e.bits >> 32) {
            printf("[%" PRIu64 "]", e.bits >> 32);
        }
    } else if (e.op == IROHA_EXPR_LOAD) {
        if (depth && e.x) {
            expression(s, e.x, depth - 1);
        } else {
            printf("mem%u", e.kind);
        }
    } else if (depth && (e.op == IROHA_OP_SEXT || e.op == IROHA_OP_ZEXT || e.op == IROHA_OP_TRUNC)) {
        printf("%s%u(", op_names[e.op], e.width);
        expression(s, e.x, depth - 1);
        putchar(')');
    } else if (depth && (e.op == IROHA_OP_BIT || e.op == IROHA_OP_SLICE)) {
        expression(s, e.x, depth - 1);
        putchar('[');
        expression(s, e.y, depth - 1);
        if (e.op == IROHA_OP_SLICE) {
            putchar(':');
            expression(s, e.z, depth - 1);
        }
        putchar(']');
    } else if (depth && (e.op == IROHA_OP_INV || e.op == IROHA_OP_NOT || e.op == IROHA_EXPR_PARITY)) {
        if (e.op == IROHA_EXPR_PARITY) {
            printf("parity(");
        } else if (e.width == 1) {
            printf("!(");
        } else {
            printf("~(");
        }
        expression(s, e.x, depth - 1);
        putchar(')');
    } else if (depth && e.op < COUNT(binary) && binary[e.op]) {
        putchar('(');
        expression(s, e.x, depth - 1);
        printf(" %s ", binary[e.op]);
        expression(s, e.y, depth - 1);
        putchar(')');
    } else if (e.op < COUNT(op_names) && op_names[e.op]) {
        printf("%s#%u", op_names[e.op], id);
    } else {
        printf("%%%u", id);
    }
}

static void outputs(Session *s, const char *name, int lane) {
    const Iroha_Function *fn = &s->fn;
    if (fn->status != IROHA_OK) {
        printf("Symbolic status %u\n", fn->status);
        return;
    }
    Iroha_Value *values = s->values;
    memset(values, 0, (fn->count + 1) * sizeof *values);
    Iroha_Evaluation eval = {
        .slots    = values,
        .capacity = s->capacity,
        .read     = read_input,
        .context  = s,
    };
    unsigned status = IrohaEvaluateSteps(fn, &eval, 4096);
    if (status != IROHA_OK && status != IROHA_PARTIAL) {
        printf("Evaluation status %u\n", status);
        return;
    }
    for (unsigned i = 0; i < fn->outputs; ++i) {
        if (name && !equal(name, s->names[i])) {
            continue;
        }
        Iroha_Output out = IrohaOutput(fn, i);
        if (lane >= 0 && (unsigned)lane >= out.lanes) {
            printf("Valid lanes are 0 through %u\n", out.lanes - 1);
            return;
        }
        unsigned first = 0, end = out.lanes;
        if (lane >= 0) {
            first = (unsigned)lane;
            end   = first + 1;
        } else if (!name && end > 1) {
            printf("  %-10s %u lanes\n", s->names[i], end);
            continue;
        }
        for (unsigned j = first; j < end; ++j) {
            out = IrohaOutputLane(fn, i, j);
            printf("  %s", s->names[i]);
            if (out.lanes > 1) {
                printf("[%u]", j);
            }
            printf(" = ");
            if (values[out.written].width && !values[out.written].bits) {
                printf("unchanged");
            } else {
                expression(s, out.value, 7);
            }
            putchar('\n');
        }
        if (name) {
            return;
        }
    }
    if (name) {
        puts("Unknown output");
    }
}

static void bytes(const uint8_t *code, unsigned size) {
    for (unsigned i = 0; i < size; ++i) {
        printf(" %02x", code[i]);
    }
}

static const char *atom(Iroha_Detail id) {
    if (id < COUNT(atom_names) && atom_names[id]) {
        return atom_names[id];
    }
    return "-";
}

static void details(const char *label, Iroha_Detail list) {
    unsigned count = IrohaDetail(list).count;
    if (!count) {
        return;
    }
    printf("  %-12s", label);
    for (unsigned i = 0; i < count; ++i) {
        Iroha_Detail item = IrohaItem(list, i).value;
        if (IrohaDetail(item).kind == IROHA_RECORD) {
            item = IrohaItem(item, 0).value;
        }
        printf(" %s", atom(item));
    }
    putchar('\n');
}

static void support(const Iroha_Context *ctx, int form) {
    static const Iroha_Chip profiles[][4] = {
        {IROHA_CHIP_X86_HASWELL, IROHA_CHIP_X86_SKYLAKE_SERVER, IROHA_CHIP_X86_AMD_ZEN4,
         IROHA_CHIP_X86_FUTURE},
        {IROHA_CHIP_ARM_CORTEX_A53, IROHA_CHIP_ARM_CORTEX_A76, IROHA_CHIP_ARM_NEOVERSE_V2,
         IROHA_CHIP_ARM_APPLE_M4_PCORE},
        {IROHA_CHIP_RISCV_SIFIVE_U74, IROHA_CHIP_RISCV_SIFIVE_P670, IROHA_CHIP_RISCV_THEAD_C906,
         IROHA_CHIP_RISCV_THEAD_C920},
    };
    static const char *const answers[] = {"unknown", "no", "yes"};
    unsigned                 supported = 0, known = 0, total = 0;
    Iroha_Context            cpu = {0};
    for (unsigned i = 1; i < IROHA_CHIP_COUNT; ++i) {
        if (IrohaSetChip(&cpu, (Iroha_Chip)i, ctx->bitness) != IROHA_OK || cpu.arch != ctx->arch) {
            continue;
        }
        ++total;
        Iroha_Truth value = IrohaSupports(&cpu, form);
        supported += value == IROHA_YES;
        known += value != IROHA_UNKNOWN;
    }
    printf("  CPU profiles %u supported   %u unsupported   %u unknown\n", supported, known - supported,
           total - known);
    unsigned shown = 0;
    for (unsigned i = 0; i < COUNT(profiles[0]); ++i) {
        Iroha_Chip chip = profiles[ctx->arch][i];
        if (IrohaSetChip(&cpu, chip, ctx->bitness) == IROHA_OK) {
            const char *name = strchr(chip_names[chip], '_') + 1;
            printf("  %-16s %s", name, answers[IrohaSupports(&cpu, form)]);
            if (++shown % 2 == 0) {
                putchar('\n');
            }
        }
    }
    if (shown % 2) {
        putchar('\n');
    }
}

static void encoding(const Iroha_Context *ctx, const Iroha_Step *step, const Iroha_Decode_Info *info) {
    static const char *const segments[] = {
        "prefix", "rex",    "rex2",  "vex", "evex",         "xop",       "mvex",
        "escape", "opcode", "modrm", "sib", "displacement", "immediate", "word",
    };
    static const char *const prefix[] = {"ignored", "effective", "mandatory"};
    const Iroha_Instruction *inst     = &step->instruction;
    const uint8_t           *code     = IrohaBytes(inst);
    Iroha_Template           layout   = IrohaTemplate(inst);
    section("Encoding");
    printf("   %s   %u bytes   operand %u   address %u\n", space_names[layout.map.space], inst->size,
           step->width, step->address_width);

    Iroha_Prefix_Use uses[16];
    unsigned         prefixes = 0;
    if (ctx->arch == IROHA_X86) {
        prefixes = IrohaPrefixes(ctx, inst, info, uses, COUNT(uses));
    }
    for (unsigned i = 0; i < info->segment_count; ++i) {
        Iroha_Segment  part = info->segments[i];
        const uint8_t *data = code + part.offset;
        if (part.kind == IROHA_SEGMENT_PREFIX && part.size <= prefixes) {
            for (unsigned j = 0; j < part.size; ++j) {
                printf("  +%02u  %-13s %02x   %s\n", j, "prefix", data[j], prefix[uses[j]]);
            }
            continue;
        }
        printf("  +%02u  %-13s", part.offset, segments[part.kind]);
        bytes(data, part.size);
        if (part.kind == IROHA_SEGMENT_MODRM) {
            printf("   mod=%u  reg=%u  rm=%u", data[0] >> 6, data[0] >> 3 & 7, data[0] & 7);
        } else if (part.kind == IROHA_SEGMENT_SIB) {
            printf("   scale=%u  index=%u  base=%u", 1u << (data[0] >> 6), data[0] >> 3 & 7, data[0] & 7);
        } else if (part.kind == IROHA_SEGMENT_REX) {
            printf("   W=%u  R=%u  X=%u  B=%u", data[0] >> 3 & 1, data[0] >> 2 & 1, data[0] >> 1 & 1,
                   data[0] & 1);
        } else if (part.kind == IROHA_SEGMENT_EVEX) {
            printf("   W=%u  VL=%u  b=%u  z=%u  aaa=%u", info->fields.w, info->fields.vl,
                   info->fields.evex_b, info->fields.z, info->fields.aaa);
        }
        putchar('\n');
    }
    if (ctx->arch != IROHA_X86) {
        for (unsigned i = 0; i < layout.encoding.slices; ++i) {
            Iroha_Field_Slice part = IrohaSlice(&layout.encoding, i);
            uint64_t          bits;
            if (part.symbol && !part.shift && IrohaReadField(step, part.symbol, &bits)) {
                printf("  %-16s 0x%" PRIx64 "\n", sym_names[part.symbol], bits);
            }
        }
    }
    Iroha_Encode_Request request = {.step = *step};
    uint8_t              data[32];
    Iroha_Encoded        out   = {.bytes = data, .capacity = sizeof data};
    Iroha_Error          error = IrohaEncode(ctx, &request, &out);
    if (error) {
        printf("  Re-encode     %s\n", error_names[error]);
    } else if (out.size == inst->size && !memcmp(code, data, out.size)) {
        puts("  Re-encode     exact match");
    } else {
        printf("  Re-encode    ");
        bytes(data, (unsigned)out.size);
        putchar('\n');
    }
}

static void operands(Iroha_Context ctx, const Iroha_Step *step) {
    static const char *const access[]     = {"-", "r", "w", "rw"};
    static const char *const kinds[]      = {"-", "rel", "reg", "mem", "abs", "ptr", "imm", "dfv", "agen"};
    static const char *const visibility[] = {"-", "explicit", "hidden", "implicit"};
    static const char *const orders[]     = {"-", "relaxed", "acquire", "release", "acq_rel", "seq_cst"};
    static const char *const types[]      = {"?", "bits", "bool", "u", "i", "f", "addr"};
    const Iroha_Instruction *inst         = &step->instruction;
    Iroha_Access_Map         map          = IrohaAccess(inst);
    unsigned                 visible      = 0;
    if (!map.count) {
        return;
    }
    section("Operands");
    puts("   access   visibility   lanes x bits   type     value");
    for (unsigned i = 0; i < map.count; ++i) {
        Iroha_Operand_Info        op          = IrohaOperand(inst, i, step->width);
        Iroha_Type                type        = IrohaDecodedType(step, i);
        const Iroha_Operand_View *v           = operand(step, i);
        char                      buffer[256] = {0};
        Iroha_Text                text        = {.buffer = buffer, .capacity = sizeof buffer};
        if (map.visible & (1u << i)) {
            IrohaFormatOperand(&ctx, step, visible++, &text);
        } else if (v->reg) {
            IrohaRegisterName(v->reg, 1, buffer, sizeof buffer);
        } else if (v->address) {
            snprintf(buffer, sizeof buffer, "[implicit memory]");
        }
        const char *conditional = "";
        if (op.access & (IROHA_CONDITIONAL_READ | IROHA_CONDITIONAL_WRITE)) {
            conditional = "*";
        }
        printf("  %u  %-5s %-2s%-6s %-11s %5u x %-5u  %-7s  %s\n", i, kinds[op.kind], access[op.access & 3],
               conditional, visibility[op.visibility], v->lanes, v->width, types[type.kind], buffer);
        if (v->address) {
            Iroha_Memory_Info mem = IrohaOperandMemory(step, i);
            if (mem.order || mem.atomic_bytes || mem.alignment) {
                printf("     order=%s", orders[mem.order]);
                if (mem.atomic_bytes) {
                    printf("  atomic=%u bytes", mem.atomic_bytes);
                }
                if (mem.alignment) {
                    printf("  alignment=%u", mem.alignment);
                }
                putchar('\n');
            }
        }
    }
    if (map.conditional_read || map.conditional_write) {
        puts("  * conditional access");
    }
}

static void effects(const Session *s) {
    static const char *const kinds[] = {"-",           "load",   "store", "touch read",
                                        "touch write", "commit", "event"};
    for (unsigned i = 0; i < s->fn.effects && i < 8; ++i) {
        Iroha_Memory_Effect e = IrohaEffect(&s->fn, i);
        printf("  %-11s", kinds[e.kind]);
        if (e.address) {
            printf(" %u x %u bits at ", e.lanes, e.width);
            expression(s, e.address, 5);
        }
        if (e.kind == IROHA_EVENT && e.space < COUNT(sym_names) && sym_names[e.space]) {
            printf(" %s", sym_names[e.space]);
        }
        if (e.kind == IROHA_STORE && e.value) {
            printf(" <- ");
            expression(s, e.value, 4);
        }
        putchar('\n');
    }
    if (s->fn.effects > 8) {
        printf("  %u more effects\n", s->fn.effects - 8);
    }
}

static void disassemble(const Iroha_Context *ctx, const Iroha_Step *step) {
    char       buffer[256];
    Iroha_Text text = {.buffer = buffer, .capacity = sizeof buffer};
    if (color) {
        text.token = token;
        text.user  = stdout;
    }
    printf("  ");
    Iroha_Error error = IrohaFormat(ctx, step, &text);
    if (error) {
        printf("Format failed (%s)", error_names[error]);
    } else if (!color) {
        fputs(buffer, stdout);
    }
    putchar('\n');
}

static void flag_names(const char *label, uint64_t mask) {
    if (mask) {
        printf("  %-12s", label);
        for (unsigned i = 0; i < COUNT(flags); ++i) {
            if (mask & flags[i].bit) {
                printf(" %s", flags[i].name);
                mask &= ~flags[i].bit;
            }
        }
        if (mask) {
            printf(" 0x%" PRIx64, mask);
        }
        putchar('\n');
    }
}

static void show(Session *s, Iroha_Context ctx, const Iroha_Decode_Info *info) {
    const Iroha_Step        *step = &s->step;
    const Iroha_Instruction *inst = &step->instruction;
    int                      form = IrohaBaseForm(inst);
    Iroha_Metadata           meta = IrohaMetadata(inst);
    char                     buffer[256];
    section("Instruction");
    printf("   %08" PRIx64 " ", ctx.image_base + inst->ea);
    bytes(IrohaBytes(inst), inst->size);
    putchar('\n');
    disassemble(&ctx, step);
    if (ctx.arch == IROHA_X86) {
        ctx.dialect = IROHA_DIALECT_X86_ATT;
        disassemble(&ctx, step);
        ctx.dialect = IROHA_DIALECT_X86_INTEL;
    }
    printf("\n  Form         %s  (#%d)\n", iform_names[form], form);
    printf("  Category     %s   Extension  %s\n", atom(meta.category), atom(meta.extension));
    details("Groups", meta.group);
    details("Tags", meta.tags);
    details("Events", meta.events);
    support(&ctx, form);
    encoding(&ctx, step, info);
    operands(ctx, step);
    Iroha_Flags used = IrohaFlags(inst);
    flag_names("Flags read", used.read);
    flag_names("Flags written", used.write);
    flag_names("Undefined", used.undefined);
    section("Semantics");
    printf("   %u inputs   %u expressions   %u effects   %u loops\n", s->fn.inputs, s->fn.count,
           s->fn.effects, s->fn.regions);
    unsigned inputs = 0;
    for (unsigned i = 0; i < s->fn.inputs; ++i) {
        Iroha_Location key = IrohaInput(&s->fn, i);
        if (key.lane || key.kind == IROHA_LOCATION_FAULT) {
            continue;
        }
        location(s, key, buffer, sizeof buffer);
        unsigned length = (unsigned)strlen(buffer) + 1;
        if (!inputs) {
            printf("  inputs ");
            inputs = 9;
        } else if (inputs + length > 88) {
            printf("\n         ");
            inputs = 9;
        }
        printf(" %s", buffer);
        inputs += length;
    }
    if (inputs) {
        putchar('\n');
    }
    outputs(s, NULL, -1);
    effects(s);
}

static int assign(Session *s, const char *name, const char *text, unsigned width) {
    Binding next = {0};
    if (strlen(name) >= sizeof next.name) {
        return 0;
    }
    strcpy(next.name, name);
    if (!text) {
        for (unsigned i = 0; i < width && i < 512; i += 8) {
            next.words[i / 64] |= (uint64_t)(rand() & 255) << (i % 64);
        }
    } else if (text[0] == '0' && (text[1] == 'x' || text[1] == 'X')) {
        unsigned digits = 0;
        for (size_t i = strlen(text); i > 2;) {
            char c = text[--i];
            if (c == '_') {
                continue;
            }
            int digit = hex(c);
            if (digit < 0 || digits >= COUNT(next.words) * 16) {
                return 0;
            }
            next.words[digits / 16] |= (uint64_t)digit << (digits % 16 * 4);
            ++digits;
        }
        if (!digits) {
            return 0;
        }
    } else if (!number(text, next.words)) {
        return 0;
    }
    Binding *b = binding(s, name);
    if (!b) {
        if (s->bound == COUNT(s->bindings)) {
            return 0;
        }
        b = s->bindings + s->bound++;
    }
    *b = next;
    return 1;
}

static int interact(Session *s, Iroha_Context ctx, const Iroha_Decode_Info *info) {
    char        line[512];
    const char *space = " \t\r\n";
    for (;;) {
        printf("nyasm> ");
        fflush(stdout);
        if (!fgets(line, sizeof line, stdin)) {
            return 1;
        }
        char    *cmd = strtok(line, space);
        char    *a   = strtok(NULL, space);
        char    *b   = strtok(NULL, space);
        uint64_t lane;
        if (!cmd) {
            continue;
        }
        if (equal(cmd, "quit") || equal(cmd, "q")) {
            return 1;
        } else if (equal(cmd, "next") || equal(cmd, "n")) {
            return 0;
        } else if (equal(cmd, "show")) {
            show(s, ctx, info);
        } else if (equal(cmd, "set") && a && b) {
            if (!assign(s, a, b, 0)) {
                puts("Invalid binding");
            }
        } else if (equal(cmd, "unset") && a) {
            Binding *entry = binding(s, a);
            if (entry) {
                *entry = s->bindings[--s->bound];
            }
        } else if (equal(cmd, "clear")) {
            s->bound = 0;
        } else if (equal(cmd, "lanes") && a) {
            outputs(s, a, -1);
        } else if (equal(cmd, "lane") && a && b && number(a, &lane) && lane < UINT16_MAX) {
            outputs(s, b, (int)lane);
        } else if (equal(cmd, "run") || equal(cmd, "random")) {
            if (equal(cmd, "random")) {
                for (unsigned i = 0; i < s->fn.inputs; ++i) {
                    Iroha_Location key = IrohaInput(&s->fn, i);
                    if (key.lane || key.kind == IROHA_LOCATION_FAULT) {
                        continue;
                    }
                    char name[48];
                    location(s, key, name, sizeof name);
                    if (!binding(s, name)) {
                        unsigned width = 64;
                        if (key.kind == IROHA_LOCATION_REGISTER) {
                            width = IrohaRegisterWidth(key.index);
                        }
                        assign(s, name, NULL, width);
                    }
                }
            }
            for (unsigned i = 0; i < s->bound; ++i) {
                const Binding *entry = s->bindings + i;
                unsigned       j     = COUNT(entry->words) - 1;
                while (j && !entry->words[j]) {
                    --j;
                }
                printf("  %s = 0x%" PRIx64, entry->name, entry->words[j]);
                while (j) {
                    printf("%016" PRIx64, entry->words[--j]);
                }
                putchar('\n');
            }
            outputs(s, NULL, -1);
            effects(s);
        } else if (equal(cmd, "expr") && a && number(a, &lane) && lane && lane <= s->fn.count) {
            Iroha_Expression e = IrohaExpression(&s->fn, (unsigned)lane);
            printf("  #%" PRIu64 "  width=%u  op=%u  x=%u y=%u z=%u  ", lane, e.width, e.op, e.x, e.y, e.z);
            expression(s, (unsigned)lane, 9);
            putchar('\n');
        } else {
            puts("set NAME VALUE | unset NAME | clear | run | random | lanes NAME | lane N NAME | expr ID "
                 "| show | next | quit");
        }
    }
}

static int inspect(Session *s, const Iroha_Context *ctx, const uint8_t *code, unsigned size,
                   int interactive) {
    for (unsigned at = 0; at < size;) {
        Iroha_Instruction inst;
        Iroha_Decode_Info info;
        Iroha_Error       error = IrohaDecodeEx(ctx, at, code + at, size - at, &inst, &info);
        if (error) {
            fprintf(stderr, "Decode failed at byte %u (%s)\n", at, error_names[error]);
            return 1;
        }
        s->step  = IrohaDecodedStep(&inst, &info);
        s->bound = 0;
        if (!lift(s)) {
            fputs("Cannot allocate symbolic workspace\n", stderr);
            return 1;
        }
        show(s, *ctx, &info);
        if (interactive && interact(s, *ctx, &info)) {
            break;
        }
        at += inst.size;
    }
    return 0;
}

int main(int argc, char **argv) {
    static const uint8_t sample[] = {
        0xf0, 0x48, 0x0f, 0xc1, 0x54, 0x8b, 0x20, 0x62, 0xf3, 0xf5,
        0x59, 0xce, 0x40, 0x01, 0x05, 0xf3, 0x0f, 0x1b, 0x04, 0x24,
    };
    static const struct {
        const char        *option;
        Iroha_Architecture arch;
        unsigned           bits;
        unsigned           thumb;
        uint8_t            example[4];
    } modes[] = {
        {"-64", IROHA_X86, 64, 0, {0}},
        {"-32", IROHA_X86, 32, 0, {0x01, 0xd8, 0x5d, 0xc3}},
        {"-16", IROHA_X86, 16, 0, {0x01, 0xd8, 0x5d, 0xc3}},
        {"-a64", IROHA_ARM, 64, 0, {0x00, 0x04, 0x00, 0x91}},
        {"-a32", IROHA_ARM, 32, 0, {0x01, 0x00, 0x80, 0xe2}},
        {"-thumb", IROHA_ARM, 32, 1, {0x01, 0x30, 0x70, 0x47}},
        {"-rv32", IROHA_RISCV, 32, 0, {0x13, 0x05, 0x15, 0x00}},
        {"-rv64", IROHA_RISCV, 64, 0, {0x13, 0x05, 0x15, 0x00}},
    };
    color         = TERMINAL() && !getenv("NO_COLOR");
    unsigned mode = 0;
    for (int i = 1; i < argc; ++i) {
        for (unsigned j = 0; j < COUNT(modes); ++j) {
            if (equal(argv[i], modes[j].option)) {
                mode = j;
            }
        }
    }
    Iroha_Context ctx = {
        .arch        = modes[mode].arch,
        .bitness     = modes[mode].bits,
        .thumb       = modes[mode].thumb,
        .has_address = 1,
        .image_base  = 0x401000,
        .vl          = 8,
        .vsew        = 2,
    };
    uint8_t  code[4096];
    unsigned size        = 0;
    int      interactive = 0;
    for (int i = 1; i < argc; ++i) {
        char *arg    = argv[i];
        char *equals = strchr(arg, '=');
        if (equal(arg, "-h") || equal(arg, "--help")) {
            puts("info [-16|-32|-64|-a32|-thumb|-a64|-rv32|-rv64] [-i] [FEATURE=VALUE] [HEX ...]");
            return 0;
        }
        if (equal(arg, "-i")) {
            interactive = 1;
        } else if (equal(arg, modes[mode].option)) {
            continue;
        } else if (equals) {
            if (!feature(&ctx, arg, equals)) {
                fprintf(stderr, "Invalid feature setting for %s\n", arg);
                return 1;
            }
        } else {
            if (arg[0] == '0' && (arg[1] == 'x' || arg[1] == 'X')) {
                arg += 2;
            }
            unsigned start = size;
            while (*arg) {
                if (isspace((unsigned char)*arg)) {
                    ++arg;
                    continue;
                }
                int high = hex(arg[0]);
                int low  = hex(arg[1]);
                if (high < 0 || low < 0 || size == sizeof code) {
                    fprintf(stderr, "Invalid byte stream at %s\n", arg);
                    return 1;
                }
                code[size++] = (uint8_t)(high * 16 + low);
                arg += 2;
            }
            if (size == start) {
                fputs("Expected hexadecimal bytes\n", stderr);
                return 1;
            }
        }
    }
    const uint8_t *stream = code;
    if (!size) {
        stream = sample;
        size   = sizeof sample;
        if (mode) {
            stream = modes[mode].example;
            size   = sizeof modes[mode].example;
        }
    }
    Session session = {0};
    int     status  = inspect(&session, &ctx, stream, size, interactive);
    free(session.values);
    free(session.work.scratch.words);
    free(session.work.result.words);
    return status;
}
