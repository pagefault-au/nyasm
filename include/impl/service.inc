// Iroha instruction database
// The generator compiled me from the Iroha Instruction Database!
// Please don't edit me directly!  >//w//<
// Copyright (c) 2026 pushfq, anakatt, and contributors
// Database tables adapted for C by the Iroha generator.
// SPDX-License-Identifier: CC-BY-4.0
// https://creativecommons.org/licenses/by/4.0/


typedef enum Iroha_Service {
    IROHA_SERVICE_NONE                           = 0,
    IROHA_SERVICE_X86_VM_EXIT                    = 3635,
    IROHA_SERVICE_X86_VM_ENTRY_LOAD              = 3636,
    IROHA_SERVICE_X86_VM_ENTRY_INJECT            = 3637,
    IROHA_SERVICE_X86_VMCS_LOAD                  = 3638,
    IROHA_SERVICE_X86_VMCS_CLEAR                 = 3639,
    IROHA_SERVICE_X86_VMCS_LINK_READ             = 3640,
    IROHA_SERVICE_X86_VMCS_LINK_WRITE            = 3641,
    IROHA_SERVICE_X86_SMM_VM_EXIT                = 3642,
    IROHA_SERVICE_X86_SEND_IPI                   = 3643,
    IROHA_SERVICE_X86_SMX_LEAF                   = 3644,
    IROHA_SERVICE_X86_SMX_SIGNAL                 = 3645,
    IROHA_SERVICE_X86_ENCLS_LEAF                 = 3646,
    IROHA_SERVICE_X86_ENCLU_LEAF                 = 3647,
    IROHA_SERVICE_X86_ENCLV_LEAF                 = 3648,
    IROHA_SERVICE_X86_SEAMOPS_LEAF               = 3649,
    IROHA_SERVICE_X86_SEAM_RETURN                = 3650,
    IROHA_SERVICE_X86_SEAM_ENTER                 = 3651,
    IROHA_SERVICE_X86_SVM_EXIT                   = 3652,
    IROHA_SERVICE_X86_VMRUN_INJECT               = 3653,
    IROHA_SERVICE_X86_SKINIT_MEASURE             = 3654,
    IROHA_SERVICE_X86_GUEST_TRANSLATE            = 3655,
    IROHA_SERVICE_X86_NESTED_TRANSLATE           = 3656,
    IROHA_SERVICE_X86_RMPOPT                     = 3657,
    IROHA_SERVICE_X86_DUAL_MONITOR_ACTIVATE      = 3658,
    IROHA_SERVICE_X86_IA64_ENTER                 = 3659,
    IROHA_SERVICE_X86_NEXGEN_HYPERCODE_CALL      = 3660,
    IROHA_SERVICE_X86_NEXGEN_MORTAL_RETURN       = 3661,
    IROHA_SERVICE_X86_NEXGEN_MORTAL_EXCEPTION    = 3662,
    IROHA_SERVICE_X86_UDBG_READ                  = 3663,
    IROHA_SERVICE_X86_UDBG_WRITE                 = 3664,
    IROHA_SERVICE_X86_SUPERSTATE_V_CALL          = 3665,
    IROHA_SERVICE_X86_KNC_GATHER_SUBSET          = 3666,
    IROHA_SERVICE_ARM_ATOM64_STORE_WITH_RESPONSE = 4989,
    IROHA_SERVICE_ARM_LD64_TRANSLATION           = 5055,
    IROHA_SERVICE_ARM_CTL64_GIC                  = 7237,
    IROHA_SERVICE_ARM_CTL64_TRANSLATE            = 7238,
    IROHA_SERVICE_ARM_CTL64_TRACE                = 7242,
    IROHA_SERVICE_ARM_CTL64_FETCH_OVERLAY        = 7245,
    IROHA_SERVICE_ARM_UNPRIVILEGED_TRANSLATION   = 8381,
    IROHA_SERVICE_ARM_BROADCAST_EVENT            = 8445,
    IROHA_SERVICE_ARM_PHYSICAL_SERROR            = 8446,
    IROHA_SERVICE_ARM_IMPLEMENTATION_PAC         = 8573,
    IROHA_SERVICE_RISCV_CV_EVENT_WAITING         = 10002,
} Iroha_Service;
