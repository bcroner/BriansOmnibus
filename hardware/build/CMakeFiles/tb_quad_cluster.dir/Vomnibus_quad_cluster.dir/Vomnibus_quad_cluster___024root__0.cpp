// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vomnibus_quad_cluster.h for the primary calling header

#include "Vomnibus_quad_cluster__pch.h"

void Vomnibus_quad_cluster___024root___eval_sample(Vomnibus_quad_cluster___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_quad_cluster___024root___eval_sample\n"); );
    Vomnibus_quad_cluster__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vomnibus_quad_cluster___024root___dump_triggers__ico(const ::VlUnpacked<::QData/*63:0*/, 2> &triggers, const ::std::string &tag);
#endif  // VL_DEBUG
bool Vomnibus_quad_cluster___024root___trigger_anySet__ico(const ::VlUnpacked<::QData/*63:0*/, 2> &in);
void Vomnibus_quad_cluster___024root___eval_body__ico(Vomnibus_quad_cluster___024root* vlSelf);

bool Vomnibus_quad_cluster___024root___eval_ico(Vomnibus_quad_cluster___024root* vlSelf, ::CData/*0:0*/ firstIteration) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_quad_cluster___024root___eval_ico\n"); );
    Vomnibus_quad_cluster__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    ::CData/*0:0*/ __VicoExecute;
    // Body
    vlSelfRef.__VicoTriggered[1U] = ((0xfffffffffffffffeULL 
                                      & vlSelfRef.__VicoTriggered[1U]) 
                                     | (::IData)((::IData)(firstIteration)));
    {
        // Inlined CFunc: _eval_triggers_vec__ico
        vlSelfRef.__VicoTriggered[0U] = (::QData)((::IData)(
                                                            ((((vlSelfRef.__VprimaryPorts.dmem_wdata 
                                                                != vlSelfRef.__Vtrigprevexpr___TOP__dmem_wdata__0) 
                                                               << 0x0000000cU) 
                                                              | (((((vlSelfRef.__VprimaryPorts.dmem_guest_vaddr 
                                                                     != vlSelfRef.__Vtrigprevexpr___TOP__dmem_guest_vaddr__0) 
                                                                    << 3U) 
                                                                   | (((::IData)(vlSelfRef.__VprimaryPorts.dmem_is_write) 
                                                                       != (::IData)(vlSelfRef.__Vtrigprevexpr___TOP__dmem_is_write__0)) 
                                                                      << 2U)) 
                                                                  | ((((::IData)(vlSelfRef.__VprimaryPorts.dmem_req_valid) 
                                                                       != (::IData)(vlSelfRef.__Vtrigprevexpr___TOP__dmem_req_valid__0)) 
                                                                      << 1U) 
                                                                     | ((::IData)(vlSelfRef.__VprimaryPorts.bus_master_id) 
                                                                        != (::IData)(vlSelfRef.__Vtrigprevexpr___TOP__bus_master_id__0)))) 
                                                                 << 8U)) 
                                                             | (((((((::IData)(vlSelfRef.__VprimaryPorts.cfg_valid) 
                                                                     != (::IData)(vlSelfRef.__Vtrigprevexpr___TOP__cfg_valid__0)) 
                                                                    << 3U) 
                                                                   | (((::IData)(vlSelfRef.__VprimaryPorts.cfg_is_jit_code) 
                                                                       != (::IData)(vlSelfRef.__Vtrigprevexpr___TOP__cfg_is_jit_code__0)) 
                                                                      << 2U)) 
                                                                  | (((vlSelfRef.__VprimaryPorts.cfg_hpa_ppn 
                                                                       != vlSelfRef.__Vtrigprevexpr___TOP__cfg_hpa_ppn__0) 
                                                                      << 1U) 
                                                                     | (vlSelfRef.__VprimaryPorts.cfg_gva_vpn 
                                                                        != vlSelfRef.__Vtrigprevexpr___TOP__cfg_gva_vpn__0))) 
                                                                 << 4U) 
                                                                | (((((::IData)(vlSelfRef.__VprimaryPorts.tlb_slot) 
                                                                      != (::IData)(vlSelfRef.__Vtrigprevexpr___TOP__tlb_slot__0)) 
                                                                     << 3U) 
                                                                    | (((::IData)(vlSelfRef.__VprimaryPorts.tlb_we) 
                                                                        != (::IData)(vlSelfRef.__Vtrigprevexpr___TOP__tlb_we__0)) 
                                                                       << 2U)) 
                                                                   | ((((::IData)(vlSelfRef.__VprimaryPorts.rst_n) 
                                                                        != (::IData)(vlSelfRef.__Vtrigprevexpr___TOP__rst_n__0)) 
                                                                       << 1U) 
                                                                      | ((::IData)(vlSelfRef.__VprimaryPorts.clk) 
                                                                         != (::IData)(vlSelfRef.__Vtrigprevexpr___TOP__clk__0))))))));
        vlSelfRef.__Vtrigprevexpr___TOP__clk__0 = vlSelfRef.__VprimaryPorts.clk;
        vlSelfRef.__Vtrigprevexpr___TOP__rst_n__0 = vlSelfRef.__VprimaryPorts.rst_n;
        vlSelfRef.__Vtrigprevexpr___TOP__tlb_we__0 
            = vlSelfRef.__VprimaryPorts.tlb_we;
        vlSelfRef.__Vtrigprevexpr___TOP__tlb_slot__0 
            = vlSelfRef.__VprimaryPorts.tlb_slot;
        vlSelfRef.__Vtrigprevexpr___TOP__cfg_gva_vpn__0 
            = vlSelfRef.__VprimaryPorts.cfg_gva_vpn;
        vlSelfRef.__Vtrigprevexpr___TOP__cfg_hpa_ppn__0 
            = vlSelfRef.__VprimaryPorts.cfg_hpa_ppn;
        vlSelfRef.__Vtrigprevexpr___TOP__cfg_is_jit_code__0 
            = vlSelfRef.__VprimaryPorts.cfg_is_jit_code;
        vlSelfRef.__Vtrigprevexpr___TOP__cfg_valid__0 
            = vlSelfRef.__VprimaryPorts.cfg_valid;
        vlSelfRef.__Vtrigprevexpr___TOP__bus_master_id__0 
            = vlSelfRef.__VprimaryPorts.bus_master_id;
        vlSelfRef.__Vtrigprevexpr___TOP__dmem_req_valid__0 
            = vlSelfRef.__VprimaryPorts.dmem_req_valid;
        vlSelfRef.__Vtrigprevexpr___TOP__dmem_is_write__0 
            = vlSelfRef.__VprimaryPorts.dmem_is_write;
        vlSelfRef.__Vtrigprevexpr___TOP__dmem_guest_vaddr__0 
            = vlSelfRef.__VprimaryPorts.dmem_guest_vaddr;
        vlSelfRef.__Vtrigprevexpr___TOP__dmem_wdata__0 
            = vlSelfRef.__VprimaryPorts.dmem_wdata;
    }
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vomnibus_quad_cluster___024root___dump_triggers__ico(vlSelfRef.__VicoTriggered, "ico"s);
    }
#endif
    __VicoExecute = Vomnibus_quad_cluster___024root___trigger_anySet__ico(vlSelfRef.__VicoTriggered);
    if (__VicoExecute) {
        Vomnibus_quad_cluster___024root___eval_body__ico(vlSelf);
    }
    return (__VicoExecute);
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vomnibus_quad_cluster___024root___dump_triggers__act(const ::VlUnpacked<::QData/*63:0*/, 1> &triggers, const ::std::string &tag);
#endif  // VL_DEBUG
void Vomnibus_quad_cluster___024root___trigger_orInto__act_vec_vec(::VlUnpacked<::QData/*63:0*/, 1> &out, const ::VlUnpacked<::QData/*63:0*/, 1> &in);

bool Vomnibus_quad_cluster___024root___eval_act(Vomnibus_quad_cluster___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_quad_cluster___024root___eval_act\n"); );
    Vomnibus_quad_cluster__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    {
        // Inlined CFunc: _eval_triggers_vec__act
        vlSelfRef.__VactTriggered[0U] = (::QData)((::IData)(
                                                            ((((~ (::IData)(vlSelfRef.__VprimaryPorts.rst_n)) 
                                                               & (::IData)(vlSelfRef.__Vtrigprevexpr___TOP__rst_n__1)) 
                                                              << 1U) 
                                                             | ((::IData)(vlSelfRef.__VprimaryPorts.clk) 
                                                                & (~ (::IData)(vlSelfRef.__Vtrigprevexpr___TOP__clk__1))))));
        vlSelfRef.__Vtrigprevexpr___TOP__clk__1 = vlSelfRef.__VprimaryPorts.clk;
        vlSelfRef.__Vtrigprevexpr___TOP__rst_n__1 = vlSelfRef.__VprimaryPorts.rst_n;
    }
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vomnibus_quad_cluster___024root___dump_triggers__act(vlSelfRef.__VactTriggered, "act"s);
    }
#endif
    Vomnibus_quad_cluster___024root___trigger_orInto__act_vec_vec(vlSelfRef.__VnbaTriggered, vlSelfRef.__VactTriggered);
    return (0U);
}

bool Vomnibus_quad_cluster___024root___eval_inact(Vomnibus_quad_cluster___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_quad_cluster___024root___eval_inact\n"); );
    Vomnibus_quad_cluster__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    return (0U);
}

bool Vomnibus_quad_cluster___024root___trigger_anySet__act(const ::VlUnpacked<::QData/*63:0*/, 1> &in);
void Vomnibus_quad_cluster___024root___nba_sequent__TOP__0(Vomnibus_quad_cluster___024root* vlSelf);
void Vomnibus_quad_cluster___024root___trigger_clear__act(::VlUnpacked<::QData/*63:0*/, 1> &out);

bool Vomnibus_quad_cluster___024root___eval_nba(Vomnibus_quad_cluster___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_quad_cluster___024root___eval_nba\n"); );
    Vomnibus_quad_cluster__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    ::CData/*0:0*/ __VnbaExecute;
    // Body
    __VnbaExecute = Vomnibus_quad_cluster___024root___trigger_anySet__act(vlSelfRef.__VnbaTriggered);
    if (__VnbaExecute) {
        {
            // Inlined CFunc: _eval_body__nba
            if ((((3ULL & vlSelfRef.__VnbaTriggered[0U])) != 0ULL)) {
                Vomnibus_quad_cluster___024root___nba_sequent__TOP__0(vlSelf);
            }
        }
        Vomnibus_quad_cluster___024root___trigger_clear__act(vlSelfRef.__VnbaTriggered);
    }
    return (__VnbaExecute);
}

bool Vomnibus_quad_cluster___024root___eval_obs(Vomnibus_quad_cluster___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_quad_cluster___024root___eval_obs\n"); );
    Vomnibus_quad_cluster__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    return (0U);
}

bool Vomnibus_quad_cluster___024root___eval_react(Vomnibus_quad_cluster___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_quad_cluster___024root___eval_react\n"); );
    Vomnibus_quad_cluster__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    return (0U);
}

void Vomnibus_quad_cluster___024root___eval_postponed(Vomnibus_quad_cluster___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_quad_cluster___024root___eval_postponed\n"); );
    Vomnibus_quad_cluster__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

bool Vomnibus_quad_cluster___024root___trigger_anySet__ico(const ::VlUnpacked<::QData/*63:0*/, 2> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_quad_cluster___024root___trigger_anySet__ico\n"); );
    // Locals
    ::IData/*31:0*/ n;
    // Body
    n = 0U;
    do {
        if (in[n]) {
            return (1U);
        }
        n = ((::IData)(1U) + n);
    } while ((2U > n));
    return (0U);
}

void Vomnibus_quad_cluster___024root___eval_body__ico(Vomnibus_quad_cluster___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_quad_cluster___024root___eval_body__ico\n"); );
    Vomnibus_quad_cluster__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((((0x0000000000000a00ULL & vlSelfRef.__VicoTriggered[0U])) != 0ULL)) {
        {
            // Inlined CFunc: _ico_comb__TOP__0
            vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__slot_match 
                = ((- (::IData)((::IData)(vlSelfRef.__VprimaryPorts.dmem_req_valid))) 
                   & ((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_valid) 
                      & ((((((((vlSelfRef.__VprimaryPorts.dmem_guest_vaddr 
                                >> 0x0000000cU) == vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_gva_vpn[15U]) 
                              << 3U) | (((vlSelfRef.__VprimaryPorts.dmem_guest_vaddr 
                                          >> 0x0000000cU) 
                                         == vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_gva_vpn[14U]) 
                                        << 2U)) | (
                                                   (((vlSelfRef.__VprimaryPorts.dmem_guest_vaddr 
                                                      >> 0x0000000cU) 
                                                     == vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_gva_vpn[13U]) 
                                                    << 1U) 
                                                   | ((vlSelfRef.__VprimaryPorts.dmem_guest_vaddr 
                                                       >> 0x0000000cU) 
                                                      == vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_gva_vpn[12U]))) 
                           << 0x0000000cU) | ((((((vlSelfRef.__VprimaryPorts.dmem_guest_vaddr 
                                                   >> 0x0000000cU) 
                                                  == vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_gva_vpn[11U]) 
                                                 << 3U) 
                                                | (((vlSelfRef.__VprimaryPorts.dmem_guest_vaddr 
                                                     >> 0x0000000cU) 
                                                    == vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_gva_vpn[10U]) 
                                                   << 2U)) 
                                               | ((((vlSelfRef.__VprimaryPorts.dmem_guest_vaddr 
                                                     >> 0x0000000cU) 
                                                    == vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_gva_vpn[9U]) 
                                                   << 1U) 
                                                  | ((vlSelfRef.__VprimaryPorts.dmem_guest_vaddr 
                                                      >> 0x0000000cU) 
                                                     == vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_gva_vpn[8U]))) 
                                              << 8U)) 
                         | (((((((vlSelfRef.__VprimaryPorts.dmem_guest_vaddr 
                                  >> 0x0000000cU) == vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_gva_vpn[7U]) 
                                << 3U) | (((vlSelfRef.__VprimaryPorts.dmem_guest_vaddr 
                                            >> 0x0000000cU) 
                                           == vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_gva_vpn[6U]) 
                                          << 2U)) | 
                              ((((vlSelfRef.__VprimaryPorts.dmem_guest_vaddr 
                                  >> 0x0000000cU) == vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_gva_vpn[5U]) 
                                << 1U) | ((vlSelfRef.__VprimaryPorts.dmem_guest_vaddr 
                                           >> 0x0000000cU) 
                                          == vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_gva_vpn[4U]))) 
                             << 4U) | (((((vlSelfRef.__VprimaryPorts.dmem_guest_vaddr 
                                           >> 0x0000000cU) 
                                          == vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_gva_vpn[3U]) 
                                         << 3U) | (
                                                   ((vlSelfRef.__VprimaryPorts.dmem_guest_vaddr 
                                                     >> 0x0000000cU) 
                                                    == vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_gva_vpn[2U]) 
                                                   << 2U)) 
                                       | ((((vlSelfRef.__VprimaryPorts.dmem_guest_vaddr 
                                             >> 0x0000000cU) 
                                            == vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_gva_vpn[1U]) 
                                           << 1U) | 
                                          ((vlSelfRef.__VprimaryPorts.dmem_guest_vaddr 
                                            >> 0x0000000cU) 
                                           == vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_gva_vpn[0U])))))));
        }
    }
    if ((((0x0000000000000f00ULL & vlSelfRef.__VicoTriggered[0U])) != 0ULL)) {
        {
            // Inlined CFunc: _ico_comb__TOP__1
            vlSelfRef.__VprimaryPorts.snoop_invalidate_mask 
                = (0x0000000fU & ((~ ((::IData)(1U) 
                                      << (::IData)(vlSelfRef.__VprimaryPorts.bus_master_id))) 
                                  & (- (::IData)(((::IData)(vlSelfRef.__VprimaryPorts.dmem_is_write) 
                                                  & ((::IData)(vlSelfRef.__VprimaryPorts.dmem_req_valid) 
                                                     & (0U 
                                                        != (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__slot_match))))))));
        }
    }
    if ((((0x0000000000000e00ULL & vlSelfRef.__VicoTriggered[0U])) != 0ULL)) {
        {
            // Inlined CFunc: _ico_comb__TOP__2
            vlSelfRef.__VprimaryPorts.cluster_smc_irq = 0U;
            vlSelfRef.__VprimaryPorts.cluster_smc_gpa = 0ULL;
            if ((::IData)((0U != (0x00ffU & (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__slot_match))))) {
                vlSelfRef.__VprimaryPorts.cluster_smc_irq 
                    = ((1U & (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__slot_match))
                        ? ((::IData)(vlSelfRef.__VprimaryPorts.dmem_is_write) 
                           & (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_is_jit_code))
                        : ((2U & (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__slot_match))
                            ? ((::IData)(vlSelfRef.__VprimaryPorts.dmem_is_write) 
                               & ((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_is_jit_code) 
                                  >> 1U)) : ((4U & (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__slot_match))
                                              ? ((::IData)(vlSelfRef.__VprimaryPorts.dmem_is_write) 
                                                 & ((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_is_jit_code) 
                                                    >> 2U))
                                              : ((8U 
                                                  & (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__slot_match))
                                                  ? 
                                                 ((::IData)(vlSelfRef.__VprimaryPorts.dmem_is_write) 
                                                  & ((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_is_jit_code) 
                                                     >> 3U))
                                                  : 
                                                 ((0x00000010U 
                                                   & (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__slot_match))
                                                   ? 
                                                  ((::IData)(vlSelfRef.__VprimaryPorts.dmem_is_write) 
                                                   & ((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_is_jit_code) 
                                                      >> 4U))
                                                   : 
                                                  ((0x00000020U 
                                                    & (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__slot_match))
                                                    ? 
                                                   ((::IData)(vlSelfRef.__VprimaryPorts.dmem_is_write) 
                                                    & ((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_is_jit_code) 
                                                       >> 5U))
                                                    : 
                                                   ((0x00000040U 
                                                     & (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__slot_match))
                                                     ? 
                                                    ((::IData)(vlSelfRef.__VprimaryPorts.dmem_is_write) 
                                                     & ((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_is_jit_code) 
                                                        >> 6U))
                                                     : 
                                                    ((::IData)(vlSelfRef.__VprimaryPorts.dmem_is_write) 
                                                     & ((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_is_jit_code) 
                                                        >> 7U)))))))));
            } else if ((::IData)((0U != (0xff00U & (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__slot_match))))) {
                vlSelfRef.__VprimaryPorts.cluster_smc_irq 
                    = ((0x00000100U & (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__slot_match))
                        ? ((::IData)(vlSelfRef.__VprimaryPorts.dmem_is_write) 
                           & ((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_is_jit_code) 
                              >> 8U)) : ((0x00000200U 
                                          & (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__slot_match))
                                          ? ((::IData)(vlSelfRef.__VprimaryPorts.dmem_is_write) 
                                             & ((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_is_jit_code) 
                                                >> 9U))
                                          : ((0x00000400U 
                                              & (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__slot_match))
                                              ? ((::IData)(vlSelfRef.__VprimaryPorts.dmem_is_write) 
                                                 & ((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_is_jit_code) 
                                                    >> 0x0aU))
                                              : ((0x00000800U 
                                                  & (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__slot_match))
                                                  ? 
                                                 ((::IData)(vlSelfRef.__VprimaryPorts.dmem_is_write) 
                                                  & ((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_is_jit_code) 
                                                     >> 0x0bU))
                                                  : 
                                                 ((0x00001000U 
                                                   & (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__slot_match))
                                                   ? 
                                                  ((::IData)(vlSelfRef.__VprimaryPorts.dmem_is_write) 
                                                   & ((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_is_jit_code) 
                                                      >> 0x0cU))
                                                   : 
                                                  ((0x00002000U 
                                                    & (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__slot_match))
                                                    ? 
                                                   ((::IData)(vlSelfRef.__VprimaryPorts.dmem_is_write) 
                                                    & ((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_is_jit_code) 
                                                       >> 0x0dU))
                                                    : 
                                                   ((0x00004000U 
                                                     & (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__slot_match))
                                                     ? 
                                                    ((::IData)(vlSelfRef.__VprimaryPorts.dmem_is_write) 
                                                     & ((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_is_jit_code) 
                                                        >> 0x0eU))
                                                     : 
                                                    ((::IData)(vlSelfRef.__VprimaryPorts.dmem_is_write) 
                                                     & ((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_is_jit_code) 
                                                        >> 0x0fU)))))))));
            }
            if (vlSelfRef.__VprimaryPorts.cluster_smc_irq) {
                vlSelfRef.__VprimaryPorts.cluster_smc_gpa 
                    = vlSelfRef.__VprimaryPorts.dmem_guest_vaddr;
            }
        }
    }
}

bool Vomnibus_quad_cluster___024root___trigger_anySet__act(const ::VlUnpacked<::QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_quad_cluster___024root___trigger_anySet__act\n"); );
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

void Vomnibus_quad_cluster___024root___nba_sequent__TOP__0(Vomnibus_quad_cluster___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_quad_cluster___024root___nba_sequent__TOP__0\n"); );
    Vomnibus_quad_cluster__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    ::CData/*0:0*/ __Vdfg_Regularize_744;
    __Vdfg_Regularize_744 = 0;
    ::CData/*0:0*/ __Vdfg_Regularize_745;
    __Vdfg_Regularize_745 = 0;
    ::CData/*0:0*/ __Vdfg_Regularize_747;
    __Vdfg_Regularize_747 = 0;
    ::CData/*0:0*/ __Vdfg_Regularize_748;
    __Vdfg_Regularize_748 = 0;
    ::CData/*0:0*/ __Vdfg_Regularize_750;
    __Vdfg_Regularize_750 = 0;
    ::CData/*0:0*/ __Vdfg_Regularize_751;
    __Vdfg_Regularize_751 = 0;
    ::CData/*0:0*/ __Vdfg_Regularize_753;
    __Vdfg_Regularize_753 = 0;
    ::CData/*0:0*/ __Vdfg_Regularize_754;
    __Vdfg_Regularize_754 = 0;
    ::QData/*63:0*/ __Vdly_Val__omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__gpr_74;
    __Vdly_Val__omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__gpr_74 = 0;
    ::CData/*4:0*/ __Vdly_Dim0__omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__gpr_75;
    __Vdly_Dim0__omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__gpr_75 = 0;
    ::CData/*0:0*/ __Vdly_Set__omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__gpr_76;
    __Vdly_Set__omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__gpr_76 = 0;
    ::CData/*0:0*/ __Vdly_Set__omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__gpr_77;
    __Vdly_Set__omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__gpr_77 = 0;
    ::QData/*63:0*/ __Vdly_Val__omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__gpr_78;
    __Vdly_Val__omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__gpr_78 = 0;
    ::CData/*4:0*/ __Vdly_Dim0__omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__gpr_79;
    __Vdly_Dim0__omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__gpr_79 = 0;
    ::CData/*0:0*/ __Vdly_Set__omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__gpr_80;
    __Vdly_Set__omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__gpr_80 = 0;
    ::CData/*0:0*/ __Vdly_Set__omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__gpr_81;
    __Vdly_Set__omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__gpr_81 = 0;
    ::QData/*63:0*/ __Vdly_Val__omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__gpr_82;
    __Vdly_Val__omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__gpr_82 = 0;
    ::CData/*4:0*/ __Vdly_Dim0__omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__gpr_83;
    __Vdly_Dim0__omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__gpr_83 = 0;
    ::CData/*0:0*/ __Vdly_Set__omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__gpr_84;
    __Vdly_Set__omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__gpr_84 = 0;
    ::CData/*0:0*/ __Vdly_Set__omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__gpr_85;
    __Vdly_Set__omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__gpr_85 = 0;
    ::QData/*63:0*/ __Vdly_Val__omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__gpr_86;
    __Vdly_Val__omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__gpr_86 = 0;
    ::CData/*4:0*/ __Vdly_Dim0__omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__gpr_87;
    __Vdly_Dim0__omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__gpr_87 = 0;
    ::CData/*0:0*/ __Vdly_Set__omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__gpr_88;
    __Vdly_Set__omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__gpr_88 = 0;
    ::CData/*0:0*/ __Vdly_Set__omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__gpr_89;
    __Vdly_Set__omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__gpr_89 = 0;
    ::QData/*51:0*/ __Vdly_Val__omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_gva_vpn_90;
    __Vdly_Val__omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_gva_vpn_90 = 0;
    ::CData/*3:0*/ __Vdly_Dim0__omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_gva_vpn_91;
    __Vdly_Dim0__omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_gva_vpn_91 = 0;
    ::CData/*0:0*/ __Vdly_Set__omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_gva_vpn_92;
    __Vdly_Set__omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_gva_vpn_92 = 0;
    ::VlWide<3>/*95:0*/ __Vtemp_2;
    ::VlWide<3>/*95:0*/ __Vtemp_5;
    ::VlWide<3>/*95:0*/ __Vtemp_8;
    ::VlWide<3>/*95:0*/ __Vtemp_11;
    // Body
    __Vdly_Set__omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_gva_vpn_92 = 0U;
    __Vdly_Set__omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__gpr_76 = 0U;
    __Vdly_Set__omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__gpr_77 = 0U;
    __Vdly_Set__omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__gpr_80 = 0U;
    __Vdly_Set__omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__gpr_81 = 0U;
    __Vdly_Set__omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__gpr_84 = 0U;
    __Vdly_Set__omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__gpr_85 = 0U;
    __Vdly_Set__omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__gpr_88 = 0U;
    __Vdly_Set__omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__gpr_89 = 0U;
    vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__wb_we 
        = ((::IData)(vlSelfRef.__VprimaryPorts.rst_n) 
           && (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__mem_reg_we));
    vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__wb_we 
        = ((::IData)(vlSelfRef.__VprimaryPorts.rst_n) 
           && (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__mem_reg_we));
    vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__wb_we 
        = ((::IData)(vlSelfRef.__VprimaryPorts.rst_n) 
           && (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__mem_reg_we));
    vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__wb_we 
        = ((::IData)(vlSelfRef.__VprimaryPorts.rst_n) 
           && (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__mem_reg_we));
    if (vlSelfRef.__VprimaryPorts.rst_n) {
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__pc_reg 
            = (4ULL + vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__pc_reg);
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__pc_reg 
            = (4ULL + vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__pc_reg);
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__pc_reg 
            = (4ULL + vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__pc_reg);
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__pc_reg 
            = (4ULL + vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__pc_reg);
        if (vlSelfRef.__VprimaryPorts.tlb_we) {
            __Vdly_Val__omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_gva_vpn_90 
                = vlSelfRef.__VprimaryPorts.cfg_gva_vpn;
            __Vdly_Dim0__omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_gva_vpn_91 
                = vlSelfRef.__VprimaryPorts.tlb_slot;
            __Vdly_Set__omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_gva_vpn_92 = 1U;
        }
    } else {
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__pc_reg = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__pc_reg = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__pc_reg = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__pc_reg = 0ULL;
    }
    if (__Vdly_Set__omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_gva_vpn_92) {
        vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_gva_vpn[__Vdly_Dim0__omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_gva_vpn_91] 
            = __Vdly_Val__omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_gva_vpn_90;
    }
    if (vlSelfRef.__VprimaryPorts.rst_n) {
        if (((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__mem_reg_we) 
             & (0U != (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__mem_rd)))) {
            __Vdly_Val__omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__gpr_74 
                = vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__mem_alu_res;
            __Vdly_Dim0__omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__gpr_75 
                = vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__mem_rd;
            __Vdly_Set__omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__gpr_76 = 1U;
        }
        if (((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__mem_reg_we) 
             & (0U != (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__mem_rd)))) {
            __Vdly_Val__omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__gpr_78 
                = vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__mem_alu_res;
            __Vdly_Dim0__omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__gpr_79 
                = vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__mem_rd;
            __Vdly_Set__omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__gpr_80 = 1U;
        }
        if (((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__mem_reg_we) 
             & (0U != (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__mem_rd)))) {
            __Vdly_Val__omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__gpr_82 
                = vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__mem_alu_res;
            __Vdly_Dim0__omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__gpr_83 
                = vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__mem_rd;
            __Vdly_Set__omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__gpr_84 = 1U;
        }
        if (((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__mem_reg_we) 
             & (0U != (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__mem_rd)))) {
            __Vdly_Val__omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__gpr_86 
                = vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__mem_alu_res;
            __Vdly_Dim0__omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__gpr_87 
                = vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__mem_rd;
            __Vdly_Set__omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__gpr_88 = 1U;
        }
        if (vlSelfRef.__VprimaryPorts.tlb_we) {
            vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_is_jit_code 
                = (((~ ((::IData)(1U) << (::IData)(vlSelfRef.__VprimaryPorts.tlb_slot))) 
                    & (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_is_jit_code)) 
                   | (0x0000ffffU & ((::IData)(vlSelfRef.__VprimaryPorts.cfg_is_jit_code) 
                                     << (::IData)(vlSelfRef.__VprimaryPorts.tlb_slot))));
            vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_valid 
                = (((~ ((::IData)(1U) << (::IData)(vlSelfRef.__VprimaryPorts.tlb_slot))) 
                    & (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_valid)) 
                   | (0x0000ffffU & ((::IData)(vlSelfRef.__VprimaryPorts.cfg_valid) 
                                     << (::IData)(vlSelfRef.__VprimaryPorts.tlb_slot))));
        }
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__ex_rs2 
            = (0x0000001fU & (vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__if_id_inst 
                              >> 0x00000014U));
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__ex_rs2 
            = (0x0000001fU & (vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__if_id_inst 
                              >> 0x00000014U));
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__ex_rs2 
            = (0x0000001fU & (vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__if_id_inst 
                              >> 0x00000014U));
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__ex_rs2 
            = (0x0000001fU & (vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__if_id_inst 
                              >> 0x00000014U));
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__ex_rs1 
            = (0x0000001fU & (vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__if_id_inst 
                              >> 0x0000000fU));
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__ex_rs1 
            = (0x0000001fU & (vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__if_id_inst 
                              >> 0x0000000fU));
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__ex_rs1 
            = (0x0000001fU & (vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__if_id_inst 
                              >> 0x0000000fU));
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__ex_rs1 
            = (0x0000001fU & (vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__if_id_inst 
                              >> 0x0000000fU));
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__ex_op_b_raw 
            = ((0U == (0x0000001fU & (vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__if_id_inst 
                                      >> 0x00000014U)))
                ? 0ULL : vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__gpr
               [(0x0000001fU & (vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__if_id_inst 
                                >> 0x00000014U))]);
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__ex_op_b_raw 
            = ((0U == (0x0000001fU & (vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__if_id_inst 
                                      >> 0x00000014U)))
                ? 0ULL : vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__gpr
               [(0x0000001fU & (vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__if_id_inst 
                                >> 0x00000014U))]);
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__ex_op_b_raw 
            = ((0U == (0x0000001fU & (vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__if_id_inst 
                                      >> 0x00000014U)))
                ? 0ULL : vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__gpr
               [(0x0000001fU & (vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__if_id_inst 
                                >> 0x00000014U))]);
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__ex_op_b_raw 
            = ((0U == (0x0000001fU & (vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__if_id_inst 
                                      >> 0x00000014U)))
                ? 0ULL : vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__gpr
               [(0x0000001fU & (vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__if_id_inst 
                                >> 0x00000014U))]);
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__ex_op_a_raw 
            = ((0U == (0x0000001fU & (vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__if_id_inst 
                                      >> 0x0000000fU)))
                ? 0ULL : vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__gpr
               [(0x0000001fU & (vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__if_id_inst 
                                >> 0x0000000fU))]);
    } else {
        __Vdly_Set__omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__gpr_77 = 1U;
        __Vdly_Set__omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__gpr_81 = 1U;
        __Vdly_Set__omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__gpr_85 = 1U;
        __Vdly_Set__omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__gpr_89 = 1U;
        vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_is_jit_code = 0U;
        vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_valid = 0U;
    }
    if (__Vdly_Set__omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__gpr_76) {
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__gpr[__Vdly_Dim0__omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__gpr_75] 
            = __Vdly_Val__omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__gpr_74;
    }
    if (__Vdly_Set__omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__gpr_77) {
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__gpr[0U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__gpr[1U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__gpr[2U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__gpr[3U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__gpr[4U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__gpr[5U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__gpr[6U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__gpr[7U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__gpr[8U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__gpr[9U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__gpr[10U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__gpr[11U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__gpr[12U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__gpr[13U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__gpr[14U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__gpr[15U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__gpr[16U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__gpr[17U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__gpr[18U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__gpr[19U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__gpr[20U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__gpr[21U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__gpr[22U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__gpr[23U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__gpr[24U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__gpr[25U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__gpr[26U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__gpr[27U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__gpr[28U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__gpr[29U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__gpr[30U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__gpr[31U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__gpr[1U] = 0x0000000000000019ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__gpr[2U] = 0x0000000000000011ULL;
    }
    if (vlSelfRef.__VprimaryPorts.rst_n) {
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__ex_op_a_raw 
            = ((0U == (0x0000001fU & (vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__if_id_inst 
                                      >> 0x0000000fU)))
                ? 0ULL : vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__gpr
               [(0x0000001fU & (vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__if_id_inst 
                                >> 0x0000000fU))]);
    }
    if (__Vdly_Set__omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__gpr_80) {
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__gpr[__Vdly_Dim0__omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__gpr_79] 
            = __Vdly_Val__omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__gpr_78;
    }
    if (__Vdly_Set__omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__gpr_81) {
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__gpr[0U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__gpr[1U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__gpr[2U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__gpr[3U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__gpr[4U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__gpr[5U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__gpr[6U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__gpr[7U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__gpr[8U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__gpr[9U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__gpr[10U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__gpr[11U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__gpr[12U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__gpr[13U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__gpr[14U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__gpr[15U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__gpr[16U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__gpr[17U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__gpr[18U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__gpr[19U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__gpr[20U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__gpr[21U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__gpr[22U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__gpr[23U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__gpr[24U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__gpr[25U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__gpr[26U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__gpr[27U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__gpr[28U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__gpr[29U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__gpr[30U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__gpr[31U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__gpr[1U] = 0x0000000000000019ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__gpr[2U] = 0x0000000000000011ULL;
    }
    if (vlSelfRef.__VprimaryPorts.rst_n) {
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__ex_op_a_raw 
            = ((0U == (0x0000001fU & (vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__if_id_inst 
                                      >> 0x0000000fU)))
                ? 0ULL : vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__gpr
               [(0x0000001fU & (vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__if_id_inst 
                                >> 0x0000000fU))]);
    }
    if (__Vdly_Set__omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__gpr_84) {
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__gpr[__Vdly_Dim0__omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__gpr_83] 
            = __Vdly_Val__omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__gpr_82;
    }
    if (__Vdly_Set__omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__gpr_85) {
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__gpr[0U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__gpr[1U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__gpr[2U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__gpr[3U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__gpr[4U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__gpr[5U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__gpr[6U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__gpr[7U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__gpr[8U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__gpr[9U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__gpr[10U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__gpr[11U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__gpr[12U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__gpr[13U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__gpr[14U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__gpr[15U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__gpr[16U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__gpr[17U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__gpr[18U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__gpr[19U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__gpr[20U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__gpr[21U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__gpr[22U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__gpr[23U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__gpr[24U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__gpr[25U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__gpr[26U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__gpr[27U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__gpr[28U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__gpr[29U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__gpr[30U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__gpr[31U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__gpr[1U] = 0x0000000000000019ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__gpr[2U] = 0x0000000000000011ULL;
    }
    if (vlSelfRef.__VprimaryPorts.rst_n) {
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__ex_op_a_raw 
            = ((0U == (0x0000001fU & (vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__if_id_inst 
                                      >> 0x0000000fU)))
                ? 0ULL : vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__gpr
               [(0x0000001fU & (vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__if_id_inst 
                                >> 0x0000000fU))]);
    }
    if (__Vdly_Set__omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__gpr_88) {
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__gpr[__Vdly_Dim0__omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__gpr_87] 
            = __Vdly_Val__omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__gpr_86;
    }
    if (__Vdly_Set__omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__gpr_89) {
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__gpr[0U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__gpr[1U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__gpr[2U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__gpr[3U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__gpr[4U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__gpr[5U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__gpr[6U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__gpr[7U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__gpr[8U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__gpr[9U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__gpr[10U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__gpr[11U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__gpr[12U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__gpr[13U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__gpr[14U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__gpr[15U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__gpr[16U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__gpr[17U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__gpr[18U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__gpr[19U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__gpr[20U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__gpr[21U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__gpr[22U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__gpr[23U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__gpr[24U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__gpr[25U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__gpr[26U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__gpr[27U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__gpr[28U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__gpr[29U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__gpr[30U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__gpr[31U] = 0ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__gpr[1U] = 0x0000000000000019ULL;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__gpr[2U] = 0x0000000000000011ULL;
    }
    vlSelfRef.__VprimaryPorts.core_imem_addr[3U] = vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__pc_reg;
    vlSelfRef.__VprimaryPorts.core_imem_addr[2U] = vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__pc_reg;
    vlSelfRef.__VprimaryPorts.core_imem_addr[1U] = vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__pc_reg;
    vlSelfRef.__VprimaryPorts.core_imem_addr[0U] = vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__pc_reg;
    vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__slot_match 
        = ((- (::IData)((::IData)(vlSelfRef.__VprimaryPorts.dmem_req_valid))) 
           & ((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_valid) 
              & ((((((((vlSelfRef.__VprimaryPorts.dmem_guest_vaddr 
                        >> 0x0000000cU) == vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_gva_vpn[15U]) 
                      << 3U) | (((vlSelfRef.__VprimaryPorts.dmem_guest_vaddr 
                                  >> 0x0000000cU) == vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_gva_vpn[14U]) 
                                << 2U)) | ((((vlSelfRef.__VprimaryPorts.dmem_guest_vaddr 
                                              >> 0x0000000cU) 
                                             == vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_gva_vpn[13U]) 
                                            << 1U) 
                                           | ((vlSelfRef.__VprimaryPorts.dmem_guest_vaddr 
                                               >> 0x0000000cU) 
                                              == vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_gva_vpn[12U]))) 
                   << 0x0000000cU) | ((((((vlSelfRef.__VprimaryPorts.dmem_guest_vaddr 
                                           >> 0x0000000cU) 
                                          == vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_gva_vpn[11U]) 
                                         << 3U) | (
                                                   ((vlSelfRef.__VprimaryPorts.dmem_guest_vaddr 
                                                     >> 0x0000000cU) 
                                                    == vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_gva_vpn[10U]) 
                                                   << 2U)) 
                                       | ((((vlSelfRef.__VprimaryPorts.dmem_guest_vaddr 
                                             >> 0x0000000cU) 
                                            == vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_gva_vpn[9U]) 
                                           << 1U) | 
                                          ((vlSelfRef.__VprimaryPorts.dmem_guest_vaddr 
                                            >> 0x0000000cU) 
                                           == vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_gva_vpn[8U]))) 
                                      << 8U)) | (((
                                                   ((((vlSelfRef.__VprimaryPorts.dmem_guest_vaddr 
                                                       >> 0x0000000cU) 
                                                      == vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_gva_vpn[7U]) 
                                                     << 3U) 
                                                    | (((vlSelfRef.__VprimaryPorts.dmem_guest_vaddr 
                                                         >> 0x0000000cU) 
                                                        == vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_gva_vpn[6U]) 
                                                       << 2U)) 
                                                   | ((((vlSelfRef.__VprimaryPorts.dmem_guest_vaddr 
                                                         >> 0x0000000cU) 
                                                        == vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_gva_vpn[5U]) 
                                                       << 1U) 
                                                      | ((vlSelfRef.__VprimaryPorts.dmem_guest_vaddr 
                                                          >> 0x0000000cU) 
                                                         == vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_gva_vpn[4U]))) 
                                                  << 4U) 
                                                 | (((((vlSelfRef.__VprimaryPorts.dmem_guest_vaddr 
                                                        >> 0x0000000cU) 
                                                       == vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_gva_vpn[3U]) 
                                                      << 3U) 
                                                     | (((vlSelfRef.__VprimaryPorts.dmem_guest_vaddr 
                                                          >> 0x0000000cU) 
                                                         == vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_gva_vpn[2U]) 
                                                        << 2U)) 
                                                    | ((((vlSelfRef.__VprimaryPorts.dmem_guest_vaddr 
                                                          >> 0x0000000cU) 
                                                         == vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_gva_vpn[1U]) 
                                                        << 1U) 
                                                       | ((vlSelfRef.__VprimaryPorts.dmem_guest_vaddr 
                                                           >> 0x0000000cU) 
                                                          == vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_gva_vpn[0U])))))));
    if (vlSelfRef.__VprimaryPorts.rst_n) {
        if (((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__ex_csr_we) 
             & (0x07c0U == ((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__ex_csr_we)
                             ? (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__ex_csr_addr)
                             : 0x07c1U)))) {
            vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__u_core__DOT__u_isa_ext__DOT__mem_mode_reg 
                = (::QData)((::IData)((1U & (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__fwd_a))));
        }
    } else {
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__u_core__DOT__u_isa_ext__DOT__mem_mode_reg = 0ULL;
    }
    vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__ex_csr_we 
        = ((::IData)(vlSelfRef.__VprimaryPorts.rst_n) 
           && (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__u_dec__DOT__csr_we));
    if (vlSelfRef.__VprimaryPorts.rst_n) {
        if (((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__ex_csr_we) 
             & (0x07c0U == ((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__ex_csr_we)
                             ? (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__ex_csr_addr)
                             : 0x07c1U)))) {
            vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__u_core__DOT__u_isa_ext__DOT__mem_mode_reg 
                = (::QData)((::IData)((1U & (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__fwd_a))));
        }
    } else {
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__u_core__DOT__u_isa_ext__DOT__mem_mode_reg = 0ULL;
    }
    vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__ex_csr_we 
        = ((::IData)(vlSelfRef.__VprimaryPorts.rst_n) 
           && (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__u_dec__DOT__csr_we));
    if (vlSelfRef.__VprimaryPorts.rst_n) {
        if (((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__ex_csr_we) 
             & (0x07c0U == ((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__ex_csr_we)
                             ? (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__ex_csr_addr)
                             : 0x07c1U)))) {
            vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__u_core__DOT__u_isa_ext__DOT__mem_mode_reg 
                = (::QData)((::IData)((1U & (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__fwd_a))));
        }
    } else {
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__u_core__DOT__u_isa_ext__DOT__mem_mode_reg = 0ULL;
    }
    vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__ex_csr_we 
        = ((::IData)(vlSelfRef.__VprimaryPorts.rst_n) 
           && (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__u_dec__DOT__csr_we));
    if (vlSelfRef.__VprimaryPorts.rst_n) {
        if (((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__ex_csr_we) 
             & (0x07c0U == ((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__ex_csr_we)
                             ? (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__ex_csr_addr)
                             : 0x07c1U)))) {
            vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__u_core__DOT__u_isa_ext__DOT__mem_mode_reg 
                = (::QData)((::IData)((1U & (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__fwd_a))));
        }
    } else {
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__u_core__DOT__u_isa_ext__DOT__mem_mode_reg = 0ULL;
    }
    vlSelfRef.__VprimaryPorts.core_tso_en = ((((2U 
                                                & ((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__u_core__DOT__u_isa_ext__DOT__mem_mode_reg) 
                                                   << 1U)) 
                                               | (1U 
                                                  & (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__u_core__DOT__u_isa_ext__DOT__mem_mode_reg))) 
                                              << 2U) 
                                             | ((2U 
                                                 & ((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__u_core__DOT__u_isa_ext__DOT__mem_mode_reg) 
                                                    << 1U)) 
                                                | (1U 
                                                   & (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__u_core__DOT__u_isa_ext__DOT__mem_mode_reg))));
    vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__ex_csr_we 
        = ((::IData)(vlSelfRef.__VprimaryPorts.rst_n) 
           && (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__u_dec__DOT__csr_we));
    if (vlSelfRef.__VprimaryPorts.rst_n) {
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__wb_rd_data 
            = vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__mem_alu_res;
        vlSelfRef.__VprimaryPorts.core_wb_data[3U] 
            = vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__wb_rd_data;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__wb_rd_data 
            = vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__mem_alu_res;
        vlSelfRef.__VprimaryPorts.core_wb_data[2U] 
            = vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__wb_rd_data;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__wb_rd_data 
            = vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__mem_alu_res;
        vlSelfRef.__VprimaryPorts.core_wb_data[1U] 
            = vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__wb_rd_data;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__wb_rd_data 
            = vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__mem_alu_res;
    } else {
        vlSelfRef.__VprimaryPorts.core_wb_data[3U] 
            = vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__wb_rd_data;
        vlSelfRef.__VprimaryPorts.core_wb_data[2U] 
            = vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__wb_rd_data;
        vlSelfRef.__VprimaryPorts.core_wb_data[1U] 
            = vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__wb_rd_data;
    }
    vlSelfRef.__VprimaryPorts.core_wb_data[0U] = vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__wb_rd_data;
    vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__mem_reg_we 
        = ((::IData)(vlSelfRef.__VprimaryPorts.rst_n) 
           && (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__ex_reg_we));
    vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__mem_reg_we 
        = ((::IData)(vlSelfRef.__VprimaryPorts.rst_n) 
           && (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__ex_reg_we));
    vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__mem_reg_we 
        = ((::IData)(vlSelfRef.__VprimaryPorts.rst_n) 
           && (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__ex_reg_we));
    vlSelfRef.__VprimaryPorts.core_wb_we = ((((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__wb_we) 
                                              << 3U) 
                                             | ((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__wb_we) 
                                                << 2U)) 
                                            | (((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__wb_we) 
                                                << 1U) 
                                               | (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__wb_we)));
    vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__mem_reg_we 
        = ((::IData)(vlSelfRef.__VprimaryPorts.rst_n) 
           && (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__ex_reg_we));
    vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__wb_rd_addr 
        = ((::IData)(vlSelfRef.__VprimaryPorts.rst_n)
            ? (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__mem_rd)
            : 0U);
    vlSelfRef.__VprimaryPorts.core_wb_addr[3U] = vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__wb_rd_addr;
    __Vdfg_Regularize_745 = ((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__wb_we) 
                             & (0U != (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__wb_rd_addr)));
    vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__wb_rd_addr 
        = ((::IData)(vlSelfRef.__VprimaryPorts.rst_n)
            ? (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__mem_rd)
            : 0U);
    vlSelfRef.__VprimaryPorts.core_wb_addr[2U] = vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__wb_rd_addr;
    __Vdfg_Regularize_748 = ((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__wb_we) 
                             & (0U != (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__wb_rd_addr)));
    vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__wb_rd_addr 
        = ((::IData)(vlSelfRef.__VprimaryPorts.rst_n)
            ? (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__mem_rd)
            : 0U);
    vlSelfRef.__VprimaryPorts.core_wb_addr[1U] = vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__wb_rd_addr;
    __Vdfg_Regularize_751 = ((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__wb_we) 
                             & (0U != (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__wb_rd_addr)));
    vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__wb_rd_addr 
        = ((::IData)(vlSelfRef.__VprimaryPorts.rst_n)
            ? (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__mem_rd)
            : 0U);
    vlSelfRef.__VprimaryPorts.core_wb_addr[0U] = vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__wb_rd_addr;
    __Vdfg_Regularize_754 = ((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__wb_we) 
                             & (0U != (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__wb_rd_addr)));
    vlSelfRef.__VprimaryPorts.snoop_invalidate_mask 
        = (0x0000000fU & ((~ ((::IData)(1U) << (::IData)(vlSelfRef.__VprimaryPorts.bus_master_id))) 
                          & (- (::IData)(((::IData)(vlSelfRef.__VprimaryPorts.dmem_is_write) 
                                          & ((::IData)(vlSelfRef.__VprimaryPorts.dmem_req_valid) 
                                             & (0U 
                                                != (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__slot_match))))))));
    vlSelfRef.__VprimaryPorts.cluster_smc_irq = 0U;
    vlSelfRef.__VprimaryPorts.cluster_smc_gpa = 0ULL;
    if ((::IData)((0U != (0x00ffU & (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__slot_match))))) {
        vlSelfRef.__VprimaryPorts.cluster_smc_irq = 
            ((1U & (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__slot_match))
              ? ((::IData)(vlSelfRef.__VprimaryPorts.dmem_is_write) 
                 & (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_is_jit_code))
              : ((2U & (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__slot_match))
                  ? ((::IData)(vlSelfRef.__VprimaryPorts.dmem_is_write) 
                     & ((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_is_jit_code) 
                        >> 1U)) : ((4U & (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__slot_match))
                                    ? ((::IData)(vlSelfRef.__VprimaryPorts.dmem_is_write) 
                                       & ((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_is_jit_code) 
                                          >> 2U)) : 
                                   ((8U & (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__slot_match))
                                     ? ((::IData)(vlSelfRef.__VprimaryPorts.dmem_is_write) 
                                        & ((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_is_jit_code) 
                                           >> 3U)) : 
                                    ((0x00000010U & (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__slot_match))
                                      ? ((::IData)(vlSelfRef.__VprimaryPorts.dmem_is_write) 
                                         & ((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_is_jit_code) 
                                            >> 4U))
                                      : ((0x00000020U 
                                          & (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__slot_match))
                                          ? ((::IData)(vlSelfRef.__VprimaryPorts.dmem_is_write) 
                                             & ((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_is_jit_code) 
                                                >> 5U))
                                          : ((0x00000040U 
                                              & (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__slot_match))
                                              ? ((::IData)(vlSelfRef.__VprimaryPorts.dmem_is_write) 
                                                 & ((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_is_jit_code) 
                                                    >> 6U))
                                              : ((::IData)(vlSelfRef.__VprimaryPorts.dmem_is_write) 
                                                 & ((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_is_jit_code) 
                                                    >> 7U)))))))));
    } else if ((::IData)((0U != (0xff00U & (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__slot_match))))) {
        vlSelfRef.__VprimaryPorts.cluster_smc_irq = 
            ((0x00000100U & (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__slot_match))
              ? ((::IData)(vlSelfRef.__VprimaryPorts.dmem_is_write) 
                 & ((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_is_jit_code) 
                    >> 8U)) : ((0x00000200U & (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__slot_match))
                                ? ((::IData)(vlSelfRef.__VprimaryPorts.dmem_is_write) 
                                   & ((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_is_jit_code) 
                                      >> 9U)) : ((0x00000400U 
                                                  & (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__slot_match))
                                                  ? 
                                                 ((::IData)(vlSelfRef.__VprimaryPorts.dmem_is_write) 
                                                  & ((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_is_jit_code) 
                                                     >> 0x0aU))
                                                  : 
                                                 ((0x00000800U 
                                                   & (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__slot_match))
                                                   ? 
                                                  ((::IData)(vlSelfRef.__VprimaryPorts.dmem_is_write) 
                                                   & ((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_is_jit_code) 
                                                      >> 0x0bU))
                                                   : 
                                                  ((0x00001000U 
                                                    & (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__slot_match))
                                                    ? 
                                                   ((::IData)(vlSelfRef.__VprimaryPorts.dmem_is_write) 
                                                    & ((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_is_jit_code) 
                                                       >> 0x0cU))
                                                    : 
                                                   ((0x00002000U 
                                                     & (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__slot_match))
                                                     ? 
                                                    ((::IData)(vlSelfRef.__VprimaryPorts.dmem_is_write) 
                                                     & ((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_is_jit_code) 
                                                        >> 0x0dU))
                                                     : 
                                                    ((0x00004000U 
                                                      & (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__slot_match))
                                                      ? 
                                                     ((::IData)(vlSelfRef.__VprimaryPorts.dmem_is_write) 
                                                      & ((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_is_jit_code) 
                                                         >> 0x0eU))
                                                      : 
                                                     ((::IData)(vlSelfRef.__VprimaryPorts.dmem_is_write) 
                                                      & ((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_is_jit_code) 
                                                         >> 0x0fU)))))))));
    }
    if (vlSelfRef.__VprimaryPorts.cluster_smc_irq) {
        vlSelfRef.__VprimaryPorts.cluster_smc_gpa = vlSelfRef.__VprimaryPorts.dmem_guest_vaddr;
    }
    vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__ex_reg_we 
        = ((::IData)(vlSelfRef.__VprimaryPorts.rst_n) 
           && ((0U != (0x0000001fU & (vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__if_id_inst 
                                      >> 7U))) & (~ (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__u_dec__DOT__csr_we))));
    vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__ex_reg_we 
        = ((::IData)(vlSelfRef.__VprimaryPorts.rst_n) 
           && ((0U != (0x0000001fU & (vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__if_id_inst 
                                      >> 7U))) & (~ (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__u_dec__DOT__csr_we))));
    vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__ex_reg_we 
        = ((::IData)(vlSelfRef.__VprimaryPorts.rst_n) 
           && ((0U != (0x0000001fU & (vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__if_id_inst 
                                      >> 7U))) & (~ (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__u_dec__DOT__csr_we))));
    vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__ex_reg_we 
        = ((::IData)(vlSelfRef.__VprimaryPorts.rst_n) 
           && ((0U != (0x0000001fU & (vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__if_id_inst 
                                      >> 7U))) & (~ (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__u_dec__DOT__csr_we))));
    if (vlSelfRef.__VprimaryPorts.rst_n) {
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__ex_csr_addr 
            = (vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__if_id_inst 
               >> 0x00000014U);
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__ex_csr_addr 
            = (vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__if_id_inst 
               >> 0x00000014U);
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__ex_csr_addr 
            = (vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__if_id_inst 
               >> 0x00000014U);
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__ex_csr_addr 
            = (vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__if_id_inst 
               >> 0x00000014U);
        if (vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__ex_sub_mode) {
            VL_SUB_W(3, __Vtemp_2, vlSelfRef.__Vdfg_Regularize_766, vlSelfRef.__Vdfg_Regularize_765);
        } else {
            VL_ADD_W(3, __Vtemp_2, vlSelfRef.__Vdfg_Regularize_765, vlSelfRef.__Vdfg_Regularize_766);
        }
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__mem_alu_res 
            = (((::QData)((::IData)(__Vtemp_2[1U])) 
                << 0x00000020U) | (::QData)((::IData)(__Vtemp_2[0U])));
        if (vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__ex_sub_mode) {
            VL_SUB_W(3, __Vtemp_5, vlSelfRef.__Vdfg_Regularize_763, vlSelfRef.__Vdfg_Regularize_762);
        } else {
            VL_ADD_W(3, __Vtemp_5, vlSelfRef.__Vdfg_Regularize_762, vlSelfRef.__Vdfg_Regularize_763);
        }
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__mem_alu_res 
            = (((::QData)((::IData)(__Vtemp_5[1U])) 
                << 0x00000020U) | (::QData)((::IData)(__Vtemp_5[0U])));
        if (vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__ex_sub_mode) {
            VL_SUB_W(3, __Vtemp_8, vlSelfRef.__Vdfg_Regularize_760, vlSelfRef.__Vdfg_Regularize_759);
        } else {
            VL_ADD_W(3, __Vtemp_8, vlSelfRef.__Vdfg_Regularize_759, vlSelfRef.__Vdfg_Regularize_760);
        }
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__mem_alu_res 
            = (((::QData)((::IData)(__Vtemp_8[1U])) 
                << 0x00000020U) | (::QData)((::IData)(__Vtemp_8[0U])));
        if (vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__ex_sub_mode) {
            VL_SUB_W(3, __Vtemp_11, vlSelfRef.__Vdfg_Regularize_757, vlSelfRef.__Vdfg_Regularize_756);
        } else {
            VL_ADD_W(3, __Vtemp_11, vlSelfRef.__Vdfg_Regularize_756, vlSelfRef.__Vdfg_Regularize_757);
        }
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__mem_alu_res 
            = (((::QData)((::IData)(__Vtemp_11[1U])) 
                << 0x00000020U) | (::QData)((::IData)(__Vtemp_11[0U])));
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__mem_rd 
            = vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__ex_rd;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__mem_rd 
            = vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__ex_rd;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__mem_rd 
            = vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__ex_rd;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__mem_rd 
            = vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__ex_rd;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__ex_sub_mode 
            = ((0x33U == (0x0000007fU & vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__if_id_inst))
                ? (::IData)((0x40000000U == (0xfe007000U 
                                             & vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__if_id_inst)))
                : (::IData)(((0x0000100bU == (0x0000107fU 
                                              & vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__if_id_inst)) 
                             & (0x73U != (0x0000007fU 
                                          & vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__if_id_inst)))));
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__ex_sub_mode 
            = ((0x33U == (0x0000007fU & vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__if_id_inst))
                ? (::IData)((0x40000000U == (0xfe007000U 
                                             & vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__if_id_inst)))
                : (::IData)(((0x0000100bU == (0x0000107fU 
                                              & vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__if_id_inst)) 
                             & (0x73U != (0x0000007fU 
                                          & vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__if_id_inst)))));
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__ex_sub_mode 
            = ((0x33U == (0x0000007fU & vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__if_id_inst))
                ? (::IData)((0x40000000U == (0xfe007000U 
                                             & vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__if_id_inst)))
                : (::IData)(((0x0000100bU == (0x0000107fU 
                                              & vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__if_id_inst)) 
                             & (0x73U != (0x0000007fU 
                                          & vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__if_id_inst)))));
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__ex_sub_mode 
            = ((0x33U == (0x0000007fU & vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__if_id_inst))
                ? (::IData)((0x40000000U == (0xfe007000U 
                                             & vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__if_id_inst)))
                : (::IData)(((0x0000100bU == (0x0000107fU 
                                              & vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__if_id_inst)) 
                             & (0x73U != (0x0000007fU 
                                          & vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__if_id_inst)))));
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__ex_rd 
            = (0x0000001fU & (vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__if_id_inst 
                              >> 7U));
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__ex_rd 
            = (0x0000001fU & (vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__if_id_inst 
                              >> 7U));
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__ex_rd 
            = (0x0000001fU & (vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__if_id_inst 
                              >> 7U));
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__ex_rd 
            = (0x0000001fU & (vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__if_id_inst 
                              >> 7U));
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__if_id_inst 
            = vlSelfRef.__VprimaryPorts.core_imem_rdata[3U];
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__if_id_inst 
            = vlSelfRef.__VprimaryPorts.core_imem_rdata[2U];
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__if_id_inst 
            = vlSelfRef.__VprimaryPorts.core_imem_rdata[1U];
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__if_id_inst 
            = vlSelfRef.__VprimaryPorts.core_imem_rdata[0U];
    } else {
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__mem_rd = 0U;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__mem_rd = 0U;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__mem_rd = 0U;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__mem_rd = 0U;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__ex_rd = 0U;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__ex_rd = 0U;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__ex_rd = 0U;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__ex_rd = 0U;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__if_id_inst = 0x00000013U;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__if_id_inst = 0x00000013U;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__if_id_inst = 0x00000013U;
        vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__if_id_inst = 0x00000013U;
    }
    __Vdfg_Regularize_744 = ((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__mem_reg_we) 
                             & (0U != (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__mem_rd)));
    __Vdfg_Regularize_747 = ((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__mem_reg_we) 
                             & (0U != (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__mem_rd)));
    __Vdfg_Regularize_750 = ((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__mem_reg_we) 
                             & (0U != (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__mem_rd)));
    __Vdfg_Regularize_753 = ((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__mem_reg_we) 
                             & (0U != (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__mem_rd)));
    vlSelfRef.__Vdfg_Regularize_765[0U] = (::IData)(
                                                    ((((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__mem_rd) 
                                                       == (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__ex_rs2)) 
                                                      & (::IData)(__Vdfg_Regularize_744))
                                                      ? vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__mem_alu_res
                                                      : 
                                                     ((((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__wb_rd_addr) 
                                                        == (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__ex_rs2)) 
                                                       & (::IData)(__Vdfg_Regularize_745))
                                                       ? vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__wb_rd_data
                                                       : vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__ex_op_b_raw)));
    vlSelfRef.__Vdfg_Regularize_765[1U] = (::IData)(
                                                    (((((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__mem_rd) 
                                                        == (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__ex_rs2)) 
                                                       & (::IData)(__Vdfg_Regularize_744))
                                                       ? vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__mem_alu_res
                                                       : 
                                                      ((((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__wb_rd_addr) 
                                                         == (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__ex_rs2)) 
                                                        & (::IData)(__Vdfg_Regularize_745))
                                                        ? vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__wb_rd_data
                                                        : vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__ex_op_b_raw)) 
                                                     >> 0x00000020U));
    vlSelfRef.__Vdfg_Regularize_765[2U] = 0U;
    vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__fwd_a 
        = ((((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__ex_rs1) 
             == (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__mem_rd)) 
            & (::IData)(__Vdfg_Regularize_744)) ? vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__mem_alu_res
            : ((((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__wb_rd_addr) 
                 == (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__ex_rs1)) 
                & (::IData)(__Vdfg_Regularize_745))
                ? vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__wb_rd_data
                : vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__ex_op_a_raw));
    vlSelfRef.__Vdfg_Regularize_762[0U] = (::IData)(
                                                    ((((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__mem_rd) 
                                                       == (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__ex_rs2)) 
                                                      & (::IData)(__Vdfg_Regularize_747))
                                                      ? vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__mem_alu_res
                                                      : 
                                                     ((((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__wb_rd_addr) 
                                                        == (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__ex_rs2)) 
                                                       & (::IData)(__Vdfg_Regularize_748))
                                                       ? vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__wb_rd_data
                                                       : vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__ex_op_b_raw)));
    vlSelfRef.__Vdfg_Regularize_762[1U] = (::IData)(
                                                    (((((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__mem_rd) 
                                                        == (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__ex_rs2)) 
                                                       & (::IData)(__Vdfg_Regularize_747))
                                                       ? vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__mem_alu_res
                                                       : 
                                                      ((((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__wb_rd_addr) 
                                                         == (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__ex_rs2)) 
                                                        & (::IData)(__Vdfg_Regularize_748))
                                                        ? vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__wb_rd_data
                                                        : vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__ex_op_b_raw)) 
                                                     >> 0x00000020U));
    vlSelfRef.__Vdfg_Regularize_762[2U] = 0U;
    vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__fwd_a 
        = ((((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__ex_rs1) 
             == (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__mem_rd)) 
            & (::IData)(__Vdfg_Regularize_747)) ? vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__mem_alu_res
            : ((((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__wb_rd_addr) 
                 == (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__ex_rs1)) 
                & (::IData)(__Vdfg_Regularize_748))
                ? vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__wb_rd_data
                : vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__ex_op_a_raw));
    vlSelfRef.__Vdfg_Regularize_759[0U] = (::IData)(
                                                    ((((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__mem_rd) 
                                                       == (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__ex_rs2)) 
                                                      & (::IData)(__Vdfg_Regularize_750))
                                                      ? vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__mem_alu_res
                                                      : 
                                                     ((((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__wb_rd_addr) 
                                                        == (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__ex_rs2)) 
                                                       & (::IData)(__Vdfg_Regularize_751))
                                                       ? vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__wb_rd_data
                                                       : vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__ex_op_b_raw)));
    vlSelfRef.__Vdfg_Regularize_759[1U] = (::IData)(
                                                    (((((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__mem_rd) 
                                                        == (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__ex_rs2)) 
                                                       & (::IData)(__Vdfg_Regularize_750))
                                                       ? vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__mem_alu_res
                                                       : 
                                                      ((((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__wb_rd_addr) 
                                                         == (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__ex_rs2)) 
                                                        & (::IData)(__Vdfg_Regularize_751))
                                                        ? vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__wb_rd_data
                                                        : vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__ex_op_b_raw)) 
                                                     >> 0x00000020U));
    vlSelfRef.__Vdfg_Regularize_759[2U] = 0U;
    vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__fwd_a 
        = ((((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__ex_rs1) 
             == (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__mem_rd)) 
            & (::IData)(__Vdfg_Regularize_750)) ? vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__mem_alu_res
            : ((((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__wb_rd_addr) 
                 == (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__ex_rs1)) 
                & (::IData)(__Vdfg_Regularize_751))
                ? vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__wb_rd_data
                : vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__ex_op_a_raw));
    vlSelfRef.__Vdfg_Regularize_756[0U] = (::IData)(
                                                    ((((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__mem_rd) 
                                                       == (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__ex_rs2)) 
                                                      & (::IData)(__Vdfg_Regularize_753))
                                                      ? vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__mem_alu_res
                                                      : 
                                                     ((((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__wb_rd_addr) 
                                                        == (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__ex_rs2)) 
                                                       & (::IData)(__Vdfg_Regularize_754))
                                                       ? vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__wb_rd_data
                                                       : vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__ex_op_b_raw)));
    vlSelfRef.__Vdfg_Regularize_756[1U] = (::IData)(
                                                    (((((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__mem_rd) 
                                                        == (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__ex_rs2)) 
                                                       & (::IData)(__Vdfg_Regularize_753))
                                                       ? vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__mem_alu_res
                                                       : 
                                                      ((((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__wb_rd_addr) 
                                                         == (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__ex_rs2)) 
                                                        & (::IData)(__Vdfg_Regularize_754))
                                                        ? vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__wb_rd_data
                                                        : vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__ex_op_b_raw)) 
                                                     >> 0x00000020U));
    vlSelfRef.__Vdfg_Regularize_756[2U] = 0U;
    vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__fwd_a 
        = ((((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__ex_rs1) 
             == (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__mem_rd)) 
            & (::IData)(__Vdfg_Regularize_753)) ? vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__mem_alu_res
            : ((((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__wb_rd_addr) 
                 == (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__ex_rs1)) 
                & (::IData)(__Vdfg_Regularize_754))
                ? vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__wb_rd_data
                : vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__ex_op_a_raw));
    vlSelfRef.__Vdfg_Regularize_766[0U] = (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__fwd_a);
    vlSelfRef.__Vdfg_Regularize_766[1U] = (::IData)(
                                                    (vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__fwd_a 
                                                     >> 0x00000020U));
    vlSelfRef.__Vdfg_Regularize_766[2U] = 0U;
    vlSelfRef.__Vdfg_Regularize_763[0U] = (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__fwd_a);
    vlSelfRef.__Vdfg_Regularize_763[1U] = (::IData)(
                                                    (vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__fwd_a 
                                                     >> 0x00000020U));
    vlSelfRef.__Vdfg_Regularize_763[2U] = 0U;
    vlSelfRef.__Vdfg_Regularize_760[0U] = (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__fwd_a);
    vlSelfRef.__Vdfg_Regularize_760[1U] = (::IData)(
                                                    (vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__fwd_a 
                                                     >> 0x00000020U));
    vlSelfRef.__Vdfg_Regularize_760[2U] = 0U;
    vlSelfRef.__Vdfg_Regularize_757[0U] = (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__fwd_a);
    vlSelfRef.__Vdfg_Regularize_757[1U] = (::IData)(
                                                    (vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__fwd_a 
                                                     >> 0x00000020U));
    vlSelfRef.__Vdfg_Regularize_757[2U] = 0U;
    vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__u_dec__DOT__csr_we 
        = ((0x33U != (0x0000007fU & vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__if_id_inst)) 
           & ((0x73U == (0x0000007fU & vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__if_id_inst)) 
              & ((1U == (7U & (vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__if_id_inst 
                               >> 0x0000000cU))) | 
                 ((2U == (7U & (vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__if_id_inst 
                                >> 0x0000000cU))) | 
                  (3U == (7U & (vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__if_id_inst 
                                >> 0x0000000cU)))))));
    vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__u_dec__DOT__csr_we 
        = ((0x33U != (0x0000007fU & vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__if_id_inst)) 
           & ((0x73U == (0x0000007fU & vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__if_id_inst)) 
              & ((1U == (7U & (vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__if_id_inst 
                               >> 0x0000000cU))) | 
                 ((2U == (7U & (vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__if_id_inst 
                                >> 0x0000000cU))) | 
                  (3U == (7U & (vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__if_id_inst 
                                >> 0x0000000cU)))))));
    vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__u_dec__DOT__csr_we 
        = ((0x33U != (0x0000007fU & vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__if_id_inst)) 
           & ((0x73U == (0x0000007fU & vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__if_id_inst)) 
              & ((1U == (7U & (vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__if_id_inst 
                               >> 0x0000000cU))) | 
                 ((2U == (7U & (vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__if_id_inst 
                                >> 0x0000000cU))) | 
                  (3U == (7U & (vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__if_id_inst 
                                >> 0x0000000cU)))))));
    vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__u_dec__DOT__csr_we 
        = ((0x33U != (0x0000007fU & vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__if_id_inst)) 
           & ((0x73U == (0x0000007fU & vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__if_id_inst)) 
              & ((1U == (7U & (vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__if_id_inst 
                               >> 0x0000000cU))) | 
                 ((2U == (7U & (vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__if_id_inst 
                                >> 0x0000000cU))) | 
                  (3U == (7U & (vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__if_id_inst 
                                >> 0x0000000cU)))))));
}

void Vomnibus_quad_cluster___024root___trigger_orInto__act_vec_vec(::VlUnpacked<::QData/*63:0*/, 1> &out, const ::VlUnpacked<::QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_quad_cluster___024root___trigger_orInto__act_vec_vec\n"); );
    // Locals
    ::IData/*31:0*/ n;
    // Body
    n = 0U;
    do {
        out[n] = (out[n] | in[n]);
        n = ((::IData)(1U) + n);
    } while ((0U >= n));
}

void Vomnibus_quad_cluster___024root___trigger_clear__act(::VlUnpacked<::QData/*63:0*/, 1> &out) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_quad_cluster___024root___trigger_clear__act\n"); );
    // Locals
    ::IData/*31:0*/ n;
    // Body
    n = 0U;
    do {
        out[n] = 0ULL;
        n = ((::IData)(1U) + n);
    } while ((1U > n));
}

#ifdef VL_DEBUG
void Vomnibus_quad_cluster___024root___eval_debug_assertions(Vomnibus_quad_cluster___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_quad_cluster___024root___eval_debug_assertions\n"); );
    Vomnibus_quad_cluster__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if (VL_UNLIKELY(((vlSelfRef.__VprimaryPorts.clk 
                      & 0xfeU)))) {
        Verilated::overWidthError("clk");
    }
    if (VL_UNLIKELY(((vlSelfRef.__VprimaryPorts.rst_n 
                      & 0xfeU)))) {
        Verilated::overWidthError("rst_n");
    }
    if (VL_UNLIKELY(((vlSelfRef.__VprimaryPorts.tlb_we 
                      & 0xfeU)))) {
        Verilated::overWidthError("tlb_we");
    }
    if (VL_UNLIKELY(((vlSelfRef.__VprimaryPorts.tlb_slot 
                      & 0xf0U)))) {
        Verilated::overWidthError("tlb_slot");
    }
    if (VL_UNLIKELY(((vlSelfRef.__VprimaryPorts.cfg_gva_vpn 
                      & 0ULL)))) {
        Verilated::overWidthError("cfg_gva_vpn");
    }
    if (VL_UNLIKELY(((vlSelfRef.__VprimaryPorts.cfg_hpa_ppn 
                      & 0ULL)))) {
        Verilated::overWidthError("cfg_hpa_ppn");
    }
    if (VL_UNLIKELY(((vlSelfRef.__VprimaryPorts.cfg_is_jit_code 
                      & 0xfeU)))) {
        Verilated::overWidthError("cfg_is_jit_code");
    }
    if (VL_UNLIKELY(((vlSelfRef.__VprimaryPorts.cfg_valid 
                      & 0xfeU)))) {
        Verilated::overWidthError("cfg_valid");
    }
    if (VL_UNLIKELY(((vlSelfRef.__VprimaryPorts.bus_master_id 
                      & 0xfcU)))) {
        Verilated::overWidthError("bus_master_id");
    }
    if (VL_UNLIKELY(((vlSelfRef.__VprimaryPorts.dmem_req_valid 
                      & 0xfeU)))) {
        Verilated::overWidthError("dmem_req_valid");
    }
    if (VL_UNLIKELY(((vlSelfRef.__VprimaryPorts.dmem_is_write 
                      & 0xfeU)))) {
        Verilated::overWidthError("dmem_is_write");
    }
}
#endif  // VL_DEBUG
