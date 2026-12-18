// Iroha instruction database
// The generator compiled me from the Iroha Instruction Database!
// Please don't edit me directly!  >//w//<
// Copyright (c) 2026 pushfq, anakatt, and contributors
// Database tables adapted for C by the Iroha generator.
// SPDX-License-Identifier: CC-BY-4.0
// https://creativecommons.org/licenses/by/4.0/


typedef enum Iroha_Service {
    IROHA_SERVICE_NONE                           = 0,
    IROHA_SERVICE_X86_VM_EXIT                    = 3070,
    IROHA_SERVICE_X86_VM_ENTRY_CHECK             = 3071,
    IROHA_SERVICE_X86_VM_ENTRY_LOAD              = 3072,
    IROHA_SERVICE_X86_VMCS_LOAD                  = 3073,
    IROHA_SERVICE_X86_VMCS_CLEAR                 = 3074,
    IROHA_SERVICE_X86_VMCS_LINK_READ             = 3075,
    IROHA_SERVICE_X86_VMCS_LINK_WRITE            = 3076,
    IROHA_SERVICE_X86_SMM_VM_EXIT                = 3077,
    IROHA_SERVICE_X86_SEND_IPI                   = 3078,
    IROHA_SERVICE_X86_SMX_LEAF                   = 3079,
    IROHA_SERVICE_X86_SMX_SIGNAL                 = 3080,
    IROHA_SERVICE_X86_ENCLS_LEAF                 = 3081,
    IROHA_SERVICE_X86_ENCLU_LEAF                 = 3082,
    IROHA_SERVICE_X86_ENCLV_LEAF                 = 3083,
    IROHA_SERVICE_X86_SEAMOPS_LEAF               = 3084,
    IROHA_SERVICE_X86_SEAM_RETURN                = 3085,
    IROHA_SERVICE_X86_SEAM_ENTER                 = 3086,
    IROHA_SERVICE_X86_SVM_EXIT                   = 3087,
    IROHA_SERVICE_X86_SVM_HOST_SAVE              = 3088,
    IROHA_SERVICE_X86_VMRUN_CONTROLS_REFUSED     = 3089,
    IROHA_SERVICE_X86_VMRUN_CONTROLS             = 3090,
    IROHA_SERVICE_X86_VMRUN_INJECT               = 3091,
    IROHA_SERVICE_X86_SKINIT_MEASURE             = 3092,
    IROHA_SERVICE_X86_GUEST_TRANSLATE            = 3093,
    IROHA_SERVICE_X86_NESTED_TRANSLATE           = 3094,
    IROHA_SERVICE_X86_RMPOPT                     = 3095,
    IROHA_SERVICE_X86_DUAL_MONITOR_ACTIVATE      = 3096,
    IROHA_SERVICE_X86_IA64_ENTER                 = 3097,
    IROHA_SERVICE_X86_NEXGEN_HYPERCODE_CALL      = 3098,
    IROHA_SERVICE_X86_NEXGEN_MORTAL_RETURN       = 3099,
    IROHA_SERVICE_X86_NEXGEN_MORTAL_EXCEPTION    = 3100,
    IROHA_SERVICE_X86_UDBG_READ                  = 3101,
    IROHA_SERVICE_X86_UDBG_WRITE                 = 3102,
    IROHA_SERVICE_X86_SUPERSTATE_V_CALL          = 3103,
    IROHA_SERVICE_X86_KNC_GATHER_SUBSET          = 3104,
    IROHA_SERVICE_ARM_ATOM64_STORE_WITH_RESPONSE = 4509,
    IROHA_SERVICE_ARM_LD64_TRANSLATION           = 4576,
    IROHA_SERVICE_ARM_CTL64_BROADCAST_EVENT      = 6777,
    IROHA_SERVICE_ARM_CTL64_PHYSICAL_SERROR      = 6789,
    IROHA_SERVICE_ARM_CTL64_GIC                  = 6825,
    IROHA_SERVICE_ARM_CTL64_TRANSLATE            = 6826,
    IROHA_SERVICE_ARM_CTL64_TRACE                = 6830,
    IROHA_SERVICE_ARM_CTL64_FETCH_OVERLAY        = 6833,
    IROHA_SERVICE_ARM_IMPLEMENTATION_PAC         = 8013,
    IROHA_SERVICE_RISCV_CV_EVENT_WAITING         = 9433,
} Iroha_Service;
