// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vomnibus_mmu.h for the primary calling header

#include "Vomnibus_mmu__pch.h"

void Vomnibus_mmu___024root___eval_sample(Vomnibus_mmu___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_mmu___024root___eval_sample\n"); );
    Vomnibus_mmu__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vomnibus_mmu___024root___dump_triggers__ico(const ::VlUnpacked<::QData/*63:0*/, 2> &triggers, const ::std::string &tag);
#endif  // VL_DEBUG
bool Vomnibus_mmu___024root___trigger_anySet__ico(const ::VlUnpacked<::QData/*63:0*/, 2> &in);
void Vomnibus_mmu___024root___ico_comb__TOP__0(Vomnibus_mmu___024root* vlSelf);

bool Vomnibus_mmu___024root___eval_ico(Vomnibus_mmu___024root* vlSelf, ::CData/*0:0*/ firstIteration) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_mmu___024root___eval_ico\n"); );
    Vomnibus_mmu__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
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
                                                            ((((vlSelfRef.__VprimaryPorts.guest_vaddr 
                                                                != vlSelfRef.__Vtrigprevexpr___TOP__guest_vaddr__0) 
                                                               << 0x0000000aU) 
                                                              | ((((::IData)(vlSelfRef.__VprimaryPorts.mem_is_write) 
                                                                   != (::IData)(vlSelfRef.__Vtrigprevexpr___TOP__mem_is_write__0)) 
                                                                  << 9U) 
                                                                 | (((::IData)(vlSelfRef.__VprimaryPorts.mem_req_valid) 
                                                                     != (::IData)(vlSelfRef.__Vtrigprevexpr___TOP__mem_req_valid__0)) 
                                                                    << 8U))) 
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
        vlSelfRef.__Vtrigprevexpr___TOP__mem_req_valid__0 
            = vlSelfRef.__VprimaryPorts.mem_req_valid;
        vlSelfRef.__Vtrigprevexpr___TOP__mem_is_write__0 
            = vlSelfRef.__VprimaryPorts.mem_is_write;
        vlSelfRef.__Vtrigprevexpr___TOP__guest_vaddr__0 
            = vlSelfRef.__VprimaryPorts.guest_vaddr;
    }
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vomnibus_mmu___024root___dump_triggers__ico(vlSelfRef.__VicoTriggered, "ico"s);
    }
#endif
    __VicoExecute = Vomnibus_mmu___024root___trigger_anySet__ico(vlSelfRef.__VicoTriggered);
    if (__VicoExecute) {
        {
            // Inlined CFunc: _eval_body__ico
            if ((((0x0000000000000500ULL & vlSelfRef.__VicoTriggered[0U])) != 0ULL)) {
                Vomnibus_mmu___024root___ico_comb__TOP__0(vlSelf);
            }
            if ((((0x0000000000000700ULL & vlSelfRef.__VicoTriggered[0U])) != 0ULL)) {
                {
                    // Inlined CFunc: _ico_comb__TOP__1
                    vlSelfRef.__VprimaryPorts.smc_trap_valid = 0U;
                    vlSelfRef.__VprimaryPorts.smc_trap_gpa = 0ULL;
                    if ((::IData)((0U != (0x00ffU & (::IData)(vlSelfRef.omnibus_mmu__DOT__slot_match))))) {
                        vlSelfRef.__VprimaryPorts.smc_trap_valid 
                            = ((1U & (::IData)(vlSelfRef.omnibus_mmu__DOT__slot_match))
                                ? ((::IData)(vlSelfRef.__VprimaryPorts.mem_is_write) 
                                   & (::IData)(vlSelfRef.omnibus_mmu__DOT__tlb_is_jit_code))
                                : ((2U & (::IData)(vlSelfRef.omnibus_mmu__DOT__slot_match))
                                    ? ((::IData)(vlSelfRef.__VprimaryPorts.mem_is_write) 
                                       & ((::IData)(vlSelfRef.omnibus_mmu__DOT__tlb_is_jit_code) 
                                          >> 1U)) : 
                                   ((4U & (::IData)(vlSelfRef.omnibus_mmu__DOT__slot_match))
                                     ? ((::IData)(vlSelfRef.__VprimaryPorts.mem_is_write) 
                                        & ((::IData)(vlSelfRef.omnibus_mmu__DOT__tlb_is_jit_code) 
                                           >> 2U)) : 
                                    ((8U & (::IData)(vlSelfRef.omnibus_mmu__DOT__slot_match))
                                      ? ((::IData)(vlSelfRef.__VprimaryPorts.mem_is_write) 
                                         & ((::IData)(vlSelfRef.omnibus_mmu__DOT__tlb_is_jit_code) 
                                            >> 3U))
                                      : ((0x00000010U 
                                          & (::IData)(vlSelfRef.omnibus_mmu__DOT__slot_match))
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
                                                  ? 
                                                 ((::IData)(vlSelfRef.__VprimaryPorts.mem_is_write) 
                                                  & ((::IData)(vlSelfRef.omnibus_mmu__DOT__tlb_is_jit_code) 
                                                     >> 6U))
                                                  : 
                                                 ((::IData)(vlSelfRef.__VprimaryPorts.mem_is_write) 
                                                  & ((::IData)(vlSelfRef.omnibus_mmu__DOT__tlb_is_jit_code) 
                                                     >> 7U)))))))));
                    } else if ((::IData)((0U != (0xff00U 
                                                 & (::IData)(vlSelfRef.omnibus_mmu__DOT__slot_match))))) {
                        vlSelfRef.__VprimaryPorts.smc_trap_valid 
                            = ((0x00000100U & (::IData)(vlSelfRef.omnibus_mmu__DOT__slot_match))
                                ? ((::IData)(vlSelfRef.__VprimaryPorts.mem_is_write) 
                                   & ((::IData)(vlSelfRef.omnibus_mmu__DOT__tlb_is_jit_code) 
                                      >> 8U)) : ((0x00000200U 
                                                  & (::IData)(vlSelfRef.omnibus_mmu__DOT__slot_match))
                                                  ? 
                                                 ((::IData)(vlSelfRef.__VprimaryPorts.mem_is_write) 
                                                  & ((::IData)(vlSelfRef.omnibus_mmu__DOT__tlb_is_jit_code) 
                                                     >> 9U))
                                                  : 
                                                 ((0x00000400U 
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
                        vlSelfRef.__VprimaryPorts.smc_trap_gpa 
                            = vlSelfRef.__VprimaryPorts.guest_vaddr;
                    }
                }
            }
        }
    }
    return (__VicoExecute);
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vomnibus_mmu___024root___dump_triggers__act(const ::VlUnpacked<::QData/*63:0*/, 1> &triggers, const ::std::string &tag);
#endif  // VL_DEBUG
void Vomnibus_mmu___024root___trigger_orInto__act_vec_vec(::VlUnpacked<::QData/*63:0*/, 1> &out, const ::VlUnpacked<::QData/*63:0*/, 1> &in);

bool Vomnibus_mmu___024root___eval_act(Vomnibus_mmu___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_mmu___024root___eval_act\n"); );
    Vomnibus_mmu__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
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
        Vomnibus_mmu___024root___dump_triggers__act(vlSelfRef.__VactTriggered, "act"s);
    }
#endif
    Vomnibus_mmu___024root___trigger_orInto__act_vec_vec(vlSelfRef.__VnbaTriggered, vlSelfRef.__VactTriggered);
    return (0U);
}

bool Vomnibus_mmu___024root___eval_inact(Vomnibus_mmu___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_mmu___024root___eval_inact\n"); );
    Vomnibus_mmu__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    return (0U);
}

bool Vomnibus_mmu___024root___trigger_anySet__act(const ::VlUnpacked<::QData/*63:0*/, 1> &in);
void Vomnibus_mmu___024root___nba_sequent__TOP__0(Vomnibus_mmu___024root* vlSelf);
void Vomnibus_mmu___024root___trigger_clear__act(::VlUnpacked<::QData/*63:0*/, 1> &out);

bool Vomnibus_mmu___024root___eval_nba(Vomnibus_mmu___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_mmu___024root___eval_nba\n"); );
    Vomnibus_mmu__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    ::CData/*0:0*/ __VnbaExecute;
    // Body
    __VnbaExecute = Vomnibus_mmu___024root___trigger_anySet__act(vlSelfRef.__VnbaTriggered);
    if (__VnbaExecute) {
        {
            // Inlined CFunc: _eval_body__nba
            if ((((3ULL & vlSelfRef.__VnbaTriggered[0U])) != 0ULL)) {
                Vomnibus_mmu___024root___nba_sequent__TOP__0(vlSelf);
            }
        }
        Vomnibus_mmu___024root___trigger_clear__act(vlSelfRef.__VnbaTriggered);
    }
    return (__VnbaExecute);
}

bool Vomnibus_mmu___024root___eval_obs(Vomnibus_mmu___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_mmu___024root___eval_obs\n"); );
    Vomnibus_mmu__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    return (0U);
}

bool Vomnibus_mmu___024root___eval_react(Vomnibus_mmu___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_mmu___024root___eval_react\n"); );
    Vomnibus_mmu__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    return (0U);
}

void Vomnibus_mmu___024root___eval_postponed(Vomnibus_mmu___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_mmu___024root___eval_postponed\n"); );
    Vomnibus_mmu__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

bool Vomnibus_mmu___024root___trigger_anySet__ico(const ::VlUnpacked<::QData/*63:0*/, 2> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_mmu___024root___trigger_anySet__ico\n"); );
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

void Vomnibus_mmu___024root___ico_comb__TOP__0(Vomnibus_mmu___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_mmu___024root___ico_comb__TOP__0\n"); );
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

bool Vomnibus_mmu___024root___trigger_anySet__act(const ::VlUnpacked<::QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_mmu___024root___trigger_anySet__act\n"); );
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

void Vomnibus_mmu___024root___nba_sequent__TOP__0(Vomnibus_mmu___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_mmu___024root___nba_sequent__TOP__0\n"); );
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
    ::QData/*51:0*/ __Vdly_Val__omnibus_mmu__DOT__tlb_gva_vpn_2;
    __Vdly_Val__omnibus_mmu__DOT__tlb_gva_vpn_2 = 0;
    ::CData/*3:0*/ __Vdly_Dim0__omnibus_mmu__DOT__tlb_gva_vpn_3;
    __Vdly_Dim0__omnibus_mmu__DOT__tlb_gva_vpn_3 = 0;
    ::CData/*0:0*/ __Vdly_Set__omnibus_mmu__DOT__tlb_gva_vpn_4;
    __Vdly_Set__omnibus_mmu__DOT__tlb_gva_vpn_4 = 0;
    ::QData/*51:0*/ __Vdly_Val__omnibus_mmu__DOT__tlb_hpa_ppn_5;
    __Vdly_Val__omnibus_mmu__DOT__tlb_hpa_ppn_5 = 0;
    ::CData/*3:0*/ __Vdly_Dim0__omnibus_mmu__DOT__tlb_hpa_ppn_6;
    __Vdly_Dim0__omnibus_mmu__DOT__tlb_hpa_ppn_6 = 0;
    ::CData/*0:0*/ __Vdly_Set__omnibus_mmu__DOT__tlb_hpa_ppn_7;
    __Vdly_Set__omnibus_mmu__DOT__tlb_hpa_ppn_7 = 0;
    // Body
    __Vdly_Set__omnibus_mmu__DOT__tlb_hpa_ppn_7 = 0U;
    __Vdly_Set__omnibus_mmu__DOT__tlb_gva_vpn_4 = 0U;
    if (vlSelfRef.__VprimaryPorts.rst_n) {
        if (vlSelfRef.__VprimaryPorts.tlb_we) {
            __Vdly_Val__omnibus_mmu__DOT__tlb_hpa_ppn_5 
                = vlSelfRef.__VprimaryPorts.cfg_hpa_ppn;
            __Vdly_Dim0__omnibus_mmu__DOT__tlb_hpa_ppn_6 
                = vlSelfRef.__VprimaryPorts.tlb_slot;
            __Vdly_Set__omnibus_mmu__DOT__tlb_hpa_ppn_7 = 1U;
            __Vdly_Val__omnibus_mmu__DOT__tlb_gva_vpn_2 
                = vlSelfRef.__VprimaryPorts.cfg_gva_vpn;
            __Vdly_Dim0__omnibus_mmu__DOT__tlb_gva_vpn_3 
                = vlSelfRef.__VprimaryPorts.tlb_slot;
            __Vdly_Set__omnibus_mmu__DOT__tlb_gva_vpn_4 = 1U;
            vlSelfRef.omnibus_mmu__DOT__tlb_is_jit_code 
                = (((~ ((::IData)(1U) << (::IData)(vlSelfRef.__VprimaryPorts.tlb_slot))) 
                    & (::IData)(vlSelfRef.omnibus_mmu__DOT__tlb_is_jit_code)) 
                   | (0x0000ffffU & ((::IData)(vlSelfRef.__VprimaryPorts.cfg_is_jit_code) 
                                     << (::IData)(vlSelfRef.__VprimaryPorts.tlb_slot))));
            vlSelfRef.omnibus_mmu__DOT__tlb_valid = 
                (((~ ((::IData)(1U) << (::IData)(vlSelfRef.__VprimaryPorts.tlb_slot))) 
                  & (::IData)(vlSelfRef.omnibus_mmu__DOT__tlb_valid)) 
                 | (0x0000ffffU & ((::IData)(vlSelfRef.__VprimaryPorts.cfg_valid) 
                                   << (::IData)(vlSelfRef.__VprimaryPorts.tlb_slot))));
        }
    } else {
        vlSelfRef.omnibus_mmu__DOT__tlb_is_jit_code = 0U;
        vlSelfRef.omnibus_mmu__DOT__tlb_valid = 0U;
    }
    if (__Vdly_Set__omnibus_mmu__DOT__tlb_hpa_ppn_7) {
        vlSelfRef.omnibus_mmu__DOT__tlb_hpa_ppn[__Vdly_Dim0__omnibus_mmu__DOT__tlb_hpa_ppn_6] 
            = __Vdly_Val__omnibus_mmu__DOT__tlb_hpa_ppn_5;
    }
    if (__Vdly_Set__omnibus_mmu__DOT__tlb_gva_vpn_4) {
        vlSelfRef.omnibus_mmu__DOT__tlb_gva_vpn[__Vdly_Dim0__omnibus_mmu__DOT__tlb_gva_vpn_3] 
            = __Vdly_Val__omnibus_mmu__DOT__tlb_gva_vpn_2;
    }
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

void Vomnibus_mmu___024root___trigger_orInto__act_vec_vec(::VlUnpacked<::QData/*63:0*/, 1> &out, const ::VlUnpacked<::QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_mmu___024root___trigger_orInto__act_vec_vec\n"); );
    // Locals
    ::IData/*31:0*/ n;
    // Body
    n = 0U;
    do {
        out[n] = (out[n] | in[n]);
        n = ((::IData)(1U) + n);
    } while ((0U >= n));
}

void Vomnibus_mmu___024root___trigger_clear__act(::VlUnpacked<::QData/*63:0*/, 1> &out) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_mmu___024root___trigger_clear__act\n"); );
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
void Vomnibus_mmu___024root___eval_debug_assertions(Vomnibus_mmu___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_mmu___024root___eval_debug_assertions\n"); );
    Vomnibus_mmu__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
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
    if (VL_UNLIKELY(((vlSelfRef.__VprimaryPorts.mem_req_valid 
                      & 0xfeU)))) {
        Verilated::overWidthError("mem_req_valid");
    }
    if (VL_UNLIKELY(((vlSelfRef.__VprimaryPorts.mem_is_write 
                      & 0xfeU)))) {
        Verilated::overWidthError("mem_is_write");
    }
}
#endif  // VL_DEBUG
