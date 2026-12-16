#ifndef IROHA_H
#define IROHA_H

#include <stddef.h>
#include <stdint.h>
#include "impl/enums.inc"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum Iroha_Status {
    IROHA_UNAVAILABLE       = 0,
    IROHA_OK                = 1,
    IROHA_INVALID           = 2,
    IROHA_MISSING_SEMANTICS = 3,
    IROHA_NEED_SCRATCH      = 4,
    IROHA_NEED_RESULT       = 5,
    IROHA_LIMIT             = 6,
    IROHA_PARTIAL           = 7,
    IROHA_NO_EXIT           = 8,
} Iroha_Status;

enum { IROHA_UNSIZED = 255 };

typedef struct Iroha_Value {
    uint64_t bits;
    uint8_t  width;
} Iroha_Value;

typedef struct Iroha_Buffer {
    uint64_t *words;
    size_t    capacity;
} Iroha_Buffer;

typedef struct Iroha_Workspace {
    Iroha_Buffer scratch;
    Iroha_Buffer result;
} Iroha_Workspace;

typedef enum Iroha_Type_Kind {
    IROHA_TYPE_UNKNOWN  = 0,
    IROHA_TYPE_BITS     = 1,
    IROHA_TYPE_BOOL     = 2,
    IROHA_TYPE_UNSIGNED = 3,
    IROHA_TYPE_SIGNED   = 4,
    IROHA_TYPE_FLOAT    = 5,
    IROHA_TYPE_ADDRESS  = 6,
} Iroha_Type_Kind;

typedef struct Iroha_Type {
    uint32_t kind;
    uint32_t width;
    uint32_t lanes;
} Iroha_Type;

typedef enum Iroha_Location_Kind {
    IROHA_LOCATION_NONE        = 0,
    IROHA_LOCATION_SOURCE      = 1,
    IROHA_LOCATION_DESTINATION = 2,
    IROHA_LOCATION_STATE       = 3,
    IROHA_LOCATION_REGISTER    = 4,
    IROHA_LOCATION_ADDRESS     = 5,
    IROHA_LOCATION_MEMORY      = 6,
    IROHA_LOCATION_FAULT       = 7,
    IROHA_LOCATION_FIELD       = 8,
    IROHA_LOCATION_EXPRESSION  = 9,
    IROHA_LOCATION_MEMBER      = 10,
} Iroha_Location_Kind;

typedef struct Iroha_Location {
    uint32_t kind;
    uint32_t index;
    uint32_t lane;
} Iroha_Location;

typedef struct Iroha_Input {
    Iroha_Location location;
    Iroha_Value    value;
} Iroha_Input;

typedef struct Iroha_Read {
    Iroha_Location location;
    uint32_t       width;
    uint32_t       space;
    Iroha_Service  service;
    Iroha_Value    address;
    Iroha_Value    segment;
    uint64_t       iteration;
} Iroha_Read;

typedef Iroha_Value (*Iroha_Reader)(void *context, const Iroha_Read *request);

typedef enum Iroha_Mask_Mode {
    IROHA_MASK_MODE_NONE            = 0,
    IROHA_MASK_MODE_MERGING         = 1,
    IROHA_MASK_MODE_ZEROING         = 2,
    IROHA_MASK_MODE_CONTROL         = 3,
    IROHA_MASK_MODE_CONTROL_ZEROING = 4,
} Iroha_Mask_Mode;

typedef struct Iroha_Operand_View {
    uint32_t reg;
    uint32_t width;
    uint32_t lanes;
    uint16_t base;
    uint16_t index;
    uint16_t segment_reg;
    uint16_t selector;
    uint16_t mask;
    uint8_t  scale;
    uint8_t  index_shift;
    uint8_t  index_kind;
    uint8_t  address;
    uint8_t  immediate;
    uint8_t  flags;
    uint8_t  encoded_bits;
    uint8_t  segment;
    uint8_t  broadcast;
    uint8_t  broadcast_from;
    uint8_t  rounding;
    uint8_t  sae;
    uint8_t  zeroing;
    uint8_t  swizzle;
    uint8_t  conversion;
    uint8_t  eviction_hint;
    uint8_t  pack;
    uint8_t  static_broadcast;
    uint8_t  mask_mode;
    uint64_t value;
    uint64_t raw;
} Iroha_Operand_View;

typedef struct Iroha_Query {
    uint32_t                  width;
    const Iroha_Input        *inputs;
    uint32_t                  count;
    uint32_t                  limit;
    uint32_t                  lanes;
    uint32_t                  address_width;
    uint32_t                  stack_width;
    const Iroha_Operand_View *operands;
    uint32_t                  operand_count;
} Iroha_Query;

enum {
    IROHA_EXPR_INPUT       = 256,
    IROHA_EXPR_UNKNOWN     = 257,
    IROHA_EXPR_PARITY      = 258,
    IROHA_EXPR_INSERT      = 259,
    IROHA_EXPR_LOAD        = 260,
    IROHA_EXPR_POPCNT      = 272,
    IROHA_EXPR_LEADZ       = 273,
    IROHA_EXPR_TRAILZ      = 274,
    IROHA_EXPR_ROL         = 275,
    IROHA_EXPR_ROR         = 276,
    IROHA_EXPR_SAR         = 277,
    IROHA_EXPR_SDIV        = 278,
    IROHA_EXPR_SREM        = 279,
    IROHA_EXPR_DIVSTEP     = 280,
    IROHA_EXPR_REMSTEP     = 281,
    IROHA_EXPR_ARGUMENT    = 282,
    IROHA_EXPR_PROJECT     = 283,
    IROHA_EXPR_TABLE       = 284,
    IROHA_EXPR_LOOKUP      = 285,
    IROHA_EXPR_UPDATE      = 286,
    IROHA_EXPR_DEFINED     = 287,
    IROHA_EXPR_ITERATION   = 288,
    IROHA_EXPR_PARAMETER   = 289,
    IROHA_EXPR_EXIT        = 290,
    IROHA_EXPR_END         = 291,
    IROHA_EXPR_CELL        = 292,
    IROHA_EXPR_BUFFER      = 293,
    IROHA_EXPR_DEPOSIT     = 294,
    IROHA_EXPR_FINISH      = 295,
    IROHA_EXPR_WINDOW      = 296,
    IROHA_EXPR_PRODUCT     = 300,
    IROHA_EXPR_UREM        = 301,
    IROHA_EXPR_ACCUMULATOR = 302,
    IROHA_EXPR_MODULUS     = 303,
    IROHA_EXPR_POWMOD      = 304,
    IROHA_EXPR_MONTGOMERY  = 305,
};

typedef struct Iroha_Expression {
    uint32_t op;
    uint32_t width;
    uint32_t x;
    uint32_t y;
    uint32_t z;
    uint32_t kind;
    uint64_t bits;
} Iroha_Expression;

typedef struct Iroha_Output {
    uint32_t status;
    uint32_t value;
    uint32_t written;
    uint32_t defined;
    uint32_t completion;
    uint32_t mask;
    uint32_t lanes;
} Iroha_Output;

typedef enum Iroha_Effect_Kind {
    IROHA_LOAD        = 1,
    IROHA_STORE       = 2,
    IROHA_TOUCH_READ  = 3,
    IROHA_TOUCH_WRITE = 4,
    IROHA_COMMIT      = 5,
    IROHA_EVENT       = 6,
} Iroha_Effect_Kind;

typedef struct Iroha_Memory_Effect {
    uint32_t space;
    uint32_t value;
    uint16_t address;
    uint16_t segment;
    uint16_t guard;
    uint16_t fault;
    uint16_t lanes;
    uint16_t operand;
    uint16_t last_expression;
    uint8_t  width;
    uint8_t  kind;
} Iroha_Memory_Effect;

typedef struct Iroha_Form_Layout {
    uint32_t word;
    uint8_t  width;
    uint8_t  vl;
    uint8_t  vsew;
    uint8_t  bound;
} Iroha_Form_Layout;

typedef struct Iroha_Function {
    uint32_t        status;
    uint32_t        count;
    uint32_t        outputs;
    uint32_t        inputs;
    uint32_t        rows;
    uint32_t        effects;
    uint32_t        completion;
    size_t          scratch_words;
    size_t          result_words;
    const uint64_t *words;
    uint32_t        regions;
    Iroha_Form_Layout layout;
} Iroha_Function;

typedef struct Iroha_Region {
    uint32_t guard;
    uint32_t first;
    uint32_t last;
    uint32_t index;
    uint32_t completion;
    uint32_t end;
    uint32_t first_effect;
    uint32_t effects;
    uint32_t carries;
} Iroha_Region;

typedef struct Iroha_Phi {
    uint32_t initial;
    uint32_t parameter;
    uint32_t next;
    uint32_t exit;
} Iroha_Phi;

typedef struct Iroha_Carry {
    Iroha_Location location;
    Iroha_Phi      value;
    Iroha_Phi      mask;
} Iroha_Carry;

typedef void (*Iroha_Sink)(void *context, uint32_t effect, uint64_t iteration,
                           const Iroha_Value *slots);

typedef struct Iroha_Evaluation {
    const Iroha_Input *inputs;
    uint32_t           count;
    Iroha_Value       *slots;
    uint32_t           capacity;
    Iroha_Reader       read;
    Iroha_Sink         sink;
    void              *context;
    uint32_t           region;
    uint64_t           iteration;
} Iroha_Evaluation;

static inline Iroha_Location IrohaSource(uint32_t index) {
    Iroha_Location location = {IROHA_LOCATION_SOURCE, index, 0};
    return location;
}

static inline Iroha_Location IrohaDestination(uint32_t index) {
    Iroha_Location location = {IROHA_LOCATION_DESTINATION, index, 0};
    return location;
}

static inline Iroha_Location IrohaState(uint32_t symbol) {
    Iroha_Location location = {IROHA_LOCATION_STATE, symbol, 0};
    return location;
}

static inline Iroha_Location IrohaField(uint32_t step, uint32_t symbol) {
    Iroha_Location location = {IROHA_LOCATION_FIELD, step * IROHA_SYMBOL_COUNT + symbol, 0};
    return location;
}

static inline Iroha_Location IrohaPhysical(uint32_t reg) {
    Iroha_Location location = {IROHA_LOCATION_REGISTER, reg, 0};
    return location;
}

static inline Iroha_Location IrohaAddress(uint32_t operand) {
    Iroha_Location location = {IROHA_LOCATION_ADDRESS, operand, 0};
    return location;
}

static inline Iroha_Location IrohaMember(uint32_t operand, uint32_t symbol) {
    Iroha_Location location = {0, 0, 0};
    if (symbol < IROHA_SYMBOL_COUNT && operand <= (UINT32_MAX - symbol) / IROHA_SYMBOL_COUNT) {
        location.kind  = IROHA_LOCATION_MEMBER;
        location.index = operand * IROHA_SYMBOL_COUNT + symbol;
    }
    return location;
}

static inline Iroha_Location IrohaMemory(uint32_t effect) {
    Iroha_Location location = {IROHA_LOCATION_MEMORY, effect, 0};
    return location;
}

static inline Iroha_Location IrohaFault(uint32_t effect) {
    Iroha_Location location = {IROHA_LOCATION_FAULT, effect, 0};
    return location;
}

static inline Iroha_Location IrohaLane(Iroha_Location location, uint32_t lane) {
    location.lane = lane;
    return location;
}

Iroha_Function IrohaSymbolicForm(int iform, const Iroha_Query *query,
                                 const Iroha_Location *requested, uint32_t count,
                                 const Iroha_Workspace *workspace);

Iroha_Output        IrohaOutputLane(const Iroha_Function *fn, uint32_t index, uint32_t lane);
Iroha_Memory_Effect IrohaEffectLane(const Iroha_Function *fn, uint32_t index, uint32_t lane);
Iroha_Expression    IrohaExpression(const Iroha_Function *fn, uint32_t id);
uint32_t            IrohaTableEntry(const Iroha_Function *fn, uint32_t id, uint32_t lane);
Iroha_Type          IrohaExpressionType(const Iroha_Function *fn, uint32_t id);
Iroha_Location      IrohaInput(const Iroha_Function *fn, uint32_t index);
Iroha_Region        IrohaRegion(const Iroha_Function *fn, uint32_t region);
Iroha_Carry         IrohaCarry(const Iroha_Function *fn, uint32_t region, uint32_t index);

uint32_t IrohaEvaluateSteps(const Iroha_Function *fn, Iroha_Evaluation *eval, uint64_t iterations);
uint32_t IrohaEvaluate(const Iroha_Function *fn, const Iroha_Input *inputs, uint32_t count,
                       Iroha_Value *slots, uint32_t capacity);
uint32_t IrohaEvaluateWith(const Iroha_Function *fn, const Iroha_Input *inputs, uint32_t count,
                           Iroha_Value *slots, uint32_t capacity, Iroha_Reader read, void *context);

static inline Iroha_Output IrohaOutput(const Iroha_Function *fn, uint32_t index) {
    return IrohaOutputLane(fn, index, 0);
}

static inline Iroha_Memory_Effect IrohaEffect(const Iroha_Function *fn, uint32_t index) {
    return IrohaEffectLane(fn, index, 0);
}

#define IROHA_INLINE_BYTES 12u

typedef uint16_t Iroha_Detail;

typedef struct Iroha_Instruction {
    uint32_t ea;
    uint16_t size;
    uint16_t form;
    union {
        uint8_t bytes[IROHA_INLINE_BYTES];
        uint8_t borrowed[sizeof(const uint8_t *)];
    };
} Iroha_Instruction;

typedef enum Iroha_Truth {
    IROHA_UNKNOWN = 0,
    IROHA_NO      = 1,
    IROHA_YES     = 2,
} Iroha_Truth;

enum {
    IROHA_BITS_16  = 1,
    IROHA_BITS_32  = 2,
    IROHA_BITS_64  = 4,
    IROHA_BITS_128 = 8,
};

typedef enum Iroha_Architecture {
    IROHA_X86        = 0,
    IROHA_ARM        = 1,
    IROHA_RISCV      = 2,
    IROHA_ARCH_COUNT = 3,
} Iroha_Architecture;

enum {
    IROHA_X86_IFORM_START   = 0,
    IROHA_X86_IFORM_COUNT   = 10620,
    IROHA_ARM_IFORM_START   = 10620,
    IROHA_ARM_IFORM_COUNT   = 6241,
    IROHA_RISCV_IFORM_START = 16861,
    IROHA_RISCV_IFORM_COUNT = 3071,
    IROHA_IFORM_COUNT       = 19932,
    IROHA_IFORM_INVALID     = -1,
};

typedef struct Iroha_Routine {
    uint32_t offset;
    uint16_t size;
    uint16_t slots;
    uint8_t  arity;
    uint8_t  kind;
    uint16_t node_count;
} Iroha_Routine;

enum {
    IROHA_NODE_VALUE = 1,
    IROHA_NODE_WIDE  = 2,
};

typedef struct Iroha_Node {
    uint64_t a;
    uint32_t b;
    uint32_t target;
    uint16_t offset;
    uint16_t length;
    uint16_t begin;
    uint16_t first;
    uint16_t next;
    uint16_t parent;
    uint16_t arity;
    uint8_t  op;
    uint8_t  flags;
} Iroha_Node;

typedef struct Iroha_Graph {
    Iroha_Routine     routine;
    const Iroha_Node *nodes;
    uint32_t          count;
} Iroha_Graph;

typedef struct Iroha_Decoded {
    uint32_t    status;
    uint32_t    required;
    Iroha_Graph graph;
} Iroha_Decoded;

Iroha_Decoded IrohaIR(const Iroha_Instruction *inst, Iroha_Node *nodes, uint32_t capacity);
Iroha_Decoded IrohaRoutine(uint32_t id, Iroha_Node *nodes, uint32_t capacity);
int           IrohaValidIR(const Iroha_Graph *graph, uint32_t capacity);

Iroha_Value IrohaEvaluateIR(const Iroha_Graph *graph, uint32_t root, Iroha_Value *values,
                            uint32_t capacity);

int IrohaEvaluateLanes(Iroha_Op op, unsigned width, uint64_t *out, const uint64_t *x,
                       const uint64_t *y, uint32_t count);

typedef enum Iroha_Operand_Kind {
    IROHA_OPERAND_KIND_NONE  = 0,
    IROHA_OPERAND_KIND_REL   = 1,
    IROHA_OPERAND_KIND_REG   = 2,
    IROHA_OPERAND_KIND_MEM   = 3,
    IROHA_OPERAND_KIND_ABS   = 4,
    IROHA_OPERAND_KIND_PTR   = 5,
    IROHA_OPERAND_KIND_IMM   = 6,
    IROHA_OPERAND_KIND_DFV   = 7,
    IROHA_OPERAND_KIND_AGEN  = 8,
    IROHA_OPERAND_KIND_COUNT = 9,
} Iroha_Operand_Kind;

typedef enum Iroha_Visibility {
    IROHA_VISIBILITY_NONE       = 0,
    IROHA_VISIBILITY_EXPLICIT   = 1,
    IROHA_VISIBILITY_SUPPRESSED = 2,
    IROHA_VISIBILITY_IMPLICIT   = 3,
    IROHA_VISIBILITY_COUNT      = 4,
} Iroha_Visibility;

#define IROHA_MAX_OPERANDS 12u

typedef struct Iroha_Fields {
    uint32_t bitness;
    uint32_t aaa;
    uint32_t z;
    uint32_t operand_size;
    uint32_t nesting_level;
    uint32_t Q;
    uint32_t W;
    uint32_t Rt;
    uint32_t rd;
    uint32_t rs1;
    uint32_t uimm;
    uint32_t vm;
    uint32_t wd;
    uint32_t word;
    uint16_t segment_reg;
    uint8_t  lock;
    uint8_t  osz;
    uint8_t  asz;
    uint8_t  rex;
    uint8_t  rex2;
    uint8_t  mod;
    uint8_t  reg;
    uint8_t  rm;
    uint8_t  pp;
    uint8_t  vl;
    uint8_t  nd;
    uint8_t  nf;
    uint8_t  rep;
    uint8_t  w;
    uint8_t  evex_b;
    uint8_t  mvex_sss;
    uint8_t  mvex_eh;
    uint8_t  scc;
    uint8_t  branch_hint;
    uint8_t  no_track;
    uint32_t vlen;
} Iroha_Fields;

typedef enum Iroha_Segment_Kind {
    IROHA_SEGMENT_PREFIX,
    IROHA_SEGMENT_REX,
    IROHA_SEGMENT_REX2,
    IROHA_SEGMENT_VEX,
    IROHA_SEGMENT_EVEX,
    IROHA_SEGMENT_XOP,
    IROHA_SEGMENT_MVEX,
    IROHA_SEGMENT_ESCAPE,
    IROHA_SEGMENT_OPCODE,
    IROHA_SEGMENT_MODRM,
    IROHA_SEGMENT_SIB,
    IROHA_SEGMENT_DISPLACEMENT,
    IROHA_SEGMENT_IMMEDIATE,
    IROHA_SEGMENT_WORD,
    IROHA_SEGMENT_COUNT
} Iroha_Segment_Kind;

typedef struct Iroha_Segment {
    uint8_t kind;
    uint8_t offset;
    uint8_t size;
} Iroha_Segment;

typedef struct Iroha_Decode_Info {
    Iroha_Operand_View operands[IROHA_MAX_OPERANDS];
    Iroha_Segment      segments[16];
    uint8_t            operand_count;
    uint8_t            total_count;
    uint8_t            segment_count;
    uint16_t           width;
    uint16_t           address_width;
    uint16_t           stack_width;
    Iroha_Fields       fields;
} Iroha_Decode_Info;

typedef struct Iroha_Match {
    uint16_t     form;
    uint16_t     size;
    uint16_t     encoding;
    Iroha_Fields fields;
} Iroha_Match;

struct Iroha_Context;
typedef Iroha_Error (*Iroha_Decoder)(const struct Iroha_Context *ctx, uint32_t ea,
                                     const uint8_t *text, size_t length, Iroha_Match *match,
                                     Iroha_Decode_Info *info);

enum {
    IROHA_READ              = 1,
    IROHA_WRITE             = 2,
    IROHA_CONDITIONAL_READ  = 4,
    IROHA_CONDITIONAL_WRITE = 8,
    IROHA_ESCAPE_IMPLIED    = 1,
    IROHA_ESCAPE_LAST       = 2,
    IROHA_ESCAPE_FIXED_MAP  = 4,
    IROHA_ERROR_WEAK        = 1,
    IROHA_ERROR_ENCODABLE   = 2
};

typedef struct Iroha_Operand_Info {
    uint32_t     bits;
    uint32_t     stride;
    uint16_t     reg;
    uint16_t     reg_class;
    uint16_t     bank;
    uint16_t     source;
    uint32_t     count;
    uint8_t      kind;
    uint8_t      visibility;
    uint8_t      access;
    Iroha_Detail attributes;
    uint16_t     name;
    uint16_t     slot;
} Iroha_Operand_Info;

typedef enum Iroha_Memory_Order {
    IROHA_ORDER_NONE,
    IROHA_ORDER_RELAXED,
    IROHA_ORDER_ACQUIRE,
    IROHA_ORDER_RELEASE,
    IROHA_ORDER_ACQ_REL,
    IROHA_ORDER_SEQ_CST
} Iroha_Memory_Order;

typedef struct Iroha_Memory_Info {
    Iroha_Memory_Order order;
    uint32_t           atomic_bytes;
    uint32_t           alignment;
    uint8_t            exclusive;
    uint8_t            misalignable;
    uint8_t            nontemporal;
} Iroha_Memory_Info;

struct Iroha_Step;
Iroha_Memory_Info IrohaOperandMemory(const struct Iroha_Step *step, unsigned index);

typedef struct Iroha_Access_Map {
    uint16_t read;
    uint16_t write;
    uint16_t conditional_read;
    uint16_t conditional_write;
    uint16_t visible;
    uint8_t  count;
    uint8_t  visible_count;
} Iroha_Access_Map;

typedef struct Iroha_Map {
    uint16_t space;
    uint16_t selector;
    uint16_t encodings;
    uint16_t rules;
} Iroha_Map;

typedef struct Iroha_Constraint {
    unsigned     arch;
    unsigned     error;
    unsigned     stage;
    unsigned     attached;
    Iroha_Detail when;
} Iroha_Constraint;

typedef struct Iroha_Escape_Info {
    unsigned     arch;
    unsigned     code;
    unsigned     size;
    unsigned     space;
    unsigned     map;
    unsigned     flags;
    unsigned     units;
    unsigned     mask;
    unsigned     next;
    Iroha_Detail when;
} Iroha_Escape_Info;

enum {
    IROHA_X86_REG_START   = 1,
    IROHA_X86_REG_COUNT   = 1098,
    IROHA_ARM_REG_START   = 1099,
    IROHA_ARM_REG_COUNT   = 12372,
    IROHA_RISCV_REG_START = 13471,
    IROHA_RISCV_REG_COUNT = 1292,
};

typedef enum Iroha_Register_Flag {
    IROHA_REG_ZERO_EXTEND  = 1,
    IROHA_REG_IGNORE_WRITE = 2,
    IROHA_REG_STATE        = 4,
    IROHA_REG_PSEUDO       = 8,
    IROHA_REG_DYNAMIC      = 16,
    IROHA_REG_SCALABLE     = 32,
} Iroha_Register_Flag;

typedef struct Iroha_Register {
    uint32_t bits;
    uint32_t number;
    uint16_t base;
    uint16_t offset;
    uint8_t  arch;
    uint8_t  reg_class;
    uint8_t  file;
    uint8_t  flags;
} Iroha_Register;

Iroha_Register IrohaRegister(uint32_t reg);
unsigned       IrohaRegisterWidth(uint32_t reg);
int            IrohaRegistersOverlap(uint32_t left, uint32_t right);

Iroha_Physical IrohaRegisterAlias(uint32_t reg, unsigned width, unsigned offset);
Iroha_Physical IrohaPromoteRegister(uint32_t reg, unsigned width);
Iroha_Physical IrohaDemoteRegister(uint32_t reg, unsigned width);

#define IROHA_FLAG_X86_CF UINT64_C(0x1)
#define IROHA_FLAG_X86_PF UINT64_C(0x4)
#define IROHA_FLAG_X86_AF UINT64_C(0x10)
#define IROHA_FLAG_X86_ZF UINT64_C(0x40)
#define IROHA_FLAG_X86_SF UINT64_C(0x80)
#define IROHA_FLAG_X86_OF UINT64_C(0x800)
#define IROHA_FLAG_X86_DF UINT64_C(0x400)
#define IROHA_FLAG_X86_TF UINT64_C(0x100)
#define IROHA_FLAG_X86_IF UINT64_C(0x200)
#define IROHA_FLAG_X86_IOPL UINT64_C(0x3000)
#define IROHA_FLAG_X86_NT UINT64_C(0x4000)
#define IROHA_FLAG_X86_RF UINT64_C(0x10000)
#define IROHA_FLAG_X86_VM UINT64_C(0x20000)
#define IROHA_FLAG_X86_AC UINT64_C(0x40000)
#define IROHA_FLAG_X86_ID UINT64_C(0x200000)
#define IROHA_FLAG_X86_MD UINT64_C(0x8000)
#define IROHA_FLAG_X86_PADLOCK_LOADED UINT64_C(0x40000000)
#define IROHA_FLAG_X86_VIF UINT64_C(0x80000)
#define IROHA_FLAG_X86_VIP UINT64_C(0x100000)

#define IROHA_FLAG_ARM_C UINT64_C(0x80000000)
#define IROHA_FLAG_ARM_N UINT64_C(0x100000000)
#define IROHA_FLAG_ARM_V UINT64_C(0x200000000)
#define IROHA_FLAG_ARM_Z UINT64_C(0x400000000)
#define IROHA_FLAG_ARM_GE UINT64_C(0x7800000000)
#define IROHA_FLAG_ARM_Q UINT64_C(0x8000000000)

#define IROHA_FLAG_RISCV_NV UINT64_C(0x10000000000)
#define IROHA_FLAG_RISCV_OF UINT64_C(0x20000000000)
#define IROHA_FLAG_RISCV_UF UINT64_C(0x40000000000)
#define IROHA_FLAG_RISCV_NX UINT64_C(0x80000000000)
#define IROHA_FLAG_RISCV_INPUTDENORM UINT64_C(0x100000000000)
#define IROHA_FLAG_RISCV_DZ UINT64_C(0x200000000000)
#define IROHA_FLAG_RISCV_VXSAT UINT64_C(0x400000000000)
#define IROHA_FLAG_RISCV_TH_VXSAT UINT64_C(0x800000000000)

typedef struct Iroha_Flags {
    uint64_t read;
    uint64_t write;
    uint64_t tested;
    uint64_t set;
    uint64_t cleared;
    uint64_t undefined;
    uint64_t modified;
    uint64_t unspecified;
    uint64_t conditional_read;
    uint64_t conditional_write;
} Iroha_Flags;

Iroha_Flags    IrohaFlags(const Iroha_Instruction *inst);
Iroha_Flags    IrohaFlagsFor(const Iroha_Instruction *inst, Iroha_Flag_Scope scope, unsigned width,
                             uint64_t count);
int            IrohaFlagsSuppressed(const Iroha_Instruction *inst);
Iroha_Location IrohaFlagState(uint64_t flag);

#define IROHA_FEATURE_WORDS 24

typedef struct Iroha_Features {
    uint64_t words[IROHA_FEATURE_WORDS];
} Iroha_Features;

enum {
    IROHA_ENCODING_ALTERNATE  = 1,
    IROHA_ENCODING_OPCODE     = 2,
    IROHA_ENCODING_OPCODE_REG = 4,
    IROHA_MODRM_NONE          = 0,
    IROHA_MODRM_NO            = 1,
    IROHA_MODRM_YES           = 2,
    IROHA_MODRM_IGNORE_MOD    = 3,
};

typedef struct Iroha_Encoding_Info {
    uint32_t     mask;
    uint32_t     match;
    uint32_t     should_mask;
    uint32_t     should_match;
    Iroha_Detail guard;
    Iroha_Detail attributes;
    unsigned     first_slice;
    unsigned     slices;
    unsigned     modrm;
    unsigned     flags;
} Iroha_Encoding_Info;

typedef struct Iroha_Field_Slice {
    Iroha_Detail field;
    uint8_t      low;
    uint8_t      shift;
    uint8_t      width;
    uint16_t     symbol;
} Iroha_Field_Slice;

typedef struct Iroha_Candidate_List {
    uint16_t first;
    uint8_t  count;
    uint8_t  direct;
} Iroha_Candidate_List;

typedef struct Iroha_Opcode_Candidate {
    int      form;
    unsigned encoding;
} Iroha_Opcode_Candidate;

Iroha_Encoding_Info IrohaEncoding(const Iroha_Instruction *inst, unsigned index);
Iroha_Field_Slice   IrohaSlice(const Iroha_Encoding_Info *encoding, unsigned index);

Iroha_Candidate_List   IrohaWordCandidates(Iroha_Space space, uint32_t word);
Iroha_Candidate_List   IrohaCandidates(Iroha_Space space, unsigned selector, unsigned opcode,
                                       const Iroha_Fields *fields);
Iroha_Opcode_Candidate IrohaCandidate(Iroha_Candidate_List list, unsigned index);

#define IROHA_MAX_CANDIDATES 16u

typedef enum Iroha_Syntax_Kind {
    IROHA_SYNTAX_KIND_NONE    = 0,
    IROHA_SYNTAX_KIND_VARIANT = 1,
    IROHA_SYNTAX_KIND_ALIAS   = 2,
    IROHA_SYNTAX_KIND_ACCEPT  = 3,
    IROHA_SYNTAX_KIND_HINT    = 4,
    IROHA_SYNTAX_KIND_UNSEEN  = 5,
} Iroha_Syntax_Kind;

typedef struct Iroha_Syntax {
    unsigned          count;
    Iroha_Syntax_Kind kind;
    Iroha_Detail      when;
    Iroha_Detail      key[2];
    Iroha_Detail      value[2];
} Iroha_Syntax;

Iroha_Detail IrohaDialects(unsigned arch);
Iroha_Detail IrohaDefaultDialect(unsigned arch);
Iroha_Syntax IrohaSyntax(const Iroha_Instruction *inst, unsigned index);
size_t       IrohaRegisterName(uint32_t reg, int abi, char *buffer, size_t capacity);

typedef enum Iroha_Custom {
    IROHA_CUSTOM_NONE      = 0,
    IROHA_CUSTOM_THEAD     = 1,
    IROHA_CUSTOM_ANDES     = 2,
    IROHA_CUSTOM_SIFIVE    = 3,
    IROHA_CUSTOM_VENTANA   = 4,
    IROHA_CUSTOM_MIPS      = 5,
    IROHA_CUSTOM_SPACEMIT  = 6,
    IROHA_CUSTOM_ESPRESSIF = 7,
    IROHA_CUSTOM_OPENHW    = 8,
    IROHA_CUSTOM_PULP      = 9,
    IROHA_CUSTOM_ESPERANTO = 10,
    IROHA_CUSTOM_COUNT     = 11,
} Iroha_Custom;

typedef enum Iroha_Dialect {
    IROHA_DIALECT_DEFAULT     = 0,
    IROHA_DIALECT_X86_INTEL   = 1241,
    IROHA_DIALECT_X86_ATT     = 1309,
    IROHA_DIALECT_X86_IROHA   = 1323,
    IROHA_DIALECT_ARM_ARM     = 1403,
    IROHA_DIALECT_ARM_IROHA   = 1323,
    IROHA_DIALECT_RISCV_GNU   = 1414,
    IROHA_DIALECT_RISCV_IROHA = 1323,
} Iroha_Dialect;

typedef enum Iroha_Table {
    IROHA_TABLE_STREAM     = 0,
    IROHA_TABLE_FIELDS     = 1,
    IROHA_TABLE_RELATIONS  = 2,
    IROHA_TABLE_VALIDITY   = 3,
    IROHA_TABLE_MODES      = 4,
    IROHA_TABLE_POLICIES   = 5,
    IROHA_TABLE_CHOICES    = 6,
    IROHA_TABLE_TYPES      = 7,
    IROHA_TABLE_EXCEPTIONS = 8,
    IROHA_TABLE_COUNT      = 9,
} Iroha_Table;

typedef enum Iroha_Test {
    IROHA_TEST_REGISTER    = 256,
    IROHA_TEST_FIELD       = 257,
    IROHA_TEST_RELATION    = 258,
    IROHA_TEST_FEATURE     = 259,
    IROHA_TEST_REQUIREMENT = 260,
    IROHA_TEST_PLACE       = 261,
    IROHA_TEST_SELECTOR    = 262,
    IROHA_TEST_NONZERO     = 263,
} Iroha_Test;

typedef enum Iroha_Detail_Kind {
    IROHA_NONE,
    IROHA_NULL,
    IROHA_BOOLEAN,
    IROHA_NUMBER,
    IROHA_WORD_VALUE,
    IROHA_TEST,
    IROHA_LIST,
    IROHA_RECORD
} Iroha_Detail_Kind;

typedef struct Iroha_Detail_Info {
    Iroha_Detail_Kind kind;
    uint32_t          count;
    uint64_t          number;
    uint16_t          op;
    Iroha_Detail      x;
    Iroha_Detail      y;
    Iroha_Detail      z;
} Iroha_Detail_Info;

typedef struct Iroha_Pair {
    Iroha_Detail key;
    Iroha_Detail value;
} Iroha_Pair;

typedef struct Iroha_Metadata {
    Iroha_Detail category;
    Iroha_Detail extension;
    Iroha_Detail tags;
    Iroha_Detail group;
    Iroha_Detail events;
} Iroha_Metadata;

Iroha_Detail      IrohaPipeline(unsigned arch, Iroha_Table table);
Iroha_Detail_Info IrohaDetail(Iroha_Detail id);
Iroha_Detail      IrohaAttributes(const Iroha_Instruction *inst);
Iroha_Metadata    IrohaMetadata(const Iroha_Instruction *inst);
Iroha_Pair        IrohaItem(Iroha_Detail id, unsigned index);
size_t            IrohaDetailName(Iroha_Detail id, char *buffer, size_t capacity);

typedef struct Iroha_Forms {
    uint16_t first;
    uint16_t count;
} Iroha_Forms;

typedef struct Iroha_Template {
    Iroha_Encoding_Info encoding;
    Iroha_Map           map;
    Iroha_Access_Map    operands;
} Iroha_Template;

typedef struct Iroha_Step {
    Iroha_Instruction         instruction;
    const Iroha_Operand_View *operands;
    uint32_t                  count;
    uint32_t                  width;
    uint32_t                  address_width;
    uint32_t                  stack_width;
    Iroha_Fields              fields;
    uint32_t                  total_count;
} Iroha_Step;

enum {
    IROHA_OPERAND_SIGNED      = 1,
    IROHA_OPERAND_RELATIVE    = 2,
    IROHA_OPERAND_ABSOLUTE    = 4,
    IROHA_OPERAND_TRANSFORMED = 8,
    IROHA_OPERAND_SUBTRACT    = 16,
    IROHA_OPERAND_MIB         = 32,
    IROHA_OPERAND_VSIB        = 64,
    IROHA_OPERAND_QWORD_INDEX = 128
};

typedef struct Iroha_Encode_Request {
    Iroha_Step     step;
    Iroha_Mnemonic mnemonic;
    Iroha_Detail   attributes;
    Iroha_Space    space;
} Iroha_Encode_Request;

typedef struct Iroha_Encoded {
    uint8_t      *bytes;
    size_t        capacity;
    size_t        size;
    uint16_t      form;
    uint8_t       segment_count;
    Iroha_Segment segments[16];
} Iroha_Encoded;

typedef enum Iroha_Token {
    IROHA_TOKEN_TEXT,
    IROHA_TOKEN_MNEMONIC,
    IROHA_TOKEN_PREFIX,
    IROHA_TOKEN_REGISTER,
    IROHA_TOKEN_NUMBER,
    IROHA_TOKEN_ADDRESS,
    IROHA_TOKEN_SYMBOL,
    IROHA_TOKEN_PUNCTUATION,
    IROHA_TOKEN_DECORATOR
} Iroha_Token;

typedef void (*Iroha_Token_Sink)(void *user, Iroha_Token kind, const char *text, size_t length);
typedef size_t (*Iroha_Resolver)(void *user, uint64_t address, char *text, size_t capacity);

typedef struct Iroha_Text {
    char            *buffer;
    size_t           capacity;
    size_t           size;
    Iroha_Token_Sink token;
    void            *user;
} Iroha_Text;

typedef struct Iroha_Context Iroha_Context;

typedef Iroha_Error (*Iroha_Encoder)(const Iroha_Context *ctx, const Iroha_Encode_Request *request,
                                     const Iroha_Template *layout, Iroha_Encoded *out);
typedef Iroha_Error (*Iroha_Formatter)(const Iroha_Context *ctx, const Iroha_Step *step,
                                       int operand, Iroha_Text *out);

struct Iroha_Context {
    Iroha_Architecture arch;
    unsigned           chip;
    unsigned           bitness;
    unsigned           stack_width;
    Iroha_Features     present;
    Iroha_Features     known;
    uint32_t           policies;
    uint32_t           known_policies;

    unsigned emulation8080;
    unsigned thumb;
    unsigned itstate;

    unsigned custom;
    unsigned frm;
    unsigned vsew;
    unsigned vlmul;
    unsigned altfmt;
    unsigned has_vtype;
    uint64_t vl;
    uint64_t vstart;

    uint64_t       image_base;
    uint8_t        has_address;
    Iroha_Detail   dialect;
    Iroha_Resolver resolve;

    Iroha_Decoder   decode;
    Iroha_Encoder   encode;
    Iroha_Formatter format;
    void           *user;
};

Iroha_Status IrohaSetChip(Iroha_Context *ctx, Iroha_Chip chip, unsigned bitness);
Iroha_Status IrohaSetFeature(Iroha_Context *ctx, Iroha_Feature feature, uint32_t value);
Iroha_Truth  IrohaSupports(const Iroha_Context *ctx, int iform);

Iroha_Error IrohaLength(const Iroha_Context *ctx, const uint8_t *text, size_t length,
                        uint16_t *size);
Iroha_Error IrohaDecode(const Iroha_Context *ctx, uint32_t ea, const uint8_t *text, size_t length,
                        Iroha_Instruction *out);
Iroha_Error IrohaDecodeEx(const Iroha_Context *ctx, uint32_t ea, const uint8_t *text, size_t length,
                          Iroha_Instruction *out, Iroha_Decode_Info *info);
Iroha_Step  IrohaDecodedStep(const Iroha_Instruction *inst, const Iroha_Decode_Info *info);
int         IrohaReadField(const Iroha_Step *step, Iroha_Symbol symbol, uint64_t *value);

Iroha_Error IrohaEncode(const Iroha_Context *ctx, const Iroha_Encode_Request *request,
                        Iroha_Encoded *out);

Iroha_Error IrohaFormat(const Iroha_Context *ctx, const Iroha_Step *step, Iroha_Text *out);
Iroha_Error IrohaFormatOperand(const Iroha_Context *ctx, const Iroha_Step *step, unsigned index,
                               Iroha_Text *out);
Iroha_Error IrohaWriteToken(Iroha_Text *out, Iroha_Token kind, const char *text, size_t length);

const uint8_t *IrohaBytes(const Iroha_Instruction *inst);
Iroha_Mnemonic IrohaMnemonic(const Iroha_Instruction *inst);
size_t         IrohaMnemonicName(Iroha_Mnemonic mnemonic, char *buffer, size_t capacity);
Iroha_Forms    IrohaForms(Iroha_Mnemonic mnemonic);
int            IrohaBaseForm(const Iroha_Instruction *inst);
int            IrohaSelectForm(int form, unsigned encoding, const Iroha_Fields *fields);
unsigned       IrohaEncodingIndex(const Iroha_Instruction *inst);
Iroha_Template IrohaTemplate(const Iroha_Instruction *inst);

Iroha_Access_Map   IrohaAccess(const Iroha_Instruction *inst);
Iroha_Operand_Info IrohaOperand(const Iroha_Instruction *inst, unsigned index, unsigned width);
Iroha_Type         IrohaOperandType(const Iroha_Instruction *inst, unsigned index, unsigned width);
Iroha_Type         IrohaDecodedType(const Iroha_Step *step, unsigned index);
int                IrohaOperandIndex(const Iroha_Instruction *inst, unsigned visible);

Iroha_Map         IrohaMap(const Iroha_Instruction *inst, unsigned encoding);
Iroha_Reject      IrohaRule(const Iroha_Instruction *inst, unsigned encoding, unsigned index);
Iroha_Constraint  IrohaConstraint(Iroha_Reject rule);
Iroha_Escape_Info IrohaEscape(Iroha_Escape id);
unsigned          IrohaErrorFlags(unsigned arch, Iroha_Error error);

Iroha_Function IrohaSymbolic(const Iroha_Step *steps, uint32_t length, const Iroha_Query *query,
                             const Iroha_Location *requested, uint32_t count,
                             const Iroha_Workspace *workspace);

typedef enum Iroha_Prefix_Use {
    IROHA_PREFIX_IGNORED,
    IROHA_PREFIX_EFFECTIVE,
    IROHA_PREFIX_MANDATORY
} Iroha_Prefix_Use;

unsigned IrohaPrefixes(const Iroha_Context *ctx, const Iroha_Instruction *inst,
                       const Iroha_Decode_Info *info, Iroha_Prefix_Use *uses, unsigned capacity);

#ifdef __cplusplus
}
#endif

#endif
