// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vomnibus_mmu.h for the primary calling header

#include "Vomnibus_mmu__pch.h"

VL_ATTR_COLD void Vomnibus_mmu___024root___eval_static(Vomnibus_mmu___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_mmu___024root___eval_static\n"); );
    Vomnibus_mmu__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.__Vtrigprevexpr___TOP__clk__0 = vlSelfRef.__VprimaryPorts.clk;
    vlSelfRef.__Vtrigprevexpr___TOP__rst_n__0 = vlSelfRef.__VprimaryPorts.rst_n;
    vlSelfRef.__Vtrigprevexpr___TOP__tlb_we__0 = vlSelfRef.__VprimaryPorts.tlb_we;
    vlSelfRef.__Vtrigprevexpr___TOP__tlb_slot__0 = vlSelfRef.__VprimaryPorts.tlb_slot;
    vlSelfRef.__Vtrigprevexpr___TOP__cfg_gva_vpn__0 
        = vlSelfRef.__VprimaryPorts.cfg_gva_vpn;
    vlSelfRef.__Vtrigprevexpr___TOP__cfg_hpa_ppn__0 
        = vlSelfRef.__VprimaryPorts.cfg_hpa_ppn;
    vlSelfRef.__Vtrigprevexpr___TOP__cfg_is_jit_code__0 
        = vlSelfRef.__VprimaryPorts.cfg_is_jit_code;
    vlSelfRef.__Vtrigprevexpr___TOP__cfg_valid__0 = vlSelfRef.__VprimaryPorts.cfg_valid;
    vlSelfRef.__Vtrigprevexpr___TOP__mem_req_valid__0 
        = vlSelfRef.__VprimaryPorts.mem_req_valid;
    vlSelfRef.__Vtrigprevexpr___TOP__mem_is_write__0 
        = vlSelfRef.__VprimaryPorts.mem_is_write;
    vlSelfRef.__Vtrigprevexpr___TOP__guest_vaddr__0 
        = vlSelfRef.__VprimaryPorts.guest_vaddr;
    vlSelfRef.__Vtrigprevexpr___TOP__clk__1 = vlSelfRef.__VprimaryPorts.clk;
    vlSelfRef.__Vtrigprevexpr___TOP__rst_n__1 = vlSelfRef.__VprimaryPorts.rst_n;
}

VL_ATTR_COLD void Vomnibus_mmu___024root___eval_initial(Vomnibus_mmu___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_mmu___024root___eval_initial\n"); );
    Vomnibus_mmu__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vomnibus_mmu___024root___dump_triggers__stl(const ::VlUnpacked<::QData/*63:0*/, 1> &triggers, const ::std::string &tag);
#endif  // VL_DEBUG
VL_ATTR_COLD bool Vomnibus_mmu___024root___trigger_anySet__stl(const ::VlUnpacked<::QData/*63:0*/, 1> &in);
VL_ATTR_COLD void Vomnibus_mmu___024root___stl_comb__TOP__0(Vomnibus_mmu___024root* vlSelf);

VL_ATTR_COLD bool Vomnibus_mmu___024root___eval_stl(Vomnibus_mmu___024root* vlSelf, ::CData/*0:0*/ firstIteration) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_mmu___024root___eval_stl\n"); );
    Vomnibus_mmu__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    ::CData/*0:0*/ __VstlExecute;
    // Body
    vlSelfRef.__VstlTriggered[0U] = ((0xfffffffffffffffeULL 
                                      & vlSelfRef.__VstlTriggered[0U]) 
                                     | (::IData)((::IData)(firstIteration)));
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vomnibus_mmu___024root___dump_triggers__stl(vlSelfRef.__VstlTriggered, "stl"s);
    }
#endif
    __VstlExecute = Vomnibus_mmu___024root___trigger_anySet__stl(vlSelfRef.__VstlTriggered);
    if (__VstlExecute) {
        {
            // Inlined CFunc: _eval_body__stl
            if ((((1ULL & vlSelfRef.__VstlTriggered[0U])) != 0ULL)) {
                Vomnibus_mmu___024root___stl_comb__TOP__0(vlSelf);
            }
        }
    }
    return (__VstlExecute);
}

VL_ATTR_COLD void Vomnibus_mmu___024root___eval_dump_triggers__stl(Vomnibus_mmu___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_mmu___024root___eval_dump_triggers__stl\n"); );
    Vomnibus_mmu__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
#ifdef VL_DEBUG
    Vomnibus_mmu___024root___dump_triggers__stl(vlSelfRef.__VstlTriggered, "stl"s);
#endif
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vomnibus_mmu___024root___dump_triggers__ico(const ::VlUnpacked<::QData/*63:0*/, 2> &triggers, const ::std::string &tag);
#endif  // VL_DEBUG

VL_ATTR_COLD void Vomnibus_mmu___024root___eval_dump_triggers__ico(Vomnibus_mmu___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_mmu___024root___eval_dump_triggers__ico\n"); );
    Vomnibus_mmu__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
#ifdef VL_DEBUG
    Vomnibus_mmu___024root___dump_triggers__ico(vlSelfRef.__VicoTriggered, "ico"s);
#endif
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vomnibus_mmu___024root___dump_triggers__act(const ::VlUnpacked<::QData/*63:0*/, 1> &triggers, const ::std::string &tag);
#endif  // VL_DEBUG

VL_ATTR_COLD void Vomnibus_mmu___024root___eval_dump_triggers__act(Vomnibus_mmu___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_mmu___024root___eval_dump_triggers__act\n"); );
    Vomnibus_mmu__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
#ifdef VL_DEBUG
    Vomnibus_mmu___024root___dump_triggers__act(vlSelfRef.__VactTriggered, "act"s);
#endif
}

VL_ATTR_COLD void Vomnibus_mmu___024root___eval_dump_triggers__nba(Vomnibus_mmu___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_mmu___024root___eval_dump_triggers__nba\n"); );
    Vomnibus_mmu__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
#ifdef VL_DEBUG
    Vomnibus_mmu___024root___dump_triggers__act(vlSelfRef.__VnbaTriggered, "nba"s);
#endif
}

VL_ATTR_COLD void Vomnibus_mmu___024root___eval_dump_triggers__obs(Vomnibus_mmu___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_mmu___024root___eval_dump_triggers__obs\n"); );
    Vomnibus_mmu__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

VL_ATTR_COLD void Vomnibus_mmu___024root___eval_dump_triggers__react(Vomnibus_mmu___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_mmu___024root___eval_dump_triggers__react\n"); );
    Vomnibus_mmu__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

VL_ATTR_COLD void Vomnibus_mmu___024root___eval_final(Vomnibus_mmu___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_mmu___024root___eval_final\n"); );
    Vomnibus_mmu__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vomnibus_mmu___024root___dump_triggers__stl(const ::VlUnpacked<::QData/*63:0*/, 1> &triggers, const ::std::string &tag) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_mmu___024root___dump_triggers__stl\n"); );
    // Body
    if ((1U & (~ (::IData)(Vomnibus_mmu___024root___trigger_anySet__stl(triggers))))) {
        VL_DBG_MSGS("         No '" + tag + "' region triggers active\n");
    }
    if ((1U & (::IData)(triggers[0U]))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 0 is active: Internal 'stl' trigger - first iteration\n");
    }
}
#endif  // VL_DEBUG

VL_ATTR_COLD bool Vomnibus_mmu___024root___trigger_anySet__stl(const ::VlUnpacked<::QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_mmu___024root___trigger_anySet__stl\n"); );
    // Locals
    ::IData/*31:0*/ n;
    // Body
    n = 0U;
    do {
        if (in[n]) {
            return (1U);
        }
        n = ((::IData)(1U) + n);
    } while ((1U > n));
    return (0U);
}

VL_ATTR_COLD void Vomnibus_mmu___024root___stl_comb__TOP__0(Vomnibus_mmu___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_mmu___024root___stl_comb__TOP__0\n"); );
    Vomnibus_mmu__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    ::CData/*3:0*/ __Vdfg_Regularize_178;
    __Vdfg_Regularize_178 = 0;
    ::CData/*1:0*/ __Vdfg_Regularize_179;
    __Vdfg_Regularize_179 = 0;
    ::CData/*1:0*/ __Vdfg_Regularize_180;
    __Vdfg_Regularize_180 = 0;
    ::CData/*1:0*/ __Vdfg_Regularize_181;
    __Vdfg_Regularize_181 = 0;
    ::CData/*1:0*/ __Vdfg_Regularize_182;
    __Vdfg_Regularize_182 = 0;
    ::CData/*1:0*/ __Vdfg_Regularize_183;
    __Vdfg_Regularize_183 = 0;
    ::CData/*1:0*/ __Vdfg_Regularize_184;
    __Vdfg_Regularize_184 = 0;
    ::CData/*7:0*/ __Vdfg_Regularize_185;
    __Vdfg_Regularize_185 = 0;
    // Body
    __Vdfg_Regularize_179 = ((- (::IData)((::IData)(vlSelfRef.__VprimaryPorts.mem_req_valid))) 
                             & (((((vlSelfRef.__VprimaryPorts.guest_vaddr 
                                    >> 0x0000000cU) 
                                   == vlSelfRef.omnibus_mmu__DOT__tlb_gva_vpn[13U]) 
                                  << 1U) | ((vlSelfRef.__VprimaryPorts.guest_vaddr 
                                             >> 0x0000000cU) 
                                            == vlSelfRef.omnibus_mmu__DOT__tlb_gva_vpn[12U])) 
                                & ((::IData)(vlSelfRef.omnibus_mmu__DOT__tlb_valid) 
                                   >> 0x0000000cU)));
    __Vdfg_Regularize_180 = ((- (::IData)((::IData)(vlSelfRef.__VprimaryPorts.mem_req_valid))) 
                             & (((((vlSelfRef.__VprimaryPorts.guest_vaddr 
                                    >> 0x0000000cU) 
                                   == vlSelfRef.omnibus_mmu__DOT__tlb_gva_vpn[11U]) 
                                  << 1U) | ((vlSelfRef.__VprimaryPorts.guest_vaddr 
                                             >> 0x0000000cU) 
                                            == vlSelfRef.omnibus_mmu__DOT__tlb_gva_vpn[10U])) 
                                & ((::IData)(vlSelfRef.omnibus_mmu__DOT__tlb_valid) 
                                   >> 0x0000000aU)));
    __Vdfg_Regularize_181 = ((- (::IData)((::IData)(vlSelfRef.__VprimaryPorts.mem_req_valid))) 
                             & (((((vlSelfRef.__VprimaryPorts.guest_vaddr 
                                    >> 0x0000000cU) 
                                   == vlSelfRef.omnibus_mmu__DOT__tlb_gva_vpn[9U]) 
                                  << 1U) | ((vlSelfRef.__VprimaryPorts.guest_vaddr 
                                             >> 0x0000000cU) 
                                            == vlSelfRef.omnibus_mmu__DOT__tlb_gva_vpn[8U])) 
                                & ((::IData)(vlSelfRef.omnibus_mmu__DOT__tlb_valid) 
                                   >> 8U)));
    __Vdfg_Regularize_184 = ((- (::IData)((::IData)(vlSelfRef.__VprimaryPorts.mem_req_valid))) 
                             & (((((vlSelfRef.__VprimaryPorts.guest_vaddr 
                                    >> 0x0000000cU) 
                                   == vlSelfRef.omnibus_mmu__DOT__tlb_gva_vpn[15U]) 
                                  << 1U) | ((vlSelfRef.__VprimaryPorts.guest_vaddr 
                                             >> 0x0000000cU) 
                                            == vlSelfRef.omnibus_mmu__DOT__tlb_gva_vpn[14U])) 
                                & ((::IData)(vlSelfRef.omnibus_mmu__DOT__tlb_valid) 
                                   >> 0x0000000eU)));
    __Vdfg_Regularize_178 = ((- (::IData)((::IData)(vlSelfRef.__VprimaryPorts.mem_req_valid))) 
                             & (((::IData)(vlSelfRef.omnibus_mmu__DOT__tlb_valid) 
                                 >> 4U) & (((((vlSelfRef.__VprimaryPorts.guest_vaddr 
                                               >> 0x0000000cU) 
                                              == vlSelfRef.omnibus_mmu__DOT__tlb_gva_vpn[7U]) 
                                             << 3U) 
                                            | (((vlSelfRef.__VprimaryPorts.guest_vaddr 
                                                 >> 0x0000000cU) 
                                                == vlSelfRef.omnibus_mmu__DOT__tlb_gva_vpn[6U]) 
                                               << 2U)) 
                                           | ((((vlSelfRef.__VprimaryPorts.guest_vaddr 
                                                 >> 0x0000000cU) 
                                                == vlSelfRef.omnibus_mmu__DOT__tlb_gva_vpn[5U]) 
                                               << 1U) 
                                              | ((vlSelfRef.__VprimaryPorts.guest_vaddr 
                                                  >> 0x0000000cU) 
                                                 == vlSelfRef.omnibus_mmu__DOT__tlb_gva_vpn[4U])))));
    __Vdfg_Regularize_182 = ((- (::IData)((::IData)(vlSelfRef.__VprimaryPorts.mem_req_valid))) 
                             & (((((vlSelfRef.__VprimaryPorts.guest_vaddr 
                                    >> 0x0000000cU) 
                                   == vlSelfRef.omnibus_mmu__DOT__tlb_gva_vpn[3U]) 
                                  << 1U) | ((vlSelfRef.__VprimaryPorts.guest_vaddr 
                                             >> 0x0000000cU) 
                                            == vlSelfRef.omnibus_mmu__DOT__tlb_gva_vpn[2U])) 
                                & ((::IData)(vlSelfRef.omnibus_mmu__DOT__tlb_valid) 
                                   >> 2U)));
    __Vdfg_Regularize_183 = ((- (::IData)((::IData)(vlSelfRef.__VprimaryPorts.mem_req_valid))) 
                             & (((((vlSelfRef.__VprimaryPorts.guest_vaddr 
                                    >> 0x0000000cU) 
                                   == vlSelfRef.omnibus_mmu__DOT__tlb_gva_vpn[1U]) 
                                  << 1U) | ((vlSelfRef.__VprimaryPorts.guest_vaddr 
                                             >> 0x0000000cU) 
                                            == vlSelfRef.omnibus_mmu__DOT__tlb_gva_vpn[0U])) 
                                & (::IData)(vlSelfRef.omnibus_mmu__DOT__tlb_valid)));
    __Vdfg_Regularize_185 = (((::IData)(__Vdfg_Regularize_178) 
                              << 4U) | (((::IData)(__Vdfg_Regularize_182) 
                                         << 2U) | (::IData)(__Vdfg_Regularize_183)));
    vlSelfRef.omnibus_mmu__DOT__slot_match = ((((::IData)(__Vdfg_Regularize_184) 
                                                << 0x0000000eU) 
                                               | ((::IData)(__Vdfg_Regularize_179) 
                                                  << 0x0000000cU)) 
                                              | (((::IData)(__Vdfg_Regularize_180) 
                                                  << 0x0000000aU) 
                                                 | (((::IData)(__Vdfg_Regularize_181) 
                                                     << 8U) 
                                                    | (::IData)(__Vdfg_Regularize_185))));
    vlSelfRef.__VprimaryPorts.tlb_hit = (0U != (::IData)(vlSelfRef.omnibus_mmu__DOT__slot_match));
    vlSelfRef.__VprimaryPorts.smc_trap_valid = 0U;
    vlSelfRef.__VprimaryPorts.smc_trap_gpa = 0ULL;
    if ((::IData)((0U != (0x00ffU & (::IData)(vlSelfRef.omnibus_mmu__DOT__slot_match))))) {
        vlSelfRef.__VprimaryPorts.smc_trap_valid = 
            ((1U & (::IData)(vlSelfRef.omnibus_mmu__DOT__slot_match))
              ? ((::IData)(vlSelfRef.__VprimaryPorts.mem_is_write) 
                 & (::IData)(vlSelfRef.omnibus_mmu__DOT__tlb_is_jit_code))
              : ((2U & (::IData)(vlSelfRef.omnibus_mmu__DOT__slot_match))
                  ? ((::IData)(vlSelfRef.__VprimaryPorts.mem_is_write) 
                     & ((::IData)(vlSelfRef.omnibus_mmu__DOT__tlb_is_jit_code) 
                        >> 1U)) : ((4U & (::IData)(vlSelfRef.omnibus_mmu__DOT__slot_match))
                                    ? ((::IData)(vlSelfRef.__VprimaryPorts.mem_is_write) 
                                       & ((::IData)(vlSelfRef.omnibus_mmu__DOT__tlb_is_jit_code) 
                                          >> 2U)) : 
                                   ((8U & (::IData)(vlSelfRef.omnibus_mmu__DOT__slot_match))
                                     ? ((::IData)(vlSelfRef.__VprimaryPorts.mem_is_write) 
                                        & ((::IData)(vlSelfRef.omnibus_mmu__DOT__tlb_is_jit_code) 
                                           >> 3U)) : 
                                    ((0x00000010U & (::IData)(vlSelfRef.omnibus_mmu__DOT__slot_match))
                                      ? ((::IData)(vlSelfRef.__VprimaryPorts.mem_is_write) 
                                         & ((::IData)(vlSelfRef.omnibus_mmu__DOT__tlb_is_jit_code) 
                                            >> 4U))
                                      : ((0x00000020U 
                                          & (::IData)(vlSelfRef.omnibus_mmu__DOT__slot_match))
                                          ? ((::IData)(vlSelfRef.__VprimaryPorts.mem_is_write) 
                                             & ((::IData)(vlSelfRef.omnibus_mmu__DOT__tlb_is_jit_code) 
                                                >> 5U))
                                          : ((0x00000040U 
                                              & (::IData)(vlSelfRef.omnibus_mmu__DOT__slot_match))
                                              ? ((::IData)(vlSelfRef.__VprimaryPorts.mem_is_write) 
                                                 & ((::IData)(vlSelfRef.omnibus_mmu__DOT__tlb_is_jit_code) 
                                                    >> 6U))
                                              : ((::IData)(vlSelfRef.__VprimaryPorts.mem_is_write) 
                                                 & ((::IData)(vlSelfRef.omnibus_mmu__DOT__tlb_is_jit_code) 
                                                    >> 7U)))))))));
    } else if ((::IData)((0U != (0xff00U & (::IData)(vlSelfRef.omnibus_mmu__DOT__slot_match))))) {
        vlSelfRef.__VprimaryPorts.smc_trap_valid = 
            ((0x00000100U & (::IData)(vlSelfRef.omnibus_mmu__DOT__slot_match))
              ? ((::IData)(vlSelfRef.__VprimaryPorts.mem_is_write) 
                 & ((::IData)(vlSelfRef.omnibus_mmu__DOT__tlb_is_jit_code) 
                    >> 8U)) : ((0x00000200U & (::IData)(vlSelfRef.omnibus_mmu__DOT__slot_match))
                                ? ((::IData)(vlSelfRef.__VprimaryPorts.mem_is_write) 
                                   & ((::IData)(vlSelfRef.omnibus_mmu__DOT__tlb_is_jit_code) 
                                      >> 9U)) : ((0x00000400U 
                                                  & (::IData)(vlSelfRef.omnibus_mmu__DOT__slot_match))
                                                  ? 
                                                 ((::IData)(vlSelfRef.__VprimaryPorts.mem_is_write) 
                                                  & ((::IData)(vlSelfRef.omnibus_mmu__DOT__tlb_is_jit_code) 
                                                     >> 0x0aU))
                                                  : 
                                                 ((0x00000800U 
                                                   & (::IData)(vlSelfRef.omnibus_mmu__DOT__slot_match))
                                                   ? 
                                                  ((::IData)(vlSelfRef.__VprimaryPorts.mem_is_write) 
                                                   & ((::IData)(vlSelfRef.omnibus_mmu__DOT__tlb_is_jit_code) 
                                                      >> 0x0bU))
                                                   : 
                                                  ((0x00001000U 
                                                    & (::IData)(vlSelfRef.omnibus_mmu__DOT__slot_match))
                                                    ? 
                                                   ((::IData)(vlSelfRef.__VprimaryPorts.mem_is_write) 
                                                    & ((::IData)(vlSelfRef.omnibus_mmu__DOT__tlb_is_jit_code) 
                                                       >> 0x0cU))
                                                    : 
                                                   ((0x00002000U 
                                                     & (::IData)(vlSelfRef.omnibus_mmu__DOT__slot_match))
                                                     ? 
                                                    ((::IData)(vlSelfRef.__VprimaryPorts.mem_is_write) 
                                                     & ((::IData)(vlSelfRef.omnibus_mmu__DOT__tlb_is_jit_code) 
                                                        >> 0x0dU))
                                                     : 
                                                    ((0x00004000U 
                                                      & (::IData)(vlSelfRef.omnibus_mmu__DOT__slot_match))
                                                      ? 
                                                     ((::IData)(vlSelfRef.__VprimaryPorts.mem_is_write) 
                                                      & ((::IData)(vlSelfRef.omnibus_mmu__DOT__tlb_is_jit_code) 
                                                         >> 0x0eU))
                                                      : 
                                                     ((::IData)(vlSelfRef.__VprimaryPorts.mem_is_write) 
                                                      & ((::IData)(vlSelfRef.omnibus_mmu__DOT__tlb_is_jit_code) 
                                                         >> 0x0fU)))))))));
    }
    if (vlSelfRef.__VprimaryPorts.smc_trap_valid) {
        vlSelfRef.__VprimaryPorts.smc_trap_gpa = vlSelfRef.__VprimaryPorts.guest_vaddr;
    }
    vlSelfRef.__VprimaryPorts.host_paddr = ((0U != (::IData)(__Vdfg_Regularize_185))
                                             ? ((((1U 
                                                   & (::IData)(__Vdfg_Regularize_183))
                                                   ? vlSelfRef.omnibus_mmu__DOT__tlb_hpa_ppn[0U]
                                                   : 
                                                  ((2U 
                                                    & (::IData)(__Vdfg_Regularize_183))
                                                    ? vlSelfRef.omnibus_mmu__DOT__tlb_hpa_ppn[1U]
                                                    : 
                                                   ((1U 
                                                     & (::IData)(__Vdfg_Regularize_182))
                                                     ? vlSelfRef.omnibus_mmu__DOT__tlb_hpa_ppn[2U]
                                                     : 
                                                    ((2U 
                                                      & (::IData)(__Vdfg_Regularize_182))
                                                      ? vlSelfRef.omnibus_mmu__DOT__tlb_hpa_ppn[3U]
                                                      : 
                                                     ((1U 
                                                       & (::IData)(__Vdfg_Regularize_178))
                                                       ? vlSelfRef.omnibus_mmu__DOT__tlb_hpa_ppn[4U]
                                                       : 
                                                      ((2U 
                                                        & (::IData)(__Vdfg_Regularize_178))
                                                        ? vlSelfRef.omnibus_mmu__DOT__tlb_hpa_ppn[5U]
                                                        : 
                                                       ((4U 
                                                         & (::IData)(__Vdfg_Regularize_178))
                                                         ? vlSelfRef.omnibus_mmu__DOT__tlb_hpa_ppn[6U]
                                                         : vlSelfRef.omnibus_mmu__DOT__tlb_hpa_ppn[7U]))))))) 
                                                 << 0x0000000cU) 
                                                | (::QData)((::IData)(
                                                                      (0x00000fffU 
                                                                       & (::IData)(vlSelfRef.__VprimaryPorts.guest_vaddr)))))
                                             : ((- (::QData)((::IData)(
                                                                       (0U 
                                                                        != 
                                                                        (0x000000ffU 
                                                                         & ((::IData)(vlSelfRef.omnibus_mmu__DOT__slot_match) 
                                                                            >> 8U)))))) 
                                                & ((((1U 
                                                      & (::IData)(__Vdfg_Regularize_181))
                                                      ? vlSelfRef.omnibus_mmu__DOT__tlb_hpa_ppn[8U]
                                                      : 
                                                     ((2U 
                                                       & (::IData)(__Vdfg_Regularize_181))
                                                       ? vlSelfRef.omnibus_mmu__DOT__tlb_hpa_ppn[9U]
                                                       : 
                                                      ((1U 
                                                        & (::IData)(__Vdfg_Regularize_180))
                                                        ? vlSelfRef.omnibus_mmu__DOT__tlb_hpa_ppn[10U]
                                                        : 
                                                       ((2U 
                                                         & (::IData)(__Vdfg_Regularize_180))
                                                         ? vlSelfRef.omnibus_mmu__DOT__tlb_hpa_ppn[11U]
                                                         : 
                                                        ((1U 
                                                          & (::IData)(__Vdfg_Regularize_179))
                                                          ? vlSelfRef.omnibus_mmu__DOT__tlb_hpa_ppn[12U]
                                                          : 
                                                         ((2U 
                                                           & (::IData)(__Vdfg_Regularize_179))
                                                           ? vlSelfRef.omnibus_mmu__DOT__tlb_hpa_ppn[13U]
                                                           : 
                                                          ((1U 
                                                            & (::IData)(__Vdfg_Regularize_184))
                                                            ? vlSelfRef.omnibus_mmu__DOT__tlb_hpa_ppn[14U]
                                                            : vlSelfRef.omnibus_mmu__DOT__tlb_hpa_ppn[15U]))))))) 
                                                    << 0x0000000cU) 
                                                   | (::QData)((::IData)(
                                                                         (0x00000fffU 
                                                                          & (::IData)(vlSelfRef.__VprimaryPorts.guest_vaddr)))))));
}

bool Vomnibus_mmu___024root___trigger_anySet__ico(const ::VlUnpacked<::QData/*63:0*/, 2> &in);

#ifdef VL_DEBUG
VL_ATTR_COLD void Vomnibus_mmu___024root___dump_triggers__ico(const ::VlUnpacked<::QData/*63:0*/, 2> &triggers, const ::std::string &tag) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_mmu___024root___dump_triggers__ico\n"); );
    // Body
    if ((1U & (~ (::IData)(Vomnibus_mmu___024root___trigger_anySet__ico(triggers))))) {
        VL_DBG_MSGS("         No '" + tag + "' region triggers active\n");
    }
    if ((1U & (::IData)(triggers[0U]))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 0 is active: @( clk)\n");
    }
    if ((1U & (::IData)((triggers[0U] >> 1U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 1 is active: @( rst_n)\n");
    }
    if ((1U & (::IData)((triggers[0U] >> 2U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 2 is active: @( tlb_we)\n");
    }
    if ((1U & (::IData)((triggers[0U] >> 3U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 3 is active: @( tlb_slot)\n");
    }
    if ((1U & (::IData)((triggers[0U] >> 4U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 4 is active: @( cfg_gva_vpn)\n");
    }
    if ((1U & (::IData)((triggers[0U] >> 5U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 5 is active: @( cfg_hpa_ppn)\n");
    }
    if ((1U & (::IData)((triggers[0U] >> 6U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 6 is active: @( cfg_is_jit_code)\n");
    }
    if ((1U & (::IData)((triggers[0U] >> 7U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 7 is active: @( cfg_valid)\n");
    }
    if ((1U & (::IData)((triggers[0U] >> 8U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 8 is active: @( mem_req_valid)\n");
    }
    if ((1U & (::IData)((triggers[0U] >> 9U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 9 is active: @( mem_is_write)\n");
    }
    if ((1U & (::IData)((triggers[0U] >> 0x0000000aU)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 10 is active: @( guest_vaddr)\n");
    }
    if ((1U & (::IData)(triggers[1U]))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 64 is active: Internal 'ico' trigger - first iteration\n");
    }
}
#endif  // VL_DEBUG

bool Vomnibus_mmu___024root___trigger_anySet__act(const ::VlUnpacked<::QData/*63:0*/, 1> &in);

#ifdef VL_DEBUG
VL_ATTR_COLD void Vomnibus_mmu___024root___dump_triggers__act(const ::VlUnpacked<::QData/*63:0*/, 1> &triggers, const ::std::string &tag) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_mmu___024root___dump_triggers__act\n"); );
    // Body
    if ((1U & (~ (::IData)(Vomnibus_mmu___024root___trigger_anySet__act(triggers))))) {
        VL_DBG_MSGS("         No '" + tag + "' region triggers active\n");
    }
    if ((1U & (::IData)(triggers[0U]))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 0 is active: @(posedge clk)\n");
    }
    if ((1U & (::IData)((triggers[0U] >> 1U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 1 is active: @(negedge rst_n)\n");
    }
}
#endif  // VL_DEBUG

VL_ATTR_COLD void Vomnibus_mmu___024root___ctor_var_reset(Vomnibus_mmu___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_mmu___024root___ctor_var_reset\n"); );
    Vomnibus_mmu__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    const uint64_t __VscopeHash = VL_MURMUR64_HASH(vlSelf->vlNamep);
    vlSelf->__VprimaryPorts.clk = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 16707436170211756652ull);
    vlSelf->__VprimaryPorts.rst_n = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 1638864771569018232ull);
    vlSelf->__VprimaryPorts.tlb_we = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 8741559366070667129ull);
    vlSelf->__VprimaryPorts.tlb_slot = VL_SCOPED_RAND_RESET_I(4, __VscopeHash, 13578255687741161770ull);
    vlSelf->__VprimaryPorts.cfg_gva_vpn = VL_SCOPED_RAND_RESET_Q(52, __VscopeHash, 18373459366972564052ull);
    vlSelf->__VprimaryPorts.cfg_hpa_ppn = VL_SCOPED_RAND_RESET_Q(52, __VscopeHash, 990614150890539514ull);
    vlSelf->__VprimaryPorts.cfg_is_jit_code = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 7162674741020704406ull);
    vlSelf->__VprimaryPorts.cfg_valid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 6248242304995844936ull);
    vlSelf->__VprimaryPorts.mem_req_valid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 16796970116056786851ull);
    vlSelf->__VprimaryPorts.mem_is_write = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 12401655320661695292ull);
    vlSelf->__VprimaryPorts.guest_vaddr = VL_SCOPED_RAND_RESET_Q(64, __VscopeHash, 9178711408282914471ull);
    vlSelf->__VprimaryPorts.tlb_hit = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 7510362793055207617ull);
    vlSelf->__VprimaryPorts.host_paddr = VL_SCOPED_RAND_RESET_Q(64, __VscopeHash, 16426322981256798866ull);
    vlSelf->__VprimaryPorts.smc_trap_valid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 9835093588933484114ull);
    vlSelf->__VprimaryPorts.smc_trap_gpa = VL_SCOPED_RAND_RESET_Q(64, __VscopeHash, 9764707724756140510ull);
    vlSelf->omnibus_mmu__DOT__tlb_valid = VL_SCOPED_RAND_RESET_I(16, __VscopeHash, 15560894563326012470ull);
    vlSelf->omnibus_mmu__DOT__tlb_is_jit_code = VL_SCOPED_RAND_RESET_I(16, __VscopeHash, 10080711854352530001ull);
    vlSelf->omnibus_mmu__DOT__tlb_gva_vpn[0] = VL_SCOPED_RAND_RESET_Q(52, __VscopeHash, 4781888536028923463ull);
    VL_UNPACKED_FILL(vlSelf->omnibus_mmu__DOT__tlb_gva_vpn.data(), sizeof(vlSelf->omnibus_mmu__DOT__tlb_gva_vpn[0]), 16);
    vlSelf->omnibus_mmu__DOT__tlb_hpa_ppn[0] = VL_SCOPED_RAND_RESET_Q(52, __VscopeHash, 10867903718246478502ull);
    VL_UNPACKED_FILL(vlSelf->omnibus_mmu__DOT__tlb_hpa_ppn.data(), sizeof(vlSelf->omnibus_mmu__DOT__tlb_hpa_ppn[0]), 16);
    vlSelf->omnibus_mmu__DOT__slot_match = VL_SCOPED_RAND_RESET_I(16, __VscopeHash, 7324922503491389226ull);
    vlSelf->__VstlTriggered[0] = 0;
    VL_UNPACKED_FILL(vlSelf->__VstlTriggered.data(), sizeof(vlSelf->__VstlTriggered[0]), 1);
    vlSelf->__VicoTriggered[0] = 0;
    VL_UNPACKED_FILL(vlSelf->__VicoTriggered.data(), sizeof(vlSelf->__VicoTriggered[0]), 2);
    vlSelf->__Vtrigprevexpr___TOP__clk__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__rst_n__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__tlb_we__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__tlb_slot__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__cfg_gva_vpn__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__cfg_hpa_ppn__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__cfg_is_jit_code__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__cfg_valid__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__mem_req_valid__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__mem_is_write__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__guest_vaddr__0 = 0;
    vlSelf->__VactTriggered[0] = 0;
    VL_UNPACKED_FILL(vlSelf->__VactTriggered.data(), sizeof(vlSelf->__VactTriggered[0]), 1);
    vlSelf->__Vtrigprevexpr___TOP__clk__1 = 0;
    vlSelf->__Vtrigprevexpr___TOP__rst_n__1 = 0;
    vlSelf->__VnbaTriggered[0] = 0;
    VL_UNPACKED_FILL(vlSelf->__VnbaTriggered.data(), sizeof(vlSelf->__VnbaTriggered[0]), 1);
}
