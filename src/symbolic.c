// Iroha instruction database
// The generator compiled me from the Iroha Instruction Database!
// Please don't edit me directly!  >//w//<
// Copyright (c) 2026 pushfq, anakatt, and contributors
// Database tables adapted for C by the Iroha generator.
// SPDX-License-Identifier: CC-BY-4.0
// https://creativecommons.org/licenses/by/4.0/

#include "internal.h"

static const uint32_t iroha_effect_results_bits[] = {
             0,          0,          0,          0,          0,          0, 1631854595,     723968,
             0,          0,          0,          0,          0,          0,          0,          0,
             0,          0,          0,          0,          0,          0,          0,          0,
             0,          0,          0,          0,          0,          0,          0,          0,
             0,          0,          0,          0,          0,          0,          0,          0,
             0,          0,          0,          0,          0,          0,          0,          0,
             0,          0,          0,          0,          0,          0,          0,          0,
             0,          0,          0,          0,          0,          0,          0,          0,
             0,          0,          0,          0,       4096,
};

static const uint8_t iroha_effect_results_rank[] = {
     0,  0,  0,  0,  0,  0,  0,  8, 13, 13, 13, 13, 13, 13, 13, 13,
    13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13,
    13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13,
    13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13,
    13, 13, 13, 13, 13,
};

static const uint32_t iroha_effect_results_data[] = {
     272696344,         42,          0,
};

static inline unsigned iroha_effect_results(unsigned i) {
    return iroha_packed(iroha_effect_results_data, i, 3u);
}

#define IROHA_OPMASK_CLASS 18u
#define IROHA_STAGES_BEFORE 0x1e20000u
#define IROHA_STAGES_AFTER 0x81c0000u
#define IROHA_STAGES_BETWEEN 0x1ffffu
#define IROHA_STAGES_GUEST 0x1fffeu
#define IROHA_STAGES_LENGTH 0x6000000u

static inline unsigned iroha_state_views(unsigned i) {
    return iroha_state_views_data[i];
}

static inline unsigned iroha_field_widths(unsigned i) {
    unsigned page  = i / 8u;
    unsigned lane  = i % 8u;
    unsigned entry = iroha_field_widths_pages[page];
    unsigned width = entry & 15u;
    unsigned bit   = (entry >> 4) * 8u + lane * width;
    unsigned base  = ((entry >> 4) & 0u);
    return base + iroha_bits_at(iroha_field_widths_packed, bit, width);
}

static inline unsigned iroha_space_widths(unsigned i) {
    return iroha_space_widths_data[i];
}

static unsigned iroha_word_field_shift(unsigned key) {
    switch (key) {
    case 4474:
        return 12;
    case 4554:
        return 29;
    case 6427:
        return 25;
    case 6553:
        return 26;
    default:
        return 32;
    }
}

static unsigned iroha_form_atom(unsigned key) {
    switch (key) {
    case 3365:
        return IROHA_ATOM_CATEGORY;
    case 3373:
        return IROHA_ATOM_LOAD;
    case 3371:
        return IROHA_ATOM_STORE;
    case 3366:
        return IROHA_ATOM_FP_LOAD;
    case 3372:
        return IROHA_ATOM_FP_STORE;
    default:
        return 0;
    }
}

static inline int iroha_shape_argument(unsigned routine, unsigned argument) {
    switch ((routine << 8) | argument) {
    case (716u << 8) | 0u:
        return 1;
    case (1199u << 8) | 2u:
        return 1;
    case (4265u << 8) | 0u:
        return 1;
    case (4403u << 8) | 1u:
        return 1;
    case (4533u << 8) | 0u:
        return 1;
    default:
        return 0;
    }
}

typedef struct Iroha_Register_Family {
    uint32_t key;
    uint16_t first;
    uint16_t count;
} Iroha_Register_Family;

typedef struct Iroha_Tile_File {
    uint8_t file;
    uint8_t rows;
} Iroha_Tile_File;

static const Iroha_Register_Family iroha_register_families[] = {
    {2436,  1181, 32},
    {   0,     0,  0},
    {   0,     0,  0},
    {   0,     0,  0},
    {   0,     0,  0},
    {   0,     0,  0},
    {   0,     0,  0},
    {   0,     0,  0},
    {   0,     0,  0},
    {   0,     0,  0},
    {   0,     0,  0},
    {   0,     0,  0},
    { 969,   433, 32},
    {   0,     0,  0},
    {4625, 13523, 32},
    {   0,     0,  0},
    {   0,     0,  0},
    {   0,     0,  0},
    {   0,     0,  0},
    {   0,     0,  0},
    {   0,     0,  0},
    {   0,     0,  0},
    {3154,  1248, 32},
    {   0,     0,  0},
    { 720,    77,  8},
    {   0,     0,  0},
    {   0,     0,  0},
    {   0,     0,  0},
    {   0,     0,  0},
    {   0,     0,  0},
    {   0,     0,  0},
    {   0,     0,  0},
    {6383, 14696,  8},
    {   0,     0,  0},
    {   0,     0,  0},
    { 122,   832,  4},
    {3342,  1280, 32},
    {   0,     0,  0},
    {   0,     0,  0},
    {   0,     0,  0},
    {   0,     0,  0},
    {3521,  1472, 16},
    { 477,   388, 32},
    { 478,    54,  8},
    {   0,     0,  0},
    {   0,     0,  0},
    {   0,     0,  0},
    {   0,     0,  0},
    {   0,     0,  0},
    {   0,     0,  0},
    {5531, 13587, 32},
    {   0,     0,  0},
    {   0,     0,  0},
    {   0,     0,  0},
    {   0,     0,  0},
    { 925,   497, 32},
    {4058, 11014, 31},
    {4059, 10983, 31},
    {   0,     0,  0},
    {   0,     0,  0},
    { 669,   497, 32},
    { 670,   289,  4},
    {   0,     0,  0},
    {   0,     0,  0},
    { 673,   380,  8},
    {   0,     0,  0},
    { 675,   425,  8},
    {   0,     0,  0},
    {   0,     0,  0},
    {   0,     0,  0},
    {   0,     0,  0},
    {   0,     0,  0},
    {4161,  1488, 16},
    {   0,     0,  0},
    {   0,     0,  0},
    {   0,     0,  0},
    {   0,     0,  0},
    {   0,     0,  0},
    {   0,     0,  0},
    {   0,     0,  0},
    {   0,     0,  0},
    {   0,     0,  0},
    {   0,     0,  0},
    {   0,     0,  0},
    {   0,     0,  0},
    {   0,     0,  0},
    {2435,  1538, 16},
};

static const Iroha_Tile_File iroha_tile_files[] = {
    {20, 16},
};

static inline unsigned iroha_register_rows(unsigned reg) {
    switch (reg) {
    case 1:
        return 63;
    case 4:
        return 64;
    case 769:
        return 8;
    case 770:
        return 8;
    case 789:
        return 256;
    case 790:
        return 256;
    default:
        return 1;
    }
}

static const uint16_t iroha_bank_members[] = {
     54,  52,  58,  53,  55,  56,  60,  59, 832, 850, 852, 854,
};

static inline unsigned iroha_bank_row(unsigned first, unsigned i) {
    if (first == 54) {
        return iroha_bank_members[0 + i];
    }
    if (first == 832) {
        return iroha_bank_members[8 + i];
    }
    return first + i;
}

typedef struct Iroha_System_File {
    uint32_t key;
    uint16_t first;
    uint16_t pages;
    uint16_t width;
} Iroha_System_File;

static const Iroha_System_File iroha_system_files[] = {
    {   0,     0,    0,  0},
    {   0,     0,    0,  0},
    {   0,     0,    0,  0},
    {   0,     0,    0,  0},
    {   0,     0,    0,  0},
    {   0,     0,    0,  0},
    {   0,     0,    0,  0},
    {   0,     0,    0,  0},
    {3624,  1544, 2048, 64},
    {3625,  3592, 2048, 64},
    {3626,  5640, 2048, 64},
    {3627,  8202, 2048, 64},
    {   0,     0,    0,  0},
    {   0,     0,    0,  0},
    {3822, 10252,  256, 64},
    {   0,     0,    0,  0},
    {3824,  1024,  512, 64},
    {3825,  8200,    2, 32},
    {3826,  7688,  512, 64},
    {3827,  1536,    8, 64},
    {   0,     0,    0,  0},
    {   0,     0,    0,  0},
    {   0,     0,    0,  0},
    {   0,     0,    0,  0},
    { 376,     0, 1024, 64},
    {   0,     0,    0,  0},
    {4058, 10251,    1, 64},
    {4059, 10250,    1, 64},
    {   0,     0,    0,  0},
    {   0,     0,    0,  0},
    {   0,     0,    0,  0},
    {   0,     0,    0,  0},
};

static const uint32_t iroha_system_page_bits[] = {
             1,          0,          1,          0,          0,          0,          0,          0,
             7,          0,          1,          0,          0,          0,          0,          0,
             3,          1,          0,          0,          0,          0,          0,          0,
             1,          0,          3,          0,          0,          0,          0,          0,
    4046590225,  230490499,          1,          0,          1,          0,     131072,          0,
    1091567889,   18678019,          0,          0,          0,     524288,          0,          0,
            31,          0,          0,          0,          0,          0,          0,          0,
             0,          0,          0,          0,          0,          0,          0,          0,
             0,          0,          0,          0,          0,          0,          0,          0,
             0,          0,          0,          0,          0,          0,          0,          0,
          3840,          0,          0,          0,          0,          0,          0,          0,
             3,          0,          0,          0,          0,          0,          0,          0,
             0,          0,          0,          0,          0,          0,          0,          0,
             0,          0,          0,          0,          0,          0,          0,          0,
             0,          0,          0,          0,          0,          0,          0,          0,
             0,          0,          0,          0,          0,          0,          0,          0,
             0,          0,          0,          0,          0,          0,          0,          0,
             0,          0,          0,          0,          0,          0,          0,          0,
          3840,          0,          0,          0,          0,          0,          0,          0,
             3,          0,          0,          0,          0,          0,          0,          0,
             0,          0,          0,          0,          0,          0,          0,          0,
             0,          0,          0,          0,          0,          0,          0,          0,
             0,          0,          0,          0,          0,          0,          0,          0,
             0,          0,          0,          0,          0,          0,          0,          0,
             0,          0,          0,          0,          0,          0,          0,          0,
             0,          0,          0,          0,          0,          0,          0,          0,
          3840,          0,          0,          0,          0,          0,          0,          0,
             3,          0,          0,          0,          0,          0,          0,          0,
             0,          0,          0,          0,          0,          0,          0,          0,
             0,          0,          0,          0,          0,          0,          0,          0,
        130816,        208,          0,          0,          0,          0,          0,          0,
             0,          0,          0,          0,          0,          0,      69888,          0,
           512,          0,          0,          0,          0,          0,          0,          0,
             0,          0,          0,          0,          0,          0,          0,          0,
             0,          0,          0,          0,          0,          0,          0,          0,
             0,          0,          0,          0,          0,          0,          0,          0,
             0,          0,          0,          0,          0,          0,          0,          0,
             0,          0,          0,          0,          0,          0,          0,          0,
      29360128,          0,          0,          0,          0,          0,          0,          0,
             0,          0,          0,          0,          0,          0,          0,          0,
      17894400, 3490710033,         17,          0,       4096,          0,          0,          0,
             0,
};

static const uint8_t iroha_system_page_rank[] = {
      0,   1,   1,   2,   2,   2,   2,   2,   2,   5,   5,   6,   6,   6,   6,   6,
      6,   8,   9,   9,   9,   9,   9,   9,   9,  10,  10,  12,  12,  12,  12,  12,
     12,  24,  37,  38,  38,  39,  39,  40,  40,  46,  54,  54,  54,  54,  55,  55,
     55,  60,  60,  60,  60,  60,  60,  60,  60,  60,  60,  60,  60,  60,  60,  60,
     60,  60,  60,  60,  60,  60,  60,  60,  60,  60,  60,  60,  60,  60,  60,  60,
     60,  64,  64,  64,  64,  64,  64,  64,  64,  66,  66,  66,  66,  66,  66,  66,
     66,  66,  66,  66,  66,  66,  66,  66,  66,  66,  66,  66,  66,  66,  66,  66,
     66,  66,  66,  66,  66,  66,  66,  66,  66,  66,  66,  66,  66,  66,  66,  66,
     66,  66,  66,  66,  66,  66,  66,  66,  66,  66,  66,  66,  66,  66,  66,  66,
     66,  70,  70,  70,  70,  70,  70,  70,  70,  72,  72,  72,  72,  72,  72,  72,
     72,  72,  72,  72,  72,  72,  72,  72,  72,  72,  72,  72,  72,  72,  72,  72,
     72,  72,  72,  72,  72,  72,  72,  72,  72,  72,  72,  72,  72,  72,  72,  72,
     72,  72,  72,  72,  72,  72,  72,  72,  72,  72,  72,  72,  72,  72,  72,  72,
     72,  76,  76,  76,  76,  76,  76,  76,  76,  78,  78,  78,  78,  78,  78,  78,
     78,  78,  78,  78,  78,  78,  78,  78,  78,  78,  78,  78,  78,  78,  78,  78,
     78,  87,  90,  90,  90,  90,  90,  90,  90,  90,  90,  90,  90,  90,  90,  93,
     93,  94,  94,  94,  94,  94,  94,  94,  94,  94,  94,  94,  94,  94,  94,  94,
     94,  94,  94,  94,  94,  94,  94,  94,  94,  94,  94,  94,  94,  94,  94,  94,
     94,  94,  94,  94,  94,  94,  94,  94,  94,  94,  94,  94,  94,  94,  94,  94,
     94,  97,  97,  97,  97,  97,  97,  97,  97,  97,  97,  97,  97,  97,  97,  97,
     97, 102, 109, 111, 111, 112, 112, 112, 112,
};

static const uint16_t iroha_system_page_values_pages[] = {
     107, 3336, 3464, 3592, 3720, 3843, 7044,
};

static const uint32_t iroha_system_page_values_packed[] = {
     537133028, 2454295113,  612368412,  286331153,          8,          0,          0,
};

static inline unsigned iroha_system_page_values(unsigned i) {
    unsigned page  = i / 16u;
    unsigned lane  = i % 16u;
    unsigned entry = iroha_system_page_values_pages[page];
    unsigned width = entry & 7u;
    unsigned bit   = (entry >> 10) * 16u + lane * width;
    unsigned base  = ((entry >> 3) & 127u) + (lane - 16u) * 1u;
    return base + iroha_bits_at(iroha_system_page_values_packed, bit, width);
}

static inline unsigned iroha_system_page(unsigned i) {
    if (!IROHA_HAS(system_page, i)) {
        return 0u;
    }
    return iroha_system_page_values(IROHA_RANK(system_page, i));
}

static const uint32_t iroha_system_register_bits[] = {
            16,      65536, 1342178645,          5,          1,   84213781, 1163153744,      20480,
             1,      21845, 1342177280,          1, 1895825263,   33687311,         15,          1,
         65536,   50332419,      65471,          5, 4026548480,     447233,   37094399,     393216,
    2936012800, 2936473344,    8325119,   50528256,        775,  167776255,        255,   54460447,
        983040, 4294901760,   50528513, 2147483647, 4294967295,        135,          1,       1792,
            33,     171787,       1028,     590592,         21,          3,  855638050,  855638050,
      50528256,        517, 2936024847, 4294967295,          4,     196864,        176, 1345409073,
    1076973617,    3162164,    3162164, 1073758208, 4042322160, 4042322160, 4042322160, 4042322160,
    4294967295, 4294967295, 4042322160, 4042322160, 4042322160, 4042322160, 4294967295, 4294967295,
    4042322160, 4042322160, 4042322160, 4042322160, 4294967295, 4294967295, 4109758965, 4059427312,
    4042322160, 4042322160,  302125587,   33686034,   33686018,   33686018,    8421504,      16448,
       4194304,          1,          1,          1,          1,        256, 4294901760, 4294967295,
         65535, 2147483647, 2147483647,         11,         15,          1,        771,          5,
      50528256,          1,       3840,        184,         30,     458752,          1,          1,
             0,
};

static const uint16_t iroha_system_register_rank[] = {
       0,    1,    2,   10,   12,   13,   20,   31,   33,   34,   42,   44,   45,   70,   79,   83,
      84,   85,   91,  106,  108,  114,  122,  137,  139,  145,  157,  175,  179,  184,  198,  206,
     219,  223,  239,  245,  276,  308,  312,  313,  316,  318,  328,  330,  334,  337,  339,  345,
     351,  355,  358,  373,  405,  406,  409,  412,  422,  431,  437,  443,  445,  461,  477,  493,
     509,  541,  573,  589,  605,  621,  637,  669,  701,  717,  733,  749,  765,  797,  829,  851,
     871,  887,  903,  911,  916,  920,  924,  927,  929,  930,  931,  932,  933,  934,  935,  951,
     983,  999, 1030, 1061, 1064, 1068, 1069, 1073, 1075, 1079, 1080, 1084, 1088, 1092, 1095, 1096,
    1097,
};

static const uint32_t iroha_system_register_values_pages[] = {
        17366,   1590450,   2115037,   5628697,   7908637,  11390573,  14798829,  18206282,
     20828010,  23451500,  26520766,  30265085,  33673627,  36468029,  39877358,  43703803,
     46587812,  47636903,  49473960,  51423806,  55094318,  58839130,  61463517,  64891831,
     66728727,  68450382,  72120462,  75790638,  79467448,  81564664,  83661880,  85759150,
     89568424,  91667367,  93501351,  95196286,  98866360, 100963576, 103060792, 105158062,
    108967336, 111066279, 112900263, 114595198, 118265272, 120362488, 122459704, 124556974,
    128366248, 130465191, 132299175, 133997806, 137667658, 140289977, 142649641, 145011721,
    147367354, 149988169, 152347469, 155846128, 155846384, 155846640, 155846908, 159035392,
    159035648, 159035904, 159036171, 161939937, 162202005,
};

static const uint32_t iroha_system_register_values_packed[] = {
     545391307,  136348168,       8322, 2856233642,  738197504,   11535744, 1476575254,   23071488,
    2953150508,  917824512, 1639701134, 1213459337, 1361346560, 4030825650,  327664352, 2524607391,
     919205838, 2635343793, 1112694160,  268882170,       7490, 2738137472,  839677025, 1091328944,
      16777335, 3417464160,  254740858, 2543631014, 2858169062,  789149131, 1555736035, 1580396695,
    2698969502,   37748754, 1481114528, 1297293777,  138543409, 3233938558,    4985347,   67108928,
    1761722432,  226722224,  100760679,  453959088, 3261315373,  363945493,      12289, 1381114896,
     638735140, 2197439061, 2729178639, 1311684795, 1675735942, 2352623896, 4171260679, 3431663141,
        555809,   55793060, 2566914048, 2219062545, 2409027702, 2517676069,  543228599,  813794316,
    2108667382, 3302337517, 1588295078,  726837837, 2394117723, 2560557057,  451045139, 1074266112,
     436217869,    7602432, 2416209955,   38801984,  536887296,   67111936,    6291776, 1074266140,
     738238466,   54529024, 2830893280,  157377566,    4388973,   50348036,  201408544,  604242032,
     839909696, 3130553940, 2155937500, 1483227232, 1855498302, 3480923336,  454166784, 1060515108,
    1666863432, 2273211756, 2569544855, 1736886858,  648322322, 3533130001, 1342177280, 1570078208,
    1277244677,   79762169, 1296821248,  789890963,  324534317, 3241084250, 1263747403, 1283273193,
    2148532471,  718980528, 3940199917, 3400264666,  934095554,         58,   63977600, 2169775226,
    2852474922,   44569920,  764059733,  432482457, 1926992384,  942661307, 3415416364, 1080066176,
    3093702696, 2361979038, 2613645146, 1639790323, 2832981359, 2848106053,  650144361,    7092657,
      10485952,  713452664, 1208004610, 2740638976,    1835082, 2261123086,   50332327, 2818572928,
    1074158174,  313040899,  700451584,    2359334, 1879059039, 2125057024,  441481642, 1250560400,
    1200080905, 1149551878, 1099022851, 1250606848, 1200080905, 1149551878, 1099022851, 1250606848,
    1200080905, 1149551878, 1099022851, 3230121728,  335568913,  285246467,   50855984,    1065089,
    2114124800,  520649728,      34754,          0,          0, 2952790016,  676376752, 1116015124,
     338186401,       1290,  169093200, 1352745605,   84546600, 3796041728,  237254800, 2430747529,
    2299405368,  949019203, 1133055524,       4194, 1250558716, 1200080905, 1149551878, 1099022851,
    1250606848, 1200080905, 1149551878, 1099022851, 1250606848, 1200080905, 1149551878, 1099022851,
    3230121728,  335568913,  285246467,   50855984,    1065089, 2114124800,  520649728,      34754,
             0,          0, 2952790016,  676376752, 1116015124,  338186401,       1290,  169093200,
    1352745605,   84546600, 3796041728,  237254800, 2430747529, 2299405368,  949019203, 1133055524,
          4194, 1250558716, 1200080905, 1149551878, 1099022851, 1250606848, 1200080905, 1149551878,
    1099022851, 1250606848, 1200080905, 1149551878, 1099022851, 3230121728,  335568913,  285246467,
      50855984,    1065089, 2114124800,  520649728,      34754,          0,          0, 2952790016,
     676376752, 1116015124,  338186401,       1290,  169093200, 1352745605,   84546600,  559677440,
    1914030167, 1461804165, 2238846408, 3361153372, 1552249365,   37748769, 1823212620,  705435560,
    1608614589, 1382048768,  638456876, 3566028995,  152556935, 4143995389, 1533515048, 1262272578,
    1208144858, 3686459687, 3551172211, 3127486253, 1711305182,  541203338,  136362534, 3254499934,
     515712416,  519602437, 1484327244, 2704080927, 1091179232, 1359082765,  100333662, 1462802476,
    2462408879, 1122085685,     393219, 1381141504,    5851690,  464574483, 3631137654,  929151757,
    2967308012,          0,          0, 2786066432, 1638275681,  442607130, 2786746790,          0,
    1769996288, 3717862210, 3174524652, 2054114793, 4294482899, 2909493974,        181,          0,
             0,          0,
};

static inline unsigned iroha_system_register_values(unsigned i) {
    unsigned page  = i / 16u;
    unsigned lane  = i % 16u;
    unsigned entry = iroha_system_register_values_pages[page];
    unsigned width = entry & 15u;
    unsigned bit   = (entry >> 18) * 16u + lane * width;
    unsigned base  = ((entry >> 4) & 16383u) + (lane - 16u) * 1u;
    return base + iroha_bits_at(iroha_system_register_values_packed, bit, width);
}

static inline unsigned iroha_system_register(unsigned i) {
    if (!IROHA_HAS(system_register, i)) {
        return 0u;
    }
    return iroha_system_register_values(IROHA_RANK(system_register, i));
}

static inline uint32_t iroha_whole_register(uint32_t reg) {
    if (!reg || reg >= IROHA_REG_COUNT) {
        return reg;
    }
    uint32_t base = iroha_reg_base(reg);
    if (base && base != reg && iroha_view(reg).bits == iroha_view(base).bits) {
        return base;
    }
    return reg;
}

static int iroha_same_location(Iroha_Location a, Iroha_Location b) {
    if (a.kind != b.kind || a.lane != b.lane) {
        return 0;
    }
    return a.index == b.index || (a.kind == IROHA_LOCATION_REGISTER &&
                                  iroha_whole_register(a.index) == iroha_whole_register(b.index));
}

Iroha_Value iroha_bound(const Iroha_Input *inputs, uint32_t count, Iroha_Location key) {
    if (key.lane && key.lane < count && iroha_same_location(inputs[key.lane].location, key)) {
        return inputs[key.lane].value;
    }
    for (uint32_t i = 0; i < count; ++i) {
        Iroha_Location k = inputs[i].location;
        if (k.kind == key.kind && k.index == key.index && k.lane == key.lane) {
            return inputs[i].value;
        }
    }

    if (count && key.kind == IROHA_LOCATION_REGISTER) {
        uint32_t reg = iroha_whole_register(key.index);
        for (uint32_t i = 0; i < count; ++i) {
            Iroha_Location k = inputs[i].location;
            if (k.kind == key.kind && k.lane == key.lane && iroha_whole_register(k.index) == reg) {
                return inputs[i].value;
            }
        }
    }

    return (Iroha_Value){0};
}

static uint32_t iroha_fail(Iroha_Builder *b, uint32_t status) {
    if (b->status == IROHA_OK) {
        b->status = status;
    }

    return 0;
}

static uint64_t *iroha_entry(Iroha_Builder *b, uint32_t id) {
    return b->words + (size_t)id * IROHA_WORK_WORDS;
}

static inline Iroha_Expression iroha_get(Iroha_Builder *b, uint32_t id) {
    if (!id) {
        return (Iroha_Expression){0};
    }

    if (id > b->used) {
        iroha_fail(b, IROHA_PARTIAL);
        return (Iroha_Expression){0};
    }

    Iroha_Expression e;
    memcpy(&e, iroha_entry(b, id), sizeof(e));
    return e;
}

static uint64_t *iroha_link(Iroha_Builder *b, uint32_t id) {
    return iroha_entry(b, id) + IROHA_EXPR_WORDS;
}

static uint32_t iroha_hash(const Iroha_Expression *e) {
    uint32_t hash = (e->x << 16) ^ e->y ^ (e->z << 5) ^ e->op ^ (e->width << 10);
    hash ^= e->kind ^ (uint32_t)e->bits ^ (uint32_t)(e->bits >> 32);
    hash *= UINT32_C(0x9e3779b1);
    return hash ^ (hash >> 16);
}

static void iroha_set_head(uint64_t *head, uint32_t id) {
    *head = (*head & UINT64_C(0x0000ffffffffffff)) | ((uint64_t)id << 48);
}

static void iroha_hash_grow(Iroha_Builder *b) {
    b->hash_mask = b->used - 1;
    for (uint32_t id = 1; id <= b->used; ++id) {
        *iroha_link(b, id) &= UINT32_MAX;
    }
    for (uint32_t id = 1; id <= b->used; ++id) {
        Iroha_Expression e    = iroha_get(b, id);
        uint64_t        *head = iroha_link(b, 1 + (iroha_hash(&e) & b->hash_mask));
        uint64_t         next = *head >> 48;
        iroha_set_head(head, id);
        *iroha_link(b, id) |= next << 32;
    }
}

static uint32_t iroha_intern(Iroha_Builder *b, Iroha_Expression e) {
    if (b->status != IROHA_OK) {
        return 0;
    }

    uint32_t  hash = iroha_hash(&e);
    uint64_t *head = NULL;
    uint32_t first;
    if (b->hash_mask) {
        head  = iroha_link(b, 1 + (hash & b->hash_mask));
        first = (uint32_t)(*head >> 48);
    } else {
        first = b->buckets[hash % IROHA_HASH_SIZE];
    }

    for (uint32_t id = first; id; id = (uint16_t)(*iroha_link(b, id) >> 32)) {
        if (!memcmp(iroha_entry(b, id), &e, sizeof(e))) {
            return id;
        }
    }

    if (b->used == b->limit) {
        return iroha_fail(b, IROHA_LIMIT);
    }
    if ((b->used + 2) * IROHA_WORK_WORDS > b->tail) {
        return iroha_fail(b, IROHA_NEED_SCRATCH);
    }

    uint32_t  id    = ++b->used;
    uint64_t *entry = iroha_entry(b, id);
    memcpy(entry, &e, sizeof(e));
    entry[IROHA_EXPR_WORDS] = (uint64_t)first << 32;
    if (id >= 2 * IROHA_HASH_SIZE && !(id & (id - 1))) {
        iroha_hash_grow(b);
    } else if (head) {
        iroha_set_head(head, id);
    } else {
        b->buckets[hash % IROHA_HASH_SIZE] = (uint16_t)id;
    }
    return id;
}

static uint32_t iroha_literal(Iroha_Builder *b, uint64_t bits, uint32_t width) {
    if (width == 1 && b->yes && b->status == IROHA_OK) {
        if (bits & 1) {
            return b->yes;
        }
        return b->no;
    }

    Iroha_Value v = iroha_value(bits, width);
    return iroha_intern(b, (Iroha_Expression){
                               .op    = IROHA_OP_LITERAL,
                               .width = v.width,
                               .bits  = v.bits,
                           });
}

static uint32_t iroha_integer(Iroha_Builder *b, uint64_t bits) {
    if (bits < IROHA_COUNT(b->integers) && b->status == IROHA_OK) {
        uint16_t *id = &b->integers[bits];
        if (!*id) {
            *id = (uint16_t)iroha_literal(b, bits, IROHA_UNSIZED);
        }
        return *id;
    }
    return iroha_literal(b, bits, IROHA_UNSIZED);
}

static Iroha_Value iroha_known(Iroha_Expression e) {
    if (e.op == IROHA_OP_LITERAL) {
        return (Iroha_Value){e.bits, (uint8_t)e.width};
    }

    return (Iroha_Value){0};
}

static uint32_t iroha_build_op(Iroha_Builder *b, uint32_t op, uint32_t x, uint32_t y, uint32_t z);

static uint32_t iroha_pair(Iroha_Builder *b, uint32_t op, uint32_t x, uint32_t y) {
    return iroha_build_op(b, op, x, y, 0);
}

static uint32_t iroha_wide(Iroha_Builder *b, uint32_t low, uint32_t high) {
    return iroha_intern(b, (Iroha_Expression){IROHA_WIDE_SUM, 65, low, high, 0, 0, 0});
}

static uint32_t iroha_unknown(Iroha_Builder *b, uint32_t width, uint32_t kind) {
    Iroha_Expression e = {
        .op    = IROHA_EXPR_UNKNOWN,
        .width = width,
        .kind  = kind,
        .bits  = b->steps,
    };
    if (width == 65) {
        e.width       = 64;
        uint32_t low  = iroha_intern(b, e);
        e.width       = 1;
        uint32_t high = iroha_intern(b, e);
        return iroha_wide(b, low, high);
    }
    return iroha_intern(b, e);
}

static uint32_t iroha_boolean(Iroha_Builder *b, const Iroha_Expression *e,
                              const Iroha_Expression *x, const Iroha_Expression *y) {
    uint32_t identity  = b->no;
    uint32_t absorbing = b->yes;
    if (e->op == IROHA_OP_AND) {
        identity  = b->yes;
        absorbing = b->no;
    }

    if (e->x == absorbing || e->y == absorbing) {
        return absorbing;
    }
    if ((x->op == IROHA_OP_NOT && x->x == e->y) || (y->op == IROHA_OP_NOT && y->x == e->x)) {
        return absorbing;
    }

    if (e->x == identity) {
        return e->y;
    }

    if (e->y == identity || e->x == e->y) {
        return e->x;
    }

    return 0;
}

static uint32_t iroha_fold_word(Iroha_Builder *b, const Iroha_Expression *e,
                                const Iroha_Expression *x, const Iroha_Expression *y) {
    if (x->width != y->width) {
        return 0;
    }

    if (e->op == IROHA_OP_MUL) {
        if (x->op == IROHA_OP_LITERAL && x->bits <= 1) {
            if (!x->bits) {
                return e->x;
            }
            return e->y;
        }
        if (y->op == IROHA_OP_LITERAL && y->bits <= 1) {
            if (!y->bits) {
                return e->y;
            }
            return e->x;
        }
    }

    if (e->op == IROHA_OP_XOR && e->x == e->y && x->width) {
        return iroha_literal(b, 0, x->width);
    }

    if (e->op == IROHA_OP_OR || e->op == IROHA_OP_ADD) {
        if (x->op == IROHA_OP_LITERAL && !x->bits) {
            return e->y;
        }

        if (y->op == IROHA_OP_LITERAL && !y->bits) {
            return e->x;
        }
    }

    if (x->width == 1 && (e->op == IROHA_OP_AND || e->op == IROHA_OP_OR)) {
        return iroha_boolean(b, e, x, y);
    }

    return 0;
}

static uint32_t iroha_build_cast(Iroha_Builder *b, Iroha_Expression e, Iroha_Value size) {
    if (size.bits == 65 && (e.width <= 64 || e.width == IROHA_UNSIZED)) {
        uint32_t low  = iroha_pair(b, e.op, e.x, iroha_integer(b, 64));
        uint32_t high = b->no;
        if (e.op == IROHA_OP_SEXT) {
            high = iroha_pair(b, IROHA_OP_BIT, low, iroha_integer(b, 63));
        }
        return iroha_wide(b, low, high);
    }

    uint32_t width = iroha_cast_width(size);
    if (!width) {
        return iroha_fail(b, IROHA_PARTIAL);
    }

    if (width == e.width) {
        return e.x;
    }

    e.width = width;
    return iroha_intern(b, e);
}

static inline int iroha_is_add_sub(unsigned op) {
    return op == IROHA_OP_ADD || op == IROHA_OP_SUB;
}

static uint32_t iroha_slice_base(Iroha_Builder *b, uint32_t id, uint64_t *offset) {
    for (;;) {
        Iroha_Expression e = iroha_get(b, id);
        if (!iroha_is_add_sub(e.op)) {
            return id;
        }
        uint32_t    base = e.x;
        Iroha_Value c    = iroha_known(iroha_get(b, e.y));
        if (!c.width && e.op == IROHA_OP_ADD) {
            base = e.y;
            c    = iroha_known(iroha_get(b, e.x));
        }
        if (!c.width) {
            return id;
        }
        if (e.op == IROHA_OP_ADD) {
            *offset += c.bits;
        } else {
            *offset -= c.bits;
        }
        id = base;
    }
}

static uint32_t iroha_slice_span(Iroha_Builder *b, uint32_t high, uint32_t low, uint32_t bits) {
    if (high == low) {
        return 1;
    }
    uint64_t hi    = 0;
    uint64_t lo    = 0;
    uint32_t upper = iroha_slice_base(b, high, &hi);
    uint32_t lower = iroha_slice_base(b, low, &lo);
    if (upper != lower) {
        Iroha_Expression end   = iroha_get(b, upper);
        Iroha_Expression start = iroha_get(b, lower);
        if (end.op != IROHA_OP_MUL || start.op != IROHA_OP_MUL || end.y != start.y) {
            return IROHA_UNSIZED;
        }
        Iroha_Value scale = iroha_known(iroha_get(b, end.y));
        uint64_t    x     = 0;
        uint64_t    y     = 0;
        if (!scale.width || iroha_slice_base(b, end.x, &x) != iroha_slice_base(b, start.x, &y)) {
            return IROHA_UNSIZED;
        }
        hi += (x - y) * scale.bits;
    }
    if (hi - lo >= bits) {
        return iroha_fail(b, IROHA_PARTIAL);
    }
    return (uint32_t)(hi - lo) + 1;
}

static inline unsigned iroha_relation(unsigned op) {
    if (op >= IROHA_OP_ULT && op <= IROHA_OP_UGE) {
        return IROHA_OP_LT + (op - IROHA_OP_ULT);
    }
    if (op >= IROHA_OP_SLT && op <= IROHA_OP_SGE) {
        return IROHA_OP_LT + (op - IROHA_OP_SLT);
    }
    return op;
}

static inline unsigned iroha_bound_order(unsigned op) {
    if (op < IROHA_OP_LT || op > IROHA_OP_SGE) {
        return 0;
    }
    unsigned relation = iroha_relation(op);
    if (relation == IROHA_OP_LT || relation == IROHA_OP_LE) {
        return IROHA_OP_LT;
    }
    return IROHA_OP_GT;
}

static unsigned iroha_minimum(Iroha_Builder *b, Iroha_Expression e) {
    Iroha_Expression c     = iroha_get(b, e.z);
    unsigned         order = iroha_bound_order(c.op);
    if (order == IROHA_OP_GT) {
        if (c.x != e.y || c.y != e.x) {
            return 0;
        }
    } else if (order != IROHA_OP_LT || c.x != e.x || c.y != e.y) {
        return 0;
    }
    return iroha_scalar_kind(c.op);
}

static uint32_t iroha_build_op(Iroha_Builder *b, uint32_t op, uint32_t x, uint32_t y, uint32_t z) {
    if (b->status != IROHA_OK) {
        return 0;
    }

    if (op == IROHA_OP_MERGE) {
        if (x == y || z == b->yes) {
            return x;
        }

        if (z == b->no) {
            return y;
        }
    }

    Iroha_Expression left  = iroha_get(b, x);
    Iroha_Expression right = iroha_get(b, y);
    if (op == IROHA_OP_MERGE && right.op == IROHA_OP_MERGE && right.z == z) {
        y     = right.y;
        right = iroha_get(b, y);
    }
    if (left.op == IROHA_WIDE_SUM && right.op == IROHA_WIDE_SUM) {
        if (op == IROHA_OP_MERGE) {
            uint32_t low  = iroha_build_op(b, op, left.x, right.x, z);
            uint32_t high = iroha_build_op(b, op, left.y, right.y, z);
            return iroha_wide(b, low, high);
        }
        if (op == IROHA_OP_ADD) {
            uint32_t sum   = iroha_pair(b, op, left.x, right.x);
            uint32_t carry = iroha_pair(b, IROHA_OP_ULT, sum, left.x);
            uint32_t high  = iroha_pair(b, IROHA_OP_XOR, left.y, right.y);
            high           = iroha_pair(b, IROHA_OP_XOR, high, carry);
            return iroha_wide(b, sum, high);
        }
    }

    Iroha_Expression e = {
        .op    = op,
        .width = left.width,
        .x     = x,
        .y     = y,
        .z     = z,
    };
    unsigned kind = iroha_scalar_kind(op);
    // An integer from 2^63 up looks negative, so uint() of 64 bits divides as those 64 bits.
    if ((op == IROHA_OP_DIV || op == IROHA_OP_MOD) && left.op == IROHA_OP_UINT &&
        iroha_get(b, left.x).width == 64) {
        uint32_t divisor = 0;
        if (right.op == IROHA_OP_LITERAL && right.width == IROHA_UNSIZED &&
            right.bits <= INT64_MAX) {
            divisor = iroha_literal(b, right.bits, 64);
        } else if (right.op == IROHA_OP_UINT) {
            divisor = iroha_pair(b, IROHA_OP_BITS, right.x, iroha_integer(b, 64));
        }
        if (divisor) {
            return iroha_pair(b, IROHA_OP_UINT, iroha_pair(b, op, left.x, divisor), 0);
        }
    }
    if (kind == IROHA_SCALAR_WORD) {
        uint32_t simplified = iroha_fold_word(b, &e, &left, &right);
        if (simplified) {
            return simplified;
        }
    }

    Iroha_Value lhs  = iroha_known(left);
    Iroha_Value rhs  = iroha_known(right);
    Iroha_Value last = iroha_known(iroha_get(b, z));
    if (lhs.width && right.op == IROHA_OP_MERGE && iroha_bound_order(op) == IROHA_OP_LT) {
        Iroha_Expression bound = right;
        while (bound.op == IROHA_OP_MERGE && iroha_minimum(b, bound) == kind) {
            bound = iroha_get(b, bound.x);
            if (bound.width != right.width) {
                break;
            }
            if (bound.op == IROHA_OP_LITERAL) {
                Iroha_Value test = iroha_binary(op, kind, lhs, iroha_known(bound));
                if (test.width && !test.bits) {
                    return b->no;
                }
            }
        }
    } else if (lhs.width || rhs.width) {
        Iroha_Value folded = iroha_scalar_eval(op, kind, &lhs, &rhs, &last);
        if (folded.width) {
            return iroha_literal(b, folded.bits, folded.width);
        }
    }

    switch (kind) {
    case IROHA_SCALAR_RESIZE:
        return iroha_build_cast(b, e, rhs);
    case IROHA_SCALAR_SLICE:
        if (rhs.width && last.width) {
            e.width = iroha_slice_width(rhs, last);
            if (!e.width) {
                return iroha_fail(b, IROHA_PARTIAL);
            }
        } else {
            uint32_t bits = left.width;
            if (bits == IROHA_UNSIZED) {
                bits = 64;
            }
            if (bits > 64 || rhs.bits >= bits || last.bits >= bits) {
                return iroha_fail(b, IROHA_PARTIAL);
            }
            e.width = iroha_slice_span(b, y, z, bits);
        }

        break;
    default:
        e.width = iroha_result_width(kind, left.width, right.width);
        break;
    }

    return iroha_intern(b, e);
}

static uint32_t iroha_resize(Iroha_Builder *b, uint32_t id, uint32_t width) {
    if (!width || width == IROHA_UNSIZED || iroha_get(b, id).width == width) {
        return id;
    }

    return iroha_pair(b, IROHA_OP_BITS, id, iroha_integer(b, width));
}

typedef struct Iroha_Path {
    uint32_t target;
    uint32_t guard;
} Iroha_Path;

typedef struct Iroha_Frame {
    const struct Iroha_Frame *parent;
    const Iroha_Term         *args;
    Iroha_Slot *locals;
    uint32_t    count;
    uint32_t    arity;
    uint32_t    outer;
    uint32_t    guard;
    uint32_t    trapped;
    uint32_t    pending;
    Iroha_Path  paths[IROHA_PATH_MAX];
} Iroha_Frame;

static void iroha_assign(Iroha_Builder *b, Iroha_Term dst, uint32_t value, uint32_t mask,
                         Iroha_Frame *f);

static void iroha_region_global(Iroha_Builder *b, uint32_t index);

enum {
    IROHA_CARRY_INPUTS  = 3,
    IROHA_CARRY_OUTPUTS = 3,
    IROHA_CARRY_ARITY   = IROHA_CARRY_INPUTS + IROHA_CARRY_OUTPUTS,
};

static void iroha_carry(Iroha_Builder *b, Iroha_Frame *f, const Iroha_Node *n, Iroha_Term *args) {
    if (n->a != IROHA_KEY_ADD_WITH_CARRY || n->arity != IROHA_CARRY_ARITY) {
        iroha_fail(b, IROHA_PARTIAL);
        return;
    }
    if (args[0].lanes != 1 || args[1].lanes != 1) {
        iroha_fail(b, IROHA_PARTIAL);
        return;
    }

    uint32_t x     = args[0].value;
    uint32_t y     = args[1].value;
    uint32_t carry = iroha_resize(b, args[2].value, 1);
    uint32_t width = iroha_get(b, x).width;
    if (!width || width > 64) {
        iroha_fail(b, IROHA_PARTIAL);
        return;
    }

    uint32_t sum   = iroha_pair(b, IROHA_OP_ADD, x, y);
    uint32_t extra = iroha_pair(b, IROHA_OP_ZEXT, carry, iroha_integer(b, width));
    sum            = iroha_pair(b, IROHA_OP_ADD, sum, extra);

    uint32_t less  = iroha_pair(b, IROHA_OP_ULT, sum, x);
    uint32_t equal = iroha_pair(b, IROHA_OP_EQ, sum, x);
    uint32_t wrap  = iroha_pair(b, IROHA_OP_AND, carry, equal);
    uint32_t cf    = iroha_pair(b, IROHA_OP_OR, less, wrap);

    uint32_t changed  = iroha_pair(b, IROHA_OP_XOR, x, sum);
    uint32_t differ   = iroha_pair(b, IROHA_OP_XOR, x, y);
    uint32_t same     = iroha_pair(b, IROHA_OP_INV, differ, 0);
    uint32_t overflow = iroha_pair(b, IROHA_OP_AND, changed, same);
    uint32_t sign     = iroha_integer(b, width - 1);
    uint32_t of       = iroha_pair(b, IROHA_OP_BIT, overflow, sign);

    const uint32_t values[] = {sum, cf, of};
    for (unsigned i = 0; i < IROHA_COUNT(values); ++i) {
        iroha_assign(b, args[IROHA_CARRY_INPUTS + i], values[i], 0, f);
    }
}

static uint32_t iroha_reserve(Iroha_Builder *b, uint32_t words) {
    if (words > b->tail - (b->used + 1) * IROHA_WORK_WORDS) {
        return iroha_fail(b, IROHA_NEED_SCRATCH);
    }

    b->tail -= words;
    return b->tail;
}

static uint32_t iroha_span(Iroha_Builder *b, uint32_t n) {
    if (n <= 1) {
        return 0;
    }

    if (n > IROHA_MAX_LANES) {
        return iroha_fail(b, IROHA_LIMIT);
    }

    uint32_t at = iroha_reserve(b, (n + 3) / 4);
    if (!at) {
        return 0;
    }

    return ((n - 1) << IROHA_LANE_SHIFT) | at;
}

static uint32_t iroha_count_lanes(uint32_t v) {
    return 1 + (v >> IROHA_LANE_SHIFT);
}

static void iroha_pack_id(uint64_t *table, uint32_t i, uint32_t id) {
    if (!(i % 4)) {
        table[i / 4] = 0;
    }

    table[i / 4] |= (uint64_t)id << (16 * (i % 4));
}

static uint32_t iroha_unpack_id(const uint64_t *table, uint32_t i) {
    return (uint16_t)(table[i / 4] >> (16 * (i % 4)));
}

static uint32_t iroha_part(Iroha_Builder *b, uint32_t v, uint32_t i) {
    if (!(v >> IROHA_LANE_SHIFT)) {
        return v;
    }

    if (i >= iroha_count_lanes(v)) {
        return iroha_fail(b, IROHA_PARTIAL);
    }

    return iroha_unpack_id(b->words + (v & IROHA_LANE_OFFSET), i);
}

static uint32_t iroha_copy_lanes(Iroha_Builder *b, uint32_t v, uint32_t n) {
    if (n == 1) {
        return v;
    }

    uint32_t copy = iroha_span(b, n);
    if (!copy) {
        return 0;
    }

    uint64_t *words = b->words + (copy & IROHA_LANE_OFFSET);
    if (v >> IROHA_LANE_SHIFT) {
        if (iroha_count_lanes(v) != n) {
            return iroha_fail(b, IROHA_PARTIAL);
        }

        memcpy(words, b->words + (v & IROHA_LANE_OFFSET), ((n + 3) / 4) * sizeof(*words));
    } else {
        uint64_t fill = v * UINT64_C(0x0001000100010001);
        for (uint32_t i = 0; i < (n + 3) / 4; ++i) {
            words[i] = fill;
        }
    }

    return copy;
}

static void iroha_put(Iroha_Builder *b, uint32_t *v, uint32_t i, uint32_t id) {
    if (!(*v >> IROHA_LANE_SHIFT)) {
        *v = id;
        return;
    }

    iroha_pack_id(b->words + (*v & IROHA_LANE_OFFSET), i, id);
}

static uint32_t iroha_width(Iroha_Builder *b, uint32_t v) {
    return iroha_get(b, iroha_part(b, v, 0)).width;
}

static Iroha_Term iroha_term(Iroha_Builder *b, uint32_t v) {
    return (Iroha_Term){
        .value = v,
        .width = iroha_width(b, v),
        .lanes = iroha_count_lanes(v),
    };
}

static Iroha_Value iroha_constant(Iroha_Builder *b, uint32_t id) {
    if (id >> IROHA_LANE_SHIFT) {
        return (Iroha_Value){0};
    }

    return iroha_known(iroha_get(b, id));
}

static int iroha_lane_fit(uint32_t value, uint32_t lanes) {
    return !(value >> IROHA_LANE_SHIFT) || iroha_count_lanes(value) == lanes;
}

static uint32_t iroha_map(Iroha_Builder *b, uint32_t op, uint32_t x, uint32_t y, uint32_t z) {
    uint32_t n = iroha_count_lanes(x | y | z);
    if (n == 1) {
        return iroha_build_op(b, op, x, y, z);
    }

    if (!iroha_lane_fit(x, n) || !iroha_lane_fit(y, n) || !iroha_lane_fit(z, n)) {
        return iroha_fail(b, IROHA_PARTIAL);
    }

    uint32_t  out   = iroha_span(b, n);
    uint64_t *table = b->words + (out & IROHA_LANE_OFFSET);
    for (uint32_t i = 0; i < n && b->status == IROHA_OK; ++i) {
        uint32_t vx = iroha_part(b, x, i);
        uint32_t vy = iroha_part(b, y, i);
        uint32_t vz = iroha_part(b, z, i);
        iroha_pack_id(table, i, iroha_build_op(b, op, vx, vy, vz));
    }

    return out;
}

static uint32_t iroha_slice(Iroha_Builder *b, uint32_t x, uint32_t low, uint32_t width) {
    Iroha_Expression e = iroha_get(b, x);
    while (e.op == IROHA_EXPR_INSERT) {
        unsigned start = (unsigned)iroha_constant(b, e.z).bits;
        unsigned end   = start + iroha_get(b, e.y).width;
        if (low >= start && low + width <= end) {
            x = e.y;
            low -= start;
        } else if (low >= end || low + width <= start) {
            x = e.x;
        } else {
            break;
        }
        e = iroha_get(b, x);
    }

    if (!low && e.width == width) {
        return x;
    }

    if (e.op == IROHA_WIDE_SUM) {
        if (low == 64) {
            return e.y;
        }
        if (low + width <= 64) {
            return iroha_slice(b, e.x, low, width);
        }
        uint32_t part = iroha_slice(b, e.x, low, width - 1);
        uint32_t base = iroha_resize(b, part, width);
        return iroha_build_op(b, IROHA_EXPR_INSERT, base, e.y, iroha_integer(b, width - 1));
    }

    if (width == 1) {
        return iroha_pair(b, IROHA_OP_BIT, x, iroha_integer(b, low));
    }

    uint32_t first = iroha_integer(b, low);
    uint32_t last  = iroha_integer(b, low + width - 1);
    return iroha_build_op(b, IROHA_OP_SLICE, x, last, first);
}

static uint32_t iroha_insert(Iroha_Builder *b, uint32_t x, uint32_t y, uint32_t low) {
    if (!low && iroha_get(b, x).width == iroha_get(b, y).width) {
        return y;
    }

    return iroha_build_op(b, IROHA_EXPR_INSERT, x, y, iroha_integer(b, low));
}

void iroha_chunks(uint32_t bits, uint32_t *width, uint32_t *lanes) {
    *width = bits;
    *lanes = 1;
    if (bits > 64) {
        *width = bits & (0u - bits);
        if (*width > 64) {
            *width = 64;
        }
        *lanes = bits / *width;
    }
}

static uint32_t iroha_top_bits(uint32_t width, uint32_t lanes) {
    if (lanes != 1 || width <= 65 || width == IROHA_UNSIZED || !(width & 7)) {
        return 0;
    }
    return width % 64;
}

static uint32_t iroha_storage(uint32_t *width, uint32_t *lanes) {
    if (*width <= 65 || *width == IROHA_UNSIZED) {
        return 1;
    }
    uint32_t chunks;
    if (iroha_top_bits(*width, *lanes)) {
        chunks = IROHA_WORDS(*width);
        *width = 64;
        *lanes = chunks;
        return chunks;
    }
    iroha_chunks(*width, width, &chunks);
    *lanes *= chunks;
    return chunks;
}

static void iroha_slot_storage(Iroha_Slot *s) {
    uint32_t bits = s->width;
    int      top  = iroha_top_bits(s->width, s->lanes) != 0;
    s->chunks     = (uint16_t)iroha_storage(&s->width, &s->lanes);
    s->unused     = 0;
    if (top) {
        s->unused = 64 * s->lanes - bits;
    }
}

static Iroha_Term iroha_flat(uint32_t value, uint32_t width) {
    return (Iroha_Term){.value = value, .width = width, .lanes = 1};
}

static int iroha_updated(Iroha_Builder *b, uint32_t value) {
    return value && !(value >> IROHA_LANE_SHIFT) && iroha_get(b, value).op == IROHA_EXPR_UPDATE;
}

static uint32_t iroha_snapshot(Iroha_Builder *b, uint32_t version, uint32_t offset,
                               uint32_t width, uint32_t lanes);

static uint32_t iroha_cut(Iroha_Builder *b, uint32_t v, uint32_t offset, uint32_t width,
                          uint32_t lanes) {
    if (!v) {
        return 0;
    }
    uint32_t top = iroha_top_bits(width, lanes);
    iroha_storage(&width, &lanes);
    uint32_t last = width;
    if (top) {
        last = top;
    }
    Iroha_Expression e = iroha_get(b, iroha_part(b, v, 0));
    if (!(v >> IROHA_LANE_SHIFT) && e.op == IROHA_EXPR_UPDATE) {
        if (!offset && width == e.width && lanes == e.kind) {
            return v;
        }
        if (top) {
            uint32_t low  = iroha_snapshot(b, v, offset, width, lanes - 1);
            uint32_t high = iroha_snapshot(b, v, offset + width * (lanes - 1), top, 1);
            uint32_t out  = iroha_span(b, lanes);
            for (uint32_t i = 0; i + 1 < lanes; ++i) {
                iroha_put(b, &out, i, iroha_part(b, low, i));
            }
            iroha_put(b, &out, lanes - 1, iroha_resize(b, high, width));
            return out;
        }
        return iroha_snapshot(b, v, offset, width, lanes);
    }
    uint32_t stride = e.width;
    if (!offset && stride == width && lanes == iroha_count_lanes(v)) {
        return v;
    }

    if (stride == IROHA_UNSIZED) {
        stride = 64;
    }
    if (stride - 1 >= 65 || width - 1 >= 65 || lanes - 1 >= IROHA_MAX_LANES) {
        return iroha_fail(b, IROHA_PARTIAL);
    }

    uint32_t bits = stride * iroha_count_lanes(v);
    if (offset > bits || width * (lanes - 1) + last > bits - offset) {
        return iroha_fail(b, IROHA_PARTIAL);
    }

    if (iroha_count_lanes(v) == 1 && lanes == 1 && width <= 64) {
        return iroha_resize(b, iroha_slice(b, v, offset, width), width);
    }

    uint32_t source = offset / stride;
    uint32_t low    = offset % stride;
    if (width == e.width && lanes == 1 && !low) {
        return iroha_part(b, v, source);
    }

    uint32_t out = iroha_span(b, lanes);
    for (uint32_t i = 0; i < lanes && b->status == IROHA_OK; ++i) {
        if (width == 65) {
            uint32_t start = offset + i * width;
            uint32_t first = iroha_cut(b, v, start, 64, 1);
            uint32_t last  = iroha_cut(b, v, start + 64, 1, 1);
            iroha_put(b, &out, i, iroha_wide(b, first, last));
            continue;
        }
        uint32_t lane = 0;
        uint32_t size = width;
        if (i + 1 == lanes) {
            size = last;
        }
        for (uint32_t j = 0; j < size;) {
            uint32_t take = stride - low;
            if (take > size - j) {
                take = size - j;
            }

            uint32_t piece = iroha_slice(b, iroha_part(b, v, source), low, take);
            if (!j) {
                lane = iroha_resize(b, piece, width);
            } else {
                lane = iroha_insert(b, lane, piece, j);
            }

            j += take;
            low += take;
            if (low == stride) {
                low = 0;
                ++source;
            }
        }

        iroha_put(b, &out, i, lane);
    }

    return out;
}

static uint32_t iroha_lane_value(Iroha_Builder *b, uint32_t value, uint32_t i, uint32_t width) {
    if (iroha_updated(b, value)) {
        return iroha_snapshot(b, value, i * width, width, 1);
    }
    if (width > 65 && width != IROHA_UNSIZED) {
        return iroha_cut(b, value, i * width, width, 1);
    }
    return iroha_part(b, value, i);
}

static void iroha_index_ref(Iroha_Builder *b, Iroha_Term *t, uint32_t index) {
    if (t->index) {
        uint32_t scale = t->stride / t->width;
        uint32_t outer = iroha_resize(b, t->index, 32);
        uint32_t base  = iroha_pair(b, IROHA_OP_MUL, outer, iroha_literal(b, scale, 32));
        index          = iroha_pair(b, IROHA_OP_ADD, base, iroha_resize(b, index, 32));
        t->lanes += (t->extent - 1) * scale;
    }
    t->index  = index;
    t->extent = t->lanes;
    t->stride = t->width;
    t->lanes  = 1;
}

static int iroha_index_total(Iroha_Builder *b, uint32_t index, uint32_t lanes) {
    uint32_t width = iroha_width(b, index);
    return width < 32 && (1u << width) <= lanes;
}

static uint32_t iroha_array(Iroha_Builder *b, uint32_t lanes) {
    Iroha_Expression table = {
        .op    = IROHA_EXPR_TABLE,
        .width = iroha_width(b, lanes),
        .kind  = iroha_count_lanes(lanes),
        .bits  = lanes,
    };
    return iroha_intern(b, table);
}

static uint32_t iroha_lookup(Iroha_Builder *b, uint32_t table, uint32_t index, uint32_t extent,
                             uint32_t stride, uint32_t offset, uint32_t width, uint32_t outside) {
    Iroha_Expression read = {
        .op    = IROHA_EXPR_LOOKUP,
        .width = width,
        .x     = table,
        .y     = index,
        .z     = outside,
        .kind  = extent,
        .bits  = ((uint64_t)stride << 32) | offset,
    };
    return iroha_intern(b, read);
}

static uint32_t iroha_update_prefix(Iroha_Builder *b, uint32_t *base, uint32_t width,
                                    uint32_t lanes) {
    uint32_t         bits = width * lanes;
    uint32_t         high = 0;
    Iroha_Expression e    = iroha_get(b, *base);
    while (e.op == IROHA_EXPR_UPDATE) {
        if (!e.bits || e.width != width || e.kind != lanes) {
            return lanes;
        }
        Iroha_Expression pos = iroha_get(b, e.y);
        if (pos.op == IROHA_OP_MERGE) {
            Iroha_Value skip = iroha_constant(b, pos.y);
            if (skip.width && skip.bits >= bits) {
                pos = iroha_get(b, pos.x);
            }
        }
        while (pos.op == IROHA_OP_UINT || pos.op == IROHA_OP_MOD) {
            pos = iroha_get(b, pos.x);
        }
        if (pos.op != IROHA_OP_LITERAL || pos.bits >= bits || pos.bits + e.bits >= bits) {
            return lanes;
        }
        if (high < pos.bits + e.bits) {
            high = (uint32_t)(pos.bits + e.bits);
        }
        *base = e.x;
        e     = iroha_get(b, *base);
    }
    if (e.width != width) {
        return lanes;
    }
    if (e.op == IROHA_EXPR_TABLE) {
        *base = (uint32_t)e.bits;
    }
    return (high + width - 1) / width;
}

static uint32_t iroha_snapshot(Iroha_Builder *b, uint32_t version, uint32_t offset,
                               uint32_t width, uint32_t lanes) {
    iroha_storage(&width, &lanes);
    uint32_t out   = iroha_span(b, lanes);
    uint32_t first = iroha_integer(b, 0);
    uint32_t base  = version;
    uint32_t count = lanes;
    if (lanes > 1 && !offset) {
        count = iroha_update_prefix(b, &base, width, lanes);
    }
    for (uint32_t i = 0; i < count && b->status == IROHA_OK; ++i) {
        uint32_t part = iroha_lookup(b, version, first, 1, 0, offset + i * width, width, 0);
        iroha_put(b, &out, i, part);
    }
    for (uint32_t i = count; i < lanes && b->status == IROHA_OK; ++i) {
        iroha_put(b, &out, i, iroha_part(b, base, i));
    }
    return out;
}

static uint32_t iroha_index_read(Iroha_Builder *b, uint32_t source, uint32_t index, uint32_t extent,
                                 uint32_t stride, uint32_t offset, uint32_t width, uint32_t lanes,
                                 int mask) {
    uint32_t value = 0;
    uint32_t part  = width;
    uint32_t n     = lanes;
    iroha_storage(&part, &n);
    if (!iroha_index_total(b, index, extent)) {
        if (mask) {
            value = iroha_literal(b, 0, part);
        } else {
            value = iroha_unknown(b, part, 0);
        }
    }

    if ((extent > 2 && source >> IROHA_LANE_SHIFT) || iroha_updated(b, source)) {
        if (part != 65 && iroha_width(b, source) != 65) {
            uint32_t table = source;
            if (source >> IROHA_LANE_SHIFT) {
                table = iroha_array(b, source);
            }
            uint32_t out   = iroha_span(b, n);
            for (uint32_t i = 0; i < n && b->status == IROHA_OK; ++i) {
                uint32_t low = offset + i * part;
                uint32_t id  = iroha_lookup(b, table, index, extent, stride, low, part, value);
                iroha_put(b, &out, i, id);
            }
            return out;
        }
    }

    int direct = !offset && width == stride && lanes == 1 && iroha_width(b, source) == width;
    for (uint32_t i = 0; i < extent && b->status == IROHA_OK; ++i) {
        uint32_t lane;
        if (direct) {
            lane = iroha_lane_value(b, source, i, width);
        } else {
            lane = iroha_cut(b, source, offset + i * stride, width, lanes);
        }
        if (!value) {
            value = lane;
        } else {
            uint32_t match = iroha_pair(b, IROHA_OP_EQ, index, iroha_integer(b, i));
            value          = iroha_map(b, IROHA_OP_MERGE, lane, value, match);
        }
    }
    return value;
}

static Iroha_Term iroha_reg_ref(Iroha_Builder *b, uint32_t reg, uint32_t width, uint32_t lanes,
                                int source);

static uint32_t iroha_loaded_lanes(const Iroha_Builder *b, const Iroha_Term *t) {
    if (t->space || !iroha_in_range(t->operand, 1, b->operands)) {
        return t->lanes;
    }
    const Iroha_Operand_View *view = b->views[t->operand - 1];
    if (!view || !view->broadcast || view->lanes >= t->lanes) {
        return t->lanes;
    }
    return view->lanes;
}

static Iroha_Term iroha_index_lane(Iroha_Builder *b, Iroha_Term t, uint32_t index) {
    Iroha_Value known = iroha_constant(b, index);
    uint32_t loaded = iroha_loaded_lanes(b, &t);
    if (loaded < t.lanes && index && !(index >> IROHA_LANE_SHIFT) &&
        (!known.width || known.bits < t.lanes)) {
        index   = iroha_pair(b, IROHA_OP_AND, index, iroha_integer(b, loaded - 1));
        known   = iroha_constant(b, index);
        t.lanes = loaded;
    }
    if (t.reg && !t.slot && !t.bank_index && t.extent) {
        if (!index || index >> IROHA_LANE_SHIFT || known.bits >= t.extent) {
            iroha_fail(b, IROHA_PARTIAL);
            return (Iroha_Term){0};
        }
        if (!known.width) {
            uint32_t bits = iroha_width(b, index);
            if (bits < 32 && t.extent > (1u << bits)) {
                t.extent = 1u << bits;
            }
            return (Iroha_Term){
                .reg        = t.reg,
                .width      = iroha_view(t.reg).bits,
                .lanes      = 1,
                .bank_index = (uint16_t)index,
                .bank_count = (uint16_t)t.extent,
            };
        }
        uint32_t reg = iroha_bank_row(t.reg, (uint32_t)known.bits);
        return iroha_reg_ref(b, reg, iroha_view(reg).bits, 1, 0);
    }
    if (known.width && known.bits < t.lanes) {
        t.offset += (uint32_t)known.bits * t.width;
        t.value = iroha_lane_value(b, t.value, (uint32_t)known.bits, t.width);
        t.lanes = 1;
        return t;
    }

    if (known.width || t.lanes - 1 >= IROHA_MAX_LANES || !index || index >> IROHA_LANE_SHIFT) {
        iroha_fail(b, IROHA_PARTIAL);
        return (Iroha_Term){0};
    }
    if (t.value) {
        if (t.slot) {
            t.slot->owned = 0;
        }
        t.value = iroha_index_read(b, t.value, index, t.lanes, t.width, 0, t.width, 1, 0);
    }
    iroha_index_ref(b, &t, index);
    return t;
}

static int iroha_negative(Iroha_Builder *b, uint32_t value);

static Iroha_Term iroha_flat_cast(Iroha_Builder *b, unsigned op, Iroha_Term x, uint32_t width) {
    if (x.width == IROHA_UNSIZED) {
        if (op == IROHA_OP_BITS && width > 64 && iroha_negative(b, x.value)) {
            op = IROHA_OP_SEXT;
        }
        x.value = iroha_map(b, IROHA_OP_BITS, x.value, iroha_integer(b, 64), 0);
        x.width = 64;
    }
    if (width == 65 && x.width <= 64) {
        return iroha_term(b, iroha_map(b, op, x.value, iroha_integer(b, width), 0));
    }

    if (width == x.width && x.lanes > 1) {
        return (Iroha_Term){.value = x.value, .width = width, .lanes = x.lanes};
    }
    if (width <= x.width && x.lanes == 1) {
        return iroha_flat(iroha_cut(b, x.value, 0, width, 1), width);
    }

    uint32_t stride = width;
    uint32_t count  = x.lanes;
    uint32_t chunks = iroha_storage(&stride, &count);
    uint32_t out = iroha_span(b, count);
    for (uint32_t i = 0; i < x.lanes && b->status == IROHA_OK; ++i) {
        uint32_t base = i * x.width;
        uint32_t j    = 0;
        for (; j < chunks && j * stride < x.width && b->status == IROHA_OK; ++j) {
            uint32_t bits = x.width - j * stride;
            if (bits > stride) {
                bits = stride;
            }
            uint32_t part = iroha_cut(b, x.value, base + j * stride, bits, 1);
            if (bits < stride) {
                part = iroha_pair(b, op, part, iroha_integer(b, stride));
            }
            iroha_put(b, &out, i * chunks + j, part);
        }
        if (j < chunks && b->status == IROHA_OK) {
            uint32_t fill;
            if (op == IROHA_OP_SEXT) {
                uint32_t sign = iroha_cut(b, x.value, base + x.width - 1, 1, 1);
                fill = iroha_pair(b, op, sign, iroha_integer(b, stride));
            } else {
                fill = iroha_literal(b, 0, stride);
            }
            for (; j < chunks; ++j) {
                iroha_put(b, &out, i * chunks + j, fill);
            }
        }
    }
    return (Iroha_Term){.value = out, .width = width, .lanes = x.lanes};
}

static uint32_t iroha_top_value(Iroha_Builder *b, uint32_t value, uint32_t width) {
    if (!value || value >> IROHA_LANE_SHIFT || iroha_updated(b, value)) {
        return iroha_cut(b, value, 0, width, 1);
    }
    Iroha_Term x  = iroha_term(b, value);
    unsigned   op = IROHA_OP_ZEXT;
    if (x.width == IROHA_UNSIZED) {
        op = IROHA_OP_SEXT;
    }
    return iroha_flat_cast(b, op, x, width).value;
}

static uint32_t iroha_product_high(Iroha_Builder *b, uint32_t x, uint32_t y) {
    uint32_t mask  = iroha_literal(b, UINT32_MAX, 64);
    uint32_t shift = iroha_integer(b, 32);
    uint32_t xl    = iroha_pair(b, IROHA_OP_AND, x, mask);
    uint32_t xh    = iroha_pair(b, IROHA_OP_SHR, x, shift);
    uint32_t yl    = iroha_pair(b, IROHA_OP_AND, y, mask);
    uint32_t yh    = iroha_pair(b, IROHA_OP_SHR, y, shift);
    uint32_t ll    = iroha_pair(b, IROHA_OP_MUL, xl, yl);
    uint32_t hl    = iroha_pair(b, IROHA_OP_MUL, xh, yl);
    uint32_t lh    = iroha_pair(b, IROHA_OP_MUL, xl, yh);
    uint32_t hh    = iroha_pair(b, IROHA_OP_MUL, xh, yh);
    uint32_t carry = iroha_pair(b, IROHA_OP_SHR, ll, shift);
    hl             = iroha_pair(b, IROHA_OP_ADD, hl, carry);
    uint32_t mid   = iroha_pair(b, IROHA_OP_AND, hl, mask);
    lh             = iroha_pair(b, IROHA_OP_ADD, lh, mid);
    uint32_t left  = iroha_pair(b, IROHA_OP_SHR, hl, shift);
    uint32_t right = iroha_pair(b, IROHA_OP_SHR, lh, shift);
    carry          = iroha_pair(b, IROHA_OP_ADD, left, right);
    return iroha_pair(b, IROHA_OP_ADD, hh, carry);
}

static Iroha_Term iroha_product(Iroha_Builder *b, uint32_t x, uint32_t y) {
    uint32_t xl   = iroha_cut(b, x, 0, 64, 1);
    uint32_t xh   = iroha_cut(b, x, 64, 64, 1);
    uint32_t yl   = iroha_cut(b, y, 0, 64, 1);
    uint32_t yh   = iroha_cut(b, y, 64, 64, 1);
    uint32_t low  = iroha_pair(b, IROHA_OP_MUL, xl, yl);
    uint32_t high = iroha_product_high(b, xl, yl);
    uint32_t lhs  = iroha_pair(b, IROHA_OP_MUL, xl, yh);
    uint32_t rhs  = iroha_pair(b, IROHA_OP_MUL, xh, yl);
    uint32_t sum  = iroha_pair(b, IROHA_OP_ADD, lhs, rhs);
    high          = iroha_pair(b, IROHA_OP_ADD, high, sum);
    uint32_t out  = iroha_span(b, 2);
    iroha_put(b, &out, 0, low);
    iroha_put(b, &out, 1, high);
    return iroha_flat(out, 128);
}

static inline int iroha_word_pair(unsigned op) {
    return (op >= IROHA_OP_ADD && op <= IROHA_OP_XOR) || op == IROHA_OP_MERGE;
}

static uint64_t iroha_slice_mask(Iroha_Builder *b, uint32_t id, unsigned *budget) {
    Iroha_Expression e = iroha_get(b, id);
    uint64_t full = iroha_low_mask(e.width);
    if (!*budget) {
        return full;
    }
    --*budget;
    if (e.op == IROHA_OP_LITERAL) {
        return e.bits;
    }
    if (e.op == IROHA_EXPR_UNKNOWN && e.kind == IROHA_OP_LOCAL) {
        return 0;
    }
    if (e.op == IROHA_OP_SHL) {
        Iroha_Value shift = iroha_constant(b, e.y);
        if (shift.width && shift.bits < 64) {
            return full & (iroha_slice_mask(b, e.x, budget) << shift.bits);
        }
    }
    if (iroha_word_pair(e.op)) {
        uint64_t a = iroha_slice_mask(b, e.x, budget);
        uint64_t c = iroha_slice_mask(b, e.y, budget);
        if (e.op == IROHA_OP_AND) {
            return a & c;
        }
        if (e.op == IROHA_OP_MUL) {
            uint64_t step = (a & (0 - a)) * (c & (0 - c));
            return full & (0 - step);
        }
        if (iroha_is_add_sub(e.op)) {
            uint64_t bits = a | c;
            return full & (bits | (0 - bits));
        }
        return a | c;
    }
    return full;
}

static uint64_t iroha_slice_positions(Iroha_Builder *b, uint32_t index) {
    unsigned budget = IROHA_PATH_MAX;
    return iroha_slice_mask(b, index, &budget);
}

static uint64_t iroha_slice_factor(Iroha_Builder *b, uint32_t id, uint32_t unit) {
    if (id == unit) {
        return 1;
    }
    Iroha_Expression e = iroha_get(b, id);
    if (e.op == IROHA_OP_LITERAL && !e.bits) {
        return 0;
    }
    if (e.op == IROHA_OP_MUL && e.y == unit) {
        Iroha_Value factor = iroha_constant(b, e.x);
        if (factor.width) {
            return factor.bits;
        }
    }
    return UINT64_MAX;
}

static uint32_t iroha_vector_capacity(Iroha_Builder *b, uint32_t length) {
    Iroha_Expression e = iroha_get(b, length);
    if (e.op == IROHA_OP_UINT) {
        e = iroha_get(b, e.x);
    }
    if (e.op == IROHA_EXPR_INPUT && e.kind == IROHA_LOCATION_FIELD &&
        e.bits % IROHA_SYMBOL_COUNT == IROHA_SYM_VLEN) {
        return IrohaRegisterWidth(IROHA_REG_RISCV_V0);
    }
    return 0;
}

static uint32_t iroha_slice_length(Iroha_Builder *b, uint32_t high, uint32_t low) {
    uint64_t offset = 1;
    uint32_t end    = iroha_slice_base(b, high, &offset);
    if (offset || (iroha_width(b, end) != IROHA_UNSIZED && !iroha_vector_capacity(b, end))) {
        return 0;
    }
    Iroha_Expression start = iroha_get(b, low);
    if (start.op == IROHA_OP_LITERAL && !start.bits) {
        return end;
    }
    Iroha_Expression stop = iroha_get(b, end);
    if (stop.op == IROHA_OP_ADD) {
        if (stop.x == low) {
            return stop.y;
        }
        if (stop.y == low) {
            return stop.x;
        }
    }
    if (stop.op == IROHA_OP_MUL) {
        uint64_t factor = iroha_slice_factor(b, end, stop.y);
        if (factor && factor != UINT64_MAX &&
            iroha_slice_factor(b, low, stop.y) == factor - 1) {
            return stop.y;
        }
    }
    return 0;
}

static uint32_t iroha_slice_capacity(Iroha_Builder *b, uint32_t length, uint32_t bits);

static Iroha_Term iroha_variable_slice(Iroha_Builder *b, Iroha_Term x, uint32_t high,
                                      uint32_t low) {
    uint32_t bits  = x.width;
    uint32_t width = 1;
    if (low) {
        width = iroha_slice_span(b, high, low, bits);
        if (!width) {
            return (Iroha_Term){0};
        }
        if (width == IROHA_UNSIZED) {
            if (bits > 64 && !x.index && !x.space && !x.bank_index) {
                uint32_t length = iroha_slice_length(b, high, low);
                uint32_t size   = iroha_slice_capacity(b, length, bits);
                if (size) {
                    x.length = length;
                    x.width  = size;
                    x.index  = low;
                    x.stride = 1;
                    x.extent = bits - 63;
                    return x;
                }
            }
            if (!x.value || (bits > 64 && iroha_slice_positions(b, high) >= 64)) {
                iroha_fail(b, IROHA_PARTIAL);
                return (Iroha_Term){0};
            }
            if (bits > 64) {
                x.value = iroha_cut(b, x.value, 0, 64, 1);
            }
            uint32_t value = iroha_build_op(b, IROHA_OP_SLICE, x.value, high, low);
            if (bits <= 64 && x.slot && !x.index && !x.space && !x.bank_index) {
                x.value  = value;
                x.width  = IROHA_UNSIZED;
                x.index  = low;
                x.stride = 1;
                x.extent = bits;
                return x;
            }
            return iroha_term(b, value);
        }
    } else {
        low = high;
    }

    uint32_t index  = low;
    uint32_t stride = 1;
    if (bits > 64 || x.space) {
        uint32_t mask = bits | (uint32_t)iroha_slice_positions(b, low);
        if (x.index) {
            mask |= x.stride;
        }
        stride = mask & (0u - mask);
        if (stride > 1) {
            index = iroha_pair(b, IROHA_OP_SHR, low, iroha_integer(b, iroha_first_bit(stride)));
        }
    }
    uint32_t extent = (bits - width) / stride + 1;
    uint32_t limit  = iroha_width(b, index);
    if (limit < 32 && extent > (1u << limit)) {
        extent = 1u << limit;
    }
    if (!extent || (x.space && (stride & 7))) {
        iroha_fail(b, IROHA_PARTIAL);
        return (Iroha_Term){0};
    }
    if (x.value) {
        if (bits > 64 && x.slot) {
            x.slot->owned = 0;
        }
        if (bits > 64 && width == 1 && stride == 1 && !(bits % 64)) {
            uint32_t word = iroha_pair(b, IROHA_OP_SHR, index, iroha_integer(b, 6));
            uint32_t bit  = iroha_pair(b, IROHA_OP_AND, index, iroha_integer(b, 63));
            uint32_t part = iroha_index_read(b, x.value, word, (extent + 63) / 64, 64, 0, 64, 1, 0);
            x.value       = iroha_pair(b, IROHA_OP_BIT, part, bit);
        } else if (bits > 64) {
            x.value = iroha_index_read(b, x.value, index, extent, stride, 0, width, 1, 0);
        } else if (width == 1) {
            x.value = iroha_pair(b, IROHA_OP_BIT, x.value, low);
        } else {
            x.value = iroha_build_op(b, IROHA_OP_SLICE, x.value, high, low);
        }
    }
    if (x.slot || x.space || x.bank_index) {
        x.width = stride;
        x.lanes = extent;
        iroha_index_ref(b, &x, index);
    }
    x.width = width;
    return x;
}

static Iroha_Term iroha_wide_map(Iroha_Builder *b, unsigned op, const Iroha_Term *a, unsigned arity,
                                 uint32_t width);

static Iroha_Term iroha_slice_lanes(Iroha_Builder *b, Iroha_Term x, uint32_t op, uint32_t y,
                                   uint32_t z) {
    Iroha_Term a[]   = {x, iroha_term(b, y), iroha_term(b, z)};
    uint32_t   width = 1;
    if (op == IROHA_OP_SLICE) {
        uint32_t count = iroha_count_lanes(y | z);
        for (uint32_t i = 0; i < count && b->status == IROHA_OK; ++i) {
            uint32_t    high = iroha_part(b, y, i);
            uint32_t    low  = iroha_part(b, z, i);
            Iroha_Value hi   = iroha_constant(b, high);
            Iroha_Value lo   = iroha_constant(b, low);
            uint32_t    bits;
            if (hi.width && lo.width) {
                if (hi.bits >= x.width || hi.bits < lo.bits) {
                    iroha_fail(b, IROHA_PARTIAL);
                    break;
                }
                bits = (uint32_t)(hi.bits - lo.bits + 1);
            } else {
                bits = iroha_slice_span(b, high, low, x.width);
            }
            if (!bits || bits == IROHA_UNSIZED || (i && width != bits)) {
                iroha_fail(b, IROHA_PARTIAL);
                break;
            }
            width = bits;
        }
    }
    return iroha_wide_map(b, op, a, 2 + !!z, width);
}

static int iroha_wide_width(uint32_t width) {
    return width > 64 && width != IROHA_UNSIZED;
}

static Iroha_Term iroha_project_slice(Iroha_Builder *b, Iroha_Term x, uint32_t op, uint32_t y,
                                     uint32_t z) {
    int global = x.slot && x.slot->global;
    if (x.lanes > 1 && !x.operand && (x.reg || x.space || global)) {
        x.width *= x.lanes;
        x.lanes = 1;
    }
    if (x.lanes != 1 || (y | z) >> IROHA_LANE_SHIFT) {
        if (iroha_wide_width(x.width)) {
            return iroha_slice_lanes(b, x, op, y, z);
        }
        return iroha_term(b, iroha_map(b, op, x.value, y, z));
    }
    if (x.width == IROHA_UNSIZED) {
        x.width = 64;
    }
    Iroha_Value hi = iroha_constant(b, y);
    Iroha_Value lo = hi;
    if (op == IROHA_OP_SLICE) {
        lo = iroha_constant(b, z);
    }
    if (!hi.width || !lo.width) {
        return iroha_variable_slice(b, x, y, z);
    }
    uint32_t bits = x.width;
    if (hi.bits >= bits || hi.bits < lo.bits) {
        iroha_fail(b, IROHA_PARTIAL);
        return (Iroha_Term){0};
    }
    x.offset += (uint32_t)lo.bits;
    x.width = (uint32_t)(hi.bits - lo.bits + 1);
    if (x.width == IROHA_UNSIZED) {
        iroha_chunks(x.width, &x.width, &x.lanes);
    }
    if (bits > 64 || iroha_count_lanes(x.value) > 1) {
        x.value = iroha_cut(b, x.value, (uint32_t)lo.bits, x.width, x.lanes);
    } else if (x.value) {
        x.value = iroha_slice(b, x.value, (uint32_t)lo.bits, x.width);
    }
    return x;
}

static Iroha_Term iroha_math_lane(Iroha_Builder *b, uint32_t op, Iroha_Term x, Iroha_Term y);

static Iroha_Term iroha_flat_compare(Iroha_Builder *b, unsigned op, unsigned kind, Iroha_Term x,
                                     Iroha_Term y) {
    op = iroha_relation(op);
    uint32_t result = b->no;
    if (op == IROHA_OP_EQ || op == IROHA_OP_LE || op == IROHA_OP_GE) {
        result = b->yes;
    }
    if (op == IROHA_OP_GT || op == IROHA_OP_GE) {
        uint32_t tmp = x.value;
        x.value      = y.value;
        y.value      = tmp;
    }
    for (uint32_t low = 0; low < x.width && b->status == IROHA_OK; low += 64) {
        uint32_t width = x.width - low;
        if (width > 64) {
            width = 64;
        }
        uint32_t left  = iroha_cut(b, x.value, low, width, 1);
        uint32_t right = iroha_cut(b, y.value, low, width, 1);
        if (left == right) {
            continue;
        }
        if (op == IROHA_OP_EQ || op == IROHA_OP_NE) {
            uint32_t fold = IROHA_OP_AND;
            if (op == IROHA_OP_NE) {
                fold = IROHA_OP_OR;
            }
            result = iroha_pair(b, fold, result, iroha_pair(b, op, left, right));
        } else {
            uint32_t test = IROHA_OP_ULT;
            if (low + width == x.width && kind == IROHA_SCALAR_SIGNED) {
                test = IROHA_OP_SLT;
            }
            uint32_t equal = iroha_pair(b, IROHA_OP_EQ, left, right);
            uint32_t less  = iroha_pair(b, test, left, right);
            result         = iroha_build_op(b, IROHA_OP_MERGE, result, less, equal);
        }
    }
    return iroha_term(b, result);
}

static Iroha_Term iroha_flat_word(Iroha_Builder *b, unsigned op, Iroha_Term x, Iroha_Term y,
                                  uint32_t z) {
    uint32_t stride = x.width;
    uint32_t count  = 1;
    iroha_storage(&stride, &count);
    if (stride == 65) {
        stride = 64;
    }
    uint32_t out   = iroha_span(b, count);
    uint32_t carry = b->no;
    for (uint32_t low = 0; low < x.width && b->status == IROHA_OK; low += stride) {
        uint32_t width = stride;
        if (width > x.width - low) {
            width = x.width - low;
        }
        uint32_t left  = iroha_cut(b, x.value, low, width, 1);
        uint32_t right = 0;
        if (y.value) {
            right = iroha_cut(b, y.value, low, width, 1);
        }
        unsigned kind = op;
        if (op == IROHA_OP_NEG) {
            right = left;
            left  = iroha_literal(b, 0, width);
            kind  = IROHA_OP_SUB;
        }
        uint32_t part = iroha_build_op(b, kind, left, right, z);
        if (iroha_is_add_sub(kind)) {
            uint32_t sum = part;
            if (carry != b->no) {
                sum = iroha_pair(b, kind, part, iroha_resize(b, carry, width));
            }
            if (low + width < x.width) {
                unsigned test = IROHA_OP_ULT;
                if (kind == IROHA_OP_SUB) {
                    test = IROHA_OP_UGT;
                }
                uint32_t next = iroha_pair(b, test, part, left);
                if (sum != part) {
                    next = iroha_pair(b, IROHA_OP_OR, next, iroha_pair(b, test, sum, part));
                }
                carry = next;
            }
            part = sum;
        }
        if (x.width == 65 && low) {
            out = iroha_wide(b, out, part);
        } else {
            if (stride != width) {
                part = iroha_resize(b, part, stride);
            }
            iroha_put(b, &out, low / stride, part);
        }
    }
    return iroha_flat(out, x.width);
}

static Iroha_Term iroha_flat_product(Iroha_Builder *b, Iroha_Term x, Iroha_Term y);

static Iroha_Term iroha_wide_lane(Iroha_Builder *b, unsigned op, Iroha_Term x, Iroha_Term y,
                                  uint32_t z, uint32_t width) {
    unsigned kind = iroha_scalar_kind(op);
    if (op == IROHA_OP_BIT || op == IROHA_OP_SLICE) {
        return iroha_project_slice(b, x, op, y.value, z);
    }
    if (kind == IROHA_SCALAR_SHIFT || kind == IROHA_SCALAR_DIVIDE ||
        (op >= IROHA_EXPR_POPCNT && op <= IROHA_EXPR_TRAILZ)) {
        return iroha_math_lane(b, op, x, y);
    }
    if (op == IROHA_OP_NOT) {
        op = IROHA_OP_EQ;
        y  = iroha_term(b, iroha_integer(b, 0));
    }
    if (x.width == IROHA_UNSIZED) {
        x = iroha_flat_cast(b, IROHA_OP_SEXT, x, y.width);
    } else if (y.width == IROHA_UNSIZED) {
        y = iroha_flat_cast(b, IROHA_OP_SEXT, y, x.width);
    }
    if (kind == IROHA_SCALAR_COMPARE || kind == IROHA_SCALAR_SIGNED || op == IROHA_OP_EQ) {
        unsigned cast = IROHA_OP_ZEXT;
        if (kind == IROHA_SCALAR_SIGNED) {
            cast = IROHA_OP_SEXT;
        }
        if (x.width < y.width) {
            x = iroha_flat_cast(b, cast, x, y.width);
        } else if (y.width < x.width) {
            y = iroha_flat_cast(b, cast, y, x.width);
        }
        return iroha_flat_compare(b, op, kind, x, y);
    }
    if (y.lanes && x.width != y.width) {
        iroha_fail(b, IROHA_PARTIAL);
        return (Iroha_Term){0};
    }
    if (op == IROHA_OP_MUL) {
        if (width > 128) {
            return iroha_flat_product(b, x, y);
        }
        x = iroha_flat_cast(b, IROHA_OP_ZEXT, x, 128);
        y = iroha_flat_cast(b, IROHA_OP_ZEXT, y, 128);
        return iroha_flat_cast(b, IROHA_OP_TRUNC, iroha_product(b, x.value, y.value), width);
    }
    if (iroha_word_pair(op) || op == IROHA_OP_NEG || op == IROHA_OP_INV) {
        return iroha_flat_word(b, op, x, y, z);
    }
    iroha_fail(b, IROHA_PARTIAL);
    return (Iroha_Term){0};
}

static Iroha_Term iroha_wide_uint(Iroha_Builder *b, Iroha_Term x) {
    for (uint32_t i = 0; i < x.lanes && b->status == IROHA_OK; ++i) {
        for (uint32_t low = 64; low < x.width; low += 64) {
            uint32_t width = x.width - low;
            if (width > 64) {
                width = 64;
            }
            uint32_t part = iroha_cut(b, x.value, i * x.width + low, width, 1);
            Iroha_Value high = iroha_constant(b, part);
            if (!high.width || high.bits) {
                return (Iroha_Term){.value = x.value, .width = x.width, .lanes = x.lanes};
            }
        }
    }
    Iroha_Term low = iroha_flat_cast(b, IROHA_OP_TRUNC, x, 64);
    return iroha_term(b, iroha_map(b, IROHA_OP_UINT, low.value, 0, 0));
}

static Iroha_Term iroha_wide_map(Iroha_Builder *b, unsigned op, const Iroha_Term *a, unsigned arity,
                                 uint32_t width) {
    if (op == IROHA_OP_UINT) {
        return iroha_wide_uint(b, a[0]);
    }
    uint32_t lanes = 1;
    for (unsigned i = 0; i < arity; ++i) {
        if (a[i].lanes > 1) {
            if (lanes > 1 && lanes != a[i].lanes) {
                iroha_fail(b, IROHA_PARTIAL);
                return (Iroha_Term){0};
            }
            lanes = a[i].lanes;
        }
    }
    uint32_t stride = width;
    uint32_t count  = lanes;
    uint32_t chunks = iroha_storage(&stride, &count);
    uint32_t out    = 0;
    if (lanes > 1) {
        out = iroha_span(b, count);
    }
    for (uint32_t i = 0; i < lanes && b->status == IROHA_OK; ++i) {
        Iroha_Term x = a[0];
        Iroha_Term y = {0};
        uint32_t   z = 0;
        if (x.lanes > 1) {
            x = iroha_flat(iroha_lane_value(b, x.value, i, x.width), x.width);
        }
        if (arity > 1) {
            y = a[1];
            if (y.lanes > 1) {
                y = iroha_flat(iroha_lane_value(b, y.value, i, y.width), y.width);
            }
        }
        if (arity > 2) {
            z = iroha_part(b, a[2].value, i);
        }
        Iroha_Term result = iroha_wide_lane(b, op, x, y, z, width);
        if (lanes == 1) {
            return result;
        }
        if (iroha_count_lanes(result.value) != chunks) {
            result.value = iroha_cut(b, result.value, 0, stride, chunks);
        }
        for (uint32_t j = 0; j < chunks && b->status == IROHA_OK; ++j) {
            iroha_put(b, &out, i * chunks + j, iroha_part(b, result.value, j));
        }
    }
    return (Iroha_Term){.value = out, .width = width, .lanes = lanes};
}

static Iroha_Term iroha_pure_op(Iroha_Builder *b, unsigned op, Iroha_Term *a, unsigned arity) {
    Iroha_Term x = a[0];
    if (op == IROHA_OP_WIDTH) {
        if (x.length) {
            return iroha_term(b, x.length);
        }
        if (x.reg && !x.operand && x.lanes > 1 && x.width * x.lanes == iroha_view(x.reg).bits) {
            return iroha_term(b, iroha_integer(b, x.width * x.lanes));
        }
        if (!x.width || x.width == IROHA_UNSIZED) {
            iroha_fail(b, IROHA_PARTIAL);
        }

        return iroha_term(b, iroha_integer(b, x.width));
    }

    uint32_t y = 0;
    uint32_t z = 0;
    if (arity > 1) {
        y = a[1].value;
    }
    if (arity > 2) {
        z = a[2].value;
    }

    if (op == IROHA_OP_BIT && x.width == 1 && x.lanes > 1) {
        return iroha_index_lane(b, x, y);
    }
    if (op == IROHA_OP_BIT || op == IROHA_OP_SLICE) {
        return iroha_project_slice(b, x, op, y, z);
    }

    unsigned kind = iroha_scalar_kind(op);
    if (kind == IROHA_SCALAR_RESIZE) {
        Iroha_Value size = iroha_constant(b, y);
        if (iroha_wide_width(x.width) || size.bits > 65 ||
            (size.bits == 65 && x.width == IROHA_UNSIZED)) {
            if (!size.width || !size.bits || size.bits > 65536) {
                iroha_fail(b, IROHA_PARTIAL);
                return (Iroha_Term){0};
            }
            return iroha_flat_cast(b, op, x, (uint32_t)size.bits);
        }
    } else if (iroha_wide_width(x.width) || (arity > 1 && iroha_wide_width(a[1].width))) {
        uint32_t other = 0;
        if (arity > 1) {
            other = a[1].width;
        }
        return iroha_wide_map(b, op, a, arity, iroha_result_width(kind, x.width, other));
    }

    return iroha_term(b, iroha_map(b, op, x.value, y, z));
}

static Iroha_Term iroha_recast(Iroha_Builder *b, Iroha_Term x, uint32_t width) {
    uint32_t bits = x.width * x.lanes;
    if (x.width == IROHA_UNSIZED || !width || !bits || bits % width) {
        iroha_fail(b, IROHA_PARTIAL);
        return (Iroha_Term){0};
    }

    uint32_t v = x.value;
    if (width <= 65 || width != bits) {
        v = iroha_cut(b, v, 0, width, bits / width);
    }

    return (Iroha_Term){
        .value = v,
        .width = width,
        .lanes = bits / width,
    };
}

enum {
    IROHA_BOUND_VIEWS = 2,
    IROHA_STATE_FEATURE = UINT16_MAX - 1,
};

static int iroha_stack_view(uint32_t reg) {
    return reg >= IROHA_REG_X86_ST0 && reg <= IROHA_REG_X86_ST7;
}

static int iroha_stack_row(uint32_t reg) {
    return reg >= IROHA_REG_X86_FPU_R0 && reg <= IROHA_REG_X86_FPU_R7;
}

static Iroha_Location iroha_stack_input(Iroha_Location key) {
    if (key.index == IROHA_REG_X86_FPU_R && key.lane < 40) {
        key.index = IROHA_REG_X86_FPU_R0 + key.lane / 5;
        key.lane %= 5;
    }
    return key;
}

static int iroha_same_storage(const Iroha_Query *q, uint32_t a, uint32_t b) {
    uint32_t first  = iroha_reg_base(a);
    uint32_t second = iroha_reg_base(b);
    if (iroha_stack_view(a) || iroha_stack_view(b)) {
        if (iroha_stack_view(b)) {
            if (iroha_stack_view(a)) {
                return a == b;
            }
            a      = b;
            second = first;
        }
        if (!iroha_stack_row(second)) {
            return 0;
        }
        Iroha_Value top = iroha_bound(q->inputs, q->count, IrohaPhysical(IROHA_REG_X86_TOP));
        if (!top.width) {
            top = iroha_bound(q->inputs, q->count, IrohaPhysical(IROHA_REG_X86_FSW));
            top.bits >>= 11;
        }
        return !top.width || ((top.bits + iroha_reg_number(a)) & 7) == second - IROHA_REG_X86_FPU_R0;
    }
    return first == second;
}

static uint32_t iroha_input_offset(Iroha_Input input) {
    return iroha_view(input.location.index).offset + input.location.lane * input.value.width;
}

static unsigned iroha_byte_address_lanes(unsigned form);

static unsigned iroha_address_lanes(const Iroha_Builder *b, unsigned index) {
    if (b->arch == IROHA_BYTE_ARCH && index < b->operands && !b->views[index] &&
        (b->shapes[index].flags & IROHA_MEMORY_OP)) {
        return iroha_byte_address_lanes(b->form);
    }
    return 1;
}

static unsigned iroha_condition(const Iroha_Builder *b) {
    Iroha_Instruction   inst   = {.form = b->form};
    const Iroha_Fields *fields = NULL;
    if (b->decoded) {
        inst = b->decoded->instruction;
        if (b->decoded->fields.bitness) {
            fields = &b->decoded->fields;
        }
    }
    unsigned  index = IrohaEncodingIndex(&inst);
    Iroha_Map map   = IrohaMap(&inst, index);
    if (map.space == IROHA_SPACE_ARM_A64) {
        return 14;
    }
    if (map.space == IROHA_SPACE_ARM_A32) {
        Iroha_Encoding_Info encoding = IrohaEncoding(&inst, index);
        if (fields) {
            return fields->word >> 28;
        }
        if ((b->decoded || map.encodings == 1) && encoding.mask >> 28 == 15) {
            return encoding.match >> 28;
        }
    } else if (fields) {
        if (fields->itstate & 15u) {
            return (fields->itstate >> 4) & 15u;
        }
        return 14;
    }
    return 16;
}

static int iroha_outside_guest(const Iroha_Builder *b, Iroha_Location key) {
    return b->decoded && b->decoded->fields.not_guest && key.kind == IROHA_LOCATION_REGISTER &&
           (key.index == IROHA_REG_X86_VMX_NONROOT || key.index == IROHA_REG_X86_SVM_GUEST_MODE);
}

static uint32_t iroha_input_lane(Iroha_Builder *b, Iroha_Location key, uint32_t width,
                                 uint32_t source) {
    if (key.kind == IROHA_LOCATION_SOURCE || key.kind == IROHA_LOCATION_DESTINATION ||
        key.kind == IROHA_LOCATION_ADDRESS) {
        key.index += b->step * IROHA_MAX_OPERANDS;
    }
    if (key.kind == IROHA_LOCATION_REGISTER) {
        key = iroha_stack_input(key);
    }
    Iroha_Value v = iroha_bound(b->query->inputs, b->query->count, key);
    if (iroha_outside_guest(b, key)) {
        if (v.bits) {
            return iroha_fail(b, IROHA_INVALID);
        }
        return iroha_literal(b, 0, width);
    }
    if (v.width) {
        if (width && width != v.width) {
            return iroha_fail(b, IROHA_INVALID);
        }

        return iroha_literal(b, v.bits, v.width);
    }

    if (key.kind == IROHA_LOCATION_FIELD ||
        (key.kind == IROHA_LOCATION_STATE && key.index == IROHA_KEY_NF)) {
        uint32_t symbol = key.index % IROHA_SYMBOL_COUNT;
        uint64_t bits   = 0;
        if (symbol == IROHA_KEY_OPERAND_SIZE) {
            bits = b->query->width;
        } else if (symbol == IROHA_KEY_ADDRESS_SIZE) {
            bits = b->query->address_width;
        } else if (symbol == IROHA_KEY_LENGTH && b->decoded) {
            bits = b->decoded->instruction.size * 8u;
        } else if (symbol == IROHA_KEY_SPACE) {
            Iroha_Instruction        inst = {.form = b->form};
            const Iroha_Instruction *step = &inst;
            if (b->decoded) {
                step = &b->decoded->instruction;
            }
            bits = IrohaMap(step, IrohaEncodingIndex(step)).space;
        } else if (symbol == IROHA_SYM_TRANSFER_CONDITION) {
            unsigned condition = iroha_condition(b);
            if (condition < 16) {
                return iroha_literal(b, condition, width);
            }
        } else if (b->decoded && b->decoded->fields.bitness) {
            if (symbol == IROHA_KEY_BITNESS) {
                bits = b->decoded->fields.bitness;
            } else if (symbol == IROHA_KEY_OPCODE && width == 8) {
                return iroha_literal(b, b->decoded->fields.word, width);
            } else if (IrohaReadField(b->decoded, (Iroha_Symbol)symbol, &bits)) {
                return iroha_literal(b, bits, width);
            }
        } else if (b->layout && IrohaReadField(b->layout, (Iroha_Symbol)symbol, &bits)) {
            return iroha_literal(b, bits, width);
        }
        if (bits) {
            return iroha_literal(b, bits, width);
        }
        if (!b->decoded && b->arch == IROHA_BYTE_ARCH &&
            iroha_byte_fixed_field(b->form, symbol, width, &bits)) {
            return iroha_literal(b, bits, width);
        }
        unsigned shift = iroha_word_field_shift(b->arch * IROHA_SYMBOL_COUNT + symbol);
        if (shift < 32) {
            Iroha_Instruction inst = {.form = b->form};
            if (b->decoded) {
                inst = b->decoded->instruction;
            }
            if (b->decoded || IrohaMap(&inst, 0).encodings == 1) {
                Iroha_Encoding_Info encoding = IrohaEncoding(&inst, IrohaEncodingIndex(&inst));
                uint32_t mask = (uint32_t)iroha_low_mask(width) << shift;
                if ((encoding.mask & mask) == mask) {
                    return iroha_literal(b, encoding.match >> shift, width);
                }
            }
        }
    }

    if (source) {
        return source;
    }

    Iroha_Expression e = {
        .op    = IROHA_EXPR_INPUT,
        .width = width,
        .kind  = key.kind,
        .bits  = key.index | ((uint64_t)key.lane << 32),
    };
    uint32_t value = iroha_intern(b, e);
    if (key.kind == IROHA_LOCATION_REGISTER && b->physical == IROHA_BOUND_VIEWS) {
        uint32_t low = key.lane * width;
        for (uint32_t i = 0; i < b->query->count; ++i) {
            Iroha_Input input = b->query->inputs[i];
            if (input.location.kind != IROHA_LOCATION_REGISTER) {
                continue;
            }
            input.location = iroha_stack_input(input.location);
            if (iroha_stack_row(key.index) && iroha_stack_view(input.location.index) &&
                input.location.lane == key.lane) {
                uint32_t fsw = iroha_input_lane(b, IrohaPhysical(IROHA_REG_X86_FSW), 16, 0);
                uint32_t top = iroha_slice(b, fsw, 11, 3);
                uint32_t row = key.index - IROHA_REG_X86_FPU_R0;
                uint32_t pos = (row - iroha_reg_number(input.location.index)) & 7;
                uint32_t at  = iroha_pair(b, IROHA_OP_EQ, top, iroha_literal(b, pos, 3));
                uint32_t val = iroha_literal(b, input.value.bits, width);
                value        = iroha_build_op(b, IROHA_OP_MERGE, val, value, at);
                continue;
            }
            if (iroha_reg_base(input.location.index) != key.index) {
                continue;
            }
            uint32_t start = iroha_input_offset(input);
            uint32_t end   = start + input.value.width;
            if (start >= low + width || end <= low) {
                continue;
            }
            uint64_t bits = input.value.bits;
            if (start < low) {
                bits >>= low - start;
                start = low;
            }
            if (end > low + width) {
                end = low + width;
            }
            value = iroha_insert(b, value, iroha_literal(b, bits, end - start), start - low);
        }
    }
    return value;
}

static uint32_t iroha_input_value(Iroha_Builder *b, Iroha_Location key, uint32_t width,
                                  uint32_t lanes) {
    uint32_t result = iroha_span(b, lanes);
    for (uint32_t i = 0; i < lanes && b->status == IROHA_OK; ++i, ++key.lane) {
        iroha_put(b, &result, i, iroha_input_lane(b, key, width, 0));
    }

    return result;
}

static uint16_t *iroha_position(Iroha_Builder *b, Iroha_Location key) {
    uint32_t hash = key.index ^ key.kind ^ key.lane;
    uint16_t *at  = b->positions + hash % IROHA_COUNT(b->positions);
    uint64_t path = ((uint64_t)key.lane << 32) | key.index;
    while (*at) {
        uint32_t       i     = *at - 1;
        Iroha_Location prior = b->keys[i];
        if (prior.index == key.index && prior.kind == key.kind && prior.lane == key.lane) {
            break;
        }
        at = b->branches[i] + (path & 3);
        path >>= 2;
    }
    return at;
}

static void iroha_index_slot(Iroha_Builder *b, uint16_t *position, uint32_t slot) {
    memset(b->branches[slot], 0, sizeof(b->branches[slot]));
    *position = (uint16_t)(slot + 1);
}

static Iroha_Slot *iroha_global(Iroha_Builder *b, Iroha_Location key, uint32_t width,
                                uint32_t lanes) {
    Iroha_Location canonical = key;
    if (key.kind == IROHA_LOCATION_REGISTER) {
        canonical.index = iroha_whole_register(key.index);
    }
    uint16_t *position = iroha_position(b, canonical);
    if (*position) {
        return b->globals + *position - 1;
    }

    if (b->locations == IROHA_GLOBAL_MAX) {
        iroha_fail(b, IROHA_LIMIT);
        return NULL;
    }

    uint32_t id = 0;
    if (key.kind == IROHA_LOCATION_REGISTER &&
        (iroha_view(key.index).flags & IROHA_REG_IGNORE_WRITE)) {
        id = iroha_literal(b, 0, width);
    } else if (key.kind == IROHA_LOCATION_STATE && key.index == IROHA_KEY_NF && (b->facts & 3)) {
        id = iroha_literal(b, (b->facts & 2) != 0, 1);
    } else if (key.kind != IROHA_LOCATION_DESTINATION) {
        id = iroha_input_value(b, key, width, lanes);
    }

    uint32_t i    = b->locations++;
    iroha_index_slot(b, position, i);
    b->keys[i]    = canonical;
    b->globals[i] = (Iroha_Slot){
        .entry  = id,
        .value  = id,
        .width  = width,
        .lanes  = lanes,
        .global = 1,
    };
    if (b->stateful) {
        iroha_region_global(b, i);
    }
    return b->globals + i;
}

static uint32_t iroha_projected_read(Iroha_Builder *b, const Iroha_Term *t, uint32_t value) {
    if (t->index) {
        return iroha_index_read(b, value, t->index, t->extent, t->stride, t->offset,
                                t->width, t->lanes, 0);
    }
    return iroha_cut(b, value, t->offset, t->width, t->lanes);
}

static uint32_t iroha_bank_read(Iroha_Builder *b, const Iroha_Term *t) {
    uint32_t value = 0;
    uint32_t rows  = 0;
    if (t->bank_count > 2 && t->lanes == 1 && t->width <= 64) {
        rows = iroha_span(b, t->bank_count);
    } else if (!iroha_index_total(b, t->bank_index, t->bank_count)) {
        uint32_t width = t->width;
        uint32_t lanes = t->lanes;
        iroha_storage(&width, &lanes);
        value = iroha_intern(b, (Iroha_Expression){
                                   .op    = IROHA_EXPR_UNKNOWN,
                                   .width = width,
                                   .bits  = b->steps,
                               });
    }
    for (uint32_t i = 0; i < t->bank_count && b->status == IROHA_OK; ++i) {
        Iroha_Term row = iroha_reg_ref(b, iroha_bank_row(t->reg, i), 0, 0, 0);
        if (row.slot && t->index) {
            row.slot->owned = 0;
        }
        uint32_t part = iroha_projected_read(b, t, row.value);
        if (rows) {
            iroha_put(b, &rows, i, part);
        } else if (!value) {
            value = part;
        } else {
            uint32_t match = iroha_pair(b, IROHA_OP_EQ, t->bank_index, iroha_integer(b, i));
            value = iroha_map(b, IROHA_OP_MERGE, part, value, match);
        }
    }
    if (rows) {
        return iroha_index_read(b, rows, t->bank_index, t->bank_count, t->width, 0, t->width, 1, 0);
    }
    return value;
}

static void iroha_materialize(Iroha_Builder *b, Iroha_Term *t) {
    Iroha_Slot *s = t->slot;
    if (iroha_updated(b, t->value)) {
        t->value = iroha_snapshot(b, t->value, t->offset, t->width, t->lanes);
        return;
    }
    if (t->bank_index && !t->value) {
        t->value = iroha_bank_read(b, t);
    } else if (s && s->global && !s->value) {
        s->value = iroha_input_value(b, b->keys[s - b->globals], s->width, s->lanes);
        t->value = iroha_projected_read(b, t, s->value);
    }
}

static Iroha_Term iroha_ref(Iroha_Slot *slot) {
    Iroha_Term t = {.slot = slot};
    if (slot) {
        t.value = slot->value;
        t.width = slot->width;
        t.lanes = slot->lanes;
        if (slot->chunks > 1) {
            t.width = t.width * slot->chunks - slot->unused;
            t.lanes /= slot->chunks;
        }
    }

    return t;
}

static Iroha_Term iroha_reg_ref(Iroha_Builder *b, uint32_t reg, uint32_t width, uint32_t lanes,
                                int source) {
    Iroha_Term t = {0};
    if (!reg || reg >= IROHA_REG_COUNT) {
        iroha_fail(b, IROHA_INVALID);
        return t;
    }

    Iroha_View view = iroha_view(reg);
    if (view.arch != b->arch) {
        iroha_fail(b, IROHA_INVALID);
        return t;
    }

    uint32_t base = iroha_reg_base(reg);
    uint32_t bits = iroha_view(base).bits;
    if (iroha_stack_view(reg)) {
        if (width && width * lanes != 80) {
            iroha_fail(b, IROHA_INVALID);
            return t;
        }
        Iroha_Term bank = iroha_reg_ref(b, IROHA_REG_X86_FPU_R, 0, 0, source);
        uint32_t   top  = iroha_reg_ref(b, IROHA_REG_X86_TOP, 3, 1, source).value;
        uint32_t   pos  = iroha_literal(b, iroha_reg_number(reg), 3);
        t               = iroha_index_lane(b, bank, iroha_pair(b, IROHA_OP_ADD, top, pos));
        t.reg           = (uint16_t)reg;
        return t;
    }
    if (iroha_stack_row(base)) {
        view.offset += (base - IROHA_REG_X86_FPU_R0) * 80;
        base         = IROHA_REG_X86_FPU_R;
        bits         = 640;
    } else if (reg == IROHA_REG_X86_FPU_R) {
        bits      = 640;
        view.bits = bits;
        if (!width) {
            width = 80;
            lanes = 8;
        }
    }
    if (!base || !bits || !view.bits || view.offset + view.bits > bits) {
        iroha_fail(b, IROHA_PARTIAL);
        return t;
    }

    uint32_t rows = iroha_register_rows(reg);
    if (rows > 1 && !width) {
        width = view.bits;
        lanes = rows;
    } else if (!width) {
        iroha_chunks(view.bits, &width, &lanes);
    }

    if (!lanes || width > view.bits * rows / lanes) {
        iroha_fail(b, IROHA_INVALID);
        return t;
    }

    uint32_t stride;
    uint32_t count;
    iroha_chunks(bits, &stride, &count);
    count *= rows;
    if (base == IROHA_REG_X86_FPU_R) {
        stride = 16;
        count  = 40;
    }
    t.slot = iroha_global(b, IrohaPhysical(base), stride, count);
    if (t.slot) {
        t.reg      = (uint16_t)reg;
        t.width    = width;
        t.lanes    = lanes;
        t.offset   = view.offset;
        uint32_t v = t.slot->value;
        if (source) {
            v = t.slot->entry;
        }

        t.value = iroha_cut(b, v, view.offset, width, lanes);
    }

    return t;
}

static unsigned iroha_group_register(unsigned reg, unsigned flags, unsigned index) {
    unsigned span = flags >> IROHA_GROUP_WRAP;
    if (span && iroha_reg_number(reg) + index >= span) {
        return reg + index - span;
    }
    return reg + index;
}

unsigned iroha_element_width(unsigned format, unsigned stride) {
    unsigned element = iroha_width_element[iroha_format_variants[format]];
    if (element) {
        return element;
    }
    return stride;
}

static Iroha_Shape iroha_shape(const Iroha_Query *q, unsigned id, unsigned variant) {
    unsigned access  = iroha_access_code(id, variant);
    unsigned format  = iroha_shape_format(id);
    unsigned binding = iroha_shape_binding(id);
    unsigned role    = iroha_shape_role(id);
    unsigned flags   = iroha_role_flags[role] & ~(IROHA_READ_OP | IROHA_WRITE_OP);
    if (iroha_role_class[role] == IROHA_OPMASK_CLASS) {
        flags |= IROHA_OPMASK_OP;
    }
    flags |= (access & 3) << 2;
    flags |= (iroha_access_code(id, 0) & 3) * IROHA_SOURCE_OP;
    unsigned width = q->width;
    if ((flags & IROHA_STACK_OP) && q->stack_width) {
        width = q->stack_width;
    }
    uint32_t bits   = iroha_operand_bits(id, width);
    uint32_t stride = iroha_format_stride[format];
    if (flags & IROHA_SCALABLE_OP) {
        stride = iroha_element_width(format, stride);
    }
    return (Iroha_Shape){bits,
                         stride,
                         flags,
                         (uint16_t)iroha_operand_register(id, binding, bits),
                         iroha_role_upper_bits[role],
                         iroha_binding_name(binding),
                         iroha_binding_slot(binding),
                         iroha_width_variants[iroha_format_variants[format]],
                         iroha_format_pack[format],
                         iroha_role_upper[role],
                         iroha_role_at[role],
                         iroha_role_touch[role],
                         iroha_role_inset[role]};
}

static unsigned iroha_operand_index(Iroha_Builder *b, unsigned side, unsigned ordinal) {
    unsigned flag = IROHA_SOURCE_OP << side;
    for (unsigned i = 0; i < b->operands; ++i) {
        if ((b->shapes[i].flags & flag) && !ordinal--) {
            return i;
        }
    }
    return b->operands;
}

static uint32_t iroha_mask_range(Iroha_Builder *b, uint32_t mask, uint32_t low, uint32_t width,
                                 uint32_t lanes) {
    Iroha_Value bits = iroha_constant(b, mask);
    if (bits.width && bits.bits == iroha_low_mask(bits.width)) {
        return iroha_literal(b, UINT64_MAX, width);
    }

    return iroha_cut(b, mask, low, width, lanes);
}

static uint32_t iroha_pair_value(Iroha_Builder *b, uint32_t lo, uint32_t hi, uint32_t width) {
    if (width == 32) {
        return iroha_insert(b, iroha_resize(b, lo, 64), hi, 32);
    }
    uint32_t value = iroha_span(b, 2);
    iroha_put(b, &value, 0, lo);
    iroha_put(b, &value, 1, hi);
    return value;
}

static Iroha_Term iroha_pair_ref(Iroha_Builder *b, uint32_t reg, uint32_t bits, Iroha_Location key) {
    uint32_t   half   = bits / 2;
    int        source = key.kind == IROHA_LOCATION_SOURCE;
    Iroha_Term lo     = iroha_reg_ref(b, reg, half, 1, source);
    Iroha_Term hi     = lo;
    if (iroha_reg_number(reg)) {
        hi = iroha_reg_ref(b, reg + 1, half, 1, source);
    }
    if (!lo.slot || !hi.slot) {
        return (Iroha_Term){0};
    }
    uint32_t value = iroha_pair_value(b, lo.value, hi.value, half);
    if (!source) {
        uint32_t width;
        uint32_t lanes;
        iroha_chunks(bits, &width, &lanes);
        Iroha_Slot *pair = iroha_global(b, key, width, lanes);
        if (!pair) {
            return (Iroha_Term){0};
        }
        pair->value = value;
        if (lo.slot->mask || hi.slot->mask) {
            uint32_t l = iroha_cut(b, lo.slot->mask, 0, half, 1);
            uint32_t h = iroha_cut(b, hi.slot->mask, 0, half, 1);
            if (!l) {
                l = iroha_literal(b, 0, half);
            }
            if (!h) {
                h = iroha_literal(b, 0, half);
            }
            pair->mask = iroha_pair_value(b, l, h, half);
        }
        lo.slot = pair;
    }
    lo.value = value;
    lo.width = bits;
    return lo;
}

unsigned iroha_tile_stride(unsigned reg, unsigned bits) {
    unsigned file = iroha_view(reg).file;
    for (unsigned i = 0; i < IROHA_COUNT(iroha_tile_files); ++i) {
        const Iroha_Tile_File *tile = iroha_tile_files + i;
        if (tile->file == file && tile->rows) {
            return bits / tile->rows;
        }
    }
    return 0;
}

static Iroha_Term iroha_operand_ref(Iroha_Builder *b, uint32_t i, Iroha_Location key) {
    const Iroha_Shape        *s     = b->shapes + i;
    const Iroha_Operand_View *view  = b->views[i];
    uint32_t                  reg   = 0;
    uint32_t                  width = 0;
    uint32_t                  lanes = 0;
    if (view) {
        reg   = view->reg;
        width = view->width;
        lanes = view->lanes;
    }

    uint32_t bits  = s->bits;
    uint32_t fixed = s->reg;
    if (s->flags & (IROHA_IP_OP | IROHA_ADDRESS_OP)) {
        if (s->flags & IROHA_ADDRESS_OP) {
            bits = b->query->address_width;
            if (!bits) {
                bits = width;
            }
        }
        if (!bits) {
            bits = b->query->width;
            if ((s->flags & IROHA_MODE_IP) && b->decoded && b->decoded->fields.bitness) {
                bits = b->decoded->fields.bitness;
            }
            if ((s->flags & IROHA_WIDE_IP) && bits == 16) {
                bits = 32;
            }
        }
        if (fixed && bits && bits != iroha_view(fixed).bits) {
            fixed = IrohaRegisterAlias(fixed, bits, 0);
        }
    }

    if (b->physical && fixed && !(iroha_view(fixed).flags & IROHA_REG_PSEUDO)) {
        if (reg && reg != fixed && iroha_whole_register(reg) != iroha_whole_register(fixed)) {
            iroha_fail(b, IROHA_INVALID);
        }

        reg = fixed;
    }

    if (s->flags & IROHA_VECTOR_OP) {
        if (s->stride > 64 && width && width <= 64 && lanes) {
            uint32_t chunks = s->stride / width;
            if (!(s->stride % width) && !(lanes % chunks)) {
                lanes /= chunks;
                width  = s->stride;
            }
        }
        if (!width) {
            width = s->stride;
        } else if (s->stride && s->stride != width) {
            iroha_fail(b, IROHA_INVALID);
        }
        if (!width) {
            width = b->query->width;
        }

        if (!lanes && !bits) {
            lanes = b->query->lanes;
            if (!lanes && reg && width) {
                lanes = iroha_view(reg).bits / width;
            }
        } else if (!lanes && width) {
            lanes = bits / width;
        }

        if (!lanes || !width) {
            iroha_fail(b, IROHA_PARTIAL);
        }
        if (s->flags & IROHA_OPMASK_OP) {
            width *= lanes;
            lanes = 1;
        }
    } else {
        if (!lanes) {
            lanes = 1;
            if (!bits && !s->variants && b->query->lanes && (s->flags & IROHA_REGISTER_OP)) {
                lanes = b->query->lanes;
            }
        }
        if (!width) {
            width = b->query->width;
            if (bits) {
                width = bits / lanes;
            }
        }
    }

    if (!width) {
        width = iroha_bound(b->query->inputs, b->query->count, key).width;
        if (!width && reg) {
            width = iroha_view(reg).bits;
        }
    }

    if (!(s->flags & IROHA_VECTOR_OP) && lanes > 1 && width * lanes > 64) {
        width *= lanes;
        lanes  = 1;
        if (reg && width == iroha_view(reg).bits) {
            unsigned row = iroha_tile_stride(reg, width);
            if (row) {
                lanes = width / row;
                width = row;
            }
        }
    }
    if (!view && !reg && !(s->flags & IROHA_VECTOR_OP) && s->stride > 64 && bits > s->stride &&
        bits == width && !(bits % s->stride)) {
        lanes = bits / s->stride;
        width = s->stride;
    }
    uint32_t stride = width;
    uint32_t count  = lanes;
    iroha_storage(&stride, &count);
    if (count > IROHA_MAX_LANES || stride > 64 || (bits && bits != width * lanes)) {
        iroha_fail(b, IROHA_INVALID);
        return (Iroha_Term){0};
    }

    unsigned group = (s->flags >> IROHA_GROUP_SHIFT) & 7u;
    if (b->layout && !reg && group > 1) {
        if (count > IROHA_MAX_LANES / group) {
            iroha_fail(b, IROHA_LIMIT);
            return (Iroha_Term){0};
        }
        count *= group;
        lanes *= group;
    }

    Iroha_Term t;
    if (reg) {
        if (!(s->flags & IROHA_REGISTER_OP)) {
            iroha_fail(b, IROHA_INVALID);
        }

        int source = key.kind == IROHA_LOCATION_SOURCE;
        if (s->flags & IROHA_PAIR_OP) {
            t = iroha_pair_ref(b, reg, bits, key);
        } else if ((s->flags & IROHA_CSR_OP) && iroha_view(reg).bits < width) {
            t       = iroha_reg_ref(b, reg, 0, 0, source);
            t.value = iroha_resize(b, t.value, width);
        } else {
            t = iroha_reg_ref(b, reg, stride, count, source);
            if (s->at && t.slot) {
                uint32_t whole = t.slot->value;
                if (source) {
                    whole = t.slot->entry;
                }
                t.offset += s->at;
                t.value = iroha_cut(b, whole, t.offset, stride, count);
            }
            if (group > 1) {
                unsigned last = iroha_group_register(reg, s->flags, group - 1);
                if (last >= IROHA_REG_COUNT || iroha_view(reg).file != iroha_view(last).file ||
                    (!(s->flags >> IROHA_GROUP_WRAP) && iroha_reg_number(reg) % group)) {
                    iroha_fail(b, IROHA_INVALID);
                    return (Iroha_Term){0};
                }
                uint32_t joined = iroha_span(b, group * count);
                for (unsigned j = 0; j < group && b->status == IROHA_OK; ++j) {
                    uint32_t part = t.value;
                    if (j) {
                        unsigned next = iroha_group_register(reg, s->flags, j);
                        part = iroha_reg_ref(b, next, stride, count, source).value;
                    }
                    for (unsigned k = 0; k < count; ++k) {
                        iroha_put(b, &joined, j * count + k, iroha_part(b, part, k));
                    }
                }
                t.value           = joined;
                b->shapes[i].bits = width * lanes;
                lanes *= group;
            }
        }
    } else if (view && view->immediate) {
        uint64_t bits = view->value;
        if (view->flags & IROHA_OPERAND_TRANSFORMED) {
            bits = view->raw;
        }
        if (view->selector && width >= 16 && width <= 64) {
            bits = (bits & iroha_low_mask(width - 16)) | ((uint64_t)view->selector << (width - 16));
        }
        t = (Iroha_Term){.value = iroha_literal(b, bits, width)};
    } else if ((s->flags & IROHA_BOX_UPPER) && s->upper_bits > stride * count) {
        uint32_t part, n;
        iroha_chunks(s->upper_bits, &part, &n);
        t       = iroha_ref(iroha_global(b, key, part, n));
        t.value = iroha_cut(b, t.value, 0, stride, count);
    } else {
        t = iroha_ref(iroha_global(b, key, stride, count));
    }

    t.width   = width;
    t.lanes   = lanes;
    if (view && view->lanes && view->broadcast && view->broadcast_from) {
        t.lanes = lanes * view->broadcast / view->broadcast_from;
    }
    t.operand = i + 1;
    t.flags   = (uint16_t)s->flags;
    return t;
}

static Iroha_Term iroha_field_ref(Iroha_Builder *b, uint32_t symbol, uint32_t width) {
    if (width > 255) {
        return iroha_term(b, iroha_literal(b, width - 256, 8));
    }
    Iroha_Location key = IrohaField(b->step, symbol);
    if (symbol == IROHA_KEY_BITNESS || symbol == IROHA_KEY_OPERAND_SIZE ||
        symbol == IROHA_KEY_ADDRESS_SIZE || symbol == IROHA_KEY_LENGTH ||
        symbol == IROHA_KEY_SPACE) {
        width = 8;
    } else if (symbol == IROHA_SYM_TRANSFER_CONDITION) {
        width = 8;
    } else if (symbol == IROHA_KEY_NF && width == 1) {
        Iroha_Location state = IrohaState(symbol);
        if ((b->facts & 3) || iroha_bound(b->query->inputs, b->query->count, state).width) {
            key = state;
        }
    }
    if (!width) {
        width = iroha_bound(b->query->inputs, b->query->count, key).width;
        if (!width) {
            width = b->query->width;
        }
    }
    return iroha_ref(iroha_global(b, key, width, 1));
}

static const Iroha_System_File *iroha_system_file(uint32_t arch, uint32_t symbol) {
    uint32_t id = arch * IROHA_SYMBOL_COUNT + symbol;
    const Iroha_System_File *file = iroha_system_files + id % IROHA_COUNT(iroha_system_files);
    if (file->key == id) {
        return file;
    }
    return NULL;
}

static Iroha_Term iroha_system_ref(Iroha_Builder *b, Iroha_Term bank, uint32_t index) {
    Iroha_Value number = iroha_constant(b, index);
    if (!number.width && index && !(index >> IROHA_LANE_SHIFT)) {
        bank.space   = bank.name;
        bank.address = index;
        bank.width   = bank.stride;
        bank.lanes   = 1;
        return bank;
    }
    if (!number.width || number.bits / 32 >= bank.extent) {
        iroha_fail(b, IROHA_PARTIAL);
        return (Iroha_Term){0};
    }
    uint32_t n    = (uint32_t)number.bits;
    uint32_t page = iroha_system_page(bank.offset + n / 32);
    if (page) {
        uint32_t reg = iroha_system_register((page - 1) * 32 + n % 32);
        if (reg) {
            Iroha_Term t = iroha_reg_ref(b, reg, 0, 0, 0);
            if (t.width < bank.stride) {
                t.value = iroha_resize(b, t.value, bank.stride);
                t.width = bank.stride;
                t.flags |= IROHA_CSR_OP;
            }
            return t;
        }
    }
    Iroha_Location key = IrohaLane(IrohaState(bank.name), n);
    return iroha_ref(iroha_global(b, key, bank.stride, 1));
}

static uint32_t iroha_system_aliases(Iroha_Builder *b, Iroha_Term bank, uint32_t value,
                                     uint32_t guard, uint32_t *selected) {
    uint32_t    matched = b->no;
    Iroha_Frame frame;
    frame.outer = guard;
    for (uint32_t p = 0; p < bank.extent && b->status == IROHA_OK; ++p) {
        uint32_t page = iroha_system_page(bank.offset + p);
        if (!page) {
            continue;
        }
        for (uint32_t i = 0; i < 32 && b->status == IROHA_OK; ++i) {
            uint32_t reg = iroha_system_register((page - 1) * 32 + i);
            if (!reg) {
                continue;
            }
            uint32_t n     = iroha_integer(b, p * 32 + i);
            uint32_t match = iroha_pair(b, IROHA_OP_EQ, bank.address, n);
            Iroha_Term row = iroha_reg_ref(b, reg, 0, 0, 0);
            matched        = iroha_pair(b, IROHA_OP_OR, matched, match);
            if (value) {
                frame.guard = match;
                iroha_assign(b, row, value, 0, &frame);
            } else {
                uint32_t part = iroha_resize(b, row.value, bank.width);
                if (*selected) {
                    part = iroha_build_op(b, IROHA_OP_MERGE, part, *selected, match);
                }
                *selected = part;
            }
        }
    }
    return matched;
}

static int iroha_form_value(const Iroha_Builder *b, uint32_t name) {
    unsigned form = iroha_base_form(b->form);
    for (unsigned i = 0; i < IROHA_COUNT(iroha_form_value_form); ++i) {
        if (iroha_form_value_form[i] == form && iroha_form_value_name[i] == name) {
            return iroha_form_value_value[i];
        }
    }
    return -1;
}

static Iroha_Term iroha_reference(Iroha_Builder *b, Iroha_Location key, int families) {
    if (key.kind == IROHA_LOCATION_REGISTER) {
        return iroha_reg_ref(b, key.index, 0, 0, 0);
    }

    if (key.kind == IROHA_LOCATION_FIELD) {
        uint32_t symbol = key.index % IROHA_SYMBOL_COUNT;
        uint32_t index  = b->arch * IROHA_SYMBOL_COUNT + symbol;
        return iroha_field_ref(b, symbol, iroha_field_widths(IROHA_RANK(field_widths, index)));
    }

    if (key.kind == IROHA_LOCATION_SOURCE || key.kind == IROHA_LOCATION_DESTINATION) {
        unsigned side  = key.kind - IROHA_LOCATION_SOURCE;
        unsigned index = iroha_operand_index(b, side, key.index);
        if (index == b->operands) {
            iroha_fail(b, IROHA_INVALID);
            return (Iroha_Term){0};
        }

        return iroha_operand_ref(b, index, key);
    }

    if (key.kind != IROHA_LOCATION_STATE || !key.index || key.index >= IROHA_SYMBOL_COUNT) {
        iroha_fail(b, IROHA_INVALID);
        return (Iroha_Term){0};
    }

    uint32_t atom = iroha_form_atom(b->arch * IROHA_SYMBOL_COUNT + key.index);
    if (atom) {
        if (atom == IROHA_ATOM_CATEGORY) {
            Iroha_Instruction inst = {.form = b->form};
            atom = IrohaMetadata(&inst).category;
        }
        return iroha_term(b, iroha_integer(b, atom));
    }
    int value = iroha_form_value(b, key.index);
    if (value >= 0) {
        return iroha_term(b, iroha_integer(b, (uint64_t)value));
    }

    if (families) {
        const Iroha_System_File *file = iroha_system_file(b->arch, key.index);
        if (file) {
            return (Iroha_Term){.name = key.index, .offset = file->first,
                                .extent = file->pages, .stride = file->width};
        }
    }

    uint32_t r = 0;
    uint32_t w = 0;
    for (uint32_t i = 0; i < b->operands; ++i) {
        const Iroha_Shape *s     = b->shapes + i;
        int                read  = (s->flags & IROHA_SOURCE_OP) != 0;
        int                write = (s->flags & (IROHA_SOURCE_OP << 1)) != 0;
        if (key.index == s->name || key.index == s->slot) {
            if (read) {
                key = IrohaSource(r);
            } else if (write) {
                key = IrohaDestination(w);
            }

            return iroha_operand_ref(b, i, key);
        }

        r += read;
        w += write;
    }

    uint32_t index = b->arch * IROHA_SYMBOL_COUNT + key.index;
    if (families) {
        const Iroha_Register_Family *family =
            iroha_register_families + index % IROHA_COUNT(iroha_register_families);
        if (family->key == index) {
            return (Iroha_Term){.reg = family->first, .extent = family->count, .name = key.index};
        }
    }
    uint32_t reg   = iroha_state_views(IROHA_RANK(state_views, index));
    if (reg == IROHA_STATE_FEATURE) {
        return iroha_ref(iroha_global(b, key, 1, 1));
    }
    uint32_t width = 0;
    uint32_t lanes = 1;
    if (!reg) {
        iroha_fail(b, IROHA_INVALID);
    } else if (reg != UINT16_MAX) {
        if (b->physical) {
            Iroha_Term t = iroha_reg_ref(b, reg, 0, 0, 0);
            Iroha_View v = iroha_view(reg);
            if (!v.file && t.lanes > 1 && t.width * t.lanes == v.bits) {
                t.width = v.bits;
                t.lanes = 1;
            }
            return t;
        }

        iroha_chunks(iroha_view(reg).bits, &width, &lanes);
        uint32_t rows = iroha_register_rows(reg);
        if (reg == IROHA_REG_X86_FPU_R) {
            rows = 8;
        }
        if (rows > 1 || (!iroha_view(reg).file && lanes > 1)) {
            Iroha_Term t = iroha_ref(iroha_global(b, key, width, lanes * rows));
            t.width = iroha_view(reg).bits;
            t.lanes = rows;
            return t;
        }
    } else {
        width = iroha_field_widths(IROHA_RANK(field_widths, index));
        if (width) {
            return iroha_field_ref(b, key.index, width);
        }
    }

    if (!width) {
        width = iroha_bound(b->query->inputs, b->query->count, key).width;
    }

    if (!width) {
        width = b->query->width;
    }

    Iroha_Term t = iroha_ref(iroha_global(b, key, width, lanes));
    if (families && key.index == IROHA_KEY_SME_MAX_SVL) {
        for (unsigned i = 0; i < b->operands; ++i) {
            const Iroha_Operand_View *v = b->views[i];
            if (!(b->shapes[i].flags & IROHA_MATRIX_OP) || !v || !v->lanes) {
                continue;
            }
            unsigned side = 1;
            while (side * side < v->lanes) {
                ++side;
            }
            if (side * side != v->lanes || side * v->width < 128 || side * v->width > 2048) {
                iroha_fail(b, IROHA_INVALID);
                break;
            }
            uint32_t limit = iroha_integer(b, side * v->width);
            uint32_t value = iroha_pair(b, IROHA_OP_UINT, t.value, 0);
            uint32_t less  = iroha_pair(b, IROHA_OP_LT, limit, value);
            return iroha_term(b, iroha_build_op(b, IROHA_OP_MERGE, limit, value, less));
        }
    }
    return t;
}

static Iroha_Term iroha_location(Iroha_Builder *b, Iroha_Location key) {
    return iroha_reference(b, key, 0);
}

static int iroha_is_memory(Iroha_Term t) {
    return t.space || (t.flags & IROHA_MEMORY_OP);
}

static uint32_t iroha_scaled_index(Iroha_Builder *b, const Iroha_Operand_View *view,
                                   uint32_t width) {
    if (view->flags & IROHA_OPERAND_VSIB) {
        uint32_t bits = 32;
        if (view->flags & IROHA_OPERAND_QWORD_INDEX) {
            bits = 64;
        }
        uint32_t count = iroha_view(view->index).bits / bits;
        uint32_t lanes = iroha_reg_ref(b, view->index, bits, count, 1).value;
        if (bits != width) {
            lanes = iroha_map(b, IROHA_OP_SEXT, lanes, iroha_integer(b, width), 0);
        }
        if (view->scale > 1) {
            uint32_t scale = iroha_literal(b, view->scale, width);
            lanes = iroha_map(b, IROHA_OP_MUL, lanes, scale, 0);
        }
        return lanes;
    }

    uint32_t bits = iroha_view(view->index).bits;
    if (bits > width) {
        bits = width;
    }
    uint32_t value = iroha_reg_ref(b, view->index, bits, 1, 1).value;
    if (bits < width) {
        value = iroha_pair(b, IROHA_OP_ZEXT, value, iroha_integer(b, width));
    }
    unsigned shift = view->index_shift;
    if (!view->index_kind) {
        if (shift) {
            return iroha_pair(b, IROHA_OP_SHL, value, iroha_integer(b, shift));
        }
        if (view->scale > 1) {
            return iroha_pair(b, IROHA_OP_MUL, value, iroha_literal(b, view->scale, width));
        }
        return value;
    }

    if (view->index_kind == 1) {
        if (!shift || shift >= width) {
            return iroha_literal(b, 0, width);
        }
        return iroha_pair(b, IROHA_OP_SHR, value, iroha_integer(b, shift));
    }
    if (view->index_kind == 2) {
        if (!shift || shift >= width) {
            shift = width - 1;
        }
        uint32_t high = iroha_cut(b, value, shift, width - shift, 1);
        return iroha_pair(b, IROHA_OP_SEXT, high, iroha_integer(b, width));
    }
    if (view->index_kind != 3 || shift >= width) {
        return iroha_fail(b, IROHA_INVALID);
    }
    uint32_t top = value;
    if (!shift) {
        top   = iroha_resize(b, iroha_reg_ref(b, IROHA_INDEX_CARRY, 1, 1, 1).value, width);
        shift = 1;
    }
    uint32_t low  = iroha_pair(b, IROHA_OP_SHR, value, iroha_integer(b, shift));
    uint32_t high = iroha_pair(b, IROHA_OP_SHL, top, iroha_integer(b, width - shift));
    return iroha_pair(b, IROHA_OP_OR, high, low);
}

static uint32_t iroha_address_value(Iroha_Builder *b, Iroha_Term t) {
    if (t.space) {
        return t.address;
    }

    Iroha_Location key   = IrohaAddress(t.operand - 1);
    uint32_t       width = b->query->address_width;
    if (b->query->stack_width && (t.flags & IROHA_STACK_MEM)) {
        width = b->query->stack_width;
    }
    if (!width) {
        width = iroha_bound(b->query->inputs, b->query->count, key).width;
    }

    if (!width) {
        width = 64;
    }

    if (key.index < b->operands && b->views[key.index]) {
        const Iroha_Operand_View *v = b->views[key.index];
        if (v->address || v->base || v->index) {
            uint32_t reg          = v->base;
            uint64_t displacement = v->value;
            if (reg && (t.flags & IROHA_STACK_MEM)) {
                for (uint32_t i = 0; i < b->operands; ++i) {
                    const Iroha_Shape *s = b->shapes + i;
                    if ((s->flags & IROHA_STACK_OP) && (iroha_view(reg).flags & IROHA_REG_PSEUDO)) {
                        reg = s->reg;
                    }
                    if ((t.flags & IROHA_WRITE_OP) && s->reg &&
                        (iroha_view(s->reg).flags & IROHA_REG_PSEUDO)) {
                        displacement -= s->bits / 8;
                    }
                }
            }
            uint32_t address = iroha_literal(b, displacement, width);
            if (reg) {
                Iroha_Term base = iroha_reg_ref(b, reg, width, 1, 1);
                address         = iroha_pair(b, IROHA_OP_ADD, base.value, address);
            }
            if (v->index && !(v->flags & IROHA_OPERAND_MIB)) {
                unsigned op = IROHA_OP_ADD;
                if (v->flags & IROHA_OPERAND_SUBTRACT) {
                    op = IROHA_OP_SUB;
                }
                uint32_t addend = iroha_scaled_index(b, v, width);
                address         = iroha_map(b, op, address, addend, 0);
            }
            return address;
        }
    }

    return iroha_input_value(b, key, width, iroha_address_lanes(b, key.index));
}

static uint32_t iroha_path(Iroha_Builder *b, Iroha_Frame *f) {
    if (f->outer == b->yes) {
        return f->guard;
    }
    if (f->guard == b->yes) {
        return f->outer;
    }
    return iroha_pair(b, IROHA_OP_AND, f->outer, f->guard);
}

static Iroha_Memory_Effect iroha_pending(Iroha_Builder *b, uint32_t at) {
    Iroha_Memory_Effect e;
    memcpy(&e, b->words + at + 1, sizeof(e));
    return e;
}

static int iroha_same_range(const Iroha_Memory_Effect *a, const Iroha_Memory_Effect *b) {
    if (a->space != b->space || a->segment != b->segment || a->address != b->address) {
        return 0;
    }
    return a->width == b->width && a->lanes == b->lanes;
}

static uint32_t iroha_loaded(Iroha_Builder *b, const Iroha_Memory_Effect *e, uint32_t path) {
    uint32_t at = b->last_effect;
    for (uint32_t i = b->effects; i > b->fresh; --i, at = (uint32_t)b->words[at]) {
        Iroha_Memory_Effect load = iroha_pending(b, at);
        if (load.kind != IROHA_LOAD || load.operand != e->operand || !iroha_same_range(&load, e)) {
            continue;
        }
        uint32_t before = (uint32_t)(b->words[at] >> 32);
        if (iroha_pair(b, IROHA_OP_AND, path, before) == path) {
            return load.value;
        }
    }
    return 0;
}

static uint32_t iroha_load(Iroha_Builder *b, Iroha_Memory_Effect e, uint32_t source) {
    if (b->last_store) {
        Iroha_Memory_Effect store = iroha_pending(b, b->last_store);
        if (store.guard == b->yes && iroha_same_range(&store, &e)) {
            return store.value;
        }
    }

    uint32_t         result = iroha_span(b, e.lanes);
    Iroha_Expression load   = {
        .op    = IROHA_EXPR_LOAD,
        .width = e.width,
        .kind  = b->effects,
        .y     = e.address,
        .z     = e.fault,
    };

    for (uint32_t i = 0; i < e.lanes && b->status == IROHA_OK; ++i) {
        Iroha_Location key = IrohaLane(IrohaMemory(b->effects), i);
        load.x             = iroha_input_lane(b, key, e.width, iroha_part(b, source, i));
        if (iroha_constant(b, load.x).width) {
            iroha_put(b, &result, i, load.x);
            continue;
        }

        load.bits = i;
        iroha_put(b, &result, i, iroha_intern(b, load));
    }

    return result;
}

static int iroha_one_access(const Iroha_Builder *b, Iroha_Term t) {
    if (t.space || !iroha_in_range(t.operand, 1, b->operands) || (t.flags & IROHA_STACK_MEM)) {
        return 0;
    }
    uint32_t bits = b->shapes[t.operand - 1].bits;
    return bits && bits <= 512 && !(bits & (bits - 1));
}

static uint32_t iroha_access_effect(Iroha_Builder *b, Iroha_Term t, uint32_t kind, uint32_t value,
                                    uint32_t guard, int fault_result) {
    Iroha_Memory_Effect e = {
        .kind    = kind,
        .space   = t.space,
        .segment = t.segment,
        .guard   = iroha_pair(b, IROHA_OP_AND, b->completion, guard),
    };
    uint32_t selected = 0;
    uint32_t matched  = 0;
    if (t.space && t.name) {
        if (b->physical) {
            matched = iroha_system_aliases(b, t, value, guard, &selected);
            uint32_t external = iroha_pair(b, IROHA_OP_NOT, matched, 0);
            e.guard = iroha_pair(b, IROHA_OP_AND, e.guard, external);
        }
        e.fault  = b->no;
        t.offset = 0;
    }
    e.operand = t.operand;
    if (kind == IROHA_EVENT) {
        e.value = value;
        e.lanes = 1;
        e.width = 1;
    } else if (kind != IROHA_COMMIT) {
        t.lanes = iroha_loaded_lanes(b, &t);
        iroha_storage(&t.width, &t.lanes);
        if (t.width - 1 >= 64 || !t.lanes || (t.offset & 7)) {
            return iroha_fail(b, IROHA_PARTIAL);
        }
        if ((t.address | t.segment) >> IROHA_LANE_SHIFT) {
            return iroha_fail(b, IROHA_PARTIAL);
        }

        e.address = iroha_address_value(b, t);
        if ((t.offset || t.index) && iroha_width(b, e.address) == 16 && iroha_one_access(b, t)) {
            e.address = iroha_resize(b, e.address, 32);
        }
        if (t.offset) {
            e.address = iroha_pair(b, IROHA_OP_ADD, e.address, iroha_integer(b, t.offset / 8));
        }
        if (t.index) {
            uint32_t width = iroha_width(b, e.address);
            uint32_t index = iroha_resize(b, t.index, width);
            uint32_t step  = iroha_literal(b, t.stride / 8, width);
            uint32_t bytes = iroha_pair(b, IROHA_OP_MUL, index, step);
            e.address      = iroha_pair(b, IROHA_OP_ADD, e.address, bytes);
        }

        e.width = t.width;
        e.lanes = t.lanes;
        if (kind == IROHA_LOAD && e.operand && !e.space) {
            uint32_t loaded = iroha_loaded(b, &e, guard);
            if (loaded) {
                return loaded;
            }
        }
        if (!e.fault) {
            e.fault = iroha_input_value(b, IrohaFault(b->effects), 1, 1);
        }
        if (kind == IROHA_LOAD) {
            value = iroha_load(b, e, value);
        } else if (fault_result) {
            value   = e.fault;
            e.fault = b->no;
        }

        e.value = value;
        if (e.fault != b->no) {
            uint32_t failed = iroha_pair(b, IROHA_OP_AND, e.guard, e.fault);
            uint32_t ok     = iroha_pair(b, IROHA_OP_NOT, failed, 0);
            b->completion   = iroha_pair(b, IROHA_OP_AND, b->completion, ok);
        }
    }

    uint32_t at = iroha_reserve(b, IROHA_EFFECT_WORDS + 1);
    if (at) {
        e.last_expression = (uint16_t)b->used;
        b->words[at]      = ((uint64_t)guard << 32) | b->last_effect;
        memcpy(b->words + at + 1, &e, sizeof(e));
        b->last_effect = at;
        if (kind == IROHA_STORE) {
            b->last_store = at;
        } else if (kind == IROHA_TOUCH_WRITE) {
            b->last_store = 0;
        }
        ++b->effects;
        if (kind != IROHA_LOAD && kind != IROHA_TOUCH_READ) {
            b->fresh = b->effects;
        }
    }

    if (selected) {
        return iroha_build_op(b, IROHA_OP_MERGE, selected, value, matched);
    }

    return value;
}

static inline uint32_t iroha_record(Iroha_Builder *b, Iroha_Term t, uint32_t kind, uint32_t value,
                                    uint32_t guard) {
    return iroha_access_effect(b, t, kind, value, guard, 0);
}

static uint32_t iroha_broadcast(Iroha_Builder *b, uint32_t v, uint32_t width, uint32_t lanes,
                                 uint32_t chunks) {
    if (!v || !lanes || !width) {
        return iroha_fail(b, IROHA_PARTIAL);
    }

    uint32_t count = iroha_count_lanes(v);
    if (chunks > 1) {
        if (count == 1) {
            Iroha_Term x  = iroha_term(b, v);
            unsigned   op = IROHA_OP_ZEXT;
            if (x.width == IROHA_UNSIZED) {
                op = IROHA_OP_SEXT;
            }
            v     = iroha_flat_cast(b, op, x, width * chunks).value;
            count = iroha_count_lanes(v);
        }
        if (lanes > chunks && width < 64 && count == IROHA_WORDS(chunks * width) &&
            iroha_width(b, v) == 64) {
            v     = iroha_cut(b, v, 0, width, chunks);
            count = chunks;
        }
    }
    if (count == lanes && iroha_width(b, v) == width) {
        return v;
    }
    if (count == 1) {
        return iroha_copy_lanes(b, iroha_resize(b, v, width), lanes);
    }
    if (count == chunks && lanes > count && iroha_width(b, v) == width) {
        uint32_t copy = iroha_span(b, lanes);
        for (uint32_t i = 0; i < lanes && b->status == IROHA_OK; i += chunks) {
            for (uint32_t j = 0; j < chunks; ++j) {
                iroha_put(b, &copy, i + j, iroha_part(b, v, j));
            }
        }
        return copy;
    }
    if (count != lanes) {
        return iroha_cut(b, v, 0, width, lanes);
    }

    uint32_t out = iroha_span(b, lanes);
    for (uint32_t i = 0; i < lanes && b->status == IROHA_OK; ++i) {
        iroha_put(b, &out, i, iroha_resize(b, iroha_part(b, v, i), width));
    }

    return out;
}

static uint32_t iroha_nonzero(Iroha_Builder *b, uint32_t v) {
    if (iroha_width(b, v) == 1) {
        return v;
    }

    return iroha_pair(b, IROHA_OP_NE, v, iroha_integer(b, 0));
}

static void iroha_replace_lane(Iroha_Builder *b, uint32_t *span, uint32_t i, uint32_t value) {
    if (!(*span >> IROHA_LANE_SHIFT)) {
        *span = value;
        return;
    }

    uint64_t *word  = b->words + (*span & IROHA_LANE_OFFSET) + i / 4;
    unsigned  shift = 16 * (i % 4);
    *word           = (*word & ~(UINT64_C(0xffff) << shift)) | ((uint64_t)value << shift);
}

static inline uint32_t iroha_term_mask(Iroha_Builder *b, Iroha_Term t) {
    uint32_t mask = t.slot->mask;
    if (iroha_updated(b, mask) && !t.index) {
        return iroha_snapshot(b, mask, t.offset, t.width, t.lanes);
    }
    if (!mask) {
        return 0;
    }
    if (t.index && !iroha_constant(b, mask).width) {
        t.slot->owned = 0;
        return iroha_index_read(b, mask, t.index, t.extent, t.stride, t.offset, t.width, t.lanes, 1);
    }
    return iroha_mask_range(b, mask, t.offset, t.width, t.lanes);
}

static uint32_t iroha_writemask(Iroha_Builder *b, Iroha_Term dst, const Iroha_Operand_View *view,
                                uint32_t width, uint32_t lanes) {
    uint32_t count  = dst.lanes;
    uint32_t start  = dst.offset / dst.width;
    uint32_t pack   = b->shapes[dst.operand - 1].pack;
    if (pack) {
        start /= pack;
        if (count >= pack) {
            count /= pack;
        }
    }
    uint32_t stride = lanes / count;
    uint32_t bits   = iroha_reg_ref(b, view->mask, 0, 0, 1).value;
    uint32_t full   = iroha_literal(b, UINT64_MAX, width);
    uint32_t zero   = iroha_literal(b, 0, width);
    uint32_t result = iroha_span(b, lanes);
    for (uint32_t i = 0; i < count && b->status == IROHA_OK; ++i) {
        unsigned test = iroha_slice(b, bits, start + i, 1);
        unsigned lane = iroha_build_op(b, IROHA_OP_MERGE, full, zero, test);
        for (uint32_t j = 0; j < stride; ++j) {
            iroha_put(b, &result, stride * i + j, lane);
        }
    }
    return result;
}

static void iroha_indirect_store(Iroha_Builder *b, Iroha_Term dst, uint32_t value, uint32_t mask,
                                 Iroha_Frame *f) {
    uint32_t guard  = f->guard;
    uint32_t index  = dst.index;
    uint32_t extent = dst.extent;
    int      bank   = dst.bank_index != 0;
    if (bank) {
        index  = dst.bank_index;
        extent = dst.bank_count;
    } else {
        dst.index = 0;
    }

    for (uint32_t i = 0; i < extent && b->status == IROHA_OK; ++i) {
        uint32_t match = iroha_pair(b, IROHA_OP_EQ, index, iroha_integer(b, i));
        f->guard       = iroha_pair(b, IROHA_OP_AND, guard, match);
        if (f->guard != b->no) {
            if (bank) {
                Iroha_Term row = iroha_reg_ref(b, iroha_bank_row(dst.reg, i), 0, 0, 0);
                row.offset += dst.offset;
                row.width      = dst.width;
                row.lanes      = dst.lanes;
                row.index      = dst.index;
                row.stride     = dst.stride;
                row.extent     = dst.extent;
                row.bank_count = dst.bank_count;
                iroha_assign(b, row, value, mask, f);
            } else {
                iroha_assign(b, dst, value, mask, f);
            }
        }
        if (!bank) {
            dst.offset += dst.stride;
        }
    }
    f->guard = guard;
}

static uint32_t iroha_update(Iroha_Builder *b, uint32_t base, uint32_t low, uint32_t bits,
                             uint32_t value, const Iroha_Slot *s) {
    if (base >> IROHA_LANE_SHIFT) {
        base = iroha_array(b, base);
    }
    Iroha_Expression patch = {
        .op    = IROHA_EXPR_UPDATE,
        .width = s->width,
        .x     = base,
        .y     = low,
        .z     = value,
        .kind  = s->lanes,
        .bits  = bits,
    };
    return iroha_intern(b, patch);
}

static void iroha_write_range(Iroha_Builder *b, Iroha_Term dst, uint32_t value, uint32_t guard) {
    Iroha_Slot *s = dst.slot;
    uint32_t low  = iroha_integer(b, dst.offset);
    if (dst.index) {
        uint32_t index = iroha_pair(b, IROHA_OP_UINT, dst.index, 0);
        uint32_t pos   = iroha_pair(b, IROHA_OP_MUL, index, iroha_integer(b, dst.stride));
        low = iroha_pair(b, IROHA_OP_ADD, pos, low);
        if (!iroha_index_total(b, dst.index, dst.extent)) {
            uint32_t last = iroha_integer(b, dst.extent - 1);
            uint32_t valid = iroha_pair(b, IROHA_OP_ULE, index, last);
            guard = iroha_pair(b, IROHA_OP_AND, guard, valid);
        }
    }
    if (guard != b->yes) {
        uint32_t end = iroha_integer(b, s->lanes * s->width);
        low = iroha_build_op(b, IROHA_OP_MERGE, low, end, guard);
    }
    if (!s->mask) {
        s->mask = iroha_literal(b, 0, s->width);
    }

    uint32_t width  = dst.width;
    uint32_t lanes  = dst.lanes;
    uint32_t chunks = iroha_storage(&width, &lanes);
    uint32_t full   = iroha_literal(b, UINT64_MAX, width);
    value = iroha_broadcast(b, value, width, lanes, chunks);
    for (uint32_t i = 0; i < lanes && b->status == IROHA_OK; ++i) {
        uint32_t data = iroha_part(b, value, i);
        uint32_t pos  = low;
        if (i) {
            pos = iroha_pair(b, IROHA_OP_ADD, low, iroha_integer(b, i * width));
        }
        s->value = iroha_update(b, s->value, pos, width, data, s);
        s->mask  = iroha_update(b, s->mask, pos, width, full, s);
    }
    s->owned = 0;
}

static int iroha_store_range(Iroha_Builder *b, Iroha_Term dst, uint32_t value, uint32_t mask,
                             Iroha_Frame *f) {
    Iroha_Slot *s = dst.slot;
    if (!s->value || mask || !value || s->width > 64 || (dst.flags & IROHA_PAIR_OP)) {
        return 0;
    }
    if (dst.width == IROHA_UNSIZED || dst.width == 65 || !dst.width || !dst.lanes) {
        return 0;
    }

    uint32_t guard = f->guard;
    if (s->global) {
        if (s->lanes <= 64 || (!dst.index && !dst.bank_count && !iroha_updated(b, s->value))) {
            return 0;
        }
        guard = iroha_path(b, f);
    } else if (dst.extent <= 2 * s->lanes) {
        return 0;
    }
    iroha_write_range(b, dst, value, guard);
    if (!s->global || b->stateful) {
        s->value = iroha_snapshot(b, s->value, 0, s->width, s->lanes);
        s->mask  = iroha_snapshot(b, s->mask, 0, s->width, s->lanes);
    }
    return 1;
}

static void iroha_own_lanes(Iroha_Builder *b, Iroha_Slot *s) {
    if (!s->owned) {
        s->value = iroha_copy_lanes(b, s->value, s->lanes);
        s->mask  = iroha_copy_lanes(b, s->mask, s->lanes);
        s->owned = 1;
    }
}

static uint32_t iroha_written_end(const Iroha_Builder *b, Iroha_Term dst, uint32_t origin) {
    if ((dst.flags & IROHA_SIGN_UPPER) || (dst.reg && iroha_view(dst.reg).offset)) {
        return 0;
    }
    if (dst.operand) {
        const Iroha_Shape *shape = b->shapes + dst.operand - 1;
        if (!shape->bits) {
            return 0;
        }
        return origin + shape->at + shape->bits;
    }
    if (dst.reg) {
        return origin + iroha_view(dst.reg).bits;
    }
    return 0;
}

static void iroha_store(Iroha_Builder *b, Iroha_Term dst, uint32_t value, uint32_t mask,
                        Iroha_Frame *f) {
    Iroha_Slot *s = dst.slot;
    if (dst.index && dst.width == IROHA_UNSIZED && dst.stride == 1) {
        Iroha_Expression slice = iroha_get(b, dst.value);
        if (slice.op == IROHA_OP_SLICE) {
            uint32_t width = dst.extent;
            uint32_t full  = iroha_literal(b, UINT64_MAX, width);
            uint32_t trim  = iroha_pair(b, IROHA_OP_SUB, iroha_integer(b, width - 1), slice.y);
            uint32_t start = iroha_pair(b, IROHA_OP_SHL, full, dst.index);
            uint32_t end   = iroha_pair(b, IROHA_OP_SHR, full, trim);
            if (mask) {
                start = iroha_pair(b, IROHA_OP_SHL, iroha_resize(b, mask, width), dst.index);
            }
            mask      = iroha_pair(b, IROHA_OP_AND, start, end);
            value     = iroha_pair(b, IROHA_OP_SHL, iroha_resize(b, value, width), dst.index);
            dst.width = width;
            dst.index = 0;
        }
    }
    uint32_t top = iroha_top_bits(dst.width, dst.lanes);
    if (top && value) {
        value = iroha_top_value(b, value, dst.width);
        if (!s || !s->unused || dst.index || dst.offset || s->width * s->lanes != dst.width + s->unused) {
            uint32_t   low  = dst.width - top;
            uint32_t   bits = 0;
            Iroha_Term part = dst;
            part.width = low;
            if (mask) {
                bits = iroha_mask_range(b, mask, 0, low, 1);
            }
            iroha_store(b, part, iroha_cut(b, value, 0, low, 1), bits, f);
            part.width   = top;
            part.offset += low;
            if (mask) {
                bits = iroha_mask_range(b, mask, low, top, 1);
            }
            iroha_store(b, part, iroha_cut(b, value, low, top, 1), bits, f);
            return;
        }
        if (mask >> IROHA_LANE_SHIFT) {
            mask = iroha_cut(b, mask, 0, dst.width, 1);
        }
    }
    if (s && (dst.index || (s->global && s->lanes > 64))) {
        if (iroha_store_range(b, dst, value, mask, f)) {
            return;
        }
        if (iroha_updated(b, s->value)) {
            s->value = iroha_snapshot(b, s->value, 0, s->width, s->lanes);
            s->mask  = iroha_snapshot(b, s->mask, 0, s->width, s->lanes);
        }
    }
    if (dst.bank_index || (dst.index && s)) {
        iroha_indirect_store(b, dst, value, mask, f);
        return;
    }

    if (!value || (!s && !dst.space) || !dst.lanes || !dst.width) {
        iroha_fail(b, IROHA_PARTIAL);
        return;
    }

    if (dst.reg && (iroha_view(dst.reg).flags & IROHA_REG_IGNORE_WRITE)) {
        return;
    }

    if (dst.reg && (dst.flags & IROHA_PAIR_OP)) {
        uint32_t half = dst.width / 2;
        for (uint32_t i = 0; i < 2; ++i) {
            Iroha_Term part = iroha_reg_ref(b, dst.reg + i, half, 1, 0);
            uint32_t   bits = iroha_mask_range(b, mask, i * half, half, 1);
            iroha_assign(b, part, iroha_cut(b, value, i * half, half, 1), bits, f);
        }
        return;
    }
    if (dst.reg && (dst.flags & IROHA_CSR_OP) && iroha_view(dst.reg).bits < dst.width) {
        dst.width = iroha_view(dst.reg).bits;
    }

    uint32_t guard = f->guard;
    if (!s || s->global) {
        guard = iroha_path(b, f);
    }

    uint32_t width  = dst.width;
    uint32_t lanes  = dst.lanes;
    uint32_t chunks = iroha_storage(&width, &lanes);
    value = iroha_broadcast(b, value, width, lanes, chunks);
    if (dst.operand && b->shapes[dst.operand - 1].inset) {
        const Iroha_Shape *shape = b->shapes + dst.operand - 1;
        if (mask || width != shape->stride || dst.offset % width) {
            iroha_fail(b, IROHA_PARTIAL);
            return;
        }
        value = iroha_map(b, IROHA_OP_SHL, value, iroha_literal(b, shape->inset, width), 0);
    }
    if (dst.reg && dst.operand && (b->shapes[dst.operand - 1].flags >> IROHA_GROUP_SHIFT) > 1) {
        unsigned size = b->shapes[dst.operand - 1].bits;
        for (unsigned i = 0; i < lanes && b->status == IROHA_OK;) {
            unsigned offset = dst.offset + i * width;
            unsigned low    = offset % size;
            unsigned n      = (size - low) / width;
            if (!n) {
                iroha_fail(b, IROHA_INVALID);
                return;
            }
            if (n > lanes - i) {
                n = lanes - i;
            }
            unsigned flags = b->shapes[dst.operand - 1].flags;
            unsigned reg = iroha_group_register(dst.reg, flags, offset / size);
            Iroha_Term part = iroha_reg_ref(b, reg, 0, 0, 0);
            part.width = width;
            part.lanes = n;
            part.offset += low;
            uint32_t enabled = iroha_mask_range(b, mask, i * width, width, n);
            iroha_assign(b, part, iroha_cut(b, value, i * width, width, n), enabled, f);
            i += n;
        }
        return;
    }
    if (dst.operand == 1 && !(b->facts & (IROHA_MASK_EXPLICIT | IROHA_MASK_CONTROL)) &&
        !(b->shapes[0].flags & IROHA_OPMASK_OP) && b->views[0] && b->views[0]->mask) {
        const Iroha_Operand_View *view    = b->views[0];
        uint32_t                  enabled = iroha_writemask(b, dst, view, width, lanes);
        if (view->mask_mode == IROHA_MASK_MODE_ZEROING || view->zeroing) {
            value = iroha_map(b, IROHA_OP_AND, value, enabled, 0);
        } else if (mask) {
            mask = iroha_map(b, IROHA_OP_AND, mask, enabled, 0);
        } else {
            mask = enabled;
        }
    }
    if (iroha_is_memory(dst)) {
        if (!mask) {
            iroha_record(b, dst, IROHA_STORE, value, guard);
        } else {
            Iroha_Term lane = dst;
            lane.lanes      = 1;
            for (uint32_t i = 0; i < dst.lanes && b->status == IROHA_OK; ++i) {
                uint32_t enabled = iroha_nonzero(b, iroha_part(b, mask, i));
                uint32_t active  = iroha_pair(b, IROHA_OP_AND, guard, enabled);
                if (active != b->no) {
                    lane.offset = dst.offset + i * dst.width;
                    uint32_t part = iroha_lane_value(b, value, i, dst.width);
                    iroha_record(b, lane, IROHA_STORE, part, active);
                }
            }
        }

        if (!s) {
            return;
        }
    }

    dst.width = width;
    dst.lanes = lanes;
    uint32_t policy = 0;
    uint32_t limit  = s->lanes;
    uint32_t origin = 0;
    if (dst.reg && iroha_stack_row(iroha_reg_base(dst.reg))) {
        origin = (iroha_reg_base(dst.reg) - IROHA_REG_X86_FPU_R0) * 80;
        limit  = (origin + 80) / s->width;
    }
    uint32_t whole = iroha_written_end(b, dst, origin);
    int      inside = dst.offset == origin || (dst.offset > origin && dst.offset < whole);
    if (!dst.reg && inside) {
        policy = dst.flags & IROHA_BOX_UPPER;
    }
    if (dst.reg && inside) {
        if (iroha_view(dst.reg).flags & IROHA_REG_ZERO_EXTEND) {
            policy = IROHA_CLEAR_UPPER;
        }

        policy |= dst.flags & (IROHA_CLEAR_UPPER | IROHA_SIGN_UPPER | IROHA_BOX_UPPER);
    }

    width        = s->width;
    uint32_t end = dst.offset + dst.width * dst.lanes;
    if (whole < end) {
        whole = end;
    }
    if (!width || end > width * s->lanes) {
        iroha_fail(b, IROHA_PARTIAL);
        return;
    }

    int direct = guard == b->yes && !mask;
    if (direct && !dst.offset && dst.width == width && dst.lanes == s->lanes) {
        s->value = value;
        s->mask  = b->yes;
        if (width <= 64) {
            s->mask = iroha_literal(b, UINT64_MAX, width);
        }
        s->owned = 0;
        return;
    }

    if (!s->value) {
        if (s->global) {
            iroha_materialize(b, &dst);
        } else if (width <= 64 && (dst.width < width || direct)) {
            s->value = iroha_literal(b, 0, width);
        } else {
            s->value = iroha_unknown(b, width, IROHA_OP_LOCAL);
        }
    }

    if (width == IROHA_UNSIZED || width == 65) {
        uint32_t start = dst.offset / width;
        if (dst.offset % width || dst.width != width) {
            iroha_fail(b, IROHA_PARTIAL);
            return;
        }

        iroha_own_lanes(b, s);
        for (uint32_t i = 0; i < dst.lanes && b->status == IROHA_OK; ++i) {
            uint32_t old = iroha_part(b, s->value, start + i);
            uint32_t next = iroha_part(b, value, i);
            uint32_t active = guard;
            if (mask) {
                active = iroha_pair(b, IROHA_OP_AND, guard, iroha_nonzero(b, iroha_part(b, mask, i)));
            }
            uint32_t written = iroha_part(b, s->mask, start + i);
            if (written) {
                written = iroha_pair(b, IROHA_OP_OR, written, active);
            } else {
                written = active;
            }
            iroha_replace_lane(b, &s->value, start + i, iroha_build_op(b, IROHA_OP_MERGE, next, old, active));
            iroha_replace_lane(b, &s->mask, start + i, written);
        }
        return;
    }

    if (direct && !policy && s->lanes == 1 && dst.lanes == 1) {
        s->value         = iroha_insert(b, s->value, value, dst.offset);
        uint64_t written = iroha_low_mask(dst.width) << dst.offset;
        uint32_t bits    = iroha_literal(b, written, width);
        if (s->mask) {
            bits = iroha_pair(b, IROHA_OP_OR, s->mask, bits);
        }
        s->mask = bits;
        return;
    }

    uint32_t zero = iroha_literal(b, 0, width);
    if (!s->mask) {
        s->mask = zero;
    }

    iroha_own_lanes(b, s);

    uint32_t last = (end + width - 1) / width;
    if (policy) {
        last = limit;
    }

    for (uint32_t i = dst.offset / width; i < last && b->status == IROHA_OK; ++i) {
        uint32_t low     = width * i;
        uint32_t high    = low + width;
        uint32_t old     = iroha_part(b, s->value, i);
        uint32_t written = iroha_part(b, s->mask, i);
        uint32_t next    = zero;
        uint32_t bits    = zero;
        uint32_t commit  = guard;
        if (low < end) {
            uint32_t start = low;
            if (start < dst.offset) {
                start = dst.offset;
            }

            uint32_t stop = high;
            if (stop > end) {
                stop = end;
            }

            uint32_t size = stop - start;
            next          = iroha_cut(b, value, start - dst.offset, size, 1);
            if (mask) {
                bits = iroha_mask_range(b, mask, start - dst.offset, size, 1);
            } else {
                bits = iroha_literal(b, UINT64_MAX, size);
            }

            if (!mask && !policy && size < width) {
                uint32_t prior = iroha_slice(b, old, start - low, size);
                next = iroha_build_op(b, IROHA_OP_MERGE, next, prior, guard);
                next = iroha_insert(b, old, next, start - low);
                bits = iroha_insert(b, zero, bits, start - low);
                commit = b->yes;
            } else if (size != width) {
                if (policy & IROHA_SIGN_UPPER) {
                    next = iroha_pair(b, IROHA_OP_SEXT, next, iroha_integer(b, width));
                } else {
                    uint32_t fill = zero;
                    if (policy & IROHA_BOX_UPPER) {
                        fill = iroha_literal(b, UINT64_MAX, width);
                    }

                    next = iroha_insert(b, fill, next, start - low);
                }

                bits = iroha_insert(b, zero, bits, start - low);
            }
        } else if (policy & IROHA_BOX_UPPER) {
            next = iroha_literal(b, UINT64_MAX, width);
        }

        if (policy && high > whole) {
            uint64_t above = UINT64_MAX;
            if (low < whole) {
                above <<= whole - low;
            }
            bits = iroha_pair(b, IROHA_OP_OR, bits, iroha_literal(b, above, width));
        }

        Iroha_Value fixed = iroha_constant(b, bits);
        if (fixed.width && !fixed.bits) {
            continue;
        }

        if ((mask || policy) && (!fixed.width || fixed.bits != iroha_low_mask(width))) {
            uint32_t keep  = iroha_pair(b, IROHA_OP_INV, bits, 0);
            uint32_t prior = iroha_pair(b, IROHA_OP_AND, old, keep);
            next = iroha_pair(b, IROHA_OP_OR, prior, iroha_pair(b, IROHA_OP_AND, next, bits));
        }

        old             = iroha_build_op(b, IROHA_OP_MERGE, next, old, commit);
        uint32_t active = iroha_build_op(b, IROHA_OP_MERGE, bits, zero, guard);
        written         = iroha_pair(b, IROHA_OP_OR, written, active);
        iroha_replace_lane(b, &s->value, i, old);
        iroha_replace_lane(b, &s->mask, i, written);
    }
}

static uint32_t iroha_upper_value(Iroha_Builder *b, const Iroha_Shape *shape, Iroha_Term upper) {
    if (shape->upper == IROHA_UPPER_ZERO) {
        return iroha_literal(b, 0, upper.width);
    }
    if (shape->upper >= IROHA_UPPER_OPERAND) {
        const Iroha_Operand_View *view = b->views[shape->upper - IROHA_UPPER_OPERAND];
        if (view && view->reg) {
            Iroha_Term from = iroha_reg_ref(b, view->reg, 0, 0, 1);
            if (!from.slot) {
                return 0;
            }
            uint32_t offset = from.offset + shape->bits;
            return iroha_cut(b, from.slot->entry, offset, upper.width, upper.lanes);
        }
    }
    return iroha_unknown(b, upper.width, 0);
}

static void iroha_assign(Iroha_Builder *b, Iroha_Term dst, uint32_t value, uint32_t mask,
                         Iroha_Frame *f) {
    iroha_store(b, dst, value, mask, f);
    if (dst.reg && dst.operand && b->status == IROHA_OK) {
        const Iroha_Shape *shape = b->shapes + dst.operand - 1;
        if (!(shape->flags & IROHA_BOX_UPPER) && shape->upper_bits > shape->bits) {
            Iroha_Term upper = {.slot = dst.slot, .offset = iroha_view(dst.reg).offset + shape->bits};
            iroha_chunks(shape->upper_bits - shape->bits, &upper.width, &upper.lanes);
            iroha_store(b, upper, iroha_upper_value(b, shape, upper), 0, f);
        }
    }
}

unsigned iroha_math_op(uint64_t key) {
    static const struct {
        unsigned key;
        unsigned op;
    } math[] = {
        {IROHA_KEY_POPCNT, IROHA_EXPR_POPCNT},
        {IROHA_KEY_LEADZ,  IROHA_EXPR_LEADZ},
        {IROHA_KEY_TRAILZ, IROHA_EXPR_TRAILZ},
        {IROHA_KEY_IANY,   IROHA_OP_OR},
        {IROHA_KEY_ROL,    IROHA_EXPR_ROL},
        {IROHA_KEY_ROR,    IROHA_EXPR_ROR},
        {IROHA_KEY_SAR,    IROHA_EXPR_SAR},
        {IROHA_KEY_SDIV,   IROHA_EXPR_SDIV},
        {IROHA_KEY_SREM,   IROHA_EXPR_SREM},
        {IROHA_KEY_UDIV,   IROHA_OP_DIV},
        {IROHA_KEY_UREM,   IROHA_OP_MOD},
    };
    for (unsigned i = 0; i < IROHA_COUNT(math); ++i) {
        if (math[i].key == key) {
            return math[i].op;
        }
    }
    return 0;
}

static uint32_t iroha_reduce_or(Iroha_Builder *b, uint32_t value) {
    uint32_t result = iroha_part(b, value, 0);
    uint32_t lanes  = iroha_count_lanes(value);
    for (uint32_t i = 1; i < lanes && b->status == IROHA_OK; ++i) {
        result = iroha_pair(b, IROHA_OP_OR, result, iroha_part(b, value, i));
    }
    return result;
}

static Iroha_Term iroha_flat_count(Iroha_Builder *b, uint32_t op, Iroha_Term x) {
    uint32_t total      = iroha_literal(b, 0, 64);
    uint32_t components = IROHA_WORDS(x.width);
    for (uint32_t i = 0; i < components && b->status == IROHA_OK; ++i) {
        uint32_t index = i;
        if (op == IROHA_EXPR_TRAILZ) {
            index = components - 1 - i;
        }
        uint32_t width = x.width - 64 * index;
        if (width > 64) {
            width = 64;
        }
        uint32_t part  = iroha_cut(b, x.value, 64 * index, width, 1);
        uint32_t count = iroha_resize(b, iroha_pair(b, op, part, 0), 64);
        if (op == IROHA_EXPR_POPCNT || !i) {
            total = iroha_pair(b, IROHA_OP_ADD, total, count);
        } else {
            uint32_t zero = iroha_pair(b, IROHA_OP_EQ, part, iroha_integer(b, 0));
            uint32_t more = iroha_pair(b, IROHA_OP_ADD, total, iroha_integer(b, width));
            total         = iroha_build_op(b, IROHA_OP_MERGE, more, count, zero);
        }
    }
    return iroha_flat_cast(b, IROHA_OP_ZEXT, iroha_term(b, total), x.width);
}

static uint32_t iroha_shift_piece(Iroha_Builder *b, Iroha_Term x, uint32_t offset, uint32_t width,
                                  uint32_t shift, uint32_t op, uint32_t fill) {
    uint32_t first  = offset;
    uint32_t skip   = 0;
    int      rotate = op == IROHA_EXPR_ROL || op == IROHA_EXPR_ROR;
    if (op == IROHA_OP_SHL || op == IROHA_EXPR_ROL) {
        if (first < shift) {
            if (rotate) {
                first += x.width;
            } else {
                skip  = shift - first;
                first = shift;
            }
        }
        first -= shift;
    } else {
        first += shift;
        if (rotate && first >= x.width) {
            first -= x.width;
        }
    }
    if (first >= x.width || skip >= width) {
        return iroha_pair(b, IROHA_OP_SEXT, fill, iroha_integer(b, width));
    }

    uint32_t take = width - skip;
    if (take > x.width - first) {
        take = x.width - first;
    }
    uint32_t part = iroha_resize(b, iroha_cut(b, x.value, first, take, 1), width);
    if (skip) {
        return iroha_pair(b, IROHA_OP_SHL, part, iroha_integer(b, skip));
    }
    if (take == width) {
        return part;
    }
    uint32_t high;
    if (rotate) {
        high = iroha_cut(b, x.value, 0, width - take, 1);
    } else {
        high = iroha_pair(b, IROHA_OP_SEXT, fill, iroha_integer(b, width - take));
    }
    return iroha_insert(b, part, high, take);
}

static Iroha_Term iroha_flat_shift(Iroha_Builder *b, uint32_t op, Iroha_Term x, uint32_t amount) {
    int         rotate = op == IROHA_EXPR_ROL || op == IROHA_EXPR_ROR;
    Iroha_Value known  = iroha_constant(b, amount);
    uint32_t    shift  = 1;
    if (known.width) {
        if (rotate) {
            known.bits %= x.width;
        } else if (known.bits > x.width) {
            known.bits = x.width;
        }
        shift = (uint32_t)known.bits;
        if (!shift) {
            return iroha_flat(x.value, x.width);
        }
    } else {
        amount = iroha_resize(b, amount, 64);
        if (!rotate) {
            uint32_t width = iroha_literal(b, x.width, 64);
            uint32_t large = iroha_pair(b, IROHA_OP_UGE, amount, width);
            amount         = iroha_build_op(b, IROHA_OP_MERGE, width, amount, large);
        } else if (x.width & (x.width - 1)) {
            amount = iroha_pair(b, IROHA_OP_MOD, amount, iroha_integer(b, x.width));
        }
    }

    uint32_t fill = b->no;
    if (op == IROHA_EXPR_SAR) {
        fill = iroha_cut(b, x.value, x.width - 1, 1, 1);
    }
    uint32_t stride = x.width;
    uint32_t lanes  = 1;
    iroha_storage(&stride, &lanes);
    int pair = stride == 65;
    if (pair) {
        stride = 64;
    }
    for (uint32_t bit = 0; shift <= x.width - rotate && b->status == IROHA_OK; ++bit, shift *= 2) {
        uint32_t test = b->yes;
        if (!known.width) {
            test = iroha_slice(b, amount, bit, 1);
        }
        uint32_t out = 0;
        if (!pair) {
            out = iroha_span(b, lanes);
        }
        for (uint32_t low = 0; low < x.width && b->status == IROHA_OK; low += stride) {
            uint32_t width = stride;
            if (width > x.width - low) {
                width = x.width - low;
            }
            uint32_t part = iroha_shift_piece(b, x, low, width, shift, op, fill);
            if (test != b->yes) {
                uint32_t prior = iroha_cut(b, x.value, low, width, 1);
                part           = iroha_build_op(b, IROHA_OP_MERGE, part, prior, test);
            }
            if (!pair) {
                part = iroha_resize(b, part, stride);
            }
            if (pair && low) {
                out = iroha_wide(b, out, part);
            } else {
                iroha_put(b, &out, low / stride, part);
            }
        }
        x.value = out;
        if (known.width) {
            break;
        }
    }
    return iroha_flat(x.value, x.width);
}

static uint32_t iroha_component_op(Iroha_Builder *b, unsigned op, uint32_t x, uint32_t y, uint32_t n) {
    uint32_t result = iroha_span(b, n);
    Iroha_Expression e = {.op = op, .width = 64, .x = x, .y = y, .kind = n};
    for (uint32_t i = 0; i < n && b->status == IROHA_OK; ++i) {
        e.bits = i;
        iroha_put(b, &result, i, iroha_intern(b, e));
    }
    return result;
}

static Iroha_Term iroha_component_pair(Iroha_Builder *b, unsigned op, Iroha_Term x, Iroha_Term y) {
    uint32_t n = x.width / 64;
    uint32_t a = iroha_array(b, iroha_cut(b, x.value, 0, 64, n));
    uint32_t d = iroha_array(b, iroha_cut(b, y.value, 0, 64, n));
    return iroha_flat(iroha_component_op(b, op, a, d, n), x.width);
}

static Iroha_Term iroha_flat_product(Iroha_Builder *b, Iroha_Term x, Iroha_Term y) {
    uint32_t width = x.width;
    uint32_t n     = IROHA_WORDS(width);
    x = iroha_flat_cast(b, IROHA_OP_ZEXT, x, 64 * n);
    y = iroha_flat_cast(b, IROHA_OP_ZEXT, y, 64 * n);
    if (n > 2) {
        return iroha_flat(iroha_component_pair(b, IROHA_EXPR_PRODUCT, x, y).value, width);
    }
    uint32_t zero = iroha_literal(b, 0, 64);
    uint32_t out  = iroha_copy_lanes(b, zero, n);
    for (uint32_t i = 0; i < n && b->status == IROHA_OK; ++i) {
        uint32_t left = iroha_part(b, x.value, i);
        if (left == zero) {
            continue;
        }
        uint32_t carry = zero;
        for (uint32_t j = 0; i + j < n && b->status == IROHA_OK; ++j) {
            uint32_t right = iroha_part(b, y.value, j);
            if (right == zero && carry == zero) {
                continue;
            }
            uint32_t prior = iroha_part(b, out, i + j);
            uint32_t low   = iroha_pair(b, IROHA_OP_MUL, left, right);
            uint32_t sum   = iroha_pair(b, IROHA_OP_ADD, prior, low);
            uint32_t total = iroha_pair(b, IROHA_OP_ADD, sum, carry);
            iroha_replace_lane(b, &out, i + j, total);
            if (i + j + 1 == n) {
                break;
            }
            uint32_t high = zero;
            if (right != zero) {
                high = iroha_product_high(b, left, right);
            }
            if (prior != zero && low != zero) {
                uint32_t extra = iroha_pair(b, IROHA_OP_ULT, sum, prior);
                high = iroha_pair(b, IROHA_OP_ADD, high, iroha_resize(b, extra, 64));
            }
            if (carry != zero && sum != zero) {
                uint32_t extra = iroha_pair(b, IROHA_OP_ULT, total, sum);
                high = iroha_pair(b, IROHA_OP_ADD, high, iroha_resize(b, extra, 64));
            }
            carry = high;
        }
    }
    return iroha_flat_cast(b, IROHA_OP_TRUNC, iroha_flat(out, 64 * n), width);
}

static uint32_t iroha_conditional_negate(Iroha_Builder *b, uint32_t value, uint32_t sign) {
    if (sign == b->no) {
        return value;
    }
    uint32_t n     = iroha_count_lanes(value);
    uint32_t mask  = iroha_pair(b, IROHA_OP_SEXT, sign, iroha_integer(b, 64));
    uint32_t carry = sign;
    uint32_t out   = iroha_span(b, n);
    for (uint32_t i = 0; i < n && b->status == IROHA_OK; ++i) {
        uint32_t component = iroha_pair(b, IROHA_OP_XOR, iroha_part(b, value, i), mask);
        uint32_t sum       = iroha_pair(b, IROHA_OP_ADD, component, iroha_resize(b, carry, 64));
        iroha_put(b, &out, i, sum);
        if (i + 1 < n) {
            carry = iroha_pair(b, IROHA_OP_ULT, sum, component);
        }
    }
    return out;
}

static uint32_t iroha_magnitude(Iroha_Builder *b, Iroha_Term x, uint32_t sign) {
    uint32_t n     = IROHA_WORDS(x.width);
    uint32_t out   = iroha_span(b, n);
    uint32_t low   = iroha_cut(b, x.value, 0, 64, 1);
    uint32_t zero  = iroha_literal(b, 0, 64);
    uint32_t upper = zero;
    int      small = 1;
    if (sign != b->no) {
        uint32_t top = iroha_slice(b, low, 63, 1);
        upper        = iroha_pair(b, IROHA_OP_SEXT, top, iroha_integer(b, 64));
    }
    iroha_put(b, &out, 0, low);
    for (uint32_t i = 1; i < n && b->status == IROHA_OK; ++i) {
        uint32_t width = x.width - i * 64;
        if (width > 64) {
            width = 64;
        }
        uint32_t part = iroha_cut(b, x.value, i * 64, width, 1);
        if (width != 64) {
            uint32_t cast = IROHA_OP_ZEXT;
            if (sign != b->no) {
                cast = IROHA_OP_SEXT;
            }
            part = iroha_pair(b, cast, part, iroha_integer(b, 64));
        }
        small &= part == upper;
        iroha_put(b, &out, i, part);
    }
    if (small && sign != b->no) {
        uint32_t neg = iroha_pair(b, IROHA_OP_NEG, low, 0);
        iroha_put(b, &out, 0, iroha_build_op(b, IROHA_OP_MERGE, neg, low, sign));
        for (uint32_t i = 1; i < n && b->status == IROHA_OK; ++i) {
            iroha_put(b, &out, i, zero);
        }
        return out;
    }
    return iroha_conditional_negate(b, out, sign);
}

static uint32_t iroha_divide_bit(Iroha_Builder *b, uint32_t bit, uint32_t divisor,
                                 uint32_t *remainder, uint32_t *shifted, uint32_t *diff) {
    uint32_t borrow = b->no;
    uint32_t n      = iroha_count_lanes(divisor);
    for (uint32_t i = 0; i < n && b->status == IROHA_OK; ++i) {
        uint32_t prior = iroha_part(b, *remainder, i);
        uint32_t d     = iroha_part(b, divisor, i);
        uint32_t next  = iroha_pair(b, IROHA_OP_SHL, prior, iroha_integer(b, 1));
        next           = iroha_insert(b, next, bit, 0);
        iroha_put(b, shifted, i, next);
        uint32_t sub  = iroha_pair(b, IROHA_OP_SUB, next, d);
        uint32_t less = iroha_pair(b, IROHA_OP_ULT, next, d);
        if (i) {
            uint32_t equal = iroha_pair(b, IROHA_OP_EQ, next, d);
            uint32_t extra = iroha_pair(b, IROHA_OP_AND, equal, borrow);
            less           = iroha_pair(b, IROHA_OP_OR, less, extra);
            sub            = iroha_pair(b, IROHA_OP_SUB, sub, iroha_resize(b, borrow, 64));
        }
        borrow = less;
        iroha_put(b, diff, i, sub);
        if (i + 1 < n) {
            bit = iroha_slice(b, prior, 63, 1);
        }
    }
    for (uint32_t i = 0; i < n && b->status == IROHA_OK; ++i) {
        uint32_t old  = iroha_part(b, *shifted, i);
        uint32_t take = iroha_part(b, *diff, i);
        iroha_put(b, remainder, i, iroha_build_op(b, IROHA_OP_MERGE, old, take, borrow));
    }
    return iroha_pair(b, IROHA_OP_NOT, borrow, 0);
}

static uint32_t iroha_unsigned_divide(Iroha_Builder *b, uint32_t x, uint32_t d, int rem) {
    uint32_t n             = iroha_count_lanes(d);
    uint32_t zero          = iroha_literal(b, 0, 64);
    uint32_t low           = iroha_part(b, d, 0);
    uint32_t rest          = zero;
    uint32_t rev           = 0;
    uint32_t shift         = 0;
    uint32_t diff          = 0;
    int      short_divisor = 1;
    for (uint32_t i = 1; i < n; ++i) {
        short_divisor &= iroha_part(b, d, i) == zero;
    }
    if (!short_divisor) {
        rest  = iroha_copy_lanes(b, zero, n);
        shift = iroha_span(b, n);
        diff  = iroha_span(b, n);
    }
    if (!rem) {
        rev = iroha_span(b, n);
    }
    for (uint32_t i = n; i && b->status == IROHA_OK; --i) {
        uint32_t word = iroha_part(b, x, i - 1);
        uint32_t q    = zero;
        if (short_divisor) {
            if (!rem) {
                q = iroha_build_op(b, IROHA_EXPR_DIVSTEP, word, low, rest);
            }
            if (rem || i > 1) {
                rest = iroha_build_op(b, IROHA_EXPR_REMSTEP, word, low, rest);
            }
        } else {
            for (uint32_t j = 64; j && b->status == IROHA_OK; --j) {
                uint32_t bit = iroha_slice(b, word, j - 1, 1);
                uint32_t set = iroha_divide_bit(b, bit, d, &rest, &shift, &diff);
                if (!rem) {
                    q = iroha_insert(b, q, set, j - 1);
                }
            }
        }
        if (!rem) {
            iroha_put(b, &rev, n - i, q);
        }
    }
    uint32_t valid = 0;
    if (!short_divisor) {
        uint32_t nonzero = iroha_pair(b, IROHA_OP_NE, iroha_reduce_or(b, d), zero);
        valid            = iroha_resize(b, nonzero, 64);
    }
    uint32_t out = iroha_span(b, n);
    for (uint32_t i = 0; i < n && b->status == IROHA_OK; ++i) {
        uint32_t part = zero;
        if (!rem) {
            part = iroha_part(b, rev, n - 1 - i);
        } else if (!short_divisor || !i) {
            part = iroha_part(b, rest, i);
        }
        if (valid) {
            part = iroha_pair(b, IROHA_OP_DIV, part, valid);
        }
        iroha_put(b, &out, i, part);
    }
    return out;
}

static Iroha_Term iroha_flat_divide(Iroha_Builder *b, uint32_t op, Iroha_Term x, Iroha_Term y) {
    if (op == IROHA_OP_MOD && x.width == y.width && x.width > 128) {
        uint32_t   width  = x.width;
        uint32_t   bits   = 64 * IROHA_WORDS(width);
        Iroha_Term left   = iroha_flat_cast(b, IROHA_OP_ZEXT, x, bits);
        Iroha_Term right  = iroha_flat_cast(b, IROHA_OP_ZEXT, y, bits);
        Iroha_Term result = iroha_component_pair(b, IROHA_EXPR_UREM, left, right);
        result.width = width;
        return result;
    }
    int      rem = op == IROHA_OP_MOD || op == IROHA_EXPR_SREM;
    uint32_t sx  = b->no;
    uint32_t sy  = b->no;
    if (op == IROHA_EXPR_SDIV || op == IROHA_EXPR_SREM) {
        sx = iroha_cut(b, x.value, x.width - 1, 1, 1);
        sy = iroha_cut(b, y.value, y.width - 1, 1, 1);
    }
    uint32_t a    = iroha_magnitude(b, x, sx);
    uint32_t d    = iroha_magnitude(b, y, sy);
    uint32_t out  = iroha_unsigned_divide(b, a, d, rem);
    uint32_t sign = sx;
    if (!rem && sy != b->no) {
        sign = iroha_pair(b, IROHA_OP_XOR, sx, sy);
    }
    out = iroha_conditional_negate(b, out, sign);
    if (x.width == 65) {
        uint32_t lo = iroha_part(b, out, 0);
        uint32_t hi = iroha_slice(b, iroha_part(b, out, 1), 0, 1);
        return iroha_flat(iroha_wide(b, lo, hi), 65);
    }
    Iroha_Term result = iroha_flat(out, 64 * IROHA_WORDS(x.width));
    if (x.width != result.width) {
        return iroha_flat_cast(b, IROHA_OP_TRUNC, result, x.width);
    }
    return result;
}

static uint32_t iroha_shift_amount(Iroha_Builder *b, uint32_t op, uint32_t width, Iroha_Term y) {
    if (!iroha_wide_width(y.width)) {
        return y.value;
    }
    if (width == IROHA_UNSIZED) {
        width = 64;
    }
    uint32_t limit  = iroha_literal(b, width, 64);
    uint32_t amount = iroha_literal(b, 0, 64);
    for (uint32_t i = IROHA_WORDS(y.width); i && b->status == IROHA_OK; --i) {
        uint32_t start = (i - 1) * 64;
        uint32_t bits  = y.width - start;
        if (bits > 64) {
            bits = 64;
        }
        uint32_t word = iroha_resize(b, iroha_cut(b, y.value, start, bits, 1), 64);
        if (op == IROHA_EXPR_ROL || op == IROHA_EXPR_ROR) {
            amount = iroha_build_op(b, IROHA_EXPR_REMSTEP, word, limit, amount);
        } else if (i > 1) {
            amount = iroha_pair(b, IROHA_OP_OR, amount, word);
        } else {
            uint32_t high = iroha_pair(b, IROHA_OP_NE, amount, iroha_integer(b, 0));
            amount        = iroha_build_op(b, IROHA_OP_MERGE, limit, word, high);
        }
    }
    return amount;
}

static Iroha_Term iroha_math_lane(Iroha_Builder *b, uint32_t op, Iroha_Term x, Iroha_Term y) {
    if (iroha_scalar_kind(op) == IROHA_SCALAR_SHIFT) {
        uint32_t amount = iroha_shift_amount(b, op, x.width, y);
        if (!iroha_wide_width(x.width)) {
            return iroha_term(b, iroha_pair(b, op, x.value, amount));
        }
        return iroha_flat_shift(b, op, x, amount);
    }
    if (!y.lanes) {
        return iroha_flat_count(b, op, x);
    }
    if (x.width == IROHA_UNSIZED || y.width == IROHA_UNSIZED) {
        uint32_t cast = IROHA_OP_ZEXT;
        if (op == IROHA_EXPR_SDIV || op == IROHA_EXPR_SREM) {
            cast = IROHA_OP_SEXT;
        }
        if (x.width == IROHA_UNSIZED) {
            x = iroha_flat_cast(b, cast, x, y.width);
        } else {
            y = iroha_flat_cast(b, cast, y, x.width);
        }
    }
    return iroha_flat_divide(b, op, x, y);
}

static Iroha_Term iroha_any_lane(Iroha_Builder *b, Iroha_Term x) {
    if (x.lanes == 1) {
        return iroha_flat(x.value, x.width);
    }
    if (!iroha_wide_width(x.width)) {
        return iroha_term(b, iroha_reduce_or(b, x.value));
    }
    uint32_t out = iroha_lane_value(b, x.value, 0, x.width);
    for (uint32_t i = 1; i < x.lanes && b->status == IROHA_OK; ++i) {
        uint32_t part = iroha_lane_value(b, x.value, i, x.width);
        if (x.width == 65) {
            uint32_t lo = iroha_pair(b, IROHA_OP_OR, iroha_cut(b, out, 0, 64, 1),
                                     iroha_cut(b, part, 0, 64, 1));
            uint32_t hi = iroha_pair(b, IROHA_OP_OR, iroha_cut(b, out, 64, 1, 1),
                                     iroha_cut(b, part, 64, 1, 1));
            out = iroha_wide(b, lo, hi);
        } else {
            out = iroha_map(b, IROHA_OP_OR, out, part, 0);
        }
    }
    return iroha_flat(out, x.width);
}

static Iroha_Term iroha_math(Iroha_Builder *b, Iroha_Node n, Iroha_Term *args) {
    unsigned op = iroha_math_op(n.a);
    if (!op) {
        return (Iroha_Term){0};
    }
    Iroha_Term x = args[0];
    if (op == IROHA_OP_OR) {
        return iroha_any_lane(b, x);
    }
    Iroha_Term y = {0};
    if (n.arity == 2) {
        y = args[1];
    }
    if (!iroha_wide_width(x.width) && !iroha_wide_width(y.width)) {
        return iroha_term(b, iroha_map(b, op, x.value, y.value, 0));
    }
    unsigned width = iroha_result_width(iroha_scalar_kind(op), x.width, y.width);
    return iroha_wide_map(b, op, args, n.arity, width);
}

static uint64_t iroha_size_literal(Iroha_Node node) {
    if (node.op != IROHA_OP_LITERAL || (node.flags & IROHA_NODE_WIDE)) {
        return 0;
    }
    return node.a;
}

static int iroha_pack_word(Iroha_Builder *b, Iroha_Frame *f, Iroha_Routine r, Iroha_Cursor *pc,
                           Iroha_Term *a, uint64_t *components) {
    static const uint8_t tail[] = {IROHA_OP_MUL, IROHA_OP_SHL, IROHA_OP_OR, IROHA_OP_STORE};
    Iroha_Term dst = a[-2];
    if (!dst.slot || dst.slot->global || dst.slot != a[-1].slot || dst.slot < f->locals + f->arity) {
        return 0;
    }
    if (dst.offset || a[-1].offset || dst.lanes != 1 || a[-1].lanes != 1 || a->lanes != 1) {
        return 0;
    }
    if (dst.slot->width != 64 || dst.slot->lanes * 64 != dst.width || dst.width != a[-1].width) {
        return 0;
    }
    if (!a->width || a->width > 64 || 64 % a->width || r.node_count - pc->index < 2 + IROHA_COUNT(tail)) {
        return 0;
    }
    if (dst.width != iroha_constant(b, a[1].value).bits) {
        return 0;
    }

    Iroha_Cursor next = *pc;
    if (iroha_size_literal(iroha_operation(r, &next, components)) != a->width) {
        return 0;
    }
    Iroha_Node index = iroha_operation(r, &next, components);
    if (index.op != IROHA_OP_LOCAL || index.a >= f->count) {
        return 0;
    }
    for (unsigned i = 0; i < IROHA_COUNT(tail); ++i) {
        if (iroha_operation(r, &next, components).op != tail[i]) {
            return 0;
        }
    }

    Iroha_Slot *slot = f->locals + index.a;
    Iroha_Value word = iroha_constant(b, slot->value);
    if (slot->width != IROHA_UNSIZED || !word.width || word.bits >= dst.width / a->width) {
        return 0;
    }
    if (!dst.slot->value) {
        uint32_t unknown = iroha_unknown(b, 64, IROHA_OP_LOCAL);
        dst.slot->value = iroha_copy_lanes(b, unknown, dst.slot->lanes);
    }
    dst.offset     = (uint32_t)word.bits * a->width;
    dst.width      = a->width;
    uint32_t prior = iroha_cut(b, dst.slot->value, dst.offset, dst.width, 1);
    iroha_assign(b, dst, iroha_pair(b, IROHA_OP_OR, prior, a->value), 0, f);
    *pc = next;
    return 1;
}

static int iroha_shift_trunc(Iroha_Builder *b, Iroha_Routine r, Iroha_Cursor *pc, Iroha_Term *a,
                             uint64_t *components) {
    if (a->lanes != 1 || a[1].lanes != 1 || r.node_count - pc->index < 2) {
        return 0;
    }
    Iroha_Value offset = iroha_constant(b, a[1].value);
    if (offset.bits >= a->width || (!offset.width && (a->width % 64 || iroha_wide_width(a[1].width)))) {
        return 0;
    }
    Iroha_Cursor next = *pc;
    uint64_t     size = iroha_size_literal(iroha_operation(r, &next, components));
    if (!size || size > 64 || size > a->width - offset.bits ||
        iroha_operation(r, &next, components).op != IROHA_OP_TRUNC) {
        return 0;
    }
    uint32_t width = (uint32_t)size;
    uint32_t value;
    if (offset.width) {
        value = iroha_cut(b, a->value, (uint32_t)offset.bits, width, 1);
    } else {
        uint32_t n     = a->width / 64;
        uint32_t words = iroha_span(b, n + 1);
        for (uint32_t i = 0; i < n; ++i) {
            iroha_put(b, &words, i, iroha_cut(b, a->value, i * 64, 64, 1));
        }
        iroha_put(b, &words, n, iroha_literal(b, 0, 64));
        uint32_t table = iroha_array(b, words);
        uint32_t zero  = iroha_literal(b, 0, width);
        value = iroha_lookup(b, table, a[1].value, a->width, 1, 0, width, zero);
    }
    *a  = iroha_flat(value, width);
    *pc = next;
    return 1;
}

static int iroha_digit_loop(Iroha_Builder *b, Iroha_Frame *f, Iroha_Routine r, Iroha_Cursor *pc,
                            uint32_t end, uint32_t limit, Iroha_Term *a, uint64_t *components) {
    enum {
        A = 256, B, M, R, I, J, N, DIGIT, PRIME, Q, WIDTH, WORD, TOP, REM
    };
    static const uint16_t montgomery[] = {
        DIGIT, B, WORD, I, IROHA_OP_MUL, IROHA_OP_SHR, WORD, IROHA_OP_TRUNC, IROHA_OP_STORE,
        R, R, A, DIGIT, WIDTH, IROHA_OP_ZEXT, IROHA_OP_MUL, IROHA_OP_ADD, IROHA_OP_STORE,
        Q, R, WORD, IROHA_OP_TRUNC, PRIME, IROHA_OP_MUL, IROHA_OP_STORE,
        R, R, M, Q, WIDTH, IROHA_OP_ZEXT, IROHA_OP_MUL, IROHA_OP_ADD, WORD, IROHA_OP_SHR,
        IROHA_OP_STORE, IROHA_OP_NEXT,
    };
    static const uint16_t exponent[] = {
        DIGIT, B, WORD, N, I, IROHA_OP_SUB, IROHA_OP_MUL, IROHA_OP_SHR, WORD, IROHA_OP_TRUNC,
        IROHA_OP_STORE, J, IROHA_OP_ZERO, TOP, IROHA_OP_LOOP,
        R, R, R, IROHA_OP_MUL, M, REM, IROHA_OP_STORE,
        DIGIT, TOP, J, IROHA_OP_SUB, IROHA_OP_BIT, IROHA_OP_ONE, IROHA_OP_EQ, IROHA_OP_BRANCH,
        R, R, A, IROHA_OP_MUL, M, REM, IROHA_OP_STORE, IROHA_OP_NEXT, IROHA_OP_NEXT,
    };
    uint32_t        count   = end - pc->index;
    unsigned        power   = count == IROHA_COUNT(exponent);
    const uint16_t *pattern = montgomery;
    if (power) {
        pattern = exponent;
    } else if (count != IROHA_COUNT(montgomery)) {
        return 0;
    }
    Iroha_Value start = iroha_constant(b, a[1].value);
    if (!start.width || start.bits != power) {
        return 0;
    }
    Iroha_Cursor next             = *pc;
    Iroha_Slot  *slots[WIDTH - A] = {0};
    uint32_t     sizes[]          = {0, 32, 31};
    for (uint32_t i = 0; i < count; ++i) {
        Iroha_Node node  = iroha_operation(r, &next, components);
        unsigned   token = pattern[i];
        if (token < A) {
            if (node.op != token || (token == IROHA_OP_BRANCH && node.a != end - 2) ||
                (token == IROHA_OP_LOOP && node.a != end - 1)) {
                return 0;
            }
        } else if (token < WIDTH) {
            if (node.op != IROHA_OP_LOCAL || node.a >= f->count) {
                return 0;
            }
            Iroha_Slot *slot = f->locals + node.a;
            if (slots[token - A] && slots[token - A] != slot) {
                return 0;
            }
            slots[token - A] = slot;
            if (token == B) {
                sizes[0] = 64u * slot->chunks;
            }
        } else if (token == REM) {
            if (node.op != IROHA_OP_INTRINSIC || node.a != IROHA_KEY_UREM || node.arity != 2) {
                return 0;
            }
        } else if (iroha_size_literal(node) != sizes[token - WIDTH]) {
            return 0;
        }
    }
    uint32_t chunks = slots[B - A]->chunks;
    if (slots[I - A] != a->slot || chunks < 2 || limit >= chunks * 2 + power) {
        return 0;
    }
    for (unsigned i = 0; i < IROHA_COUNT(slots); ++i) {
        Iroha_Slot *slot = slots[i];
        if (!slot) {
            continue;
        }
        if (i <= R - A) {
            if (slot->width != 64 || slot->lanes != chunks || slot->chunks != chunks) {
                return 0;
            }
        } else {
            uint32_t width = IROHA_UNSIZED;
            if (i > N - A) {
                width = 32;
            }
            if (slot->lanes != 1 || slot->width != width) {
                return 0;
            }
        }
        for (unsigned j = 0; j < i; ++j) {
            if (slot == slots[j]) {
                return 0;
            }
        }
    }
    if ((power && slots[N - A] != a[2].slot) || (!power && !slots[PRIME - A]->value)) {
        return 0;
    }
    Iroha_Cursor tail = next;
    while (tail.index < r.node_count) {
        Iroha_Node use = iroha_operation(r, &tail, components);
        if (use.op == IROHA_OP_OUTLINE) {
            return 0;
        }
        if (use.op == IROHA_OP_LOCAL) {
            Iroha_Slot *slot = f->locals + use.a;
            if (slot == slots[DIGIT - A] || slot == slots[J - A] || slot == slots[Q - A]) {
                return 0;
            }
        }
    }
    uint32_t inputs[R - A + 1];
    for (unsigned i = 0; i < IROHA_COUNT(inputs); ++i) {
        Iroha_Slot *s     = slots[i];
        uint32_t    value = s->value;
        if (!value) {
            value = iroha_copy_lanes(b, iroha_unknown(b, 64, IROHA_OP_LOCAL), s->lanes);
        }
        s->owned  = 0;
        inputs[i] = iroha_array(b, value);
    }
    uint32_t n     = a[2].value;
    uint32_t prime = 0;
    unsigned op    = IROHA_EXPR_POWMOD;
    if (!power) {
        n     = iroha_pair(b, IROHA_OP_ADD, n, iroha_integer(b, 1));
        prime = slots[PRIME - A]->value;
        op    = IROHA_EXPR_MONTGOMERY;
    }
    Iroha_Expression acc = {IROHA_EXPR_ACCUMULATOR, 64, inputs[0], inputs[1], inputs[3], 0, 0};
    Iroha_Expression mod = {IROHA_EXPR_MODULUS, 64, inputs[2], n, prime, 0, 0};
    uint32_t x     = iroha_intern(b, acc);
    uint32_t y     = iroha_intern(b, mod);
    uint32_t value = iroha_component_op(b, op, x, y, chunks);
    iroha_assign(b, iroha_ref(slots[R - A]), value, 0, f);
    a->slot->value = a[2].value;
    *pc = next;
    return 1;
}

enum { IROHA_DIGITS = 65536 / 32 };

static uint32_t iroha_digits(const uint32_t *x, uint32_t n) {
    while (n && !x[n - 1]) {
        --n;
    }
    return n;
}

static void iroha_multiply_add(uint32_t *out, const uint32_t *x, uint32_t k, uint32_t d,
                               uint32_t n) {
    uint64_t carry = 0;
    uint32_t i = 0;
    for (; i < k && i < n; ++i) {
        carry += (uint64_t)x[i] * d + out[i];
        out[i] = (uint32_t)carry;
        carry >>= 32;
    }
    for (; carry && i < n; ++i) {
        carry += out[i];
        out[i] = (uint32_t)carry;
        carry >>= 32;
    }
}

static void iroha_multiply_digits(uint32_t *out, const uint32_t *x, const uint32_t *y,
                                  uint32_t n) {
    uint32_t k = iroha_digits(x, n);
    uint32_t l = iroha_digits(y, n);
    memset(out, 0, n * sizeof(*out));
    for (uint32_t i = 0; i < l; ++i) {
        if (y[i]) {
            iroha_multiply_add(out + i, x, k, y[i], n - i);
        }
    }
}

static uint32_t iroha_shift_digits(uint32_t *x, uint32_t n, unsigned shift) {
    uint64_t carry = 0;
    for (uint32_t i = 0; i < n; ++i) {
        carry |= (uint64_t)x[i] << shift;
        x[i] = (uint32_t)carry;
        carry >>= 32;
    }
    return (uint32_t)carry;
}

static void iroha_reduce_digits(uint32_t *x, uint32_t n, const uint32_t *m, uint32_t k,
                                unsigned shift) {
    n = iroha_digits(x, n);
    if (n < k) {
        return;
    }
    x[n] = iroha_shift_digits(x, n, shift);
    for (uint32_t i = n; i >= k; --i) {
        uint64_t hi = ((uint64_t)x[i] << 32) | x[i - 1];
        uint64_t q = hi / m[k - 1];
        if (!q) {
            continue;
        }
        if (q > UINT32_MAX) {
            q = UINT32_MAX;
        }
        uint32_t *word = x + (i - k);
        uint64_t borrow = 0;
        for (uint32_t j = 0; j < k; ++j) {
            uint64_t product = q * m[j] + borrow;
            borrow = (product >> 32) + (word[j] < (uint32_t)product);
            word[j] -= (uint32_t)product;
        }
        x[i] -= (uint32_t)borrow;
        while (x[i]) {
            iroha_multiply_add(word, m, k, 1, k + 1);
        }
    }
    if (shift) {
        for (uint32_t i = 0; i < k; ++i) {
            x[i] = (x[i] >> shift) | (x[i + 1] << (32 - shift));
        }
    }
}

static void iroha_power_digits(uint32_t *r, const uint32_t *a, const uint32_t *exponent,
                               const uint32_t *m, uint32_t k, unsigned shift, uint32_t n,
                               uint32_t count) {
    uint32_t t[IROHA_DIGITS + 1];
    uint32_t initial = iroha_digits(r, n);
    if (!initial) {
        return;
    }
    if (initial == 1 && r[0] == 1 && (k > 1 || (m[0] >> shift) > 1)) {
        count = iroha_digits(exponent, count);
    }
    uint32_t square = 2 * k;
    uint32_t product = k + iroha_digits(a, n);
    if (square < initial * 2) {
        square = initial * 2;
    }
    if (square < product) {
        square = product;
    }
    if (n > square) {
        n = square;
    }
    uint32_t *out = r;
    uint32_t *temp = t;
    for (uint32_t i = count; i; --i) {
        for (uint32_t bit = UINT32_C(1) << 31; bit; bit >>= 1) {
            iroha_multiply_digits(temp, r, r, n);
            iroha_reduce_digits(temp, n, m, k, shift);
            if (exponent[i - 1] & bit) {
                iroha_multiply_digits(r, temp, a, n);
                iroha_reduce_digits(r, n, m, k, shift);
            } else {
                uint32_t *swap = r;
                r = temp;
                temp = swap;
            }
        }
    }
    if (r != out) {
        memcpy(out, r, n * sizeof(*r));
    }
}

static void iroha_montgomery_digits(uint32_t *r, const uint32_t *a, const uint32_t *b,
                                    const uint32_t *m, uint32_t prime, uint32_t n, uint32_t count) {
    uint32_t left = iroha_digits(a, n);
    uint32_t mod  = iroha_digits(m, n);
    for (uint32_t i = 0; i < count; ++i) {
        iroha_multiply_add(r, a, left, b[i], n);
        iroha_multiply_add(r, m, mod, r[0] * prime, n);
        memmove(r, r + 1, (n - 1) * sizeof(*r));
        r[n - 1] = 0;
    }
}

static inline uint32_t iroha_binding(uint32_t routine) {
    return IROHA_SYMBOL_COUNT + routine;
}

static uint32_t iroha_argument(Iroha_Builder *b, uint32_t list, Iroha_Term arg, unsigned index) {
    unsigned lanes = iroha_count_lanes(arg.value);
    for (unsigned lane = 0; lane < lanes && b->status == IROHA_OK; ++lane) {
        uint32_t value = iroha_part(b, arg.value, lane);
        Iroha_Expression item = {
            .op    = IROHA_EXPR_ARGUMENT,
            .width = iroha_get(b, value).width,
            .x     = list,
            .y     = value,
            .kind  = arg.name,
            .bits  = index | ((uint64_t)lane << 32),
        };
        list = iroha_intern(b, item);
    }
    return list;
}

static uint32_t iroha_arguments(Iroha_Builder *b, const Iroha_Term *args, unsigned count) {
    uint32_t list = 0;
    for (unsigned i = 0; i < count; ++i) {
        list = iroha_argument(b, list, args[i], i);
    }
    return list;
}

static uint32_t iroha_project_value(Iroha_Builder *b, Iroha_Expression e, uint32_t index,
                                    uint32_t width, uint32_t lanes) {
    iroha_storage(&width, &lanes);
    e.width = width;
    uint32_t value = iroha_span(b, lanes);
    for (uint32_t lane = 0; lane < lanes && b->status == IROHA_OK; ++lane) {
        e.bits = index | ((uint64_t)lane << 32);
        iroha_put(b, &value, lane, iroha_intern(b, e));
    }
    return value;
}

static int iroha_service_register(Iroha_Builder *b, uint32_t key) {
    unsigned index = b->arch * IROHA_SYMBOL_COUNT + key;
    unsigned reg   = iroha_state_views(IROHA_RANK(state_views, index));
    return reg < IROHA_REG_COUNT && !(iroha_view(reg).flags & IROHA_REG_PSEUDO);
}

static void iroha_event(Iroha_Builder *b, Iroha_Frame *f, uint32_t op, uint32_t key,
                        uint32_t list) {
    Iroha_Expression event = {
        .op    = op,
        .width = 1,
        .x     = list,
        .kind  = key,
        .bits  = b->step,
    };
    Iroha_Term source = {.space = key};
    uint32_t   guard  = iroha_path(b, f);
    iroha_record(b, source, IROHA_EVENT, iroha_intern(b, event), guard);
    if (op != IROHA_OP_EFFECT || key == IROHA_KEY_FAULT || key == IROHA_KEY_TRAP) {
        uint32_t pass = iroha_pair(b, IROHA_OP_NOT, guard, 0);
        b->completion = iroha_pair(b, IROHA_OP_AND, b->completion, pass);
        f->trapped    = iroha_pair(b, IROHA_OP_OR, f->trapped, f->guard);
        f->guard      = b->no;
    }
}

static void iroha_service(Iroha_Builder *b, Iroha_Frame *parent, Iroha_Routine_Info info,
                          Iroha_Slot *slots, Iroha_Term *args, unsigned outputs, int event) {
    Iroha_Routine r = info.routine;
    uint32_t list = 0;
    for (unsigned i = 0; i < r.arity; ++i) {
        if (!(outputs & (1u << i))) {
            args[i].value = slots[i].value;
            list = iroha_argument(b, list, args[i], i);
        }
    }

    Iroha_Cursor pc = {.at = r.offset};
    uint64_t components[IROHA_LITERAL_COMPONENTS];
    Iroha_Node n = {0};
    unsigned input = r.arity;
    while (pc.index < r.node_count && b->status == IROHA_OK) {
        n = iroha_operation(r, &pc, components);
        if (n.op == IROHA_OP_WRITES) {
            break;
        }
        if (n.op == IROHA_OP_READS) {
            uint32_t key = (uint32_t)n.a;
            if (!iroha_service_register(b, key)) {
                continue;
            }
            Iroha_Term state = iroha_location(b, IrohaState(key));
            iroha_materialize(b, &state);
            state.name = key;
            list = iroha_argument(b, list, state, input++);
        }
    }
    uint32_t binding = iroha_binding(info.id);
    if (event) {
        iroha_event(b, parent, IROHA_OP_EVENT, binding, list);
        return;
    }

    uint32_t guard = iroha_pair(b, IROHA_OP_AND, b->completion, iroha_path(b, parent));
    Iroha_Expression call = {
        .op    = IROHA_OP_CALL,
        .width = 1,
        .x     = list,
        .y     = guard,
        .kind  = binding,
        .bits  = b->steps,
    };
    Iroha_Expression result = {
        .op   = IROHA_EXPR_PROJECT,
        .x    = iroha_intern(b, call),
        .y    = guard,
        .kind = binding,
    };
    Iroha_Term service = {.space = binding};
    iroha_record(b, service, IROHA_EVENT, result.x, guard);
    for (unsigned i = 0; i < r.arity; ++i) {
        if (outputs & (1u << i)) {
            uint32_t value = iroha_project_value(b, result, i, slots[i].width, slots[i].lanes);
            iroha_assign(b, args[i], value, 0, parent);
        }
    }
    if (r.kind & IROHA_RESULT) {
        Iroha_Slot *s = slots + r.arity;
        s->value = iroha_project_value(b, result, r.arity, s->width, s->lanes);
    }

    unsigned output = r.arity + 1;
    while (n.op == IROHA_OP_WRITES && b->status == IROHA_OK) {
        uint32_t key = (uint32_t)n.a;
        if (!iroha_service_register(b, key)) {
            b->last_store = 0;
        } else {
            Iroha_Term dst = iroha_location(b, IrohaState(key));
            uint32_t value = iroha_project_value(b, result, output, dst.width, dst.lanes);
            iroha_assign(b, dst, value, 0, parent);
        }
        ++output;
        if (pc.index == r.node_count) {
            break;
        }
        n = iroha_operation(r, &pc, components);
    }
}

static void iroha_effect(Iroha_Builder *b, Iroha_Frame *f, Iroha_Node n, Iroha_Term *args,
                         unsigned inputs) {
    if (n.op == IROHA_OP_EFFECT && n.a == IROHA_KEY_ADD_WITH_CARRY) {
        iroha_carry(b, f, &n, args);
        return;
    }

    uint32_t list = iroha_arguments(b, args, inputs);
    if (inputs == n.arity) {
        iroha_event(b, f, n.op, (uint32_t)n.a, list);
        return;
    }

    Iroha_Expression output = {
        .op   = IROHA_EXPR_PROJECT,
        .x    = list,
        .y    = iroha_pair(b, IROHA_OP_AND, b->completion, iroha_path(b, f)),
        .kind = (uint32_t)n.a,
    };
    for (unsigned i = inputs; i < n.arity; ++i) {
        uint32_t value = iroha_project_value(b, output, i - inputs, args[i].width, args[i].lanes);
        iroha_assign(b, args[i], value, 0, f);
    }
}

static uint32_t iroha_known_feature(Iroha_Builder *b, uint32_t id) {
    Iroha_Expression name = iroha_get(b, id);
    if (!b->stage || !b->decoded || name.op != IROHA_EXPR_INPUT ||
        name.kind != IROHA_LOCATION_STATE) {
        return 0;
    }
    const Iroha_Fields *fields = &b->decoded->fields;
    for (unsigned at = iroha_stage_starts[b->stage - 1]; at < iroha_stage_starts[b->stage]; ++at) {
        if (iroha_stage_symbols[at] == name.bits && ((fields->stage_known >> at) & 1u)) {
            return ((fields->stage_present >> at) & 1u) ? b->yes : b->no;
        }
    }
    return 0;
}

static Iroha_Term iroha_property(Iroha_Builder *b, Iroha_Node n, Iroha_Term *args) {
    Iroha_Expression e = {
        .op    = n.op,
        .width = 1,
        .kind  = (uint32_t)n.a,
    };
    if (n.a == IROHA_KEY_FEATURE) {
        uint32_t known = iroha_known_feature(b, args[0].value);
        if (known) {
            return iroha_term(b, known);
        }
    }
    if (n.a == IROHA_KEY_FORMAT) {
        unsigned operand = args[0].operand;
        if (operand && operand <= b->operands) {
            Iroha_Instruction inst = {.form = (uint16_t)b->form};
            unsigned id     = iroha_operand_id(&inst, operand - 1);
            unsigned tag    = iroha_type_tag(iroha_shape_format(id), b->decoded);
            unsigned format = iroha_width_ieee[tag];
            if (format) {
                return iroha_term(b, iroha_integer(b, format - 1));
            }
        }

        e.width = IROHA_UNSIZED;
        e.bits  = b->form | ((uint64_t)args[0].operand << 32);
        if (!args[0].operand) {
            e.x = iroha_arguments(b, args, n.arity);
        }
    } else {
        e.x = iroha_arguments(b, args, n.arity);
    }
    return iroha_term(b, iroha_intern(b, e));
}

typedef struct Iroha_Region_Frame {
    uint32_t completion;
    uint32_t outer;
    uint32_t guard;
    uint32_t trapped;
    uint32_t iteration;
    uint32_t pending;
    uint32_t parameters;
} Iroha_Region_Frame;

enum { IROHA_CARRIED = 16 };

typedef struct Iroha_Region_Shape {
    uint8_t  assigned[IROHA_LOCAL_MAX];
    uint8_t  partly[IROHA_LOCAL_MAX];
    uint32_t body;
    unsigned state;
    unsigned loops;
    unsigned memory;
    unsigned commit;
} Iroha_Region_Shape;

static void iroha_region_assign(Iroha_Region_Shape *shape, int dst, unsigned partly) {
    shape->assigned[dst % IROHA_LOCAL_MAX] = (uint8_t)(1 + dst / IROHA_LOCAL_MAX);
    shape->partly[dst % IROHA_LOCAL_MAX]  |= partly || dst >= IROHA_LOCAL_MAX;
}

static int iroha_region_shape(Iroha_Routine r, Iroha_Cursor pc, uint32_t end,
                              Iroha_Region_Shape *shape, uint64_t *components, unsigned depth) {
    if (depth == IROHA_DEPTH_MAX || r.slots > IROHA_LOCAL_MAX) {
        return 0;
    }
    int16_t  origin[IROHA_STACK_MAX];
    unsigned top    = 0;
    unsigned local  = 0;
    uint64_t target = 0;
    uint32_t start  = pc.index;
    while (pc.index < r.node_count) {
        Iroha_Node n = iroha_operation(r, &pc, components);
        if (!n.length || n.arity > top || n.op == IROHA_OP_OUTLINE) {
            return 0;
        }
        if (!depth && (pc.index == end || (!end && n.op == IROHA_OP_VECTOREND))) {
            if (n.op != IROHA_OP_NEXT && n.op != IROHA_OP_VECTOREND) {
                return 0;
            }
            shape->body += pc.index - start;
            return !top && target < pc.index && (local || shape->memory);
        }
        if (shape->commit || (depth && n.op == IROHA_OP_COMMIT)) {
            return 0;
        }
        shape->commit = n.op == IROHA_OP_COMMIT;
        if (iroha_is_branch(n.op) && n.a > target) {
            target = n.a;
        }
        int scatter = n.op == IROHA_OP_SCATTER || n.op == IROHA_OP_SCATTERBITS;
        int vector  = n.op == IROHA_OP_IOTA || n.op == IROHA_OP_MASK || scatter;
        if (!depth && (vector || n.op == IROHA_OP_RETURN || n.op == IROHA_OP_EXIT)) {
            return 0;
        }
        top           -= n.arity;
        shape->loops  |= n.op == IROHA_OP_LOOP;
        shape->memory |= n.op == IROHA_OP_ADDRESS || n.op == IROHA_OP_WRITE || n.op == IROHA_OP_READ;
        if (n.op == IROHA_OP_STORE || n.op == IROHA_OP_REDUCE || scatter) {
            int dst = origin[top];
            if (dst >= 0) {
                iroha_region_assign(shape, dst, (unsigned)scatter);
                local = 1;
            } else if (dst == -IROHA_OP_STATE) {
                shape->state = 1;
            } else if (dst != -IROHA_OP_ADDRESS) {
                return 0;
            }
        } else if (n.op == IROHA_OP_EFFECT) {
            unsigned outputs = iroha_effect_results(IROHA_RANK(effect_results, n.a));
            for (unsigned i = 0; i < outputs; ++i) {
                int dst = origin[top + n.arity - i - 1];
                if (dst < 0) {
                    return 0;
                }
                iroha_region_assign(shape, dst, 0);
            }
        } else if (n.op == IROHA_OP_DECLARE && (n.b & IROHA_OUTPUT) && n.a < r.arity) {
            shape->assigned[n.a] = 1;
        } else if (n.op == IROHA_OP_CALL) {
            Iroha_Routine      callee = iroha_routine_by_id((uint32_t)n.a).routine;
            Iroha_Cursor       start  = {.at = callee.offset};
            Iroha_Region_Shape sub    = {0};
            if (!iroha_region_shape(callee, start, callee.node_count, &sub, components, depth + 1)) {
                return 0;
            }
            shape->state  |= sub.state;
            shape->memory |= sub.memory;
            shape->body   += sub.body;
            for (unsigned i = 0; i < n.arity; ++i) {
                if (!sub.assigned[i]) {
                    continue;
                }
                int dst = origin[top + i];
                if (dst < 0) {
                    return 0;
                }
                iroha_region_assign(shape, dst, sub.partly[i]);
                local = 1;
            }
        }
        if (n.flags & IROHA_NODE_VALUE) {
            if (top == IROHA_STACK_MAX) {
                return 0;
            }
            int key = -n.op;
            if (n.op == IROHA_OP_LOCAL) {
                if (n.a >= r.slots) {
                    return 0;
                }
                key = (int)n.a;
            } else if (n.op == IROHA_OP_INDEX || n.op == IROHA_OP_SLICE || n.op == IROHA_OP_BIT) {
                key = origin[top];
                if (key >= 0 && key < IROHA_LOCAL_MAX) {
                    key += IROHA_LOCAL_MAX;
                }
            }
            origin[top++] = (int16_t)key;
        }
    }
    shape->body += r.node_count;
    return depth && !top && target <= r.node_count;
}

static void iroha_region_parameter(Iroha_Builder *b, Iroha_Slot *s, uint32_t index) {
    uint32_t value    = s->value;
    uint32_t mask     = s->mask;
    uint32_t original = mask;
    uint32_t width    = s->width;
    if (width == IROHA_UNSIZED) {
        width = 1;
    }
    if (!value) {
        value = iroha_unknown(b, s->width, IROHA_OP_LOCAL);
    }
    if (!mask) {
        mask = iroha_literal(b, 0, width);
    }
    s->value = iroha_span(b, s->lanes);
    s->mask  = iroha_span(b, s->lanes);
    s->owned = 0;
    for (uint32_t i = 0; i < s->lanes && b->status == IROHA_OK; ++i) {
        uint32_t initial = iroha_part(b, mask, i);
        Iroha_Expression p = {
            .op    = IROHA_EXPR_PARAMETER,
            .width = s->width,
            .x     = iroha_part(b, value, i),
            .y     = b->iteration,
            .kind  = index * 2,
            .bits  = (uint64_t)i << 32,
        };
        if (s->lanes > 1 || original) {
            p.bits |= initial;
        }
        iroha_put(b, &s->value, i, iroha_intern(b, p));
        p.x     = initial;
        p.width = width;
        ++p.kind;
        iroha_put(b, &s->mask, i, iroha_intern(b, p));
    }
}

static void iroha_region_global(Iroha_Builder *b, uint32_t index) {
    Iroha_Slot *s = b->globals + index;
    if (s->value && s->width <= 64) {
        if (iroha_updated(b, s->value)) {
            s->value = iroha_snapshot(b, s->value, 0, s->width, s->lanes);
            s->mask  = iroha_snapshot(b, s->mask, 0, s->width, s->lanes);
        }
        iroha_region_parameter(b, s, IROHA_LOCAL_MAX + index);
    }
}

static int iroha_large_loop(Iroha_Builder *b, uint32_t last, uint32_t body);

static int iroha_begin_region(Iroha_Builder *b, Iroha_Frame *f, Iroha_Region_Frame *saved,
                              Iroha_Routine r, Iroha_Cursor pc, uint32_t end,
                              const Iroha_Term *a, uint64_t *components, uint32_t outer) {
    if (b->stateful || b->completion == b->no || r.slots != f->count) {
        return 0;
    }
    if (!a->slot || a->slot->global || a[1].lanes != 1 || a[2].lanes != 1) {
        return 0;
    }
    Iroha_Region_Shape shape = {0};
    if (!iroha_region_shape(r, pc, end, &shape, components, 0) || (shape.state && b->iteration)) {
        return 0;
    }
    Iroha_Value last = iroha_constant(b, a[2].value);
    if (shape.state && !shape.commit) {
        if (!shape.memory || (shape.loops && last.width)) {
            return 0;
        }
        for (uint32_t i = 0; i < b->operands; ++i) {
            if (IROHA_WORDS(b->shapes[i].bits) > shape.body) {
                return 0;
            }
        }
        uint32_t carries = 0;
        for (uint32_t i = 0; i < b->locations; ++i) {
            carries += b->globals[i].lanes;
            if (carries > shape.body) {
                return 0;
            }
        }
    }
    uint32_t lanes  = 0;
    unsigned wide   = 0;
    int      region = shape.state && (shape.commit || !last.width);
    for (uint32_t i = 0; i < f->count; ++i) {
        Iroha_Slot *s = f->locals + i;
        wide |= s->chunks > 2;
        if (!shape.assigned[i]) {
            continue;
        }
        if (s->length) {
            if (s->width || !s->entry || shape.assigned[i] != 2) {
                return 0;
            }
            shape.assigned[i] = 0;
            region = 1;
            continue;
        }
        if (s == a->slot || !s->lanes || s->width == 65 || iroha_updated(b, s->value)) {
            return 0;
        }
        lanes += s->lanes;
    }
    region |= shape.loops && lanes >= 64;
    region |= b->iteration && !f->parent && !shape.memory && lanes >= 16;
    if (!region) {
        int memory_only  = !lanes && shape.memory && !shape.state;
        int inner        = f->parent && !shape.loops && (memory_only || (lanes && !f->pending));
        region = wide && (f->parent || shape.memory) && (!last.width || last.bits >= 63);
        if (!region && inner && !b->iteration) {
            if (last.width) {
                region = end && outer && last.bits < UINT32_MAX &&
                         last.bits >= UINT16_MAX / shape.body / ((uint64_t)outer + 1);
            } else {
                region = iroha_large_loop(b, a[2].value, shape.body);
            }
        }
        if (!region) {
            return 0;
        }
    }
    *saved = (Iroha_Region_Frame){b->completion, f->outer, f->guard, f->trapped,
                                  b->iteration, f->pending, 0};
    Iroha_Expression index = {
        .op    = IROHA_EXPR_ITERATION,
        .width = IROHA_UNSIZED,
        .x     = a[1].value,
        .y     = a[2].value,
        .z     = iroha_pair(b, IROHA_OP_AND, b->completion, iroha_path(b, f)),
        .kind  = b->effects,
        .bits  = b->regions++,
    };
    b->iteration   = iroha_intern(b, index);
    b->stateful    = shape.state;
    a->slot->value = b->iteration;
    b->last_store  = 0;
    b->fresh       = b->effects;
    b->completion  = b->yes;
    f->outer       = b->yes;
    f->guard       = b->yes;
    f->trapped     = b->no;
    for (uint32_t i = 0; i < f->count; ++i) {
        if (shape.assigned[i]) {
            Iroha_Slot *s = f->locals + i;
            if (shape.partly[i] && !s->value) {
                s->value = iroha_literal(b, 0, s->width);
            }
            iroha_region_parameter(b, s, i);
        }
    }
    if (shape.state) {
        for (uint32_t i = 0; i < b->locations; ++i) {
            iroha_region_global(b, i);
        }
    } else {
        saved->parameters = b->used;
    }
    return 1;
}

static uint32_t iroha_region_exit(Iroha_Builder *b, Iroha_Location key, uint32_t param,
                                  uint32_t next) {
    Iroha_Expression e = {
        .op    = IROHA_EXPR_EXIT,
        .width = iroha_get(b, param).width,
        .x     = param,
        .y     = next,
        .kind  = key.kind,
        .bits  = key.index | ((uint64_t)key.lane << 32),
    };
    *iroha_link(b, param) |= IROHA_CARRIED;
    uint32_t id = iroha_intern(b, e);
    if (id) {
        *iroha_link(b, id) |= IROHA_CARRIED;
    }
    return id;
}

static void iroha_end_region(Iroha_Builder *b, Iroha_Frame *f, const Iroha_Region_Frame *saved) {
    uint32_t start = b->iteration;
    uint32_t first = iroha_get(b, start).kind;
    uint32_t at    = b->last_effect;
    if (f->pending != saved->pending) {
        iroha_fail(b, IROHA_PARTIAL);
        return;
    }
    for (uint32_t i = first + 1; i < b->effects; ++i) {
        at = (uint32_t)b->words[at];
        if (iroha_pending(b, at).kind == IROHA_COMMIT) {
            iroha_fail(b, IROHA_PARTIAL);
            return;
        }
    }
    uint32_t last  = saved->parameters;
    uint32_t count = 0;
    if (b->stateful) {
        last = b->used;
    }
    for (uint32_t id = start + 1; id <= last && b->status == IROHA_OK; ++id) {
        Iroha_Expression p = iroha_get(b, id);
        if (p.op != IROHA_EXPR_PARAMETER || p.y != start) {
            continue;
        }
        uint32_t index = p.kind / 2;
        Iroha_Location key = {.index = index};
        Iroha_Slot *s;
        if (index < IROHA_LOCAL_MAX) {
            s = f->locals + index;
        } else {
            index -= IROHA_LOCAL_MAX;
            s = b->globals + index;
            key = b->keys[index];
        }
        uint32_t value = s->value;
        uint32_t mask  = s->mask;
        s->value = iroha_span(b, s->lanes);
        s->mask  = iroha_span(b, s->lanes);
        s->owned = 0;
        for (uint32_t lane = 0; lane < s->lanes && b->status == IROHA_OK; ++lane) {
            uint32_t next = iroha_part(b, value, lane);
            uint32_t bits = iroha_part(b, mask, lane);
            if (next == id && bits == id + 1) {
                p    = iroha_get(b, id);
                next = p.x;
                bits = (uint32_t)p.bits;
            } else {
                key.lane = lane;
                next     = iroha_region_exit(b, key, id, next);
                bits     = iroha_region_exit(b, key, id + 1, bits);
                ++count;
            }
            iroha_put(b, &s->value, lane, next);
            iroha_put(b, &s->mask, lane, bits);
            id += 2;
        }
        --id;
    }
    Iroha_Expression end = {
        .op    = IROHA_EXPR_END,
        .width = 1,
        .x     = start,
        .y     = b->completion,
        .z     = saved->completion,
        .kind  = count,
        .bits  = b->effects,
    };
    b->completion = iroha_intern(b, end);
    if (b->completion) {
        *iroha_link(b, b->completion) |= IROHA_CARRIED;
    }
    f->outer      = saved->outer;
    f->guard      = saved->guard;
    f->trapped    = saved->trapped;
    b->stateful   = 0;
    b->iteration  = saved->iteration;
    b->last_store = 0;
    b->fresh      = b->effects;
}

typedef struct Iroha_Scatter {
    Iroha_Slot *output;
    Iroha_Slot *scale;
    Iroha_Slot *index;
    uint32_t    first;
    uint32_t    last;
    uint32_t    end;
    uint32_t    guard;
    uint32_t    width;
    uint32_t    factor;
    uint32_t    limit;
} Iroha_Scatter;

static int iroha_scatter_shape(Iroha_Builder *b, Iroha_Frame *f, Iroha_Scatter *plan,
                               Iroha_Routine r, Iroha_Cursor pc, uint32_t end,
                               const Iroha_Term *a, uint64_t *components) {
    if (!end || b->iteration || !a->slot || a->slot->global) {
        return 0;
    }
    Iroha_Slot *out = NULL;
    for (uint32_t i = f->arity; i < f->count; ++i) {
        Iroha_Slot *s = f->locals + i;
        if (!s->width && s->length && !s->entry) {
            out = s;
            break;
        }
    }
    if (!out) {
        return 0;
    }
    Iroha_Region_Shape shape = {0};
    if (!iroha_region_shape(r, pc, end, &shape, components, 0) || shape.loops || shape.memory ||
        shape.state || shape.assigned[out - f->locals] != 2) {
        return 0;
    }
    Iroha_Expression last = iroha_get(b, a[2].value);
    Iroha_Expression div  = iroha_get(b, last.x);
    if (last.op == IROHA_OP_SUB && div.op == IROHA_OP_DIV) {
        Iroha_Expression size = iroha_get(b, div.y);
        if (size.op == IROHA_OP_SHL) {
            Iroha_Value base = iroha_constant(b, size.x);
            Iroha_Expression shift = iroha_get(b, size.y);
            if (shift.op == IROHA_OP_UINT) {
                shift = iroha_get(b, shift.x);
            }
            if (base.width && base.bits && shift.width && shift.width <= 3 &&
                base.bits <= (65536u >> iroha_low_mask(shift.width))) {
                for (uint32_t i = 0; i < f->count; ++i) {
                    if (f->locals[i].value == div.y && !shape.assigned[i]) {
                        plan->scale  = f->locals + i;
                        plan->width  = div.y;
                        plan->factor = (uint32_t)base.bits;
                        plan->limit  = plan->factor << iroha_low_mask(shift.width);
                        break;
                    }
                }
            }
        }
    }
    Iroha_Value length = iroha_constant(b, out->length);
    uint32_t cells = 2 * IROHA_MAX_LANES;
    if (length.width && length.bits <= (uint64_t)cells * 64) {
        cells = IROHA_WORDS((uint32_t)length.bits);
    }
    uint32_t tail = 0;
    for (uint32_t i = 0; i < cells && b->status == IROHA_OK; ++i) {
        tail = iroha_intern(b, (Iroha_Expression){
            .op = IROHA_EXPR_CELL, .width = 64, .x = tail, .kind = i, .bits = b->steps,
        });
    }
    out->entry = out->value = iroha_intern(b, (Iroha_Expression){
        .op = IROHA_EXPR_BUFFER, .width = 64, .x = tail, .y = out->length, .kind = cells,
    });
    plan->output = out;
    plan->index  = a->slot;
    plan->first  = a[1].value;
    plan->last   = a[2].value;
    plan->end    = end;
    plan->guard  = f->guard;
    return 1;
}

static void iroha_scatter_begin(Iroha_Builder *b, Iroha_Frame *f, Iroha_Scatter *plan,
                                Iroha_Routine r, Iroha_Cursor pc, Iroha_Region_Frame *saved,
                                uint64_t *components) {
    if (plan->scale) {
        uint32_t size  = iroha_integer(b, plan->factor);
        uint32_t match = iroha_pair(b, IROHA_OP_EQ, plan->width, size);
        f->guard = iroha_pair(b, IROHA_OP_AND, plan->guard, match);
        plan->scale->value = size;
        for (uint32_t i = f->arity; i < f->count; ++i) {
            Iroha_Slot *s = f->locals + i;
            if (s == plan->output || !s->length || s->width) {
                continue;
            }
            uint64_t factor = iroha_slice_factor(b, s->length, plan->width);
            if (!factor || factor > 65536 / plan->factor) {
                iroha_fail(b, IROHA_PARTIAL);
                return;
            }
            s->entry  = s->length;
            s->length = 0;
            s->width  = (uint32_t)factor * plan->factor;
            s->lanes  = 1;
            iroha_slot_storage(s);
        }
    }
    Iroha_Term args[] = {iroha_ref(plan->index), iroha_term(b, plan->first),
                         iroha_term(b, plan->last)};
    if (!iroha_begin_region(b, f, saved, r, pc, plan->end, args, components, 0)) {
        iroha_fail(b, IROHA_PARTIAL);
    }
}

static int iroha_scatter_next(Iroha_Builder *b, Iroha_Frame *f, Iroha_Scatter *plan) {
    Iroha_Slot *out = plan->output;
    out->entry = out->value = iroha_intern(b, (Iroha_Expression){
        .op = IROHA_EXPR_FINISH, .width = 64, .x = out->entry, .y = out->value,
        .z = b->completion, .kind = iroha_get(b, out->entry).kind,
    });
    if (!plan->scale) {
        return 0;
    }
    plan->scale->value = plan->width;
    f->guard = plan->guard;
    for (uint32_t i = f->arity; i < f->count; ++i) {
        Iroha_Slot *s = f->locals + i;
        if (s != out && s->entry && !s->length) {
            *s = (Iroha_Slot){.length = s->entry};
        }
    }
    plan->factor *= 2;
    return plan->factor <= plan->limit;
}

static Iroha_Term iroha_buffer_slice(Iroha_Builder *b, Iroha_Term *a) {
    Iroha_Term out = *a;
    out.index  = a[2].value;
    out.length = iroha_pair(b, IROHA_OP_SUB, a[1].value, out.index);
    out.length = iroha_pair(b, IROHA_OP_ADD, out.length, iroha_integer(b, 1));
    return out;
}

static void iroha_deposit(Iroha_Builder *b, Iroha_Frame *f, Iroha_Term *a) {
    Iroha_Slot *s      = a->slot;
    uint32_t    size   = a[1].width;
    uint32_t    low    = a->index;
    int         scalar = size && size != IROHA_UNSIZED && a[1].lanes == 1;
    if (!b->iteration || !low || !s || !scalar) {
        iroha_fail(b, IROHA_PARTIAL);
        return;
    }
    uint32_t active = iroha_pair(b, IROHA_OP_EQ, a->length, iroha_integer(b, size));
    active = iroha_pair(b, IROHA_OP_AND, active, f->guard);
    if (active == b->no) {
        return;
    }
    uint32_t cells = iroha_get(b, s->entry).kind;
    uint32_t skip  = 0;
    if (active != b->yes) {
        skip = iroha_integer(b, UINT64_MAX);
    }
    for (uint32_t i = 0; i < size && b->status == IROHA_OK; i += 64) {
        uint32_t width = size - i;
        if (width > 64) {
            width = 64;
        }
        uint32_t part = iroha_cut(b, a[1].value, i, width, 1);
        uint32_t pos  = iroha_pair(b, IROHA_OP_ADD, low, iroha_integer(b, i));
        if (skip) {
            pos = iroha_build_op(b, IROHA_OP_MERGE, pos, skip, active);
        }
        s->value = iroha_intern(b, (Iroha_Expression){
            .op = IROHA_EXPR_DEPOSIT, .width = 64, .x = s->value, .y = pos,
            .z = part, .kind = cells, .bits = width,
        });
    }
}

static void iroha_buffer_transfer(Iroha_Builder *b, Iroha_Frame *f, Iroha_Routine r,
                                  Iroha_Term *a, uint64_t *components) {
    enum { DEST = 128, SRC, I, BANK, ROW };
    static const uint8_t pattern[] = {
        IROHA_OP_PROCESSOR, IROHA_OP_DECLARE, IROHA_OP_ANYWIDTH, IROHA_OP_DECLARE,
        IROHA_OP_DECLARE, SRC, IROHA_OP_WIDTH, ROW, IROHA_OP_LT, IROHA_OP_BRANCH,
        BANK, DEST, IROHA_OP_INDEX, SRC, IROHA_OP_WIDTH, IROHA_OP_ONE, IROHA_OP_SUB,
        IROHA_OP_ZERO, IROHA_OP_SLICE, SRC, IROHA_OP_STORE, IROHA_OP_JUMP,
        I, IROHA_OP_ZERO, SRC, IROHA_OP_WIDTH, ROW, IROHA_OP_DIV, IROHA_OP_ONE,
        IROHA_OP_SUB, IROHA_OP_LOOP, BANK, DEST, I, IROHA_OP_ADD, IROHA_OP_INDEX,
        ROW, IROHA_OP_ONE, IROHA_OP_SUB, IROHA_OP_ZERO, IROHA_OP_SLICE,
        SRC, I, IROHA_OP_ONE, IROHA_OP_ADD, ROW, IROHA_OP_MUL, IROHA_OP_ONE,
        IROHA_OP_SUB, I, ROW, IROHA_OP_MUL, IROHA_OP_SLICE, IROHA_OP_STORE, IROHA_OP_NEXT,
    };
    if (r.node_count != IROHA_COUNT(pattern) || r.arity != 2 || r.slots != 3) {
        iroha_fail(b, IROHA_PARTIAL);
        return;
    }
    Iroha_Cursor pc         = {.at = r.offset};
    uint32_t     symbols[2] = {0};
    for (uint32_t i = 0; i < IROHA_COUNT(pattern); ++i) {
        Iroha_Node n   = iroha_operation(r, &pc, components);
        unsigned   op  = pattern[i];
        uint64_t   arg = n.a;
        if (op >= BANK) {
            uint32_t *symbol = symbols + (op - BANK);
            if (!*symbol) {
                *symbol = (uint32_t)n.a;
            }
            op  = IROHA_OP_STATE;
            arg = *symbol;
        } else if (op >= DEST) {
            arg = op - DEST;
            op  = IROHA_OP_LOCAL;
        } else if (op == IROHA_OP_BRANCH) {
            arg = 22;
        } else if (op == IROHA_OP_LOOP || op == IROHA_OP_JUMP) {
            arg = r.node_count;
        }
        if (n.op != op || n.a != arg) {
            iroha_fail(b, IROHA_PARTIAL);
            return;
        }
    }
    Iroha_Term bank = iroha_reference(b, IrohaState(symbols[0]), 1);
    uint32_t   row  = iroha_reference(b, IrohaState(symbols[1]), 1).value;
    if (!bank.reg || !bank.extent || !row) {
        iroha_fail(b, IROHA_PARTIAL);
        return;
    }
    uint32_t zero   = iroha_integer(b, 0);
    uint32_t first  = a[1].index;
    uint32_t length = a[1].length;
    if (!first) {
        first = zero;
    }
    uint32_t partial = iroha_pair(b, IROHA_OP_LT, length, row);
    uint32_t count   = iroha_pair(b, IROHA_OP_DIV, length, row);
    count = iroha_build_op(b, IROHA_OP_MERGE, iroha_integer(b, 1), count, partial);
    uint32_t width = iroha_build_op(b, IROHA_OP_MERGE, length, row, partial);
    uint32_t guard = iroha_path(b, f);
    uint32_t full  = 0;
    for (uint32_t i = 0; i < bank.extent && b->status == IROHA_OK; ++i) {
        uint32_t pos    = iroha_pair(b, IROHA_OP_SUB, iroha_integer(b, i), a->value);
        uint32_t inside = iroha_pair(b, IROHA_OP_ULT, pos, count);
        uint32_t active = iroha_pair(b, IROHA_OP_AND, guard, inside);
        if (active == b->no) {
            continue;
        }
        uint32_t size = iroha_build_op(b, IROHA_OP_MERGE, width, zero, active);
        uint32_t low  = iroha_pair(b, IROHA_OP_MUL, pos, row);
        low = iroha_pair(b, IROHA_OP_ADD, first, low);
        uint32_t reg  = iroha_bank_row(bank.reg, i);
        uint32_t bits = iroha_view(reg).bits;
        if (!bits || bits % 64) {
            iroha_fail(b, IROHA_PARTIAL);
            return;
        }
        Iroha_Slot *s = iroha_global(b, IrohaPhysical(reg), 64, bits / 64);
        if (!s) {
            return;
        }
        if (!full) {
            full = iroha_literal(b, UINT64_MAX, 64);
        }
        if (!s->mask) {
            s->mask = iroha_literal(b, 0, 64);
        }
        Iroha_Expression window = {
            .op = IROHA_EXPR_WINDOW, .width = 64, .x = a[1].value, .y = low, .z = size,
        };
        s->value = iroha_update(b, s->value, zero, 0, iroha_intern(b, window), s);
        window.x = full;
        s->mask  = iroha_update(b, s->mask, zero, 0, iroha_intern(b, window), s);
        s->owned = 0;
    }
}

typedef struct Iroha_Loop {
    Iroha_Slot        *index;
    Iroha_Cursor       pc;
    uint32_t           exits;
    uint32_t           limit;
    uint32_t           current;
    uint32_t           first;
    uint32_t           last;
    uint32_t           guard;
    uint32_t           active;
    uint32_t           body;
    Iroha_Region_Frame region;
    Iroha_Scatter      scatter;
} Iroha_Loop;

static uint32_t iroha_join_guards(Iroha_Builder *b, uint32_t guard, uint32_t pending) {
    for (;;) {
        Iroha_Expression left = iroha_get(b, guard);
        if (left.op != IROHA_OP_AND) {
            break;
        }
        Iroha_Expression tail  = iroha_get(b, pending);
        Iroha_Expression right = tail;
        if (tail.op == IROHA_OP_OR) {
            right = iroha_get(b, tail.x);
        }
        if (right.op != IROHA_OP_AND || left.x != right.x) {
            break;
        }
        Iroha_Expression a = iroha_get(b, left.y);
        Iroha_Expression c = iroha_get(b, right.y);
        if (!(a.op == IROHA_OP_NOT && a.x == right.y) &&
            !(c.op == IROHA_OP_NOT && c.x == left.y)) {
            break;
        }
        guard = left.x;
        if (tail.op != IROHA_OP_OR) {
            return guard;
        }
        pending = tail.y;
    }
    return iroha_pair(b, IROHA_OP_OR, guard, pending);
}

static uint32_t iroha_join(Iroha_Builder *b, Iroha_Frame *f, uint32_t pc, uint32_t guard) {
    for (unsigned i = f->pending; i; --i) {
        Iroha_Path path = f->paths[i - 1];
        if (path.target == pc) {
            f->paths[i - 1] = f->paths[--f->pending];
            return iroha_join_guards(b, guard, path.guard);
        }
    }
    return guard;
}

static void iroha_split(Iroha_Builder *b, Iroha_Frame *f, Iroha_Node n, const Iroha_Term *a) {
    uint32_t skip = f->guard;
    if (n.op == IROHA_OP_JUMP) {
        f->guard = b->no;
    } else {
        uint32_t cond = iroha_resize(b, iroha_reduce_or(b, a->value), 1);
        f->guard      = iroha_pair(b, IROHA_OP_AND, skip, cond);
        if (n.op == IROHA_OP_MASK) {
            return;
        }
        skip = iroha_pair(b, IROHA_OP_AND, skip, iroha_pair(b, IROHA_OP_NOT, cond, 0));
    }
    if (skip == b->no) {
        return;
    }
    skip = iroha_join(b, f, (uint32_t)n.a, skip);
    if (f->pending == IROHA_PATH_MAX) {
        iroha_fail(b, IROHA_LIMIT);
        return;
    }
    f->paths[f->pending++] = (Iroha_Path){(uint32_t)n.a, skip};
}

static uint32_t iroha_load_enabled(Iroha_Builder *b, uint32_t mask, uint32_t index,
                                   uint32_t from, uint32_t to) {
    if (to && from <= 1) {
        return iroha_nonzero(b, iroha_slice(b, mask, 0, to));
    }
    uint32_t enabled = iroha_slice(b, mask, index, 1);
    for (uint32_t i = index + from; i < to && enabled != b->yes; i += from) {
        enabled = iroha_pair(b, IROHA_OP_OR, enabled, iroha_slice(b, mask, i, 1));
    }
    return enabled;
}

static uint32_t iroha_read_memory(Iroha_Builder *b, Iroha_Term *t, uint32_t guard) {
    if (!t->operand || t->space || t->width > 64) {
        return iroha_record(b, *t, IROHA_LOAD, t->value, guard);
    }

    const Iroha_Operand_View *view = b->views[t->operand - 1];
    uint32_t pack = b->shapes[t->operand - 1].pack;
    uint32_t mask = 0;
    if ((b->facts & IROHA_FAULT_SUPPRESSION) && b->views[0] && b->views[0]->mask) {
        mask = iroha_reg_ref(b, b->views[0]->mask, 0, 0, 1).value;
    }
    if (!mask && !pack) {
        return iroha_record(b, *t, IROHA_LOAD, t->value, guard);
    }

    Iroha_Term unit = *t;
    uint32_t stride = t->width;
    if (pack) {
        stride *= pack;
        if (t->lanes >= pack) {
            unit.width = stride;
            unit.lanes /= pack;
        }
    }
    uint32_t result;
    if (!mask) {
        uint32_t source = iroha_cut(b, t->value, 0, unit.width, unit.lanes);
        result = iroha_record(b, unit, IROHA_LOAD, source, guard);
    } else {
        uint32_t from = 0;
        uint32_t to   = 0;
        if (view) {
            from = view->broadcast_from;
            to   = view->broadcast;
            if (view->static_broadcast) {
                to = view->static_broadcast;
            }
        }
        uint32_t count = unit.lanes;
        result = iroha_span(b, count);
        unit.lanes = 1;
        for (uint32_t i = 0; i < count && b->status == IROHA_OK; ++i) {
            unit.offset = t->offset + i * unit.width;
            uint32_t enabled = iroha_load_enabled(b, mask, unit.offset / stride, from, to);
            uint32_t active  = iroha_pair(b, IROHA_OP_AND, guard, enabled);
            uint32_t value;
            if (active == b->no) {
                value = iroha_literal(b, 0, unit.width);
            } else {
                uint32_t source;
                if (unit.width == t->width) {
                    source = iroha_part(b, t->value, i);
                } else {
                    source = iroha_cut(b, t->value, i * unit.width, unit.width, 1);
                }
                value = iroha_record(b, unit, IROHA_LOAD, source, active);
            }
            iroha_put(b, &result, i, value);
        }
    }
    if (unit.width != t->width) {
        result = iroha_cut(b, result, 0, t->width, t->lanes);
    }
    return result;
}

static void iroha_consume(Iroha_Builder *b, Iroha_Frame *f, Iroha_Term *t) {
    uint32_t whole = t->lanes;
    t->lanes = iroha_loaded_lanes(b, t);
    iroha_materialize(b, t);
    if (!t->value && t->slot && !t->slot->global && t->width && t->lanes) {
        uint32_t width = t->width;
        uint32_t lanes = t->lanes;
        iroha_storage(&width, &lanes);
        t->value = iroha_unknown(b, width, IROHA_OP_LOCAL);
        if (lanes > 1) {
            t->value = iroha_copy_lanes(b, t->value, lanes);
        }
    }
    if (t->slot && t->slot->lanes > 1) {
        t->slot->owned = 0;
    }

    if (t->space || ((t->flags & IROHA_MEMORY_OP) && (t->flags & IROHA_READ_OP))) {
        t->value = iroha_read_memory(b, t, iroha_path(b, f));
    }
    if (t->lanes < whole) {
        t->value = iroha_broadcast(b, t->value, t->width, whole, t->lanes);
        t->lanes = whole;
    }
}

static uint32_t iroha_extent(Iroha_Builder *b, uint32_t id, uint32_t max) {
    Iroha_Value size = iroha_constant(b, id);
    if (!size.width || size.bits > max) {
        return iroha_fail(b, IROHA_PARTIAL);
    }
    return (uint32_t)size.bits;
}

static uint32_t iroha_local_capacity(Iroha_Builder *b, uint32_t length);

static void iroha_declare(Iroha_Builder *b, Iroha_Frame *f, Iroha_Node n, const Iroha_Term *a,
                          Iroha_Term *args, uint32_t routine) {
    if (n.a >= f->count) {
        iroha_fail(b, IROHA_PARTIAL);
        return;
    }

    Iroha_Slot *s = f->locals + n.a;
    if (n.a < f->arity && (n.b & IROHA_INPUT)) {
        if (iroha_shape_argument(routine, (uint32_t)n.a)) {
            s->value = 0;
        } else {
            iroha_consume(b, f, args + n.a);
            s->value = args[n.a].value;
        }
    }
    uint32_t width = IROHA_UNSIZED;
    uint32_t lanes = s->lanes;
    int local = n.a >= f->arity && !(n.b & (IROHA_ARRAY | IROHA_INTEGER));
    Iroha_Value size = {0};
    if (local) {
        size = iroha_constant(b, a->value);
    }
    if (local && (!size.width || size.bits > 65536)) {
        width = iroha_local_capacity(b, a->value);
        s->length = a->value;
        if (!width) {
            return;
        }
    } else if (!(n.b & IROHA_INTEGER)) {
        width = iroha_extent(b, a->value, 65536);
        if (!width) {
            width = s->width;
        }
    }
    if (n.b & IROHA_ARRAY) {
        lanes = iroha_extent(b, a[n.arity - 1].value, IROHA_MAX_LANES);
        if (!lanes) {
            iroha_fail(b, IROHA_PARTIAL);
            return;
        }
    } else if (!lanes) {
        lanes = 1;
    }

    s->width = width;
    s->lanes = lanes;
    iroha_slot_storage(s);
    if (s->lanes > IROHA_MAX_LANES) {
        iroha_fail(b, IROHA_LIMIT);
        return;
    }

    if (s->value && width && !(n.b & IROHA_INTEGER)) {
        if (s->unused) {
            s->value = iroha_top_value(b, s->value, width);
        }
        s->value = iroha_broadcast(b, s->value, s->width, s->lanes, s->chunks);
    }
}

static Iroha_Term iroha_space(Iroha_Builder *b, Iroha_Node n, const Iroha_Term *a) {
    Iroha_Term t    = {.space = iroha_binding((uint32_t)n.a)};
    uint32_t   bits = iroha_space_widths(IROHA_RANK(space_widths, n.a));
    if (bits && n.arity == 1) {
        t.address = a[0].value;
    } else if (bits && n.arity == 2) {
        uint32_t lo = iroha_resize(b, a[0].value, 32);
        uint32_t hi = iroha_resize(b, a[1].value, 32);
        t.address   = iroha_pair_value(b, lo, hi, 32);
    } else if (!bits && (n.arity == 2 || n.arity == 3)) {
        bits = iroha_extent(b, a[n.arity - 1].value, 8192) * 8;
        t.address = a[n.arity - 2].value;
        if (n.arity == 3) {
            t.segment = a[0].value;
        }
    }

    if (!bits || !t.address) {
        iroha_fail(b, IROHA_PARTIAL);
    }

    t.width = bits;
    t.lanes = 1;
    return t;
}

static uint32_t iroha_cat_chunk(Iroha_Builder *b, const Iroha_Term *a, uint32_t lane,
                                uint32_t width, unsigned *end, uint32_t *offset) {
    uint32_t value = 0;
    for (uint32_t i = 0; i < width;) {
        const Iroha_Term *arg = a + *end - 1;
        uint32_t take = arg->width - *offset;
        if (take > width - i) {
            take = width - i;
        }

        uint32_t part;
        if (take == arg->width) {
            part = iroha_part(b, arg->value, lane);
        } else {
            uint32_t low = *offset;
            if (arg->lanes > 1) {
                low += lane * arg->width;
            }
            part = iroha_cut(b, arg->value, low, take, 1);
        }
        if (!i) {
            value = iroha_resize(b, part, width);
        } else {
            value = iroha_insert(b, value, part, i);
        }

        i += take;
        *offset += take;
        if (*offset == arg->width) {
            --*end;
            *offset = 0;
        }
    }
    return value;
}

static Iroha_Term iroha_cat(Iroha_Builder *b, const Iroha_Term *args, unsigned count) {
    uint32_t width = 0;
    uint32_t lanes = 1;
    for (unsigned i = 0; i < count; ++i) {
        uint32_t bits = args[i].width;
        uint32_t n    = args[i].lanes;
        if (bits == IROHA_UNSIZED || !iroha_in_range(bits, 1, 65536 - width) ||
            (n > 1 && lanes > 1 && n != lanes)) {
            iroha_fail(b, IROHA_PARTIAL);
            return (Iroha_Term){0};
        }

        width += bits;
        if (n > lanes) {
            lanes = n;
        }
    }

    uint32_t stride = width;
    uint32_t total  = lanes;
    uint32_t chunks = iroha_storage(&stride, &total);
    if (width == 65) {
        stride = 64;
    }
    uint32_t out = iroha_span(b, total);
    for (uint32_t i = 0; i < lanes && b->status == IROHA_OK; ++i) {
        unsigned end    = count;
        uint32_t offset = 0;
        for (uint32_t j = 0; j < chunks; ++j) {
            uint32_t size = stride;
            if (size > width - j * stride) {
                size = width - j * stride;
            }
            uint32_t part = iroha_resize(b, iroha_cat_chunk(b, args, i, size, &end, &offset), stride);
            if (width == 65) {
                uint32_t high = iroha_cat_chunk(b, args, i, 1, &end, &offset);
                part = iroha_wide(b, part, high);
            }
            iroha_put(b, &out, i * chunks + j, part);
        }
    }
    return (Iroha_Term){.value = out, .width = width, .lanes = lanes};
}

static Iroha_Slot iroha_slot(const Iroha_Term *t) {
    return (Iroha_Slot){.value = t->value, .width = t->width, .lanes = t->lanes};
}

static Iroha_Term iroha_literal_bits(Iroha_Builder *b, uint32_t width, const uint64_t *bits) {
    uint32_t count      = IROHA_WORDS(width);
    uint32_t components = iroha_span(b, count);
    for (uint32_t i = 0; i < count && b->status == IROHA_OK; ++i) {
        iroha_put(b, &components, i, iroha_literal(b, bits[i], 64));
    }
    return iroha_flat(iroha_cut(b, components, 0, width, 1), width);
}

static Iroha_Term iroha_table(Iroha_Builder *b, Iroha_Routine_Info info, Iroha_Cursor pc,
                              Iroha_Node decl, const Iroha_Term *a, uint64_t *bits) {
    Iroha_Routine r     = info.routine;
    Iroha_Value   size  = iroha_constant(b, a[decl.arity - 1].value);
    uint32_t      width = IROHA_UNSIZED;
    if (!(decl.b & IROHA_INTEGER)) {
        Iroha_Value w = iroha_constant(b, a->value);
        if (!w.width || !w.bits || w.bits > 64 * IROHA_LITERAL_COMPONENTS) {
            return (Iroha_Term){0};
        }
        width = (uint32_t)w.bits;
    }
    if (!size.width || !size.bits || size.bits > IROHA_MAX_LANES ||
        r.node_count - pc.index != size.bits + 3) {
        return (Iroha_Term){0};
    }

    uint32_t lanes      = (uint32_t)size.bits;
    uint32_t components = 1;
    if (width != IROHA_UNSIZED) {
        components = IROHA_WORDS(width);
    }
    uint32_t group = 1;
    while (width * group <= 32 && !(lanes & group)) {
        group *= 2;
    }
    Iroha_Term t = {.width = width, .lanes = lanes, .group = (uint16_t)group};
    for (uint32_t at = b->tables; at; at = (uint32_t)b->words[at]) {
        if (b->words[at] >> 32 == info.id) {
            t.value  = (uint32_t)b->words[at + 1];
            return t;
        }
    }

    Iroha_Node local = iroha_operation(r, &pc, bits);
    if (local.op != IROHA_OP_LOCAL || local.a != decl.a) {
        return (Iroha_Term){0};
    }
    Iroha_Cursor data = pc;
    for (uint32_t i = 0; i < lanes; ++i) {
        Iroha_Node n = iroha_operation(r, &pc, bits);
        if (n.op != IROHA_OP_LITERAL && n.op != IROHA_OP_ZERO && n.op != IROHA_OP_ONE) {
            return (Iroha_Term){0};
        }
    }
    Iroha_Node list = iroha_operation(r, &pc, bits);
    if ((list.op != IROHA_OP_ARRAY && list.op != IROHA_OP_SET) || list.arity != lanes ||
        iroha_operation(r, &pc, bits).op != IROHA_OP_STORE) {
        return (Iroha_Term){0};
    }

    t.value = iroha_span(b, components * (lanes / group));
    uint32_t storage = width;
    if (group > 1 || components > 1) {
        storage = 64;
    }
    uint64_t word = 0;
    for (uint32_t i = 0; i < lanes && b->status == IROHA_OK; ++i) {
        Iroha_Node n = iroha_operation(r, &data, bits);
        uint64_t low = n.a;
        if (n.op == IROHA_OP_ONE) {
            low = 1;
        }
        word |= (low & iroha_low_mask(width)) << (width * (i % group));
        if ((i + 1) % group) {
            continue;
        }
        uint32_t at = i / group * components;
        iroha_put(b, &t.value, at, iroha_literal(b, word, storage));
        word = 0;
        for (uint32_t j = 1; j < components; ++j) {
            uint64_t high = 0;
            if (64 * j < n.b) {
                high = bits[j];
            }
            iroha_put(b, &t.value, at + j, iroha_literal(b, high, 64));
        }
    }
    uint32_t at = iroha_reserve(b, 2);
    if (at) {
        b->words[at]     = ((uint64_t)info.id << 32) | b->tables;
        b->words[at + 1] = t.value;
        b->tables        = at;
    }
    return t;
}

static uint32_t iroha_table_row(Iroha_Builder *b, Iroha_Term t, uint32_t index) {
    uint32_t shift = iroha_first_bit(t.group);
    t.lanes /= t.group;
    if (t.group > 1 || iroha_wide_width(t.width)) {
        t.width = (t.width + 63) / 64 * 64;
    }
    Iroha_Expression e = iroha_get(b, index);
    if (e.op == IROHA_OP_UINT) {
        index = e.x;
    }
    if (shift) {
        index = iroha_pair(b, IROHA_OP_SHR, index, iroha_integer(b, shift));
    }
    return iroha_index_lane(b, t, index).value;
}

static Iroha_Term iroha_table_cell(Iroha_Builder *b, Iroha_Term t, uint32_t index) {
    if (!index || index >> IROHA_LANE_SHIFT) {
        iroha_fail(b, IROHA_PARTIAL);
        return (Iroha_Term){0};
    }
    uint32_t value = iroha_table_row(b, t, index);
    if (t.group > 1) {
        uint32_t low   = iroha_resize(b, index, 6);
        uint32_t i     = iroha_pair(b, IROHA_OP_AND, low, iroha_integer(b, t.group - 1));
        uint32_t shift = iroha_pair(b, IROHA_OP_MUL, i, iroha_integer(b, t.width));
        value = iroha_pair(b, IROHA_OP_SHR, value, shift);
    }
    if (t.width != IROHA_UNSIZED) {
        value = iroha_cut(b, value, 0, t.width, 1);
    }
    return iroha_flat(value, t.width);
}

static void iroha_unpack_table(Iroha_Builder *b, Iroha_Term *t) {
    uint32_t width = t->width;
    uint32_t lanes = t->lanes;
    uint32_t parts = iroha_storage(&width, &lanes);
    if (t->group > 1 || (parts > 1 && width != 64) || width == 65) {
        uint32_t value = iroha_span(b, lanes);
        for (uint32_t i = 0; i < t->lanes && b->status == IROHA_OK; ++i) {
            Iroha_Term item = iroha_table_cell(b, *t, iroha_integer(b, i));
            if (parts > 1) {
                item.value = iroha_cut(b, item.value, 0, width, parts);
            }
            for (uint32_t j = 0; j < parts; ++j) {
                iroha_put(b, &value, i * parts + j, iroha_part(b, item.value, j));
            }
        }
        t->value = value;
    }
    t->group  = 0;
    t->offset = 0;
}

static const Iroha_Term *iroha_actual(const Iroha_Frame *f, const Iroha_Term *t) {
    while (t->slot && !t->slot->global) {
        uint32_t index = (uint32_t)(t->slot - f->locals);
        if (index >= f->arity) {
            break;
        }
        t = f->args + index;
        f = f->parent;
    }
    return t;
}

static const Iroha_Operand_View *iroha_term_view(const Iroha_Builder *b, const Iroha_Term *term) {
    if (!iroha_in_range(term->operand, 1, b->operands)) {
        return NULL;
    }
    return b->views[term->operand - 1];
}

static unsigned iroha_member_width(const Iroha_Builder *b, unsigned index, unsigned key) {
    if (index >= b->operands || !key) {
        return 0;
    }
    unsigned flags = b->shapes[index].flags;
    if (key == IROHA_KEY_NUMBER && (flags & IROHA_REGISTER_OP)) {
        return 16;
    }
    if (!(flags & IROHA_MEMORY_OP)) {
        return 0;
    }
    if (key == IROHA_KEY_SEGMENT) {
        return 16;
    }
    if (key == IROHA_KEY_SCALE) {
        return 8;
    }
    if (key == IROHA_KEY_DISP) {
        return 64;
    }
    if (key == IROHA_KEY_BASE || key == IROHA_KEY_INDEX) {
        if (b->query->address_width) {
            return b->query->address_width;
        }
        return 64;
    }
    return 0;
}

static Iroha_Term iroha_member_input(Iroha_Builder *b, unsigned index, unsigned key, unsigned width) {
    unsigned operand = b->step * IROHA_MAX_OPERANDS + index;
    uint32_t value   = iroha_input_lane(b, IrohaMember(operand, key), width, 0);
    if (key != IROHA_KEY_BASE && key != IROHA_KEY_INDEX) {
        value = iroha_pair(b, IROHA_OP_UINT, value, 0);
    }
    return iroha_term(b, value);
}

static inline void iroha_push(Iroha_Builder *b, Iroha_Term term) {
    if (b->top >= IROHA_STACK_MAX) {
        iroha_fail(b, IROHA_LIMIT);
        return;
    }
    b->stack[b->top++] = term;
}

static inline Iroha_Term iroha_local(Iroha_Builder *b, Iroha_Frame *f, uint32_t key) {
    if (key >= f->count) {
        iroha_fail(b, IROHA_PARTIAL);
        return (Iroha_Term){0};
    }

    Iroha_Term local = iroha_ref(f->locals + key);
    if (f->guard != b->yes && iroha_count_lanes(local.value) == 1) {
        Iroha_Expression e = iroha_get(b, local.value);
        if (e.op == IROHA_OP_MERGE && e.z == f->guard) {
            local.value = e.x;
        }
    }
    return local;
}

static Iroha_Term iroha_leaf(Iroha_Builder *b, Iroha_Frame *f, Iroha_Node n, Iroha_Term *a) {
    unsigned scalar = iroha_rules[n.op].scalar;
    if (scalar) {
        if (scalar == IROHA_SCALAR_RESIZE && a->lanes == 1 && !iroha_constant(b, a[1].value).width) {
            uint32_t width = iroha_local_capacity(b, a[1].value);
            if (width) {
                Iroha_Term result = iroha_flat_cast(b, n.op, *a, width);
                result.length = a[1].value;
                return result;
            }
        }
        Iroha_Term result = iroha_pure_op(b, n.op, a, n.arity);
        if (n.op == IROHA_OP_INV) {
            result.length = a->length;
        }
        return result;
    }
    uint32_t key = (uint32_t)n.a;
    switch (n.op) {
    case IROHA_OP_FIELD:
        return iroha_location(b, IrohaField(b->step, key));
    case IROHA_OP_STATE:
        if (key == IROHA_KEY_SRC || key == IROHA_KEY_DST || key == IROHA_KEY_ENCODINGS) {
            return (Iroha_Term){.operand = UINT32_MAX, .offset = key};
        }
        return iroha_reference(b, IrohaState(key), 1);
    case IROHA_OP_SRC0:
    case IROHA_OP_SRC1:
        return iroha_location(b, IrohaSource(n.op == IROHA_OP_SRC1));
    case IROHA_OP_DST0:
        return iroha_location(b, IrohaDestination(0));
    case IROHA_OP_ADDRESS:
        return iroha_space(b, n, a);
    case IROHA_OP_INDEX: {
        const Iroha_Term *index = a + 1;
        if (a->group) {
            return iroha_table_cell(b, *a, index->value);
        }
        if (a->name && !a->reg && !a->width && a->extent) {
            return iroha_system_ref(b, *a, index->value);
        }
        if (a->operand == UINT32_MAX) {
            Iroha_Value i = iroha_constant(b, index->value);
            if (!i.width || i.bits > UINT32_MAX) {
                break;
            }
            if (a->offset == IROHA_KEY_ENCODINGS) {
                Iroha_Instruction inst  = {.form = (uint16_t)b->form};
                uint32_t          match = IrohaEncoding(&inst, (unsigned)i.bits).match;
                return (Iroha_Term){.value = iroha_integer(b, match), .name = IROHA_KEY_ENCODINGS};
            }
            if (a->offset == IROHA_KEY_SRC) {
                return iroha_location(b, IrohaSource((uint32_t)i.bits));
            }
            return iroha_location(b, IrohaDestination((uint32_t)i.bits));
        }
        if (a->reg && !a->slot && a->extent) {
            if (index->reg && !index->slot && !index->bank_index &&
                iroha_view(a->reg).file == iroha_view(index->reg).file) {
                return iroha_index_lane(b, *a, iroha_integer(b, iroha_reg_number(index->reg)));
            }
        }
        const Iroha_Operand_View *view = iroha_term_view(b, a);
        if ((view && (view->flags & IROHA_OPERAND_VSIB)) ||
            (!view && iroha_address_lanes(b, a->operand - 1) > 1)) {
            Iroha_Term addresses = iroha_term(b, iroha_address_value(b, *a));
            return iroha_index_lane(b, addresses, index->value);
        }
        unsigned vector_read = IROHA_VECTOR_OP | IROHA_READ_OP;
        if (view && a->reg && a->slot && !a->offset && (a->flags & vector_read) == vector_read) {
            const Iroha_Shape *shape = b->shapes + a->operand - 1;
            if (!shape->bits && !shape->stride && view->lanes == a->lanes && view->width == a->width) {
                Iroha_Value i = iroha_constant(b, index->value);
                if (i.width && i.bits >= a->lanes && i.bits < iroha_view(a->reg).bits / a->width) {
                    uint32_t offset = (uint32_t)i.bits * a->width;
                    return iroha_flat(iroha_cut(b, a->slot->entry, offset, a->width, 1), a->width);
                }
            }
        }
        return iroha_index_lane(b, *a, index->value);
    }
    case IROHA_OP_MEMBER:
        if (key == IROHA_KEY_MATCH && a->name == IROHA_KEY_ENCODINGS) {
            return iroha_term(b, a->value);
        }
        if (iroha_is_memory(*a)) {
            const Iroha_Operand_View *view = iroha_term_view(b, a);
            if (view && key == IROHA_KEY_SEGMENT) {
                Iroha_Term segment = iroha_term(b, iroha_integer(b, view->segment_reg));
                if (view->segment_reg < IROHA_REG_COUNT) {
                    segment.reg = view->segment_reg;
                }
                return segment;
            }
            if (view && key == IROHA_KEY_DISP) {
                return iroha_term(b, iroha_integer(b, view->value));
            }
            if (view && key == IROHA_KEY_SCALE) {
                return iroha_term(b, iroha_integer(b, view->scale));
            }
            if (view && key == IROHA_KEY_BASE && view->base) {
                return iroha_reg_ref(b, view->base, 0, 0, 0);
            }
            if (view && key == IROHA_KEY_INDEX && view->index) {
                return iroha_reg_ref(b, view->index, 0, 0, 0);
            }
            if (key == IROHA_KEY_ADDRESS) {
                return iroha_term(b, iroha_address_value(b, *a));
            }
            unsigned width = iroha_member_width(b, a->operand - 1, key);
            if (width && !view) {
                return iroha_member_input(b, a->operand - 1, key, width);
            }
            unsigned absent = key == IROHA_KEY_BASE || key == IROHA_KEY_INDEX;
            if (absent && view && (view->address || view->base || view->index)) {
                return iroha_term(b, iroha_literal(b, 0, width));
            }
        }
        if (key == IROHA_KEY_NUMBER || key == IROHA_KEY_REGISTER) {
            const Iroha_Term *ref = iroha_actual(f, a);
            if (ref->bank_index) {
                if (key == IROHA_KEY_NUMBER) {
                    return iroha_term(b, iroha_pair(b, IROHA_OP_UINT, ref->bank_index, 0));
                }
                Iroha_Term row = {.reg = ref->reg, .bank_index = ref->bank_index,
                                  .bank_count = ref->bank_count};
                iroha_chunks(iroha_view(row.reg).bits, &row.width, &row.lanes);
                return row;
            }
            if (ref->reg) {
                if (key == IROHA_KEY_NUMBER) {
                    return iroha_term(b, iroha_integer(b, iroha_reg_number(ref->reg)));
                }
                return iroha_reg_ref(b, ref->reg, 0, 0, 0);
            }
            if (ref->slot && (ref->flags & IROHA_REGISTER_OP)) {
                if (key == IROHA_KEY_REGISTER) {
                    if (ref->flags & IROHA_BOX_UPPER) {
                        return iroha_ref(ref->slot);
                    }
                    return *ref;
                }
                unsigned index = ref->operand - 1;
                unsigned width = iroha_member_width(b, index, key);
                if (width) {
                    unsigned fixed = b->shapes[index].reg;
                    if (fixed) {
                        return iroha_term(b, iroha_integer(b, iroha_reg_number(fixed)));
                    }
                    return iroha_member_input(b, index, key, width);
                }
            }
        }
        return iroha_property(b, n, a);
    case IROHA_OP_NAMED:
        a->name = (uint16_t)key;
        return *a;
    case IROHA_OP_UNDEFINED:
        return iroha_term(b, iroha_unknown(b, IROHA_UNSIZED, 0));
    case IROHA_OP_LANES:
        return iroha_term(b, iroha_integer(b, a[0].lanes));
    case IROHA_OP_FLAT:
        return iroha_recast(b, a[0], a[0].width * a[0].lanes);
    case IROHA_OP_SPLIT:
        return iroha_recast(b, *a, iroha_extent(b, a[1].value, 65536));
    case IROHA_OP_ARRAY:
    case IROHA_OP_SET: {
        if (n.arity > 1 && iroha_top_bits(a->width, a->lanes)) {
            for (uint32_t i = 0; i < n.arity; ++i) {
                a[i].value = iroha_cut(b, a[i].value, 0, 1, a->width);
            }
        }
        uint32_t chunks = iroha_count_lanes(a->value);
        uint32_t list   = iroha_span(b, chunks * n.arity);
        for (uint32_t i = 0; i < n.arity && b->status == IROHA_OK; ++i) {
            if (iroha_count_lanes(a[i].value) != chunks) {
                iroha_fail(b, IROHA_PARTIAL);
                break;
            }
            for (uint32_t j = 0; j < chunks; ++j) {
                iroha_put(b, &list, i * chunks + j, iroha_part(b, a[i].value, j));
            }
        }
        return (Iroha_Term){.value = list, .width = a->width, .lanes = a->lanes * n.arity};
    }
    case IROHA_OP_IN: {
        uint32_t found = b->no;
        for (uint32_t i = 0; i < a[1].lanes; ++i) {
            uint32_t item = iroha_part(b, a[1].value, i);
            uint32_t eq   = iroha_map(b, IROHA_OP_EQ, a[0].value, item, 0);
            found         = iroha_map(b, IROHA_OP_OR, found, eq, 0);
        }
        return iroha_term(b, found);
    }
    case IROHA_OP_INTRINSIC: {
        if (key == IROHA_KEY_POPPAR) {
            return iroha_term(b, iroha_map(b, IROHA_EXPR_PARITY, a[0].value, 0, 0));
        }
        if (key == IROHA_KEY_CAT) {
            return iroha_cat(b, a, n.arity);
        }
        if (key == IROHA_KEY_FAULTS) {
            if (!iroha_is_memory(*a)) {
                break;
            }
            uint32_t guard = iroha_path(b, f);
            return iroha_term(b, iroha_access_effect(b, *a, IROHA_TOUCH_READ, 0, guard, 1));
        }
        Iroha_Term math = iroha_math(b, n, a);
        if (math.value) {
            return math;
        }
        return iroha_property(b, n, a);
    }
    }
    iroha_fail(b, IROHA_PARTIAL);
    return (Iroha_Term){0};
}

typedef struct Iroha_Bounds {
    int64_t low;
    int64_t high;
} Iroha_Bounds;

static int iroha_guard_bound(Iroha_Builder *b, uint32_t guard, int truth, uint32_t id,
                             unsigned depth, Iroha_Bounds *out) {
    if (!depth) {
        return 0;
    }
    Iroha_Expression e = iroha_get(b, guard);
    if (e.op == IROHA_OP_NOT) {
        return iroha_guard_bound(b, e.x, !truth, id, depth - 1, out);
    }
    if ((truth && e.op == IROHA_OP_AND) || (!truth && e.op == IROHA_OP_OR)) {
        return iroha_guard_bound(b, e.y, truth, id, depth - 1, out) ||
               iroha_guard_bound(b, e.x, truth, id, depth - 1, out);
    }
    if (e.x != id || e.op < IROHA_OP_ULT || e.op > IROHA_OP_UGE || truth != (e.op <= IROHA_OP_ULE)) {
        return 0;
    }
    unsigned    strict = e.op == IROHA_OP_ULT || e.op == IROHA_OP_UGE;
    Iroha_Value limit  = iroha_constant(b, e.y);
    if (!limit.width || limit.bits - strict > UINT32_MAX) {
        return 0;
    }
    *out = (Iroha_Bounds){0, (int64_t)(limit.bits - strict)};
    return 1;
}

static uint32_t iroha_reassembled(Iroha_Builder *b, Iroha_Expression e) {
    uint32_t source = 0;
    uint32_t width  = e.width;
    while (e.op == IROHA_EXPR_INSERT) {
        Iroha_Expression part = iroha_get(b, e.y);
        if (part.op != IROHA_OP_SLICE || part.z != e.z || (source && source != part.x)) {
            return 0;
        }
        Iroha_Value low = iroha_constant(b, e.z);
        if (!low.width || low.bits >= width || part.width != width - low.bits) {
            return 0;
        }
        source = part.x;
        width  = (uint32_t)low.bits;
        e      = iroha_get(b, e.x);
    }
    if (e.op != IROHA_OP_BITS || e.width != iroha_width(b, source)) {
        return 0;
    }
    Iroha_Expression part = iroha_get(b, e.x);
    if (part.op == IROHA_OP_SLICE && part.x == source && part.width == width) {
        Iroha_Value low = iroha_constant(b, part.z);
        if (low.width && !low.bits) {
            return source;
        }
    }
    return 0;
}

static int iroha_bounds(Iroha_Builder *b, uint32_t path, uint32_t id, unsigned depth,
                        Iroha_Bounds *out) {
    if (!depth || !id || iroha_count_lanes(id) != 1) {
        return 0;
    }
    Iroha_Expression e = iroha_get(b, id);
    if (e.op == IROHA_OP_LITERAL) {
        if (e.bits > INT64_MAX) {
            return 0;
        }
        out->low = out->high = (int64_t)e.bits;
        return 1;
    }
    if (e.op == IROHA_EXPR_POPCNT || e.op == IROHA_EXPR_LEADZ || e.op == IROHA_EXPR_TRAILZ) {
        out->low  = 0;
        out->high = e.width;
        return 1;
    }
    if (e.width && e.width <= 32) {
        out->low  = 0;
        out->high = (uint32_t)iroha_low_mask(e.width);
        if (e.op == IROHA_OP_SLICE && path > e.x) {
            Iroha_Value low = iroha_constant(b, e.z);
            Iroha_Bounds base;
            if (low.width && low.bits < 64 &&
                iroha_guard_bound(b, path, 1, e.x, IROHA_DEPTH_MAX, &base) &&
                (base.high >> low.bits) < out->high) {
                out->high = base.high >> low.bits;
            }
        }
        return 1;
    }
    if (e.width != IROHA_UNSIZED && e.width != 64) {
        return 0;
    }
    if (e.width == 64 && path > id && iroha_guard_bound(b, path, 1, id, IROHA_DEPTH_MAX, out)) {
        return 1;
    }
    if (e.op == IROHA_EXPR_INSERT) {
        return iroha_bounds(b, path, iroha_reassembled(b, e), depth - 1, out);
    }
    if (e.op == IROHA_OP_UINT || e.op == IROHA_OP_BITS || e.op == IROHA_OP_ZEXT) {
        return iroha_bounds(b, path, e.x, depth - 1, out);
    }
    Iroha_Bounds x;
    Iroha_Bounds y;
    if (e.op == IROHA_OP_MERGE) {
        Iroha_Expression prior = iroha_get(b, e.y);
        if (prior.op == IROHA_EXPR_UNKNOWN && prior.kind == IROHA_OP_LOCAL) {
            return iroha_bounds(b, path, e.x, depth - 1, out);
        }
        unsigned minimum = iroha_minimum(b, e);
        int      have_x  = iroha_bounds(b, path, e.x, depth - 1, &x);
        int      have_y  = iroha_bounds(b, path, e.y, depth - 1, &y);
        if (minimum == IROHA_SCALAR_COMPARE) {
            if (!have_x || x.low < 0) {
                if (!have_y || y.low < 0) {
                    return 0;
                }
                x = y;
            }
            if (!have_y || y.low < 0) {
                y = x;
            }
            x.low = 0;
        } else if (!have_x || !have_y) {
            return 0;
        }
        if (x.low > y.low) {
            x.low = y.low;
        }
        if ((minimum && x.high > y.high) || (!minimum && x.high < y.high)) {
            x.high = y.high;
        }
        *out = x;
        return 1;
    }
    if (e.width != IROHA_UNSIZED && e.op != IROHA_OP_ADD && e.op != IROHA_OP_MOD) {
        return 0;
    }
    if (!iroha_bounds(b, path, e.y, depth - 1, &y) || y.high > UINT32_MAX) {
        return 0;
    }
    if (e.op == IROHA_OP_MOD && y.low > 0) {
        *out = (Iroha_Bounds){0, y.high - 1};
        return 1;
    }
    if (!iroha_bounds(b, path, e.x, depth - 1, &x) || x.high > UINT32_MAX) {
        return 0;
    }
    switch (e.op) {
    case IROHA_OP_ADD:
        if (x.high + y.high > UINT32_MAX || x.low + y.low < INT32_MIN) {
            return 0;
        }
        *out = (Iroha_Bounds){x.low + y.low, x.high + y.high};
        return 1;
    case IROHA_OP_SUB:
        if (x.low - y.high < INT32_MIN || x.high - y.low > UINT32_MAX) {
            return 0;
        }
        *out = (Iroha_Bounds){x.low - y.high, x.high - y.low};
        return 1;
    case IROHA_OP_MUL:
        if (x.low < 0 || y.low < 0 || (uint64_t)x.high * (uint64_t)y.high > UINT32_MAX) {
            return 0;
        }
        *out = (Iroha_Bounds){x.low * y.low, x.high * y.high};
        return 1;
    case IROHA_OP_DIV:
        if (x.low < 0 || y.low <= 0) {
            return 0;
        }
        *out = (Iroha_Bounds){x.low / y.high, x.high / y.low};
        return 1;
    case IROHA_OP_SHL:
        if (x.low < 0 || y.low < 0 || y.high >= 32 || (x.high << y.high) > UINT32_MAX) {
            return 0;
        }
        *out = (Iroha_Bounds){x.low << y.low, x.high << y.high};
        return 1;
    case IROHA_OP_SHR:
        if (x.low < 0 || y.low < 0 || y.high >= 32) {
            return 0;
        }
        *out = (Iroha_Bounds){x.low >> y.high, x.high >> y.low};
        return 1;
    default:
        return 0;
    }
}

static int iroha_natural(Iroha_Builder *b, uint32_t id, unsigned depth) {
    Iroha_Expression e = iroha_get(b, id);
    Iroha_Bounds     bounds;
    if (e.op == IROHA_OP_UINT) {
        return 1;
    }
    if (iroha_bounds(b, 0, id, IROHA_DEPTH_MAX, &bounds)) {
        return bounds.low >= 0;
    }
    switch (e.op) {
    case IROHA_OP_ADD:
    case IROHA_OP_MUL:
    case IROHA_OP_DIV:
    case IROHA_OP_MOD:
    case IROHA_OP_SHL:
    case IROHA_OP_SHR:
    case IROHA_OP_MERGE:
        return depth && iroha_natural(b, e.x, depth - 1) && iroha_natural(b, e.y, depth - 1);
    default:
        return 0;
    }
}

static int iroha_negative(Iroha_Builder *b, uint32_t value) {
    uint32_t lanes = iroha_count_lanes(value);
    for (uint32_t i = 0; i < lanes; ++i) {
        if (!iroha_natural(b, iroha_part(b, value, i), IROHA_DEPTH_MAX)) {
            return 1;
        }
    }
    return 0;
}

static uint32_t iroha_slice_capacity(Iroha_Builder *b, uint32_t length, uint32_t bits) {
    uint32_t capacity = iroha_vector_capacity(b, length);
    if (capacity && capacity <= bits) {
        return capacity;
    }
    Iroha_Bounds bounds;
    if (!iroha_bounds(b, 0, length, IROHA_DEPTH_MAX, &bounds) || bounds.low <= 0 ||
        bounds.high > bits || (bounds.high & 63) || (iroha_slice_positions(b, length) & 63)) {
        return 0;
    }
    return (uint32_t)bounds.high;
}

static uint32_t iroha_local_capacity(Iroha_Builder *b, uint32_t length) {
    Iroha_Bounds bounds;
    if (iroha_bounds(b, 0, length, IROHA_DEPTH_MAX, &bounds) && bounds.low > 0 &&
        bounds.high <= 64) {
        return (uint32_t)bounds.high;
    }
    return iroha_slice_capacity(b, length, 65536);
}

static void iroha_local_slice(Iroha_Builder *b, Iroha_Term *local) {
    if (local->length || local->index || local->offset ||
        local->width != local->slot->width * local->slot->lanes) {
        return;
    }
    local->length = local->slot->length;
    if (local->width > 64) {
        local->index  = iroha_integer(b, 0);
        local->extent = local->width - 63;
        local->stride = 1;
    }
}

static Iroha_Term iroha_read_slice(Iroha_Builder *b, Iroha_Term src) {
    if (src.slot) {
        src.slot->owned = 0;
    }
    if (src.width <= 64) {
        uint32_t full  = iroha_literal(b, UINT64_MAX, src.width);
        uint32_t count = iroha_pair(b, IROHA_OP_SUB, iroha_integer(b, src.width), src.length);
        uint32_t mask  = iroha_pair(b, IROHA_OP_SHR, full, count);
        return iroha_flat(iroha_pair(b, IROHA_OP_AND, src.value, mask), src.width);
    }
    uint32_t out  = iroha_span(b, src.width / 64);
    uint32_t zero = iroha_literal(b, 0, 64);
    Iroha_Value low = iroha_constant(b, src.index);
    for (uint32_t i = 0; i < src.width && b->status == IROHA_OK; i += 64) {
        uint32_t word;
        if (!src.index) {
            word = iroha_part(b, src.value, i / 64);
        } else if (low.width && low.bits < src.extent - i) {
            word = iroha_cut(b, src.value, (uint32_t)low.bits + i, 64, 1);
        } else {
            word = iroha_index_read(b, src.value, src.index, src.extent - i, 1, i, 64, 1, 0);
        }
        if (!i && iroha_vector_capacity(b, src.length)) {
            uint32_t narrow = iroha_pair(b, IROHA_OP_EQ, src.length, iroha_integer(b, 32));
            uint32_t low32  = iroha_pair(b, IROHA_OP_AND, word, iroha_literal(b, UINT32_MAX, 64));
            word = iroha_build_op(b, IROHA_OP_MERGE, low32, word, narrow);
        }
        uint32_t active = iroha_pair(b, IROHA_OP_ULT, iroha_integer(b, i), src.length);
        iroha_put(b, &out, i / 64, iroha_build_op(b, IROHA_OP_MERGE, word, zero, active));
    }
    return iroha_flat(out, src.width);
}

static int iroha_assign_rows(Iroha_Builder *b, Iroha_Term dst, uint32_t value, Iroha_Frame *f) {
    uint64_t row = iroha_slice_factor(b, dst.index, dst.length);
    if (row >= (dst.extent + 63) / dst.width) {
        return 0;
    }
    Iroha_Expression e = iroha_get(b, dst.length);
    while (e.op == IROHA_OP_MERGE && iroha_constant(b, e.x).width) {
        e = iroha_get(b, e.y);
    }
    if (e.op != IROHA_OP_LITERAL) {
        return 0;
    }
    uint32_t guard  = f->guard;
    uint32_t length = dst.length;
    dst.index = dst.length = 0;
    for (uint32_t id = length; id && b->status == IROHA_OK; id = e.y) {
        e = iroha_get(b, id);
        uint32_t size = id;
        if (e.op == IROHA_OP_MERGE) {
            size = e.x;
        }
        uint32_t match = iroha_pair(b, IROHA_OP_EQ, length, size);
        f->guard = iroha_pair(b, IROHA_OP_AND, guard, match);
        Iroha_Term part = dst;
        part.width = (uint32_t)iroha_constant(b, size).bits;
        part.offset += (uint32_t)row * part.width;
        iroha_assign(b, part, value, 0, f);
    }
    f->guard = guard;
    return 1;
}

static void iroha_assign_slice(Iroha_Builder *b, Iroha_Term dst, uint32_t value, Iroha_Frame *f) {
    if (iroha_assign_rows(b, dst, value, f)) {
        return;
    }
    Iroha_Value low = iroha_constant(b, dst.index);
    if (low.width && low.bits <= dst.extent + 63 - dst.width) {
        dst.offset += (uint32_t)low.bits;
        dst.index  = 0;
        dst.extent = 0;
    } else if (!(iroha_slice_positions(b, dst.index) & 63)) {
        dst.index  = iroha_pair(b, IROHA_OP_SHR, dst.index, iroha_integer(b, 6));
        dst.stride = 64;
        dst.extent = (dst.extent - 1) / 64 + 1;
    }
    uint32_t guard  = f->guard;
    uint32_t width  = dst.width;
    uint32_t length = dst.length;
    uint32_t split  = iroha_vector_capacity(b, length);
    dst.length = 0;
    for (uint32_t i = 0; i < width && b->status == IROHA_OK; i += dst.width) {
        dst.width = 64;
        uint32_t part = iroha_part(b, value, i / 64);
        if (split && i < 64) {
            dst.width = 32;
            part = iroha_cut(b, part, i, dst.width, 1);
        }
        uint32_t active = iroha_pair(b, IROHA_OP_ULT, iroha_integer(b, i), length);
        f->guard = iroha_pair(b, IROHA_OP_AND, guard, active);
        iroha_assign(b, dst, part, 0, f);
        dst.offset += dst.width;
        if (dst.index) {
            dst.extent -= dst.width / dst.stride;
        }
    }
    f->guard = guard;
}

static int iroha_large_loop(Iroha_Builder *b, uint32_t last, uint32_t body) {
    if (iroha_constant(b, last).width) {
        return 0;
    }
    Iroha_Bounds range;
    return !iroha_bounds(b, 0, last, IROHA_DEPTH_MAX, &range) || range.high >= UINT16_MAX / body;
}

static void iroha_iteration(Iroha_Builder *b, Iroha_Frame *f, Iroha_Loop *loop) {
    uint32_t i         = iroha_integer(b, loop->current);
    loop->index->value = i;
    if (loop->first || loop->last) {
        uint32_t active = b->yes;
        if (loop->first) {
            active = iroha_pair(b, IROHA_OP_ULE, loop->first, i);
        }
        if (loop->last) {
            uint32_t inside = iroha_pair(b, IROHA_OP_SLE, i, loop->last);
            active          = iroha_pair(b, IROHA_OP_AND, active, inside);
        }
        loop->guard  = f->guard;
        loop->active = active;
        f->guard     = iroha_pair(b, IROHA_OP_AND, f->guard, active);
        loop->body   = f->guard;
    }
}

static void iroha_begin_loop(Iroha_Builder *b, Iroha_Frame *f, Iroha_Loop *loop,
                             unsigned op, const Iroha_Term *a) {
    Iroha_Bounds first;
    Iroha_Bounds last;
    Iroha_Value  end = iroha_constant(b, a[2].value);
    if (b->completion == b->no || (end.width && end.bits == UINT64_MAX)) {
        f->guard = b->no;
        return;
    }
    uint32_t path = iroha_pair(b, IROHA_OP_AND, b->completion, iroha_path(b, f));
    if (!a->slot || !iroha_bounds(b, path, a[1].value, IROHA_DEPTH_MAX, &first) ||
        !iroha_bounds(b, path, a[2].value, IROHA_DEPTH_MAX, &last) || last.high > UINT32_MAX) {
        iroha_fail(b, IROHA_PARTIAL);
        return;
    }
    if (first.low < 0) {
        first.low = 0;
    }
    if (first.low > last.high) {
        f->guard = b->no;
        return;
    }
    if (op == IROHA_OP_LOOP) {
        loop->exits = b->no;
    }
    if (!iroha_constant(b, a[1].value).width) {
        loop->first = iroha_pair(b, IROHA_OP_UINT, a[1].value, 0);
    }
    if (!end.width) {
        loop->last = iroha_pair(b, IROHA_OP_UINT, a[2].value, 0);
    }
    loop->index   = a->slot;
    loop->current = (uint32_t)first.low;
    loop->limit   = (uint32_t)last.high;
    iroha_iteration(b, f, loop);
}

static int iroha_memory_slice(Iroha_Builder *b, Iroha_Term *a) {
    if (!a->operand || a->space || !(a->flags & IROHA_MEMORY_OP) || !(a->flags & IROHA_WRITE_OP)) {
        return 0;
    }
    uint32_t bits = a->width * a->lanes;
    if ((a->flags & IROHA_READ_OP) && bits <= 512) {
        return 0;
    }
    Iroha_Value high = iroha_constant(b, a[1].value);
    Iroha_Value low  = iroha_constant(b, a[2].value);
    if (!high.width || !low.width || (low.bits & 7) || (high.bits & 7) != 7) {
        return 0;
    }
    if (a->lanes > 1 && (a->flags & IROHA_VECTOR_OP)) {
        return 0;
    }
    a->width = bits;
    a->lanes = 1;
    return 1;
}

static inline int iroha_lazy_slice(Iroha_Builder *b, unsigned op, Iroha_Term *a) {
    if (a[1].lanes != 1 || (op == IROHA_OP_SLICE && a[2].lanes != 1)) {
        return 0;
    }
    if (op == IROHA_OP_SLICE && iroha_memory_slice(b, a)) {
        return 1;
    }
    if (a->bank_index || iroha_updated(b, a->value)) {
        return 1;
    }
    if (op == IROHA_OP_BIT || a->operand || a->space || !a->slot) {
        return 0;
    }
    return a->slot->owned && a->slot->global && iroha_slice_length(b, a[1].value, a[2].value);
}

static int iroha_written_whole(Iroha_Builder *b, const Iroha_Slot *s) {
    if (s->width > 64) {
        return s->mask == b->yes;
    }
    for (uint32_t i = 0; i < s->lanes; ++i) {
        Iroha_Value lane = iroha_constant(b, iroha_part(b, s->mask, i));
        if (lane.width != s->width || lane.bits != iroha_low_mask(s->width)) {
            return 0;
        }
    }
    return 1;
}

static Iroha_Term iroha_run(Iroha_Builder *b, Iroha_Routine_Info info, Iroha_Frame *parent,
                            Iroha_Term *args, uint32_t depth, int outline) {
    Iroha_Routine r    = info.routine;
    Iroha_Term    none = {0};
    uint32_t      kind = r.kind & ~IROHA_RESULT;
    Iroha_Cursor  pc   = {.at = r.offset};
    uint64_t components[IROHA_LITERAL_COMPONENTS];
    unsigned outputs = 0;
    int      event   = 0;
    if (info.status != IROHA_OK) {
        iroha_fail(b, IROHA_PARTIAL);
        return none;
    }
    if (kind == IROHA_KIND_SERVICE && r.node_count) {
        Iroha_Cursor header = pc;
        if (iroha_operation(r, &header, components).op == IROHA_OP_EVENT) {
            pc    = header;
            event = 1;
        }
    }

    uint32_t base  = b->top;
    uint32_t start = b->allocated;
    if (depth >= IROHA_DEPTH_MAX || r.slots > IROHA_LOCAL_MAX - start || r.arity > r.slots) {
        iroha_fail(b, IROHA_LIMIT);
        return none;
    }

    Iroha_Frame f;
    f.pending = 0;
    f.trapped = b->no;
    f.parent  = parent;
    f.args    = args;
    f.arity   = r.arity;
    if (outline) {
        f.parent = parent->parent;
        f.args   = parent->args;
        f.arity  = parent->arity;
        f.locals = parent->locals;
        f.count  = parent->count;
        f.outer  = parent->outer;
        f.guard  = parent->guard;
    } else {
        f.outer = b->yes;
        f.guard = b->yes;
        if (parent) {
            f.outer = iroha_path(b, parent);
        }

        f.locals = b->locals + start;
        f.count  = r.slots;
        b->allocated += r.slots;
        memset(f.locals + r.arity, 0, sizeof(*f.locals) * (r.slots - r.arity));
        for (uint32_t i = 0; i < r.arity; ++i) {
            f.locals[i] = iroha_slot(args + i);
        }
    }

    Iroha_Loop   loops[IROHA_DEPTH_MAX];
    Iroha_Loop  *loop = loops;
    for (uint32_t step = pc.index; step < r.node_count && b->status == IROHA_OK; ++step) {
        if (!++b->steps) {
            iroha_fail(b, IROHA_LIMIT);
            break;
        }

        f.guard = iroha_join(b, &f, step, f.guard);
        if (f.guard == b->no && !f.pending && loop == loops) {
            break;
        }
        Iroha_Node n = iroha_operation(r, &pc, components);
        if (n.op == IROHA_OP_NEXT || n.op == IROHA_OP_VECTOREND) {
            if (loop == loops) {
                iroha_fail(b, IROHA_PARTIAL);
                break;
            }
            --loop;
            if (loop->region.completion) {
                iroha_end_region(b, &f, &loop->region);
                if (loop->scatter.output && iroha_scatter_next(b, &f, &loop->scatter)) {
                    pc   = loop->pc;
                    step = pc.index - 1;
                    iroha_scatter_begin(b, &f, &loop->scatter, r, pc, &loop->region, components);
                    ++loop;
                }
                continue;
            }
            if (n.op == IROHA_OP_VECTOREND) {
                f.guard = loop->exits;
            } else if (loop->body && f.guard == loop->body) {
                f.guard = loop->guard;
            } else if (loop->active) {
                uint32_t skip = iroha_pair(b, IROHA_OP_NOT, loop->active, 0);
                skip          = iroha_pair(b, IROHA_OP_AND, loop->guard, skip);
                f.guard       = iroha_pair(b, IROHA_OP_OR, f.guard, skip);
            }
            if (f.guard != b->no && loop->current < loop->limit) {
                ++loop->current;
                iroha_iteration(b, &f, loop);
                pc = loop->pc;
                step = pc.index - 1;
                ++loop;
            } else if (loop->exits != b->no) {
                f.guard = iroha_pair(b, IROHA_OP_OR, f.guard, loop->exits);
            }
            continue;
        }
        if (n.op == IROHA_OP_LOOP || n.op == IROHA_OP_IOTA) {
            if (loop == loops + IROHA_DEPTH_MAX) {
                iroha_fail(b, IROHA_LIMIT);
                break;
            }
            *loop++ = (Iroha_Loop){.pc = pc, .exits = f.guard};
        }
        if (f.guard == b->no) {
            continue;
        }
        if (!n.length || n.arity > b->top - base) {
            iroha_fail(b, IROHA_PARTIAL);
            break;
        }

        switch (n.op) {
        case IROHA_OP_LOCAL:
            iroha_push(b, iroha_local(b, &f, (uint32_t)n.a));
            continue;
        case IROHA_OP_ZERO:
        case IROHA_OP_ONE:
        case IROHA_OP_ANYWIDTH:
            iroha_push(b, iroha_term(b, iroha_integer(b, n.op == IROHA_OP_ONE)));
            continue;
        case IROHA_OP_LITERAL:
            if (n.flags & IROHA_NODE_WIDE) {
                iroha_push(b, iroha_literal_bits(b, n.b, components));
            } else {
                iroha_push(b, iroha_term(b, iroha_integer(b, n.a)));
            }
            continue;
        }

        uint32_t    at     = b->top - n.arity;
        Iroha_Term *a      = b->stack + at;
        unsigned    inputs = n.arity;
        int reference = n.op == IROHA_OP_INTRINSIC &&
                        (n.a == IROHA_KEY_FORMAT || n.a == IROHA_KEY_FAULTS);
        if (n.op == IROHA_OP_CALL || reference) {
            inputs = 0;
        } else if (n.op == IROHA_OP_EFFECT) {
            inputs -= iroha_effect_results(IROHA_RANK(effect_results, n.a));
        }
        int slicing = n.op == IROHA_OP_SLICE || n.op == IROHA_OP_BIT;
        for (unsigned i = 0; i < n.arity; ++i) {
            if (a[i].slot && a[i].slot->length) {
                if (!a[i].slot->width) {
                    if (!a[i].slot->entry) {
                        iroha_fail(b, IROHA_PARTIAL);
                        break;
                    }
                    if (!a[i].length) {
                        a[i].length = a[i].slot->length;
                    }
                    if (n.op == IROHA_OP_SLICE || n.op == IROHA_OP_CALL ||
                        n.op == IROHA_OP_WIDTH || (!i && n.op == IROHA_OP_STORE)) {
                        continue;
                    }
                    iroha_fail(b, IROHA_PARTIAL);
                    break;
                }
                if (!slicing) {
                    iroha_local_slice(b, a + i);
                }
            }
            if (a[i].length) {
                if (n.op == IROHA_OP_WIDTH || (n.op == IROHA_OP_STORE && !i)) {
                    continue;
                }
                if (n.op == IROHA_OP_INV && a[i].width <= 64) {
                    continue;
                }
                int store = n.op == IROHA_OP_STORE && a->length == a[i].length;
                if (store && !a[i].index) {
                    continue;
                }
                if (store || (!i && n.op == IROHA_OP_ZEXT)) {
                    a[i] = iroha_read_slice(b, a[i]);
                    continue;
                }
                iroha_fail(b, IROHA_PARTIAL);
                break;
            }
            if (i || n.op != IROHA_OP_INDEX) {
                if (a[i].group) {
                    iroha_unpack_table(b, a + i);
                } else if (a[i].name && !a[i].width && a[i].extent) {
                    a[i] = iroha_location(b, IrohaState(a[i].name));
                }
            }
            if (i >= inputs || (!i && IROHA_TEST(iroha_reference_inputs, n.op))) {
                continue;
            }
            if (!i && slicing && iroha_lazy_slice(b, n.op, a)) {
                continue;
            }
            iroha_consume(b, &f, a + i);
            a[i].space = a[i].operand = a[i].flags = 0;
        }

        if (n.op == IROHA_OP_ZEXT && at >= base + 2 && iroha_wide_width(a[-2].width) &&
            iroha_pack_word(b, &f, r, &pc, a, components)) {
            b->top = at - 2;
            step   = pc.index - 1;
            continue;
        }
        if (n.op == IROHA_OP_SHR && iroha_wide_width(a->width) &&
            iroha_shift_trunc(b, r, &pc, a, components)) {
            b->top = at + 1;
            step   = pc.index - 1;
            continue;
        }

        Iroha_Term out = {0};
        switch (n.op) {
        case IROHA_OP_DECLARE:
            if (kind == IROHA_KIND_PARAMETER && (n.b & IROHA_ARRAY) && !n.a) {
                out = iroha_table(b, info, pc, n, a, components);
                if (out.group) {
                    b->allocated = start;
                    b->top       = base;
                    return out;
                }
            }
            iroha_declare(b, &f, n, a, args, info.id);
            if (kind == IROHA_KIND_SERVICE && (n.b & IROHA_OUTPUT)) {
                outputs |= 1u << n.a;
            }
            break;
        case IROHA_OP_STORE:
            if (!a->width && a->length) {
                iroha_deposit(b, &f, a);
            } else if (a->length && a->width > 64) {
                iroha_assign_slice(b, *a, a[1].value, &f);
            } else if (a->slot && !a->slot->global && !a->slot->lanes) {
                *a->slot = iroha_slot(a + 1);
                iroha_slot_storage(a->slot);
                if (a->slot->unused) {
                    a->slot->value = iroha_top_value(b, a->slot->value, a[1].width);
                }
            } else {
                iroha_assign(b, *a, a[1].value, 0, &f);
            }
            break;
        case IROHA_OP_LOOP:
        case IROHA_OP_IOTA: {
            uint32_t outer = 0;
            if (loop > loops + 1) {
                outer = loop[-2].limit;
            }
            if (at == base && n.op == IROHA_OP_LOOP &&
                iroha_scatter_shape(b, &f, &loop[-1].scatter, r, pc, (uint32_t)n.a, a, components)) {
                iroha_scatter_begin(b, &f, &loop[-1].scatter, r, pc, &loop[-1].region, components);
                break;
            }
            if (at == base &&
                iroha_begin_region(b, &f, &loop[-1].region, r, pc, (uint32_t)n.a, a, components, outer)) {
                break;
            }
            iroha_begin_loop(b, &f, loop - 1, n.op, a);
            if (!parent && n.op == IROHA_OP_LOOP && loop == loops + 1 && loop[-1].index &&
                iroha_digit_loop(b, &f, r, &pc, (uint32_t)n.a, loop[-1].limit, a, components)) {
                --loop;
                if (loop->active) {
                    f.guard = loop->guard;
                }
                step = pc.index - 1;
            }
            break;
        }
        case IROHA_OP_EXIT:
            if (loop == loops) {
                iroha_fail(b, IROHA_PARTIAL);
                break;
            }
            loop[-1].exits = iroha_pair(b, IROHA_OP_OR, loop[-1].exits, f.guard);
            f.guard = b->no;
            break;
        case IROHA_OP_RETURN:
            f.guard = b->no;
            break;
        case IROHA_OP_SCATTER:
            iroha_assign(b, iroha_index_lane(b, *a, a[1].value), a[2].value, 0, &f);
            break;
        case IROHA_OP_SCATTERBITS:
            iroha_assign(b, iroha_pure_op(b, IROHA_OP_BIT, a, 2), a[2].value, 0, &f);
            break;
        case IROHA_OP_REDUCE:
            iroha_assign(b, *a, iroha_map(b, (uint32_t)n.a, a->value, a[1].value, 0), 0, &f);
            break;
        case IROHA_OP_MASK:
        case IROHA_OP_BRANCH:
        case IROHA_OP_JUMP:
            iroha_split(b, &f, n, a);
            break;
        case IROHA_OP_READ:
        case IROHA_OP_WRITE:
            if (iroha_is_memory(*a)) {
                uint32_t action = IROHA_TOUCH_READ;
                if (n.op == IROHA_OP_WRITE) {
                    action = IROHA_TOUCH_WRITE;
                }
                iroha_record(b, *a, action, 0, iroha_path(b, &f));
            }
            break;
        case IROHA_OP_COMMIT:
            iroha_record(b, none, IROHA_COMMIT, 0, iroha_path(b, &f));
            break;
        case IROHA_OP_REPEAT:
        case IROHA_OP_EFFECT:
            iroha_effect(b, &f, n, a, inputs);
            break;
        case IROHA_OP_CONSTANT:
        case IROHA_OP_CALL:
        case IROHA_OP_OUTLINE:
            if (n.op == IROHA_OP_CALL && n.arity == 2 && !a[1].width && a[1].length) {
                iroha_buffer_transfer(b, &f, iroha_routine_by_id((uint32_t)n.a).routine, a, components);
                break;
            }
            out = iroha_run(b, iroha_routine_by_id((uint32_t)n.a), &f, a, depth + 1,
                            n.op == IROHA_OP_OUTLINE);
            break;
        case IROHA_OP_DECODE:
        case IROHA_OP_FORM:
        case IROHA_OP_CAUSE:
        case IROHA_OP_PROCESSOR:
        case IROHA_OP_READS:
        case IROHA_OP_WRITES:
            break;
        default:
            if (n.op == IROHA_OP_SLICE && !a->width && a->length) {
                out = iroha_buffer_slice(b, a);
                break;
            }
            out = iroha_leaf(b, &f, n, a);
            break;
        }

        b->top = at;
        if (n.flags & IROHA_NODE_VALUE) {
            iroha_push(b, out);
        }
    }

    b->allocated = start;
    b->top       = base;
    if (outline) {
        parent->outer   = f.outer;
        parent->guard   = f.guard;
        parent->trapped = iroha_pair(b, IROHA_OP_OR, parent->trapped, f.trapped);
        return none;
    }
    if (b->status != IROHA_OK) {
        return none;
    }

    if (kind == IROHA_KIND_SERVICE) {
        iroha_service(b, parent, info, f.locals, args, outputs, event);
    } else if (parent) {
        if (f.trapped != b->no) {
            uint32_t stop   = iroha_pair(b, IROHA_OP_AND, parent->guard, f.trapped);
            parent->trapped = iroha_pair(b, IROHA_OP_OR, parent->trapped, stop);
            if (f.trapped == b->yes) {
                parent->guard = b->no;
                return none;
            }
            uint32_t pass = iroha_pair(b, IROHA_OP_NOT, stop, 0);
            parent->outer = iroha_pair(b, IROHA_OP_AND, parent->outer, pass);
        }
        for (uint32_t i = 0; i < f.arity; ++i) {
            Iroha_Slot *s = f.locals + i;
            if (s->mask) {
                uint32_t mask = s->mask;
                if (iroha_is_memory(args[i]) && iroha_written_whole(b, s)) {
                    mask = 0;
                }
                iroha_assign(b, args[i], s->value, mask, parent);
            }
        }
    }

    if (((r.kind & IROHA_RESULT) || kind == IROHA_KIND_PARAMETER) && r.arity < f.count) {
        Iroha_Slot *result = f.locals + r.arity;
        if (result->chunks > 1) {
            Iroha_Term t = iroha_ref(result);
            t.slot = NULL;
            return t;
        }
        Iroha_Term out = iroha_term(b, result->value);
        out.length = result->length;
        return out;
    }

    return none;
}

enum {
    IROHA_KEEP   = 1,
    IROHA_DEFINE = 2,
    IROHA_ROOT   = 4,
    IROHA_TRACED = 8,
    IROHA_ELIDED = 32,
};

static uint32_t iroha_remap(Iroha_Builder *b, uint32_t id) {
    return (uint16_t)*iroha_link(b, id);
}

static void iroha_mark(Iroha_Builder *b, uint32_t id, uint32_t flags) {
    if (!id || id > b->used) {
        iroha_fail(b, IROHA_PARTIAL);
    } else {
        *iroha_link(b, id) |= flags;
    }
}

static uint32_t iroha_defined(Iroha_Builder *b, uint32_t id) {
    uint32_t predicate = (uint16_t)(*iroha_link(b, id) >> 16);
    if (!predicate) {
        predicate = b->yes;
    }
    return predicate;
}

static int iroha_operands_valid(const Iroha_Expression *e) {
    uint32_t op = e->op;
    if (op < IROHA_COUNT(iroha_rules) && iroha_rules[op].scalar) {
        unsigned n = iroha_rules[op].inputs;
        return e->x && (e->y != 0) == (n >= 2) && (e->z != 0) == (n >= 3);
    }
    switch (op) {
    case IROHA_EXPR_MODULUS:
        return e->x && e->y;
    case IROHA_EXPR_CELL:
        return !e->y && !e->z && e->width == 64 && !!e->x == !!e->kind;
    case IROHA_EXPR_DEPOSIT:
    case IROHA_EXPR_FINISH:
    case IROHA_EXPR_WINDOW:
    case IROHA_EXPR_ITERATION:
    case IROHA_EXPR_END:
    case IROHA_EXPR_ACCUMULATOR:
    case IROHA_EXPR_INSERT:
    case IROHA_EXPR_LOAD:
    case IROHA_EXPR_DIVSTEP:
    case IROHA_EXPR_REMSTEP:
        return e->x && e->y && e->z;
    case IROHA_EXPR_PRODUCT:
    case IROHA_EXPR_UREM:
    case IROHA_EXPR_POWMOD:
    case IROHA_EXPR_MONTGOMERY:
        return e->x && e->y && !e->z && e->kind <= IROHA_DIGITS / 2 && e->bits < e->kind;
    case IROHA_EXPR_BUFFER:
    case IROHA_EXPR_PARAMETER:
    case IROHA_EXPR_EXIT:
    case IROHA_EXPR_ROL:
    case IROHA_EXPR_ROR:
    case IROHA_EXPR_SAR:
    case IROHA_EXPR_SDIV:
    case IROHA_EXPR_SREM:
        return e->x && e->y && !e->z;
    case IROHA_EXPR_DEFINED:
    case IROHA_EXPR_PARITY:
    case IROHA_EXPR_POPCNT:
    case IROHA_EXPR_LEADZ:
    case IROHA_EXPR_TRAILZ:
        return e->x && !e->y && !e->z;
    case IROHA_EXPR_TABLE:
        return !e->x && !e->y && !e->z && e->kind && e->kind <= IROHA_MAX_LANES;
    case IROHA_EXPR_UPDATE:
        return e->x && e->y && e->z && e->bits <= 64;
    case IROHA_EXPR_LOOKUP:
        return e->x && e->y && e->kind;
    case IROHA_EXPR_INPUT:
    case IROHA_EXPR_UNKNOWN:
    case IROHA_OP_LITERAL:
        return !e->x && !e->y && !e->z;
    case IROHA_EXPR_ARGUMENT:
    case IROHA_OP_CALL:
    case IROHA_EXPR_PROJECT:
        return e->y && !e->z;
    case IROHA_OP_INTRINSIC:
    case IROHA_OP_MEMBER:
    case IROHA_OP_EFFECT:
    case IROHA_OP_EVENT:
    case IROHA_OP_REPEAT:
        return !e->y && !e->z;
    default:
        return 0;
    }
}

static uint32_t iroha_trace(Iroha_Builder *b, Iroha_Function *fn, uint32_t last) {
    uint32_t first = 0;
    for (uint32_t i = last; i; --i) {
        uint32_t flags = iroha_remap(b, i);
        if (!flags || (flags & IROHA_TRACED)) {
            continue;
        }
        Iroha_Expression e = iroha_get(b, i);
        if (!iroha_value(0, e.width).width || e.x >= i || e.y >= i || e.z >= i ||
            !iroha_operands_valid(&e)) {
            return iroha_fail(b, IROHA_PARTIAL);
        }
        if (e.op == IROHA_EXPR_UNKNOWN && (flags & IROHA_DEFINE)) {
            first = i;
        }
        *iroha_link(b, i) |= IROHA_TRACED;
        uint32_t keep = IROHA_KEEP | (flags & IROHA_DEFINE);
        if (e.op == IROHA_EXPR_TABLE) {
            fn->rows += (e.kind + 3) / 4;
            for (uint32_t lane = 0; lane < e.kind; ++lane) {
                uint32_t value = iroha_part(b, (uint32_t)e.bits, lane);
                if (!value || value >= i) {
                    return iroha_fail(b, IROHA_PARTIAL);
                }
                *iroha_link(b, value) |= keep;
            }
        }
        if (e.x) {
            *iroha_link(b, e.x) |= keep;
        }
        if (e.y) {
            *iroha_link(b, e.y) |= keep;
        }
        if (e.z) {
            *iroha_link(b, e.z) |= keep;
        }
        ++fn->count;
        fn->inputs += e.op == IROHA_EXPR_INPUT;
    }
    return first;
}

static uint32_t iroha_definitions(Iroha_Builder *b, uint32_t first) {
    uint32_t last    = b->used;
    uint32_t pending = 0;
    for (uint32_t i = first; i <= last && b->status == IROHA_OK; ++i) {
        uint32_t flags = iroha_remap(b, i);
        if (!(flags & IROHA_DEFINE)) {
            continue;
        }
        Iroha_Expression e = iroha_get(b, i);
        int dependent = e.op == IROHA_EXPR_UNKNOWN || iroha_defined(b, e.x) != b->yes ||
                        iroha_defined(b, e.y) != b->yes || iroha_defined(b, e.z) != b->yes;
        if (e.op == IROHA_EXPR_TABLE) {
            for (uint32_t j = 0; j < e.kind && !dependent; ++j) {
                uint32_t element = iroha_part(b, (uint32_t)e.bits, j);
                dependent = iroha_defined(b, element) != b->yes;
            }
        }
        if (!dependent) {
            continue;
        }
        uint32_t predicate = b->no;
        if (flags & IROHA_ROOT) {
            if (e.op != IROHA_EXPR_UNKNOWN) {
                Iroha_Expression check = {
                    .op    = IROHA_EXPR_DEFINED,
                    .width = 1,
                    .x     = i,
                };
                predicate = iroha_intern(b, check);
            }
            iroha_mark(b, predicate, IROHA_KEEP);
            if (pending < predicate) {
                pending = predicate;
            }
        }
        *iroha_link(b, i) |= (uint64_t)predicate << 16;
    }
    return pending;
}

static size_t iroha_schedule(const Iroha_Function *fn) {
    return fn->rows + (size_t)fn->effects * IROHA_EFFECT_WORDS;
}

static size_t iroha_root_words(const Iroha_Function *fn) {
    return iroha_schedule(fn) + (fn->inputs + 3) / 4;
}

typedef struct Iroha_Root {
    uint32_t value;
    uint32_t written;
    uint32_t mask;
    uint32_t lanes;
} Iroha_Root;

static uint32_t iroha_order(Iroha_Builder *b, uint32_t id) {
    return (uint32_t)(*iroha_link(b, id) >> 32);
}

static int iroha_invariant(Iroha_Builder *b, Iroha_Expression e) {
    switch (e.op) {
    case IROHA_EXPR_INPUT:
        return e.kind != IROHA_LOCATION_FAULT && e.kind != IROHA_LOCATION_MEMORY;
    case IROHA_EXPR_DEPOSIT:
    case IROHA_EXPR_ITERATION:
    case IROHA_EXPR_LOAD:
    case IROHA_EXPR_PROJECT:
    case IROHA_OP_CALL:
    case IROHA_OP_EVENT:
    case IROHA_OP_EFFECT:
        return 0;
    case IROHA_EXPR_TABLE:
        for (uint32_t i = 0; i < e.kind; ++i) {
            if (!iroha_order(b, iroha_part(b, (uint32_t)e.bits, i))) {
                return 0;
            }
        }
        return 1;
    }
    return (!e.x || iroha_order(b, e.x)) && (!e.y || iroha_order(b, e.y)) &&
           (!e.z || iroha_order(b, e.z));
}

static void iroha_region_order(Iroha_Builder *b, Iroha_Function *fn) {
    uint32_t start = 0;
    uint32_t used  = 0;
    for (uint32_t i = 1; i <= b->used; ++i) {
        uint64_t *link = iroha_link(b, i);
        *link &= UINT32_MAX;
        if (!iroha_remap(b, i)) {
            continue;
        }
        Iroha_Expression e = iroha_get(b, i);
        if (e.op == IROHA_EXPR_ITERATION && !start) {
            start = i;
        }
        if (e.op == IROHA_EXPR_PARAMETER && !(*link & IROHA_CARRIED)) {
            *link |= IROHA_ELIDED | ((uint64_t)iroha_order(b, e.x) << 32);
            --fn->count;
        } else if (!start || iroha_invariant(b, e)) {
            *link |= (uint64_t)++used << 32;
        }
        if (e.op == IROHA_EXPR_END && e.x == start) {
            for (uint32_t j = start; j <= i; ++j) {
                uint32_t flags = iroha_remap(b, j);
                if (flags && !(flags & IROHA_ELIDED) && !iroha_order(b, j)) {
                    *iroha_link(b, j) |= (uint64_t)++used << 32;
                }
            }
            start = 0;
        }
    }
}

static uint32_t iroha_descriptors(const Iroha_Function *fn) {
    return fn->outputs + (fn->regions + 3) / 4;
}

static void iroha_retain(Iroha_Builder *b, Iroha_Function *fn, const Iroha_Location *keys,
                         Iroha_Buffer out) {
    Iroha_Root roots[IROHA_LOCATION_MAX];
    *iroha_link(b, 0) = 0;
    fn->regions       = b->regions;
    fn->effects       = b->effects;
    fn->rows          = iroha_descriptors(fn);
    for (uint32_t i = 0; i < fn->outputs; ++i) {
        Iroha_Term t = iroha_location(b, keys[i]);
        t.lanes      = iroha_loaded_lanes(b, &t);
        iroha_storage(&t.width, &t.lanes);
        if (b->status != IROHA_OK || !t.slot || !t.width || !t.lanes || t.width > 64) {
            iroha_fail(b, IROHA_PARTIAL);
            return;
        }
        iroha_materialize(b, &t);
        uint32_t mask = iroha_term_mask(b, t);
        if (!mask) {
            mask = iroha_literal(b, 0, t.width);
        }
        uint32_t written = mask;
        if (t.width != 1) {
            written = iroha_map(b, IROHA_OP_NE, mask, iroha_integer(b, 0), 0);
        }
        roots[i] = (Iroha_Root){t.value, written, mask, t.lanes};
        for (uint32_t j = 0; j < t.lanes; ++j) {
            uint32_t value = iroha_part(b, t.value, j);
            iroha_mark(b, value, IROHA_ROOT | IROHA_DEFINE);
            iroha_mark(b, iroha_part(b, written, j), IROHA_KEEP);
            iroha_mark(b, iroha_part(b, mask, j), IROHA_KEEP);
            if (b->status != IROHA_OK) {
                return;
            }
        }
        fn->rows += t.lanes;
    }

    iroha_mark(b, b->completion, IROHA_KEEP);
    if (fn->outputs) {
        iroha_mark(b, b->yes, IROHA_KEEP);
    }
    for (uint32_t at = b->last_effect; at; at = (uint32_t)b->words[at]) {
        Iroha_Memory_Effect e = iroha_pending(b, at);
        if (e.kind != IROHA_COMMIT && e.kind != IROHA_EVENT) {
            iroha_mark(b, e.address, IROHA_KEEP);
            iroha_mark(b, e.fault, IROHA_KEEP);
        }
        if (e.segment) {
            iroha_mark(b, e.segment, IROHA_KEEP);
        }
        iroha_mark(b, e.guard, IROHA_KEEP);
        if (!e.value && (e.kind == IROHA_LOAD || e.kind == IROHA_STORE || e.kind == IROHA_EVENT)) {
            iroha_fail(b, IROHA_PARTIAL);
            return;
        }
        if (e.value) {
            for (uint32_t j = 0; j < e.lanes; ++j) {
                iroha_mark(b, iroha_part(b, e.value, j), IROHA_KEEP);
            }
            if (e.lanes > 1) {
                fn->rows += (e.lanes + 3) / 4;
            }
        }
    }

    if (b->status != IROHA_OK) {
        return;
    }
    uint32_t unknown = iroha_trace(b, fn, b->used);
    if (unknown) {
        uint32_t pending = iroha_definitions(b, unknown);
        if (pending && b->status == IROHA_OK) {
            iroha_trace(b, fn, pending);
        }
    }
    if (b->status != IROHA_OK) {
        return;
    }
    if (fn->regions) {
        iroha_region_order(b, fn);
    }
    size_t offset    = iroha_root_words(fn);
    fn->result_words = offset + fn->count * IROHA_EXPR_WORDS;
    if (!out.words || out.capacity < fn->result_words) {
        iroha_fail(b, IROHA_NEED_RESULT);
        return;
    }

    uint32_t arrays = fn->rows;
    uint32_t used   = 0;
    uint32_t inputs = 0;
    uint32_t time   = 0;
    if (fn->regions) {
        memset(out.words + fn->outputs, 0, ((fn->regions + 3) / 4) * sizeof(*out.words));
    }
    for (uint32_t i = 1; i <= b->used; ++i) {
        if (!iroha_remap(b, i)) {
            *iroha_link(b, i) = (uint64_t)time << 32;
            continue;
        }
        Iroha_Expression e = iroha_get(b, i);
        e.x                = iroha_remap(b, e.x);
        e.y                = iroha_remap(b, e.y);
        e.z                = iroha_remap(b, e.z);
        if (fn->regions) {
            used = iroha_order(b, i);
            if (iroha_remap(b, i) & IROHA_ELIDED) {
                *iroha_link(b, i) = (*iroha_link(b, i) & UINT32_C(0xffff0000)) | e.x |
                                    ((uint64_t)time << 32);
                continue;
            }
            if (time < used) {
                time = used;
            }
            if (e.op == IROHA_EXPR_PARAMETER) {
                e.kind &= 1;
                e.bits = 0;
            } else if (e.op == IROHA_EXPR_END) {
                uint32_t index = (uint32_t)iroha_get(b, iroha_get(b, i).x).bits;
                out.words[fn->outputs + index / 4] |= (uint64_t)used << (16 * (index % 4));
            }
        } else {
            ++used;
            time = used;
        }
        if (e.op == IROHA_EXPR_TABLE) {
            arrays -= (e.kind + 3) / 4;
            for (uint32_t lane = 0; lane < e.kind; ++lane) {
                uint32_t value = iroha_part(b, (uint32_t)e.bits, lane);
                iroha_pack_id(out.words + arrays, lane, iroha_remap(b, value));
            }
            e.bits = arrays;
        }
        memcpy(out.words + offset + (used - 1) * IROHA_EXPR_WORDS, &e, sizeof(e));
        *iroha_link(b, i) = (*iroha_link(b, i) & UINT32_C(0xffff0000)) | used |
                            ((uint64_t)time << 32);
        if (e.op == IROHA_EXPR_INPUT) {
            iroha_pack_id(out.words + iroha_schedule(fn), inputs++, used);
        }
    }

    fn->completion = iroha_remap(b, b->completion);
    uint32_t next  = iroha_descriptors(fn);
    for (uint32_t i = 0; i < fn->outputs; ++i) {
        Iroha_Root r = roots[i];
        out.words[i] = next | ((uint64_t)r.lanes << 32);
        for (uint32_t j = 0; j < r.lanes; ++j) {
            uint32_t  value = iroha_part(b, r.value, j);
            uint64_t *row   = out.words + next++;
            iroha_pack_id(row, 0, iroha_remap(b, value));
            iroha_pack_id(row, 1, iroha_remap(b, iroha_part(b, r.written, j)));
            iroha_pack_id(row, 2, iroha_remap(b, iroha_part(b, r.mask, j)));
            iroha_pack_id(row, 3, iroha_remap(b, iroha_defined(b, value)));
        }
    }

    uint32_t index = fn->effects;
    for (uint32_t at = b->last_effect; at; at = (uint32_t)b->words[at]) {
        Iroha_Memory_Effect e = iroha_pending(b, at);
        e.last_expression = (uint16_t)iroha_order(b, e.last_expression);
        e.address         = (uint16_t)iroha_remap(b, e.address);
        e.segment         = (uint16_t)iroha_remap(b, e.segment);
        e.guard           = (uint16_t)iroha_remap(b, e.guard);
        e.fault           = (uint16_t)iroha_remap(b, e.fault);
        if (e.value && e.lanes > 1) {
            for (uint32_t j = 0; j < e.lanes; ++j) {
                iroha_pack_id(out.words + next, j, iroha_remap(b, iroha_part(b, e.value, j)));
            }
            e.value = next + 1;
            next += (e.lanes + 3) / 4;
        } else {
            e.value = iroha_remap(b, e.value);
        }
        memcpy(out.words + fn->rows + --index * IROHA_EFFECT_WORDS, &e, sizeof(e));
    }
    fn->words = out.words;
}

static int iroha_valid_key(Iroha_Location key) {
    if (key.lane >= IROHA_MAX_LANES) {
        if (key.kind == IROHA_LOCATION_STATE && key.index && key.index < IROHA_SYMBOL_COUNT) {
            for (unsigned arch = 0; arch < IROHA_ARCH_COUNT; ++arch) {
                const Iroha_System_File *file = iroha_system_file(arch, key.index);
                if (file && key.lane / 32 < file->pages) {
                    return 1;
                }
            }
        }
        return 0;
    }

    switch (key.kind) {
    case IROHA_LOCATION_MEMBER:
        return !key.lane && key.index % IROHA_SYMBOL_COUNT &&
               key.index / IROHA_SYMBOL_COUNT / IROHA_MAX_OPERANDS < IROHA_STEP_MAX;
    case IROHA_LOCATION_FIELD:
        return !key.lane && key.index % IROHA_SYMBOL_COUNT &&
               key.index / IROHA_SYMBOL_COUNT < IROHA_STEP_MAX;
    case IROHA_LOCATION_STATE:
        return key.index && key.index < IROHA_SYMBOL_COUNT;
    case IROHA_LOCATION_REGISTER:
        return key.index && key.index < IROHA_REG_COUNT;
    case IROHA_LOCATION_FAULT:
        return !key.lane;
    case IROHA_LOCATION_ADDRESS:
    case IROHA_LOCATION_SOURCE:
    case IROHA_LOCATION_DESTINATION:
    case IROHA_LOCATION_MEMORY:
        return 1;
    }

    return 0;
}

static int iroha_valid_inputs(const Iroha_Input *inputs, uint32_t count) {
    if ((count && !inputs) || count > UINT16_MAX) {
        return 0;
    }

    uint64_t seen = 0;
    for (uint32_t i = 0; i < count; ++i) {
        Iroha_Location key   = inputs[i].location;
        unsigned       width = inputs[i].value.width;
        if (!iroha_valid_key(key) || width - 1 >= 64) {
            return 0;
        }

        if (key.kind == IROHA_LOCATION_FAULT && width != 1) {
            return 0;
        }

        uint32_t index = key.index;
        if (key.kind == IROHA_LOCATION_REGISTER) {
            index = iroha_whole_register(index);
        }
        uint64_t bit = IROHA_BIT(key.kind + index + key.lane);
        if ((seen & bit) && iroha_bound(inputs, i, key).width) {
            return 0;
        }
        seen |= bit;
    }

    return 1;
}

static int iroha_overlap(Iroha_Buffer a, Iroha_Buffer b) {
    if (!a.words || !b.words || !a.capacity || !b.capacity) {
        return 0;
    }

    uintptr_t x = (uintptr_t)a.words;
    uintptr_t y = (uintptr_t)b.words;
    if (x < y) {
        return (y - x) / sizeof(uint64_t) < a.capacity;
    }

    return (x - y) / sizeof(uint64_t) < b.capacity;
}

static int iroha_bind_key(Iroha_Builder *b, Iroha_Location key) {
    switch (key.kind) {
    case IROHA_LOCATION_STATE:
        if (key.lane >= IROHA_MAX_LANES) {
            const Iroha_System_File *file = iroha_system_file(b->arch, key.index);
            return file && key.lane / 32 < file->pages;
        }
        return 1;
    case IROHA_LOCATION_SOURCE:
    case IROHA_LOCATION_DESTINATION:
        return iroha_operand_index(b, key.kind - IROHA_LOCATION_SOURCE, key.index) < b->operands;
    case IROHA_LOCATION_ADDRESS:
        return key.index < b->operands && (b->shapes[key.index].flags & IROHA_MEMORY_OP) &&
               key.lane < iroha_address_lanes(b, key.index);
    case IROHA_LOCATION_REGISTER:
        if (!b->physical) {
            b->physical = 1;
        }
        return iroha_view(key.index).arch == b->arch;
    default:
        return 1;
    }
}

static int iroha_bind_register(Iroha_Builder *b, uint32_t reg) {
    return !reg || (reg < IROHA_REG_COUNT && iroha_bind_key(b, IrohaPhysical(reg)));
}

static int iroha_bind_view(Iroha_Builder *b, const Iroha_Operand_View *v, const Iroha_Shape *s) {
    unsigned flags = s->flags;
    if (v->lanes > IROHA_MAX_LANES) {
        return 0;
    }
    if (v->width > 64) {
        if (!(flags & IROHA_VECTOR_OP) || (s->stride && s->stride != v->width)) {
            return 0;
        }
        if (!s->stride && (v->width > IROHA_MAX_LANES * 64 || (v->width & (v->width - 1)))) {
            return 0;
        }
        uint32_t width = v->width;
        uint32_t lanes = v->lanes;
        iroha_storage(&width, &lanes);
        if (lanes > IROHA_MAX_LANES || (s->bits && v->lanes && width * lanes != s->bits)) {
            return 0;
        }
    }
    if (v->reg && (!(flags & IROHA_REGISTER_OP) || !iroha_bind_register(b, v->reg))) {
        return 0;
    }
    if (v->reg && (flags & IROHA_PAIR_OP)) {
        uint32_t number = iroha_reg_number(v->reg);
        if ((number & 1) || v->reg + 1 >= IROHA_REG_COUNT ||
            iroha_view(v->reg).file != iroha_view(v->reg + 1).file ||
            iroha_reg_number(v->reg + 1) != number + 1) {
            return 0;
        }
    }
    if (v->immediate && (flags & (IROHA_REGISTER_OP | IROHA_MEMORY_OP))) {
        return 0;
    }
    if ((v->address || v->base || v->index) && !(flags & IROHA_MEMORY_OP)) {
        return 0;
    }
    return iroha_bind_register(b, v->base) && iroha_bind_register(b, v->index) &&
           iroha_bind_register(b, v->mask);
}

static int iroha_bind_query(Iroha_Builder *b, const Iroha_Location *keys, uint32_t count,
                            uint32_t length) {
    const Iroha_Query *q = b->query;
    if (count > IROHA_LOCATION_MAX || (count && !keys)) {
        return 0;
    }

    if (q->width > 64 || q->address_width > 64 || q->lanes > IROHA_MAX_LANES) {
        return 0;
    }

    unsigned stack = q->stack_width;
    if (stack && stack != 16 && stack != 32 && stack != 64) {
        return 0;
    }

    for (uint32_t i = 0; i < count; ++i) {
        Iroha_Location key = keys[i];
        if (key.kind < IROHA_LOCATION_DESTINATION || key.kind > IROHA_LOCATION_REGISTER) {
            return 0;
        }
        if (key.lane || !iroha_valid_key(key) || !iroha_bind_key(b, key)) {
            return 0;
        }
    }

    uint32_t nf = b->step * IROHA_SYMBOL_COUNT + IROHA_KEY_NF;
    for (uint32_t i = 0; i < q->count; ++i) {
        Iroha_Location key = q->inputs[i].location;
        if (key.kind == IROHA_LOCATION_MEMBER) {
            unsigned operand = key.index / IROHA_SYMBOL_COUNT;
            unsigned step    = operand / IROHA_MAX_OPERANDS;
            unsigned member  = key.index % IROHA_SYMBOL_COUNT;
            if (step >= length) {
                return 0;
            }
            if (step == b->step) {
                unsigned width = iroha_member_width(b, operand % IROHA_MAX_OPERANDS, member);
                if (q->inputs[i].value.width != width) {
                    return 0;
                }
            }
            continue;
        }
        if (b->step && key.kind == IROHA_LOCATION_REGISTER) {
            continue;
        }
        if (key.kind == IROHA_LOCATION_SOURCE || key.kind == IROHA_LOCATION_DESTINATION ||
            key.kind == IROHA_LOCATION_ADDRESS) {
            uint32_t step = key.index / IROHA_MAX_OPERANDS;
            if (step >= length) {
                return 0;
            }
            if (step != b->step) {
                continue;
            }
            key.index %= IROHA_MAX_OPERANDS;
        } else if (key.kind == IROHA_LOCATION_FIELD && key.index / IROHA_SYMBOL_COUNT >= length) {
            return 0;
        }
        if (!iroha_bind_key(b, key)) {
            return 0;
        }

        if (key.kind != IROHA_LOCATION_REGISTER) {
            int state = key.kind == IROHA_LOCATION_STATE && key.index == IROHA_KEY_NF;
            int field = key.kind == IROHA_LOCATION_FIELD && key.index == nf;
            if ((state || field) && (b->facts & 3) &&
                (q->inputs[i].value.width != 1 || q->inputs[i].value.bits != ((b->facts & 2) != 0))) {
                return 0;
            }
            continue;
        }

        uint32_t width;
        uint32_t lanes;
        uint32_t base  = iroha_reg_base(key.index);
        int      alias = iroha_whole_register(key.index) != base;
        iroha_chunks(iroha_view(key.index).bits, &width, &lanes);
        lanes *= iroha_register_rows(key.index);
        if (key.index == IROHA_REG_X86_FPU_R) {
            alias = 1;
            lanes *= 8;
        }
        if (iroha_stack_view(key.index)) {
            base = key.index;
        }
        if (!base || width != q->inputs[i].value.width || key.lane >= lanes) {
            return 0;
        }
        if (!alias) {
            continue;
        }
        b->physical = IROHA_BOUND_VIEWS;
        Iroha_Input current = q->inputs[i];
        current.location = iroha_stack_input(current.location);
        uint32_t low = iroha_input_offset(current);
        for (uint32_t j = 0; j < q->count; ++j) {
            Iroha_Input other = q->inputs[j];
            if (i == j || other.location.kind != IROHA_LOCATION_REGISTER) {
                continue;
            }
            other.location = iroha_stack_input(other.location);
            if (!iroha_same_storage(q, current.location.index, other.location.index)) {
                continue;
            }
            uint32_t start = iroha_input_offset(other);
            if (start < low + width && low < start + other.value.width) {
                return 0;
            }
        }
    }

    return 1;
}

static void iroha_next_step(Iroha_Builder *b) {
    unsigned keep = 0;
    memset(b->positions, 0, sizeof(b->positions));
    for (unsigned i = 0; i < b->locations; ++i) {
        Iroha_Location key = b->keys[i];
        if (key.kind != IROHA_LOCATION_REGISTER &&
            (key.kind != IROHA_LOCATION_STATE || key.index == IROHA_KEY_NF)) {
            continue;
        }
        Iroha_Slot *s = b->globals + keep;
        if (keep != i) {
            b->keys[keep] = key;
            *s            = b->globals[i];
        }
        iroha_index_slot(b, iroha_position(b, key), keep);
        ++keep;
        s->entry = s->value;
        s->owned = 0;
    }
    b->locations = keep;
    b->fresh     = b->effects;
    ++b->step;
}

static int iroha_bind_step(Iroha_Builder *b, unsigned base, unsigned form, const Iroha_Step *step,
                           Iroha_Query *q) {
    unsigned shape   = iroha_shape_offsets(base);
    unsigned variant = iroha_variant(form);
    unsigned header  = iroha_header(base);
    unsigned arch    = iroha_header_arch[header];
    if (b->step && b->arch != arch) {
        return 0;
    }
    b->arch     = arch;
    b->form     = form;
    b->operands = iroha_header_operands[header];
    b->facts    = iroha_header_facts[header];
    b->stages   = iroha_header_stages[header];
    b->decoded  = step;
    if (step) {
        if ((step->count || step->total_count) && !step->operands) {
            return 0;
        }
        if (step->total_count && step->total_count != b->operands) {
            return 0;
        }
        if (step->width) {
            q->width = step->width;
        }
        if (step->address_width) {
            q->address_width = step->address_width;
        }
        if (step->stack_width) {
            q->stack_width = step->stack_width;
        }
    } else if (q->operand_count > b->operands || (q->operand_count && !q->operands)) {
        return 0;
    }
    unsigned visible = iroha_header_visible[header];
    unsigned n       = 0;
    unsigned hidden  = 0;
    if (step) {
        hidden = step->count;
    }
    for (unsigned i = 0; i < b->operands; ++i) {
        unsigned id  = iroha_shape_id(shape, i);
        b->shapes[i] = iroha_shape(q, id, variant);
        b->views[i]  = NULL;
        if (step) {
            if (visible & (1u << i)) {
                if (n < step->count) {
                    b->views[i] = step->operands + n++;
                } else if (step->total_count) {
                    return 0;
                }
            } else if (hidden < step->total_count) {
                if ((b->shapes[i].flags & IROHA_MEMORY_OP) || !b->shapes[i].reg) {
                    b->views[i] = step->operands + hidden;
                }
                ++hidden;
            }
        } else if (b->layout) {
            const Iroha_Operand_View *v = b->layout->operands + i;
            if (v->width && v->lanes) {
                if (v->address) {
                    b->shapes[i].bits   = v->width * v->lanes;
                    b->shapes[i].stride = v->width;
                } else {
                    b->views[i] = v;
                }
                continue;
            }
        } else if (i < q->operand_count) {
            b->views[i] = q->operands + i;
        }
        if (!step && !q->lanes && !b->views[i] && !b->shapes[i].bits) {
            if (arch == IROHA_BYTE_ARCH) {
                iroha_byte_shape_size(b, i, b->shapes + i);
                continue;
            }
            iroha_word_shape_size(b, base, i, b->shapes + i);
        }
        Iroha_Shape *held = b->shapes + i;
        if ((held->flags & IROHA_BOX_UPPER) && b->views[i] &&
            iroha_in_range(b->views[i]->reg, IROHA_REG_RISCV_X0, 32)) {
            held->flags ^= IROHA_BOX_UPPER | IROHA_SIGN_UPPER;
            held->upper_bits = 0;
            if (held->bits == 64 && step && step->fields.bitness == 32) {
                held->flags |= IROHA_PAIR_OP;
            }
        }
        if (b->views[i] && !iroha_bind_view(b, b->views[i], b->shapes + i)) {
            return 0;
        }
    }
    return !step || n == step->count;
}

static void iroha_touch_operands(Iroha_Builder *b, uint32_t guard) {
    for (unsigned i = 0; i < b->operands && b->status == IROHA_OK; ++i) {
        if (b->shapes[i].touch) {
            Iroha_Term t = {
                .width   = 8,
                .lanes   = 1,
                .operand = i + 1,
                .flags   = (uint16_t)b->shapes[i].flags,
            };
            iroha_record(b, t, IROHA_TOUCH_READ, 0, guard);
        }
    }
}

static Iroha_Frame *iroha_guarded(const Iroha_Builder *b, Iroha_Frame *frame, uint32_t guard) {
    if (guard == b->yes) {
        return NULL;
    }
    frame->parent  = NULL;
    frame->args    = NULL;
    frame->locals  = NULL;
    frame->count   = 0;
    frame->arity   = 0;
    frame->outer   = b->yes;
    frame->guard   = guard;
    frame->trapped = b->no;
    frame->pending = 0;
    return frame;
}

static uint32_t iroha_stage_guard(Iroha_Builder *b, unsigned stage) {
    unsigned first = iroha_stage_starts[stage];
    unsigned end   = iroha_stage_starts[stage + 1];
    uint32_t guard = b->no;
    if (first == end) {
        return b->yes;
    }
    for (unsigned at = first; at < end; ++at) {
        Iroha_Node n    = {.op = IROHA_OP_INTRINSIC, .a = IROHA_KEY_FEATURE, .arity = 1};
        Iroha_Term name = iroha_reference(b, IrohaState(iroha_stage_symbols[at]), 0);
        name            = iroha_property(b, n, &name);
        guard           = iroha_pair(b, IROHA_OP_OR, guard, name.value);
    }
    return guard;
}

static uint32_t iroha_run_stages(Iroha_Builder *b, uint32_t selected, uint32_t run) {
    uint32_t stages = b->stages & selected;
    for (unsigned i = 0; stages && b->status == IROHA_OK; ++i, stages >>= 1) {
        if (!(stages & 1u)) {
            continue;
        }
        b->stage       = i + 1;
        uint32_t guard = iroha_stage_guard(b, i);
        uint32_t path  = iroha_pair(b, IROHA_OP_AND, run, guard);
        if (path == b->no) {
            continue;
        }
        Iroha_Frame        frame;
        Iroha_Routine_Info info   = iroha_routine_by_id(iroha_stages[i]);
        Iroha_Term         result = iroha_run(b, info, iroha_guarded(b, &frame, path), NULL, 0, 0);
        if (info.routine.kind & IROHA_RESULT) {
            uint32_t skip = iroha_pair(b, IROHA_OP_NOT, guard, 0);
            uint32_t pass = iroha_pair(b, IROHA_OP_OR, iroha_nonzero(b, result.value), skip);
            run           = iroha_pair(b, IROHA_OP_AND, run, pass);
        }
    }
    b->stage = 0;
    return run;
}

enum { IROHA_LENGTH_MAX = 8 };

static uint32_t iroha_run_length(Iroha_Builder *b, uint32_t *lengths) {
    uint32_t stages = b->stages & IROHA_STAGES_LENGTH;
    if (!stages) {
        iroha_fail(b, IROHA_PARTIAL);
        return 0;
    }
    while (!(stages >> b->stage & 1u)) {
        ++b->stage;
    }
    Iroha_Routine_Info info  = iroha_routine_by_id(iroha_stages[b->stage++]);
    uint32_t           value = iroha_run(b, info, NULL, NULL, 0, 0).value;
    b->stage                 = 0;

    uint32_t choices[IROHA_LENGTH_MAX * 2] = {value};
    uint32_t count                         = 1;
    uint32_t found                         = 0;
    for (uint32_t i = 0; i < count && b->status == IROHA_OK; ++i) {
        Iroha_Expression e       = iroha_get(b, choices[i]);
        uint32_t         next[2] = {e.x, e.y};
        if (e.op == IROHA_OP_LITERAL && e.bits && found < IROHA_LENGTH_MAX) {
            lengths[found++] = (uint32_t)e.bits;
            continue;
        }
        if (e.op != IROHA_OP_MERGE) {
            iroha_fail(b, IROHA_PARTIAL);
        }
        for (uint32_t j = 0; j < 2 && b->status == IROHA_OK; ++j) {
            uint32_t at = 0;
            while (at < count && choices[at] != next[j]) {
                ++at;
            }
            if (at == IROHA_COUNT(choices)) {
                iroha_fail(b, IROHA_LIMIT);
            } else if (at == count) {
                choices[count++] = next[j];
            }
        }
    }
    lengths[found] = 0;
    return value;
}

static void iroha_run_lengths(Iroha_Builder *b, Iroha_Routine_Info info, uint32_t run) {
    Iroha_Frame frame;
    uint32_t    unit = 0;
    for (unsigned i = 0; i < b->operands && !unit && b->decoded && !b->query->lanes; ++i) {
        const Iroha_Operand_View *v = b->views[i];
        if ((b->shapes[i].flags & IROHA_SCALABLE_OP) && v && !v->lanes) {
            unit = v->width;
            if (b->shapes[i].flags & IROHA_PREDICATE_OP) {
                unit *= 8;
            }
        }
    }
    if (!unit) {
        iroha_run(b, info, iroha_guarded(b, &frame, run), NULL, 0, 0);
        return;
    }

    Iroha_Operand_View        sized[IROHA_MAX_OPERANDS];
    const Iroha_Operand_View *views[IROHA_MAX_OPERANDS];
    Iroha_Shape               shapes[IROHA_MAX_OPERANDS];
    memcpy(views, b->views, sizeof(views));
    memcpy(shapes, b->shapes, sizeof(shapes));
    uint32_t lengths[IROHA_LENGTH_MAX + 1] = {0};
    uint32_t value                         = iroha_run_length(b, lengths);
    uint32_t start[IROHA_GLOBAL_MAX];
    uint32_t merged[IROHA_GLOBAL_MAX];
    uint32_t known      = b->locations;
    uint32_t before     = b->completion;
    uint32_t completion = b->completion;
    for (uint32_t i = 0; i < known; ++i) {
        start[i] = merged[i] = b->globals[i].value;
    }
    for (uint32_t *length = lengths; *length && b->status == IROHA_OK; ++length) {
        uint32_t match = iroha_pair(b, IROHA_OP_EQ, value, iroha_integer(b, *length));
        uint32_t guard = iroha_pair(b, IROHA_OP_AND, run, match);
        if (guard == b->no) {
            continue;
        }
        memcpy(b->shapes, shapes, sizeof(shapes));
        uint32_t status = iroha_scale_views(b, views, sized, *length / unit);
        if (status != IROHA_OK) {
            iroha_fail(b, status);
            break;
        }
        for (uint32_t i = 0; i < known; ++i) {
            b->globals[i].value = start[i];
            b->globals[i].owned = 0;
        }
        b->completion = before;
        iroha_run(b, info, iroha_guarded(b, &frame, guard), NULL, 0, 0);
        completion = iroha_pair(b, IROHA_OP_AND, completion, b->completion);
        for (; known < b->locations; ++known) {
            start[known] = merged[known] = b->globals[known].entry;
        }
        for (uint32_t i = 0; i < known && b->status == IROHA_OK; ++i) {
            Iroha_Slot *s     = b->globals + i;
            int         first = !merged[i] || merged[i] == start[i];
            if (iroha_updated(b, s->value)) {
                if (first) {
                    start[i] = merged[i] = s->value;
                    continue;
                }
                s->value = iroha_snapshot(b, s->value, 0, s->width, s->lanes);
                s->mask  = iroha_snapshot(b, s->mask, 0, s->width, s->lanes);
            }
            if (first) {
                merged[i] = s->value;
            } else if (s->value != start[i]) {
                merged[i] = iroha_map(b, IROHA_OP_MERGE, s->value, merged[i], guard);
            }
        }
    }
    for (uint32_t i = 0; i < known; ++i) {
        b->globals[i].value = merged[i];
        b->globals[i].owned = 0;
    }
    b->completion = completion;
    memcpy(b->views, views, sizeof(views));
}

static Iroha_Function iroha_build(int iform, const Iroha_Step *steps, uint32_t length,
                                  const Iroha_Query *query, const Iroha_Location *requested,
                                  uint32_t count, const Iroha_Workspace *workspace,
                                  const Iroha_Step *layout, size_t peak, uint32_t stage) {
    Iroha_Query defaults = {0};
    if (!query) {
        query = &defaults;
    }

    Iroha_Query    current;
    Iroha_Function fn = {.status = IROHA_INVALID};
    if (!iroha_valid_inputs(query->inputs, query->count)) {
        return fn;
    }
    Iroha_Builder b;
    memset(&b, 0, offsetof(Iroha_Builder, buckets));
    b.layout   = layout;
    b.query    = &current;
    b.status   = IROHA_OK;
    b.physical = steps != NULL;
    size_t maximum = IROHA_LANE_OFFSET + 1u;
    b.limit = UINT16_MAX;
    if (query->limit) {
        b.limit = query->limit;
    }
    for (uint32_t i = 0; i < length && b.status == IROHA_OK; ++i) {
        const Iroha_Step *step = NULL;
        if (steps) {
            step  = steps + i;
            iform = step->instruction.form;
        }
        unsigned           base = iroha_base_form((unsigned)iform);
        Iroha_Routine_Info info = iroha_routine(base);
        if (info.status != IROHA_OK) {
            return (Iroha_Function){.status = info.status};
        }
        IROHA_PREFETCH(iroha_ir + info.routine.offset);

        if (i) {
            iroha_next_step(&b);
        }
        current          = *query;
        uint32_t outputs = 0;
        if (i + 1 == length) {
            outputs = count;
        }
        if (!iroha_bind_step(&b, base, (unsigned)iform, step, &current) ||
            !iroha_bind_query(&b, requested, outputs, length)) {
            return fn;
        }

        if (!i) {
            if (query->limit > UINT16_MAX) {
                fn.status = IROHA_LIMIT;
                return fn;
            }
            if (!workspace || !workspace->scratch.words ||
                workspace->scratch.capacity < 3u * IROHA_WORK_WORDS) {
                fn.status        = IROHA_NEED_SCRATCH;
                fn.scratch_words = maximum;
                return fn;
            }
            fn.scratch_words = workspace->scratch.capacity;
            if (fn.scratch_words > maximum) {
                fn.scratch_words = maximum;
            }
            if (iroha_overlap(workspace->scratch, workspace->result)) {
                return fn;
            }

            memset(b.buckets, 0, sizeof(b.buckets));
            b.words      = workspace->scratch.words;
            b.tail       = (uint32_t)fn.scratch_words;
            b.no         = iroha_literal(&b, 0, 1);
            b.yes        = iroha_literal(&b, 1, 1);
            b.completion = b.yes;
        }
        if (stage) {
            iroha_run_stages(&b, stage, b.yes);
            continue;
        }
        uint32_t run = iroha_run_stages(&b, IROHA_STAGES_BEFORE, b.yes);
        if (run != b.no) {
            iroha_touch_operands(&b, run);
            iroha_run_lengths(&b, info, run);
            iroha_run_stages(&b, IROHA_STAGES_AFTER, run);
        }
    }

    if (b.status == IROHA_OK) {
        fn.outputs = count;
        iroha_retain(&b, &fn, requested, workspace->result);
    }

    if (b.status == IROHA_NEED_SCRATCH) {
        if (fn.scratch_words == maximum) {
            b.status = IROHA_LIMIT;
        }
        fn.scratch_words = maximum;
    } else {
        fn.scratch_words -= b.tail - (b.used + 1u) * IROHA_WORK_WORDS;
    }

    if (fn.scratch_words < peak) {
        fn.scratch_words = peak;
    }
    if (b.status != IROHA_OK) {
        return (Iroha_Function){
            .status        = b.status,
            .scratch_words = fn.scratch_words,
            .result_words  = fn.result_words,
        };
    }

    fn.status = IROHA_OK;
    return fn;
}

Iroha_Function IrohaSymbolic(const Iroha_Step *steps, uint32_t length, const Iroha_Query *query,
                             const Iroha_Location *requested, uint32_t count,
                             const Iroha_Workspace *workspace) {
    if (!steps || !length || length > IROHA_STEP_MAX) {
        return (Iroha_Function){.status = IROHA_INVALID};
    }
    return iroha_build(0, steps, length, query, requested, count, workspace, NULL, 0, 0);
}

uint32_t IrohaStages(const Iroha_Step *step) {
    unsigned form = IROHA_IFORM_COUNT;
    if (step) {
        form = (unsigned)IrohaBaseForm(&step->instruction);
    }
    if (form >= IROHA_IFORM_COUNT) {
        return 0;
    }
    unsigned header = iroha_header(form);
    uint32_t stages = iroha_header_stages[header] & IROHA_STAGES_BETWEEN;
    if (step->fields.not_guest) {
        stages &= ~IROHA_STAGES_GUEST;
    }
    return stages >> iroha_first_stage[iroha_header_arch[header]];
}

Iroha_Function IrohaSymbolicStage(const Iroha_Step *step, unsigned stage, const Iroha_Query *query,
                                  const Iroha_Location *requested, uint32_t count,
                                  const Iroha_Workspace *workspace) {
    if (stage >= 32 || !((IrohaStages(step) >> stage) & 1u)) {
        return (Iroha_Function){.status = IROHA_INVALID};
    }
    unsigned header = iroha_header((unsigned)IrohaBaseForm(&step->instruction));
    uint32_t bit    = 1u << (stage + iroha_first_stage[iroha_header_arch[header]]);
    return iroha_build(0, step, 1, query, requested, count, workspace, NULL, 0, bit);
}

static int iroha_function_valid(const Iroha_Function *fn) {
    if (!fn || fn->status != IROHA_OK || !fn->words) {
        return 0;
    }
    uint32_t count = fn->count;
    if (count > UINT16_MAX || fn->inputs > count || fn->regions > count ||
        !iroha_in_range(fn->completion, 1, count)) {
        return 0;
    }
    uint32_t max_rows = IROHA_LANE_OFFSET + fn->outputs;
    max_rows += (fn->outputs + fn->effects) * IROHA_MAX_LANES;
    return fn->outputs <= IROHA_LOCATION_MAX &&
           fn->effects <= IROHA_LANE_OFFSET / IROHA_EFFECT_WORDS &&
           fn->rows >= iroha_descriptors(fn) && fn->rows <= max_rows &&
           fn->result_words == iroha_root_words(fn) + count * IROHA_EXPR_WORDS;
}

static Iroha_Output iroha_output_at(const Iroha_Function *fn, uint32_t index, uint32_t lane) {
    uint64_t descriptor = fn->words[index];
    uint32_t first      = (uint32_t)descriptor;
    uint32_t lanes      = (uint32_t)(descriptor >> 32);
    if (lane >= lanes || first < fn->outputs || first > fn->rows || lanes > fn->rows - first) {
        return (Iroha_Output){.status = IROHA_INVALID};
    }
    const uint64_t *row = fn->words + first + lane;
    Iroha_Output out = {IROHA_OK, iroha_unpack_id(row, 0), iroha_unpack_id(row, 1),
                        iroha_unpack_id(row, 3), fn->completion, iroha_unpack_id(row, 2), lanes};
    if (!iroha_in_range(out.value, 1, fn->count) || !iroha_in_range(out.written, 1, fn->count) ||
        !iroha_in_range(out.defined, 1, fn->count) || !iroha_in_range(out.mask, 1, fn->count)) {
        return (Iroha_Output){.status = IROHA_INVALID};
    }
    return out;
}

Iroha_Output IrohaOutputLane(const Iroha_Function *fn, uint32_t index, uint32_t lane) {
    if (fn && fn->status != IROHA_OK) {
        return (Iroha_Output){.status = fn->status};
    }
    if (!iroha_function_valid(fn) || index >= fn->outputs) {
        return (Iroha_Output){.status = IROHA_INVALID};
    }
    return iroha_output_at(fn, index, lane);
}

static int iroha_span_valid(uint64_t base, uint32_t length, uint32_t count) {
    return base && base <= count && length <= count - base + 1;
}

static int iroha_effect_inputs(const Iroha_Memory_Effect *e, uint32_t count) {
    return iroha_in_range(e->guard, 1, count) && e->address <= count && e->segment <= count;
}

static Iroha_Memory_Effect iroha_effect_at(const Iroha_Function *fn, uint32_t index, uint32_t lane,
                                          const uint64_t **values) {
    if (index >= fn->effects) {
        return (Iroha_Memory_Effect){0};
    }
    Iroha_Memory_Effect e;
    memcpy(&e, fn->words + fn->rows + index * IROHA_EFFECT_WORDS, sizeof(e));
    if (!iroha_in_range(e.kind, 1, IROHA_EVENT) || !iroha_effect_inputs(&e, fn->count) ||
        e.lanes > IROHA_MAX_LANES || (lane && lane >= e.lanes)) {
        return (Iroha_Memory_Effect){0};
    }
    if (e.value && e.lanes > 1) {
        if (!iroha_span_valid(e.value, (e.lanes + 3u) / 4, fn->rows)) {
            return (Iroha_Memory_Effect){0};
        }
        const uint64_t *row = fn->words + (e.value - 1);
        if (values) {
            *values = row;
        }
        e.value = iroha_unpack_id(row, lane);
    }
    if (e.fault > fn->count || e.value > fn->count || (e.kind == IROHA_EVENT && !e.value)) {
        return (Iroha_Memory_Effect){0};
    }
    return e;
}

Iroha_Memory_Effect IrohaEffectLane(const Iroha_Function *fn, uint32_t index, uint32_t lane) {
    if (!iroha_function_valid(fn)) {
        return (Iroha_Memory_Effect){0};
    }
    return iroha_effect_at(fn, index, lane, NULL);
}

static Iroha_Expression iroha_expression_at(const Iroha_Function *fn, uint32_t id) {
    Iroha_Expression e;
    memcpy(&e, fn->words + iroha_root_words(fn) + (id - 1) * IROHA_EXPR_WORDS, sizeof(e));
    if (e.x >= id || e.y >= id || e.z >= id) {
        return (Iroha_Expression){0};
    }
    return e;
}

Iroha_Expression IrohaExpression(const Iroha_Function *fn, uint32_t id) {
    if (!iroha_function_valid(fn) || !iroha_in_range(id, 1, fn->count)) {
        return (Iroha_Expression){0};
    }
    return iroha_expression_at(fn, id);
}

static uint32_t iroha_table_entry(const Iroha_Function *fn, uint32_t id, Iroha_Expression table,
                                  uint32_t lane) {
    if (table.op != IROHA_EXPR_TABLE || lane >= table.kind || table.bits >= fn->rows ||
        lane / 4 >= fn->rows - table.bits) {
        return 0;
    }
    uint32_t value = iroha_unpack_id(fn->words + table.bits, lane);
    if (value < id) {
        return value;
    }
    return 0;
}

uint32_t IrohaTableEntry(const Iroha_Function *fn, uint32_t id, uint32_t lane) {
    return iroha_table_entry(fn, id, IrohaExpression(fn, id), lane);
}

static Iroha_Value iroha_table_read(const Iroha_Function *fn, const Iroha_Value *slots,
                                     Iroha_Expression table, uint32_t id, uint64_t low,
                                     uint32_t width) {
    if (table.op != IROHA_EXPR_TABLE || !table.width || low >= (uint64_t)table.width * table.kind) {
        return (Iroha_Value){0};
    }
    uint32_t lane  = (uint32_t)(low / table.width);
    uint32_t shift = (uint32_t)(low % table.width);
    if (!shift && width == table.width) {
        return slots[iroha_table_entry(fn, id, table, lane)];
    }
    uint64_t bits = 0;
    if (width > 64 || table.width > 64) {
        return (Iroha_Value){0};
    }
    for (uint32_t at = 0; at < width; ++lane) {
        Iroha_Value part = slots[iroha_table_entry(fn, id, table, lane)];
        if (!part.width) {
            return part;
        }
        if (part.width != table.width) {
            return (Iroha_Value){0};
        }
        bits |= (part.bits >> shift) << at;
        at += table.width - shift;
        shift = 0;
    }
    return iroha_value(bits, width);
}

static Iroha_Value iroha_evaluate_lookup(const Iroha_Function *fn, const Iroha_Value *slots,
                                         Iroha_Expression e) {
    Iroha_Value index = slots[e.y];
    if (!index.width) {
        return index;
    }
    if (!e.x) {
        return (Iroha_Value){0};
    }
    if (index.bits >= e.kind) {
        return slots[e.z];
    }
    uint64_t low     = index.bits * (e.bits >> 32) + (uint32_t)e.bits;
    uint64_t pending = iroha_low_mask(e.width);
    uint64_t value   = 0;
    uint32_t id      = e.x;
    while (id && pending) {
        Iroha_Expression patch = iroha_expression_at(fn, id);
        if (patch.op != IROHA_EXPR_UPDATE) {
            Iroha_Value base = slots[id];
            if (id == e.x || patch.op == IROHA_EXPR_TABLE) {
                base = iroha_table_read(fn, slots, patch, id, low, e.width);
            } else if (base.width && iroha_in_range(patch.width, 1, 64)) {
                unsigned shift = (unsigned)(low % patch.width);
                uint64_t bits  = base.bits >> shift;
                for (unsigned i = patch.width - shift; i < e.width && i < 64; i += patch.width) {
                    bits |= base.bits << i;
                }
                base.bits = bits;
            }
            if (id == e.x || !base.width) {
                return base;
            }
            return iroha_value(value | (base.bits & pending), e.width);
        }
        id = patch.x;
        if (!patch.bits) {
            if (!patch.z) {
                return (Iroha_Value){0};
            }
            Iroha_Expression window = iroha_expression_at(fn, patch.z);
            Iroha_Value      size   = slots[window.z];
            if (window.op != IROHA_EXPR_WINDOW || !window.x || !size.width) {
                return (Iroha_Value){0};
            }
            if (low >= size.bits) {
                continue;
            }
            uint64_t         mask = pending & iroha_low_mask((uint32_t)(size.bits - low));
            Iroha_Expression src  = iroha_expression_at(fn, window.x);
            uint64_t         bits = slots[window.x].bits;
            if (src.op == IROHA_EXPR_FINISH) {
                Iroha_Value pos   = slots[window.y];
                uint64_t    limit = (uint64_t)src.kind * 64;
                if (!pos.width || pos.bits >= limit || low >= limit - pos.bits ||
                    !iroha_span_valid(bits, src.kind, fn->count)) {
                    return (Iroha_Value){0};
                }
                uint32_t           lane  = (uint32_t)((pos.bits + low) / 64);
                uint32_t           shift = (uint32_t)((pos.bits + low) % 64);
                const Iroha_Value *p     = slots + bits + lane;
                bits = p->bits >> shift;
                if (shift && lane + 1 < src.kind) {
                    bits |= p[1].bits << (64 - shift);
                }
            }
            value |= bits & mask;
            pending &= ~mask;
            continue;
        }

        Iroha_Value pos = slots[patch.y];
        if (!pos.width) {
            return pos;
        }
        if (patch.bits > 64) {
            return (Iroha_Value){0};
        }
        if (pos.bits >= low + e.width || pos.bits + patch.bits <= low) {
            continue;
        }
        uint64_t from = low;
        if (from < pos.bits) {
            from = pos.bits;
        }
        unsigned left  = (unsigned)(from - low);
        unsigned right = (unsigned)(from - pos.bits);
        uint64_t mask  = pending & (iroha_low_mask((uint32_t)patch.bits - right) << left);
        if (mask) {
            Iroha_Value data = slots[patch.z];
            if (!data.width) {
                return data;
            }
            value |= ((data.bits >> right) << left) & mask;
            pending &= ~mask;
        }
    }
    if (pending) {
        return (Iroha_Value){0};
    }
    return iroha_value(value, e.width);
}

static uint32_t iroha_expression_kind(Iroha_Expression e) {
    uint32_t op = e.op;
    if (op == IROHA_EXPR_INPUT && e.kind == IROHA_LOCATION_MEMBER) {
        unsigned key = (uint32_t)e.bits % IROHA_SYMBOL_COUNT;
        if (key == IROHA_KEY_BASE || key == IROHA_KEY_INDEX) {
            return IROHA_TYPE_ADDRESS;
        }
        return IROHA_TYPE_UNSIGNED;
    }
    if (op == IROHA_EXPR_UNKNOWN || op == IROHA_EXPR_PROJECT || op == IROHA_OP_INTRINSIC ||
        op == IROHA_OP_MEMBER) {
        return IROHA_TYPE_UNKNOWN;
    }
    if (e.width == 1) {
        return IROHA_TYPE_BOOL;
    }
    if (op == IROHA_OP_SEXT || op == IROHA_OP_SINT || op == IROHA_EXPR_SAR ||
        op == IROHA_EXPR_SDIV || op == IROHA_EXPR_SREM) {
        return IROHA_TYPE_SIGNED;
    }
    unsigned scalar = iroha_scalar_kind(op);
    if (op == IROHA_OP_ZEXT || scalar == IROHA_SCALAR_INTEGER || scalar == IROHA_SCALAR_DIVIDE ||
        (op >= IROHA_EXPR_POPCNT && op <= IROHA_EXPR_TRAILZ)) {
        return IROHA_TYPE_UNSIGNED;
    }
    return IROHA_TYPE_BITS;
}

Iroha_Type IrohaExpressionType(const Iroha_Function *fn, uint32_t id) {
    Iroha_Expression e = IrohaExpression(fn, id);
    if (!e.op) {
        return (Iroha_Type){0};
    }
    Iroha_Type type = {IROHA_TYPE_BITS, e.width, 1};
    if (type.width == IROHA_UNSIZED) {
        type.width = 0;
    }
    if (e.op == IROHA_EXPR_INPUT && e.kind == IROHA_LOCATION_ADDRESS) {
        type.kind = IROHA_TYPE_ADDRESS;
    } else if (e.op == IROHA_EXPR_ARGUMENT && e.y) {
        type.kind = iroha_expression_kind(iroha_expression_at(fn, e.y));
    } else if (e.op == IROHA_OP_MERGE && e.x && e.y) {
        uint32_t kind = iroha_expression_kind(iroha_expression_at(fn, e.x));
        if (kind == iroha_expression_kind(iroha_expression_at(fn, e.y))) {
            type.kind = kind;
        }
    } else {
        type.kind = iroha_expression_kind(e);
    }
    return type;
}

static Iroha_Location iroha_key(Iroha_Expression e) {
    return (Iroha_Location){e.kind, (uint32_t)e.bits, (uint32_t)(e.bits >> 32)};
}

Iroha_Region IrohaRegion(const Iroha_Function *fn, uint32_t region) {
    if (!iroha_function_valid(fn) || region >= fn->regions) {
        return (Iroha_Region){0};
    }
    uint32_t end = iroha_unpack_id(fn->words + fn->outputs, region);
    if (!iroha_in_range(end, 1, fn->count)) {
        return (Iroha_Region){0};
    }
    Iroha_Expression last = iroha_expression_at(fn, end);
    if (last.op != IROHA_EXPR_END || !iroha_operands_valid(&last) ||
        last.bits > fn->effects || last.kind > (end - last.x - 1) / 2) {
        return (Iroha_Region){0};
    }
    Iroha_Expression first = iroha_expression_at(fn, last.x);
    if (first.op != IROHA_EXPR_ITERATION || !iroha_operands_valid(&first) ||
        first.bits != region || first.kind > last.bits) {
        return (Iroha_Region){0};
    }
    return (Iroha_Region){first.z, first.x, first.y, last.x, last.y, end, first.kind,
                          (uint32_t)last.bits - first.kind, last.kind};
}

static Iroha_Phi iroha_phi(const Iroha_Function *fn, Iroha_Region r, uint32_t id) {
    Iroha_Expression exit = iroha_expression_at(fn, id);
    if (exit.op != IROHA_EXPR_EXIT || exit.x <= r.index || !exit.y ||
        exit.y >= r.end - 2 * r.carries) {
        return (Iroha_Phi){0};
    }
    Iroha_Expression p = iroha_expression_at(fn, exit.x);
    if (p.op != IROHA_EXPR_PARAMETER || !p.x || p.x >= r.index || p.y != r.index) {
        return (Iroha_Phi){0};
    }
    return (Iroha_Phi){p.x, exit.x, exit.y, id};
}

Iroha_Carry IrohaCarry(const Iroha_Function *fn, uint32_t region, uint32_t index) {
    Iroha_Region r = IrohaRegion(fn, region);
    if (index >= r.carries) {
        return (Iroha_Carry){0};
    }
    uint32_t id = r.end - 2 * (r.carries - index);
    return (Iroha_Carry){iroha_key(iroha_expression_at(fn, id)), iroha_phi(fn, r, id),
                         iroha_phi(fn, r, id + 1)};
}

static Iroha_Location iroha_scheduled_input(const Iroha_Function *fn, uint32_t index) {
    uint32_t id = iroha_unpack_id(fn->words + iroha_schedule(fn), index);
    if (id && id <= fn->count) {
        Iroha_Expression e = iroha_expression_at(fn, id);
        if (e.op == IROHA_EXPR_INPUT) {
            return iroha_key(e);
        }
    }
    return (Iroha_Location){0};
}

Iroha_Location IrohaInput(const Iroha_Function *fn, uint32_t index) {
    if (!iroha_function_valid(fn) || index >= fn->inputs) {
        return (Iroha_Location){0};
    }
    return iroha_scheduled_input(fn, index);
}

uint32_t IrohaEvaluate(const Iroha_Function *fn, const Iroha_Input *inputs, uint32_t count,
                       Iroha_Value *slots, uint32_t capacity) {
    return IrohaEvaluateWith(fn, inputs, count, slots, capacity, NULL, NULL);
}

static Iroha_Value iroha_read(const Iroha_Function *fn, uint32_t id, const Iroha_Evaluation *ev,
                              Iroha_Read *request) {
    Iroha_Location key = request->location;
    if (key.kind == IROHA_LOCATION_MEMORY || key.kind == IROHA_LOCATION_FAULT) {
        const Iroha_Value  *slots = ev->slots;
        Iroha_Memory_Effect e     = iroha_effect_at(fn, key.index, 0, NULL);
        if (!iroha_effect_inputs(&e, id - 1) || !slots[e.guard].bits ||
            !slots[e.address].width || (e.segment && !slots[e.segment].width)) {
            return (Iroha_Value){0};
        }
        request->space   = e.space;
        request->address = slots[e.address];
        request->segment = slots[e.segment];
    }
    request->iteration = ev->iteration;
    return ev->read(ev->context, request);
}

enum { IROHA_UNDEFINED_VALUE = 1, IROHA_UNASSIGNED_VALUE = 2 };

static int iroha_undefined_value(Iroha_Value value) {
    return !value.width && value.bits;
}

static int iroha_unassigned_value(Iroha_Value value) {
    return !value.width && value.bits == IROHA_UNASSIGNED_VALUE;
}

static Iroha_Value iroha_read_digits(const Iroha_Function *fn, const Iroha_Value *slots,
                                     uint32_t id, uint32_t *out, uint32_t n) {
    Iroha_Expression table = iroha_expression_at(fn, id);
    if (table.width != 64 || table.kind != n / 2) {
        return (Iroha_Value){0};
    }
    for (uint32_t i = 0; i < n; i += 2) {
        Iroha_Value v = slots[iroha_table_entry(fn, id, table, i / 2)];
        if (!v.width) {
            return v;
        }
        out[i]     = (uint32_t)v.bits;
        out[i + 1] = (uint32_t)(v.bits >> 32);
    }
    return iroha_value(0, 64);
}

static Iroha_Value iroha_compute_digits(const Iroha_Function *fn, const Iroha_Value *slots,
                                        Iroha_Expression e, uint32_t *r) {
    uint32_t n = e.kind * 2;
    uint32_t a[IROHA_DIGITS];
    uint32_t b[IROHA_DIGITS];
    uint32_t m[IROHA_DIGITS];
    uint32_t count   = 0;
    uint32_t modulus = e.y;
    Iroha_Value v;
    if (e.op == IROHA_EXPR_PRODUCT) {
        v = iroha_read_digits(fn, slots, e.x, a, n);
        if (v.width) {
            v = iroha_read_digits(fn, slots, e.y, b, n);
        }
        if (v.width) {
            iroha_multiply_digits(r, a, b, n);
        }
        return v;
    }
    if (e.op == IROHA_EXPR_UREM) {
        v = iroha_read_digits(fn, slots, e.x, r, n);
        if (!v.width) {
            return v;
        }
    } else {
        Iroha_Expression acc = iroha_expression_at(fn, e.x);
        Iroha_Expression mod = iroha_expression_at(fn, e.y);
        if (acc.op != IROHA_EXPR_ACCUMULATOR || mod.op != IROHA_EXPR_MODULUS ||
            !iroha_operands_valid(&acc) || !iroha_operands_valid(&mod)) {
            return (Iroha_Value){0};
        }
        v = slots[mod.y];
        if (!v.width || v.bits > n) {
            return (Iroha_Value){0};
        }
        count = (uint32_t)v.bits;
        v = iroha_read_digits(fn, slots, acc.z, r, n);
        if (!v.width || !count) {
            return v;
        }
        v = iroha_read_digits(fn, slots, acc.x, a, n);
        if (!v.width) {
            return v;
        }
        v = iroha_read_digits(fn, slots, acc.y, b, n);
        if (!v.width) {
            return v;
        }
        modulus = mod.x;
        if (e.op == IROHA_EXPR_MONTGOMERY) {
            v = slots[mod.z];
            if (!v.width) {
                return v;
            }
            uint32_t prime = (uint32_t)v.bits;
            v = iroha_read_digits(fn, slots, modulus, m, n);
            if (v.width) {
                iroha_montgomery_digits(r, a, b, m, prime, n, count);
            }
            return v;
        }
    }
    v = iroha_read_digits(fn, slots, modulus, m, n);
    if (!v.width) {
        return v;
    }
    uint32_t k = iroha_digits(m, n);
    if (!k) {
        return (Iroha_Value){0};
    }
    unsigned shift = (unsigned)iroha_bit_count(IROHA_EXPR_LEADZ, iroha_value(m[k - 1], 32)).bits;
    iroha_shift_digits(m, k, shift);
    if (e.op == IROHA_EXPR_UREM) {
        iroha_reduce_digits(r, n, m, k, shift);
    } else {
        iroha_power_digits(r, a, b, m, k, shift, n, count);
    }
    return v;
}

static IROHA_NOINLINE uint32_t iroha_evaluate_digits(const Iroha_Function *fn, Iroha_Value *slots,
                                                      uint32_t id, Iroha_Expression first) {
    uint32_t r[IROHA_DIGITS + 1];
    if (!iroha_operands_valid(&first)) {
        return 0;
    }
    Iroha_Value v = iroha_compute_digits(fn, slots, first, r);
    Iroha_Expression e = first;
    for (;;) {
        if (v.width) {
            uint32_t i = (uint32_t)e.bits * 2;
            v.bits = r[i] | ((uint64_t)r[i + 1] << 32);
        }
        slots[id] = v;
        if (id == fn->count) {
            break;
        }
        e = iroha_expression_at(fn, id + 1);
        if (e.op != first.op || e.x != first.x || e.y != first.y || e.kind != first.kind ||
            e.bits >= e.kind) {
            break;
        }
        ++id;
    }
    return id;
}

static Iroha_Value iroha_evaluate_scalar(Iroha_Expression e, const Iroha_Value *slots) {
    Iroha_Value v = iroha_compute(e.op, slots, e.x, e.y, e.z);
    if (e.op == IROHA_OP_MERGE) {
        if (v.width && v.width != e.width) {
            return iroha_value(v.bits, e.width);
        }
        if (!v.width && !slots[e.z].width) {
            return slots[e.z];
        }
    } else if (!v.width) {
        const Iroha_Value args[] = {slots[e.x], slots[e.y], slots[e.z]};
        v.bits = 0;
        for (unsigned i = 0; i < IROHA_COUNT(args); ++i) {
            if (!args[i].width && args[i].bits > v.bits) {
                v.bits = args[i].bits;
            }
        }
    }
    return v;
}

uint32_t IrohaEvaluateWith(const Iroha_Function *fn, const Iroha_Input *inputs, uint32_t count,
                           Iroha_Value *slots, uint32_t capacity, Iroha_Reader read,
                           void *context) {
    Iroha_Evaluation eval = {.inputs = inputs, .count = count, .slots = slots,
                             .capacity = capacity, .read = read, .context = context};
    return IrohaEvaluateSteps(fn, &eval, UINT64_MAX);
}

static uint32_t iroha_evaluate_range(const Iroha_Function *fn, Iroha_Evaluation *ev,
                                     uint32_t first, uint32_t last, uint32_t *ordered) {
    const Iroha_Input *inputs = ev->inputs;
    Iroha_Value       *slots  = ev->slots;
    uint32_t           count  = ev->count;

    for (uint32_t i = first; i <= last; ++i) {
        Iroha_Expression e = iroha_expression_at(fn, i);
        Iroha_Read request = {.width = e.width};
        Iroha_Value v      = {0};
        int can_read       = 1;
        switch (e.op) {
        case IROHA_EXPR_PARAMETER:
            continue;
        case IROHA_EXPR_ITERATION:
        case IROHA_EXPR_EXIT:
        case IROHA_EXPR_END:
        case 0:
            return IROHA_INVALID;
        case IROHA_OP_LITERAL:
            slots[i] = iroha_value(e.bits, e.width);
            continue;
        case IROHA_EXPR_UNKNOWN:
            slots[i] = (Iroha_Value){.bits = IROHA_UNDEFINED_VALUE};
            if (e.kind == IROHA_OP_LOCAL) {
                slots[i].bits = IROHA_UNASSIGNED_VALUE;
            }
            continue;
        case IROHA_EXPR_DEFINED:
            slots[i] = iroha_value(!iroha_undefined_value(slots[e.x]), 1);
            continue;
        case IROHA_EXPR_PRODUCT:
        case IROHA_EXPR_UREM:
        case IROHA_EXPR_POWMOD:
        case IROHA_EXPR_MONTGOMERY:
            i = iroha_evaluate_digits(fn, slots, i, e);
            if (!i) {
                return IROHA_INVALID;
            }
            continue;
        case IROHA_EXPR_CELL:
            slots[i] = iroha_value(0, 64);
            continue;
        case IROHA_EXPR_BUFFER:
            if (!e.kind || e.kind > e.x || !slots[e.y].width) {
                return IROHA_PARTIAL;
            }
            if (slots[e.y].bits > (uint64_t)e.kind * 64) {
                return IROHA_LIMIT;
            }
            slots[i] = iroha_value(e.x + 1 - e.kind, 64);
            continue;
        case IROHA_EXPR_FINISH:
            slots[i] = slots[e.x];
            continue;
        case IROHA_EXPR_DEPOSIT: {
            uint64_t    base = slots[e.x].bits;
            Iroha_Value pos  = slots[e.y];
            if (!pos.width || e.bits - 1 >= 64 || !iroha_span_valid(base, e.kind, i - 1)) {
                return IROHA_PARTIAL;
            }
            slots[i] = slots[e.x];
            if (pos.bits == UINT64_MAX) {
                continue;
            }
            if (!e.kind || pos.bits > (uint64_t)e.kind * 64 - e.bits || !slots[e.z].width) {
                return IROHA_PARTIAL;
            }
            Iroha_Value *p     = slots + base + pos.bits / 64;
            uint32_t     shift = (uint32_t)(pos.bits % 64);
            uint64_t     mask  = iroha_low_mask((uint32_t)e.bits);
            uint64_t     bits  = slots[e.z].bits & mask;
            p->bits = (p->bits & ~(mask << shift)) | (bits << shift);
            if (shift + e.bits > 64) {
                p[1].bits = (p[1].bits & ~(mask >> (64 - shift))) | (bits >> (64 - shift));
            }
            continue;
        }
        case IROHA_EXPR_WINDOW:
        case IROHA_EXPR_MODULUS:
        case IROHA_EXPR_ACCUMULATOR:
        case IROHA_EXPR_TABLE:
        case IROHA_EXPR_UPDATE:
            slots[i] = (Iroha_Value){0};
            continue;
        case IROHA_EXPR_LOOKUP:
            slots[i] = iroha_evaluate_lookup(fn, slots, e);
            continue;
        case IROHA_EXPR_ARGUMENT:
            slots[i] = slots[e.y];
            continue;
        case IROHA_OP_CALL:
        case IROHA_OP_EFFECT:
        case IROHA_OP_EVENT:
        case IROHA_OP_REPEAT:
            slots[i] = iroha_value(1, 1);
            continue;
        case IROHA_EXPR_PROJECT:
        case IROHA_OP_INTRINSIC:
        case IROHA_OP_MEMBER:
            request.location = (Iroha_Location){IROHA_LOCATION_EXPRESSION, i, 0};
            if (e.op == IROHA_EXPR_PROJECT) {
                can_read = slots[e.y].width && slots[e.y].bits;
                if (e.x && iroha_expression_at(fn, e.x).op == IROHA_OP_CALL) {
                    request.service = (Iroha_Service)e.kind;
                    break;
                }
            }
            request.space = e.kind;
            break;
        case IROHA_EXPR_INPUT:
            request.location = iroha_key(e);
            can_read         = e.kind != IROHA_LOCATION_MEMORY;
            if (ordered && *ordered < count) {
                v = inputs[(*ordered)++].value;
            } else {
                v = iroha_bound(inputs, count, request.location);
            }
            break;
        case IROHA_EXPR_LOAD:
            request.location = IrohaLane(IrohaMemory(e.kind), (uint32_t)e.bits);
            can_read         = slots[e.z].width && !slots[e.z].bits;
            if (!ordered && count) {
                v = iroha_bound(inputs, count, request.location);
            }
            if (!v.width) {
                v = slots[e.x];
            }
            break;
        default:
            slots[i] = iroha_evaluate_scalar(e, slots);
            continue;
        }
        if (!v.width && can_read) {
            if (ev->read) {
                v = iroha_read(fn, i, ev, &request);
            }
            if (!v.width && request.service) {
                return IROHA_PARTIAL;
            }
        }
        if (v.width && v.width != e.width) {
            return IROHA_INVALID;
        }
        slots[i] = iroha_value(v.bits, v.width);
    }

    return IROHA_OK;
}

static int iroha_event_ready(const Iroha_Function *fn, const Iroha_Value *slots, uint32_t id) {
    Iroha_Expression event = iroha_expression_at(fn, id);
    if (event.op != IROHA_OP_CALL && event.op != IROHA_OP_EVENT) {
        return 1;
    }

    for (uint32_t arg = event.x; arg; arg = iroha_expression_at(fn, arg).x) {
        if (!slots[arg].width) {
            return 0;
        }
    }
    return 1;
}

static int iroha_inputs_ordered(const Iroha_Function *fn, const Iroha_Evaluation *ev) {
    if (ev->count != fn->inputs) {
        return 0;
    }
    for (unsigned i = 0; i < ev->count; ++i) {
        const Iroha_Input *input = ev->inputs + i;
        if (!input->value.width || !iroha_same_location(input->location, iroha_scheduled_input(fn, i))) {
            return 0;
        }
    }
    return 1;
}

static uint32_t iroha_evaluate_part(const Iroha_Function *fn, Iroha_Evaluation *ev,
                                    uint32_t first, uint32_t last, uint32_t effect, uint32_t end) {
    Iroha_Value *slots   = ev->slots;
    uint32_t     next    = 0;
    uint32_t    *ordered = NULL;
    if (!fn->regions) {
        if (iroha_inputs_ordered(fn, ev)) {
            ordered = &next;
        } else if (!iroha_valid_inputs(ev->inputs, ev->count)) {
            return IROHA_INVALID;
        }
    }

    for (uint32_t i = effect; i < end; ++i) {
        const uint64_t     *values = NULL;
        Iroha_Memory_Effect e      = iroha_effect_at(fn, i, 0, &values);
        if (!e.kind) {
            return IROHA_INVALID;
        }

        uint32_t after = e.last_expression;
        if (i + 1 == end && e.kind == IROHA_COMMIT) {
            after = last;
        }
        if (after > last || after + 1 < first) {
            return IROHA_INVALID;
        }
        uint32_t status = iroha_evaluate_range(fn, ev, first, after, ordered);
        if (status != IROHA_OK) {
            return status;
        }
        first = after + 1;

        if (!slots[e.guard].width) {
            return IROHA_PARTIAL;
        }
        if (!slots[e.guard].bits) {
            continue;
        }
        if (e.kind == IROHA_COMMIT || e.kind == IROHA_EVENT) {
            if (ev->sink) {
                if (e.kind == IROHA_EVENT && !iroha_event_ready(fn, slots, e.value)) {
                    return IROHA_PARTIAL;
                }
                ev->sink(ev->context, i, ev->iteration, slots);
            }
            if (fn->regions && e.kind == IROHA_EVENT) {
                Iroha_Expression event = iroha_expression_at(fn, e.value);
                if (event.op == IROHA_OP_EVENT || event.op == IROHA_OP_REPEAT ||
                    (event.op == IROHA_OP_EFFECT &&
                     (event.kind == IROHA_KEY_FAULT || event.kind == IROHA_KEY_TRAP))) {
                    return IROHA_NO_EXIT;
                }
            }
            continue;
        }
        if (!slots[e.address].width || !slots[e.fault].width ||
            (e.segment && !slots[e.segment].width)) {
            return IROHA_PARTIAL;
        }
        if (e.value && !slots[e.fault].bits) {
            uint32_t id = e.value;
            for (uint32_t j = 0; j < e.lanes; ++j) {
                if (j) {
                    id = iroha_unpack_id(values, j);
                }
                if (id > fn->count ||
                    (!slots[id].width && (e.kind != IROHA_STORE || !slots[id].bits))) {
                    return IROHA_PARTIAL;
                }
                if (iroha_unassigned_value(slots[id])) {
                    return IROHA_UNASSIGNED;
                }
            }
        }
        if (ev->sink) {
            ev->sink(ev->context, i, ev->iteration, slots);
        } else if (fn->regions && e.kind == IROHA_STORE && !slots[e.fault].bits) {
            return IROHA_PARTIAL;
        }
        if (fn->regions && slots[e.fault].bits) {
            return IROHA_NO_EXIT;
        }
    }
    return iroha_evaluate_range(fn, ev, first, last, ordered);
}

static uint32_t iroha_evaluate_block(const Iroha_Function *fn, Iroha_Evaluation *ev,
                                     uint32_t region, uint32_t first, uint32_t last,
                                     uint32_t effect, uint32_t limit, uint64_t *budget);

static uint32_t iroha_evaluate_region(const Iroha_Function *fn, Iroha_Evaluation *ev,
                                      uint32_t region, Iroha_Region r, uint64_t *budget) {
    Iroha_Value *slots  = ev->slots;
    uint32_t     exits  = r.end - 2 * r.carries;
    uint32_t     commit = r.first_effect + r.effects;
    uint32_t     guard  = 0;
    int          nested = ev->region > region + 1;
    if (r.effects) {
        Iroha_Memory_Effect e = iroha_effect_at(fn, commit - 1, 0, NULL);
        if (e.kind == IROHA_COMMIT) {
            guard = e.guard;
            --commit;
        }
    }
    Iroha_Expression end = iroha_expression_at(fn, r.end);
    slots[r.end] = iroha_value(0, 1);
    if (!slots[end.z].width || !slots[r.guard].width) {
        return IROHA_PARTIAL;
    }
    if (!slots[end.z].bits) {
        return IROHA_NO_EXIT;
    }
    for (uint32_t id = exits; id < r.end; ++id) {
        Iroha_Phi p = iroha_phi(fn, r, id);
        if (!p.exit) {
            return IROHA_INVALID;
        }
        if (!ev->region) {
            slots[id] = slots[p.initial];
        }
    }
    if (!slots[r.guard].bits) {
        slots[r.end] = iroha_value(1, 1);
        return IROHA_OK;
    }
    if (!slots[r.first].width || !slots[r.last].width) {
        return IROHA_PARTIAL;
    }
    ev->iteration = slots[r.first].bits;
    if (ev->region) {
        ev->iteration = slots[r.index].bits;
    }
    uint64_t last = slots[r.last].bits;
    while (last != UINT64_MAX && ev->iteration <= last) {
        if (!nested) {
            slots[r.index] = iroha_value(ev->iteration, IROHA_UNSIZED);
            if (!*budget) {
                ev->region = region + 1;
                return IROHA_LIMIT;
            }
            --*budget;
            ev->region = 0;
            for (uint32_t id = exits; id < r.end; ++id) {
                Iroha_Expression x = iroha_expression_at(fn, id);
                slots[x.x] = slots[id];
            }
        }
        uint32_t status = iroha_evaluate_block(fn, ev, region + 1, r.index + 1, exits - 1,
                                               r.first_effect, commit, budget);
        nested = 0;
        if (status != IROHA_OK) {
            return status;
        }
        if (!slots[r.completion].width || (guard && !slots[guard].width)) {
            return IROHA_PARTIAL;
        }
        if (!slots[r.completion].bits) {
            return IROHA_NO_EXIT;
        }
        for (uint32_t id = exits; id < r.end; id += 2) {
            Iroha_Expression value = iroha_expression_at(fn, id);
            Iroha_Expression mask  = iroha_expression_at(fn, id + 1);
            Iroha_Value      next  = slots[value.y];
            if (value.kind && (!slots[mask.y].width ||
                               (slots[mask.y].bits && !next.width && !next.bits))) {
                return IROHA_PARTIAL;
            }
        }
        for (uint32_t id = exits; id < r.end; ++id) {
            slots[id] = slots[iroha_expression_at(fn, id).y];
        }
        if (guard && slots[guard].bits && ev->sink) {
            ev->sink(ev->context, commit, ev->iteration, slots);
        }
        if (ev->iteration == last) {
            break;
        }
        ++ev->iteration;
    }
    slots[r.end] = iroha_value(1, 1);
    return IROHA_OK;
}

static uint32_t iroha_evaluate_block(const Iroha_Function *fn, Iroha_Evaluation *ev,
                                     uint32_t region, uint32_t first, uint32_t last,
                                     uint32_t effect, uint32_t limit, uint64_t *budget) {
    uint64_t outer = ev->iteration;
    if (first == 1) {
        outer = 0;
    }
    for (; region < fn->regions; ++region) {
        Iroha_Region r = IrohaRegion(fn, region);
        if (r.index > last) {
            break;
        }
        if (!r.index || r.end > last || r.first_effect + r.effects > limit) {
            return IROHA_INVALID;
        }
        if (r.end < first) {
            continue;
        }
        if (r.index < first || r.first_effect < effect) {
            return IROHA_INVALID;
        }
        if (ev->region) {
            if (r.end < IrohaRegion(fn, ev->region - 1).index) {
                continue;
            }
        } else {
            uint32_t status = iroha_evaluate_part(fn, ev, first, r.index - 1, effect, r.first_effect);
            if (status != IROHA_OK) {
                return status;
            }
        }
        uint32_t status = iroha_evaluate_region(fn, ev, region, r, budget);
        if (status != IROHA_OK) {
            return status;
        }
        ev->region    = 0;
        ev->iteration = outer;
        first         = r.end + 1;
        effect        = r.first_effect + r.effects;
    }
    return iroha_evaluate_part(fn, ev, first, last, effect, limit);
}

uint32_t IrohaEvaluateSteps(const Iroha_Function *fn, Iroha_Evaluation *ev, uint64_t iterations) {
    if (!iroha_function_valid(fn) || !ev || ev->region > fn->regions) {
        return IROHA_INVALID;
    }
    if (ev->count && (!ev->inputs || (fn->regions && !iroha_valid_inputs(ev->inputs, ev->count)))) {
        return IROHA_INVALID;
    }
    Iroha_Value *slots = ev->slots;
    if (!slots || ev->capacity <= fn->count) {
        return IROHA_NEED_RESULT;
    }
    slots[0] = (Iroha_Value){0};
    if (fn->regions) {
        slots[fn->completion] = iroha_value(0, 1);
    }
    uint32_t status = iroha_evaluate_block(fn, ev, 0, 1, fn->count, 0, fn->effects, &iterations);
    if (status != IROHA_OK) {
        return status;
    }
    if (!slots[fn->completion].width) {
        return IROHA_PARTIAL;
    }
    if (!slots[fn->completion].bits) {
        return IROHA_NO_EXIT;
    }
    for (uint32_t i = 0; i < fn->outputs; ++i) {
        uint32_t lane = 0;
        Iroha_Output out;
        do {
            out = iroha_output_at(fn, i, lane);
            if (out.status != IROHA_OK) {
                return out.status;
            }
            if (!slots[out.written].width || !slots[out.mask].width ||
                !slots[out.defined].width || (slots[out.defined].bits && !slots[out.value].width)) {
                return IROHA_PARTIAL;
            }
            if (slots[out.written].bits && slots[out.mask].bits && !slots[out.defined].bits &&
                iroha_unassigned_value(slots[out.value])) {
                status = IROHA_UNASSIGNED;
            }
        } while (++lane < out.lanes);
    }
    return status;
}

static unsigned iroha_byte_form_plan(const Iroha_Instruction *inst) {
    return iroha_byte_plan(iroha_byte_descriptor(IrohaBaseForm(inst), IrohaEncodingIndex(inst)));
}

static unsigned iroha_byte_address_lanes(unsigned form) {
    Iroha_Instruction inst = {.form = (uint16_t)form};
    Iroha_Byte_State state = {0};
    iroha_byte_layout_fields(&state, iroha_byte_plan_layout[iroha_byte_form_plan(&inst)]);
    if (!state.vsib) {
        return 1;
    }
    unsigned bits = IrohaRegisterWidth(iroha_byte_vsib_register[state.vsib]);
    unsigned flags = iroha_byte_index_flags(IrohaBaseForm(&inst), state.vsib);
    if (flags & IROHA_OPERAND_QWORD_INDEX) {
        return bits / 64;
    }
    return bits / 32;
}

static int iroha_word_layout(Iroha_Context *ctx, Iroha_Step *step, Iroha_Decode_Info *info) {
    const Iroha_Instruction *inst = &step->instruction;
    unsigned base     = IrohaBaseForm(inst);
    unsigned encoding = IrohaEncodingIndex(inst);
    unsigned slot     = iroha_word_slot(iroha_op_first(base) + encoding);
    unsigned program  = iroha_word_program(IROHA_RANK(word_program, slot));
    unsigned space    = IrohaMap(inst, encoding).space;
    unsigned shape    = iroha_shape_offsets(base);
    unsigned count    = iroha_header_operands[iroha_header(base)];
    Iroha_Encoding_Info enc = IrohaEncoding(inst, encoding);
    uint32_t fixed = enc.mask | enc.should_mask;
    uint32_t seed  = enc.match | enc.should_match | (iroha_word_defaults(space) & ~fixed);
    uint32_t mask  = iroha_word_selector_masks[iroha_word_selector[program]];
    if (ctx->arch == IROHA_ARM) {
        ctx->vl = 1;
        ctx->bitness = 64;
        if (space != IROHA_SPACE_ARM_A64) {
            ctx->bitness = 32;
        }
    }
    if (ctx->arch == IROHA_RISCV) {
        if (!iroha_word_supported(ctx, base)) {
            if (ctx->bitness == 32) {
                ctx->bitness = 64;
            } else {
                ctx->bitness = 32;
            }
        }
        ctx->vl   = 8;
        ctx->vsew = 2;
    }
    unsigned vectors = 0;
    unsigned regs[IROHA_MAX_OPERANDS] = {0};
    for (unsigned i = 0; i < count; ++i) {
        unsigned row   = iroha_word_operand(base, encoding, i);
        unsigned id    = iroha_shape_id(shape, i);
        unsigned flags = iroha_role_flags[iroha_shape_role(id)];
        mask |= iroha_wo_mask[iroha_wo_width(row)] | iroha_wo_mask[iroha_wo_stride(row)];
        if (flags & IROHA_REGISTER_OP) {
            regs[i] = iroha_wo_value(row);
        }
        if (flags & IROHA_VECTOR_OP) {
            vectors |= 1u << i;
        }
    }
    mask &= ~fixed;
    uint32_t taken = fixed | mask;
    for (unsigned i = 0; i < count; ++i) {
        if (regs[i] && !(taken & iroha_wo_mask[regs[i]])) {
            iroha_word_scatter(ctx, regs[i], i + 1, &seed, &taken);
        }
    }
    unsigned first = ctx->vsew;
    unsigned last  = first + (first == 2);
    uint32_t change = 0;
    do {
        uint32_t word = seed ^ change;
        for (ctx->vsew = first; ctx->vsew <= last; ++ctx->vsew) {
            if (iroha_word_check(ctx, slot, word, NULL) ||
                iroha_word_operands(ctx, base, slot, word, info)) {
                continue;
            }
            unsigned pending = vectors;
            while (pending && info->operands[iroha_first_bit(pending)].width) {
                pending &= pending - 1;
            }
            if (!pending) {
                step->fields.bitness = ctx->bitness;
                step->fields.word    = word;
                step->count          = count;
                return 1;
            }
        }
        change = (change - mask) & mask;
    } while (change);
    return 0;
}

Iroha_Function IrohaSymbolicForm(int iform, const Iroha_Query *query,
                                 const Iroha_Location *requested, uint32_t count,
                                 const Iroha_Workspace *workspace) {
    Iroha_Function fn = iroha_build(iform, NULL, 1, query, requested, count, workspace, NULL, 0, 0);
    if (!query || !query->width || query->operand_count || query->count || query->lanes) {
        return fn;
    }
    if (fn.status != IROHA_PARTIAL && !(fn.status == IROHA_LIMIT && count && !query->limit)) {
        return fn;
    }
    Iroha_Instruction inst = {.form = (uint16_t)iform};
    unsigned arch = iroha_header_arch[iroha_header(IrohaBaseForm(&inst))];
    if (arch == IROHA_BYTE_ARCH) {
        Iroha_Query q = *query;
        unsigned plan  = iroha_byte_form_plan(&inst);
        unsigned index = iroha_preset_width[iroha_byte_plan_group[plan]];
        unsigned sizes = iroha_preset_sizes[index];
        if (sizes && !(sizes & (sizes - 1))) {
            q.width = sizes;
        } else if (!(q.width & sizes) && (sizes & 32)) {
            q.width = 32;
        }
        if (!(iroha_preset_modes[index] & 64)) {
            if (!q.address_width || q.address_width == 64) {
                q.address_width = 32;
            }
            if (!q.stack_width || q.stack_width == 64) {
                q.stack_width = 32;
            }
        }
        Iroha_Input selector = {IrohaField(0, IROHA_SYM_MVEX_SSS), {0, 3}};
        if (IrohaMap(&inst, IrohaEncodingIndex(&inst)).space == IROHA_SPACE_X86_MVEX) {
            q.inputs = &selector;
            q.count  = 1;
        }
        fn = iroha_build(iform, NULL, 1, &q, requested, count, workspace, NULL, fn.scratch_words, 0);
        fn.layout.width = q.width;
        return fn;
    }
    Iroha_Context ctx = {.arch = arch, .bitness = 64};
    if (query->width == 32) {
        ctx.bitness = 32;
    }
    Iroha_Decode_Info info = {0};
    Iroha_Operand_View dimensions[IROHA_MAX_OPERANDS] = {0};
    Iroha_Step step = {.instruction = inst, .operands = dimensions};
    if (!iroha_word_layout(&ctx, &step, &info)) {
        return fn;
    }
    Iroha_Query q = *query;
    q.width = ctx.bitness;
    for (unsigned i = 0; i < step.count; ++i) {
        const Iroha_Operand_View *op = info.operands + i;
        if (!op->immediate) {
            dimensions[i].width   = op->width;
            dimensions[i].lanes   = op->lanes;
            dimensions[i].address = op->address;
        }
    }
    fn = iroha_build(iform, NULL, 1, &q, requested, count, workspace, &step, fn.scratch_words, 0);
    if (fn.status == IROHA_PARTIAL || (fn.status == IROHA_LIMIT && !query->limit)) {
        step.operands = info.operands;
        fn = iroha_build(iform, NULL, 1, &q, requested, count, workspace, &step, fn.scratch_words, 0);
        fn.layout.bound = 1;
    }
    fn.layout.word  = step.fields.word;
    fn.layout.width = ctx.bitness;
    fn.layout.vl    = ctx.vl;
    fn.layout.vsew  = ctx.vsew;
    return fn;
}
