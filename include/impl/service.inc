// Iroha instruction database
// The generator compiled me from the Iroha Instruction Database!
// Please don't edit me directly!  >//w//<
// Copyright (c) 2026 pushfq, anakatt, and contributors
// Database tables adapted for C by the Iroha generator.
// SPDX-License-Identifier: CC-BY-4.0
// https://creativecommons.org/licenses/by/4.0/


typedef enum Iroha_Service {
    IROHA_SERVICE_NONE                           = 0,
    IROHA_SERVICE_X86_VM_EXIT                    = 3096,
    IROHA_SERVICE_X86_VM_ENTRY_CHECK             = 3097,
    IROHA_SERVICE_X86_VM_ENTRY_LOAD              = 3098,
    IROHA_SERVICE_X86_VMCS_LOAD                  = 3099,
    IROHA_SERVICE_X86_VMCS_CLEAR                 = 3100,
    IROHA_SERVICE_X86_VMCS_LINK_READ             = 3101,
    IROHA_SERVICE_X86_VMCS_LINK_WRITE            = 3102,
    IROHA_SERVICE_X86_SMM_VM_EXIT                = 3103,
    IROHA_SERVICE_X86_SEND_IPI                   = 3104,
    IROHA_SERVICE_X86_SMX_LEAF                   = 3105,
    IROHA_SERVICE_X86_SMX_SIGNAL                 = 3106,
    IROHA_SERVICE_X86_ENCLS_LEAF                 = 3107,
    IROHA_SERVICE_X86_ENCLU_LEAF                 = 3108,
    IROHA_SERVICE_X86_ENCLV_LEAF                 = 3109,
    IROHA_SERVICE_X86_SEAMOPS_LEAF               = 3110,
    IROHA_SERVICE_X86_SEAM_RETURN                = 3111,
    IROHA_SERVICE_X86_SEAM_ENTER                 = 3112,
    IROHA_SERVICE_X86_SVM_EXIT                   = 3113,
    IROHA_SERVICE_X86_SVM_HOST_SAVE              = 3114,
    IROHA_SERVICE_X86_VMRUN_CONTROLS_REFUSED     = 3115,
    IROHA_SERVICE_X86_VMRUN_CONTROLS             = 3116,
    IROHA_SERVICE_X86_VMRUN_INJECT               = 3117,
    IROHA_SERVICE_X86_SKINIT_MEASURE             = 3118,
    IROHA_SERVICE_X86_GUEST_TRANSLATE            = 3119,
    IROHA_SERVICE_X86_NESTED_TRANSLATE           = 3120,
    IROHA_SERVICE_X86_RMPOPT                     = 3121,
    IROHA_SERVICE_X86_DUAL_MONITOR_ACTIVATE      = 3122,
    IROHA_SERVICE_X86_IA64_ENTER                 = 3123,
    IROHA_SERVICE_X86_NEXGEN_HYPERCODE_CALL      = 3124,
    IROHA_SERVICE_X86_NEXGEN_MORTAL_RETURN       = 3125,
    IROHA_SERVICE_X86_NEXGEN_MORTAL_EXCEPTION    = 3126,
    IROHA_SERVICE_X86_UDBG_READ                  = 3127,
    IROHA_SERVICE_X86_UDBG_WRITE                 = 3128,
    IROHA_SERVICE_X86_SUPERSTATE_V_CALL          = 3129,
    IROHA_SERVICE_X86_KNC_GATHER_SUBSET          = 3130,
    IROHA_SERVICE_ARM_ATOM64_STORE_WITH_RESPONSE = 4534,
    IROHA_SERVICE_ARM_LD64_TRANSLATION           = 4601,
    IROHA_SERVICE_ARM_CTL64_BROADCAST_EVENT      = 6802,
    IROHA_SERVICE_ARM_CTL64_PHYSICAL_SERROR      = 6814,
    IROHA_SERVICE_ARM_CTL64_GIC                  = 6850,
    IROHA_SERVICE_ARM_CTL64_TRANSLATE            = 6851,
    IROHA_SERVICE_ARM_CTL64_TRACE                = 6855,
    IROHA_SERVICE_ARM_CTL64_FETCH_OVERLAY        = 6858,
    IROHA_SERVICE_ARM_IMPLEMENTATION_PAC         = 8038,
    IROHA_SERVICE_RISCV_CV_EVENT_WAITING         = 9458,
} Iroha_Service;
