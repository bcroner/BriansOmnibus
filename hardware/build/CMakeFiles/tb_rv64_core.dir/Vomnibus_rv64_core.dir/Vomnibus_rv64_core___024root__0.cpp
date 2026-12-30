// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vomnibus_rv64_core.h for the primary calling header

#include "Vomnibus_rv64_core__pch.h"

void Vomnibus_rv64_core___024root___eval_sample(Vomnibus_rv64_core___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_rv64_core___024root___eval_sample\n"); );
    Vomnibus_rv64_core__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

void Vomnibus_rv64_core___024root___eval_triggers_vec__ico(Vomnibus_rv64_core___024root* vlSelf);
#ifdef VL_DEBUG
VL_ATTR_COLD void Vomnibus_rv64_core___024root___dump_triggers__ico(const ::VlUnpacked<::QData/*63:0*/, 2> &triggers, const ::std::string &tag);
#endif  // VL_DEBUG
bool Vomnibus_rv64_core___024root___trigger_anySet__ico(const ::VlUnpacked<::QData/*63:0*/, 2> &in);
void Vomnibus_rv64_core___024root___eval_body__ico(Vomnibus_rv64_core___024root* vlSelf);

bool Vomnibus_rv64_core___024root___eval_ico(Vomnibus_rv64_core___024root* vlSelf, ::CData/*0:0*/ firstIteration) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_rv64_core___024root___eval_ico\n"); );
    Vomnibus_rv64_core__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    ::CData/*0:0*/ __VicoExecute;
    // Body
    vlSelfRef.__VicoTriggered[1U] = ((0xfffffffffffffffeULL 
                                      & vlSelfRef.__VicoTriggered[1U]) 
                                     | (::IData)((::IData)(firstIteration)));
    Vomnibus_rv64_core___024root___eval_triggers_vec__ico(vlSelf);
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vomnibus_rv64_core___024root___dump_triggers__ico(vlSelfRef.__VicoTriggered, "ico"s);
    }
#endif
    __VicoExecute = Vomnibus_rv64_core___024root___trigger_anySet__ico(vlSelfRef.__VicoTriggered);
    if (__VicoExecute) {
        Vomnibus_rv64_core___024root___eval_body__ico(vlSelf);
    }
    return (__VicoExecute);
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vomnibus_rv64_core___024root___dump_triggers__act(const ::VlUnpacked<::QData/*63:0*/, 1> &triggers, const ::std::string &tag);
#endif  // VL_DEBUG
void Vomnibus_rv64_core___024root___trigger_orInto__act_vec_vec(::VlUnpacked<::QData/*63:0*/, 1> &out, const ::VlUnpacked<::QData/*63:0*/, 1> &in);

bool Vomnibus_rv64_core___024root___eval_act(Vomnibus_rv64_core___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_rv64_core___024root___eval_act\n"); );
    Vomnibus_rv64_core__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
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
        Vomnibus_rv64_core___024root___dump_triggers__act(vlSelfRef.__VactTriggered, "act"s);
    }
#endif
    Vomnibus_rv64_core___024root___trigger_orInto__act_vec_vec(vlSelfRef.__VnbaTriggered, vlSelfRef.__VactTriggered);
    return (0U);
}

bool Vomnibus_rv64_core___024root___eval_inact(Vomnibus_rv64_core___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_rv64_core___024root___eval_inact\n"); );
    Vomnibus_rv64_core__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    return (0U);
}

bool Vomnibus_rv64_core___024root___trigger_anySet__act(const ::VlUnpacked<::QData/*63:0*/, 1> &in);
void Vomnibus_rv64_core___024root___nba_sequent__TOP__0(Vomnibus_rv64_core___024root* vlSelf);
void Vomnibus_rv64_core___024root___trigger_clear__act(::VlUnpacked<::QData/*63:0*/, 1> &out);

bool Vomnibus_rv64_core___024root___eval_nba(Vomnibus_rv64_core___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_rv64_core___024root___eval_nba\n"); );
    Vomnibus_rv64_core__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    ::CData/*0:0*/ __VnbaExecute;
    // Body
    __VnbaExecute = Vomnibus_rv64_core___024root___trigger_anySet__act(vlSelfRef.__VnbaTriggered);
    if (__VnbaExecute) {
        {
            // Inlined CFunc: _eval_body__nba
            if ((((3ULL & vlSelfRef.__VnbaTriggered[0U])) != 0ULL)) {
                Vomnibus_rv64_core___024root___nba_sequent__TOP__0(vlSelf);
            }
        }
        Vomnibus_rv64_core___024root___trigger_clear__act(vlSelfRef.__VnbaTriggered);
    }
    return (__VnbaExecute);
}

bool Vomnibus_rv64_core___024root___eval_obs(Vomnibus_rv64_core___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_rv64_core___024root___eval_obs\n"); );
    Vomnibus_rv64_core__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    return (0U);
}

bool Vomnibus_rv64_core___024root___eval_react(Vomnibus_rv64_core___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_rv64_core___024root___eval_react\n"); );
    Vomnibus_rv64_core__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    return (0U);
}

void Vomnibus_rv64_core___024root___eval_postponed(Vomnibus_rv64_core___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_rv64_core___024root___eval_postponed\n"); );
    Vomnibus_rv64_core__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

void Vomnibus_rv64_core___024root___eval_triggers_vec__ico(Vomnibus_rv64_core___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_rv64_core___024root___eval_triggers_vec__ico\n"); );
    Vomnibus_rv64_core__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.__VicoTriggered[0U] = (::QData)((::IData)(
                                                        ((((0U 
                                                            != 
                                                            ((((((((vlSelfRef.__VprimaryPorts.guest_vreg_wdata[0U] 
                                                                    ^ vlSelfRef.__Vtrigprevexpr___TOP__guest_vreg_wdata__0[0U]) 
                                                                   | (vlSelfRef.__VprimaryPorts.guest_vreg_wdata[1U] 
                                                                      ^ vlSelfRef.__Vtrigprevexpr___TOP__guest_vreg_wdata__0[1U])) 
                                                                  | (vlSelfRef.__VprimaryPorts.guest_vreg_wdata[2U] 
                                                                     ^ vlSelfRef.__Vtrigprevexpr___TOP__guest_vreg_wdata__0[2U])) 
                                                                 | (vlSelfRef.__VprimaryPorts.guest_vreg_wdata[3U] 
                                                                    ^ vlSelfRef.__Vtrigprevexpr___TOP__guest_vreg_wdata__0[3U])) 
                                                                | (vlSelfRef.__VprimaryPorts.guest_vreg_wdata[4U] 
                                                                   ^ vlSelfRef.__Vtrigprevexpr___TOP__guest_vreg_wdata__0[4U])) 
                                                               | (vlSelfRef.__VprimaryPorts.guest_vreg_wdata[5U] 
                                                                  ^ vlSelfRef.__Vtrigprevexpr___TOP__guest_vreg_wdata__0[5U])) 
                                                              | (vlSelfRef.__VprimaryPorts.guest_vreg_wdata[6U] 
                                                                 ^ vlSelfRef.__Vtrigprevexpr___TOP__guest_vreg_wdata__0[6U])) 
                                                             | (vlSelfRef.__VprimaryPorts.guest_vreg_wdata[7U] 
                                                                ^ vlSelfRef.__Vtrigprevexpr___TOP__guest_vreg_wdata__0[7U]))) 
                                                           << 0x0000000cU) 
                                                          | ((((((::IData)(vlSelfRef.__VprimaryPorts.vreg_we) 
                                                                 != (::IData)(vlSelfRef.__Vtrigprevexpr___TOP__vreg_we__0)) 
                                                                << 3U) 
                                                               | (((::IData)(vlSelfRef.__VprimaryPorts.guest_vreg_idx) 
                                                                   != (::IData)(vlSelfRef.__Vtrigprevexpr___TOP__guest_vreg_idx__0)) 
                                                                  << 2U)) 
                                                              | ((((::IData)(vlSelfRef.__VprimaryPorts.flag_update_en) 
                                                                   != (::IData)(vlSelfRef.__Vtrigprevexpr___TOP__flag_update_en__0)) 
                                                                  << 1U) 
                                                                 | ((::IData)(vlSelfRef.__VprimaryPorts.alu_sub_mode) 
                                                                    != (::IData)(vlSelfRef.__Vtrigprevexpr___TOP__alu_sub_mode__0)))) 
                                                             << 8U)) 
                                                         | ((((((vlSelfRef.__VprimaryPorts.alu_op_b 
                                                                 != vlSelfRef.__Vtrigprevexpr___TOP__alu_op_b__0) 
                                                                << 3U) 
                                                               | ((vlSelfRef.__VprimaryPorts.alu_op_a 
                                                                   != vlSelfRef.__Vtrigprevexpr___TOP__alu_op_a__0) 
                                                                  << 2U)) 
                                                              | (((vlSelfRef.__VprimaryPorts.csr_wdata 
                                                                   != vlSelfRef.__Vtrigprevexpr___TOP__csr_wdata__0) 
                                                                  << 1U) 
                                                                 | ((::IData)(vlSelfRef.__VprimaryPorts.csr_addr) 
                                                                    != (::IData)(vlSelfRef.__Vtrigprevexpr___TOP__csr_addr__0)))) 
                                                             << 4U) 
                                                            | (((((::IData)(vlSelfRef.__VprimaryPorts.csr_we) 
                                                                  != (::IData)(vlSelfRef.__Vtrigprevexpr___TOP__csr_we__0)) 
                                                                 << 3U) 
                                                                | (((::IData)(vlSelfRef.__VprimaryPorts.active_guest_isa) 
                                                                    != (::IData)(vlSelfRef.__Vtrigprevexpr___TOP__active_guest_isa__0)) 
                                                                   << 2U)) 
                                                               | ((((::IData)(vlSelfRef.__VprimaryPorts.rst_n) 
                                                                    != (::IData)(vlSelfRef.__Vtrigprevexpr___TOP__rst_n__0)) 
                                                                   << 1U) 
                                                                  | ((::IData)(vlSelfRef.__VprimaryPorts.clk) 
                                                                     != (::IData)(vlSelfRef.__Vtrigprevexpr___TOP__clk__0))))))));
    vlSelfRef.__Vtrigprevexpr___TOP__clk__0 = vlSelfRef.__VprimaryPorts.clk;
    vlSelfRef.__Vtrigprevexpr___TOP__rst_n__0 = vlSelfRef.__VprimaryPorts.rst_n;
    vlSelfRef.__Vtrigprevexpr___TOP__active_guest_isa__0 
        = vlSelfRef.__VprimaryPorts.active_guest_isa;
    vlSelfRef.__Vtrigprevexpr___TOP__csr_we__0 = vlSelfRef.__VprimaryPorts.csr_we;
    vlSelfRef.__Vtrigprevexpr___TOP__csr_addr__0 = vlSelfRef.__VprimaryPorts.csr_addr;
    vlSelfRef.__Vtrigprevexpr___TOP__csr_wdata__0 = vlSelfRef.__VprimaryPorts.csr_wdata;
    vlSelfRef.__Vtrigprevexpr___TOP__alu_op_a__0 = vlSelfRef.__VprimaryPorts.alu_op_a;
    vlSelfRef.__Vtrigprevexpr___TOP__alu_op_b__0 = vlSelfRef.__VprimaryPorts.alu_op_b;
    vlSelfRef.__Vtrigprevexpr___TOP__alu_sub_mode__0 
        = vlSelfRef.__VprimaryPorts.alu_sub_mode;
    vlSelfRef.__Vtrigprevexpr___TOP__flag_update_en__0 
        = vlSelfRef.__VprimaryPorts.flag_update_en;
    vlSelfRef.__Vtrigprevexpr___TOP__guest_vreg_idx__0 
        = vlSelfRef.__VprimaryPorts.guest_vreg_idx;
    vlSelfRef.__Vtrigprevexpr___TOP__vreg_we__0 = vlSelfRef.__VprimaryPorts.vreg_we;
    vlSelfRef.__Vtrigprevexpr___TOP__guest_vreg_wdata__0[0U] 
        = vlSelfRef.__VprimaryPorts.guest_vreg_wdata[0U];
    vlSelfRef.__Vtrigprevexpr___TOP__guest_vreg_wdata__0[1U] 
        = vlSelfRef.__VprimaryPorts.guest_vreg_wdata[1U];
    vlSelfRef.__Vtrigprevexpr___TOP__guest_vreg_wdata__0[2U] 
        = vlSelfRef.__VprimaryPorts.guest_vreg_wdata[2U];
    vlSelfRef.__Vtrigprevexpr___TOP__guest_vreg_wdata__0[3U] 
        = vlSelfRef.__VprimaryPorts.guest_vreg_wdata[3U];
    vlSelfRef.__Vtrigprevexpr___TOP__guest_vreg_wdata__0[4U] 
        = vlSelfRef.__VprimaryPorts.guest_vreg_wdata[4U];
    vlSelfRef.__Vtrigprevexpr___TOP__guest_vreg_wdata__0[5U] 
        = vlSelfRef.__VprimaryPorts.guest_vreg_wdata[5U];
    vlSelfRef.__Vtrigprevexpr___TOP__guest_vreg_wdata__0[6U] 
        = vlSelfRef.__VprimaryPorts.guest_vreg_wdata[6U];
    vlSelfRef.__Vtrigprevexpr___TOP__guest_vreg_wdata__0[7U] 
        = vlSelfRef.__VprimaryPorts.guest_vreg_wdata[7U];
}

bool Vomnibus_rv64_core___024root___trigger_anySet__ico(const ::VlUnpacked<::QData/*63:0*/, 2> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_rv64_core___024root___trigger_anySet__ico\n"); );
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

void Vomnibus_rv64_core___024root___ico_comb__TOP__3(Vomnibus_rv64_core___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_rv64_core___024root___ico_comb__TOP__3\n"); );
    Vomnibus_rv64_core__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    ::VlWide<4>/*127:0*/ __Vdfg_Regularize_111;
    VL_ZERO_W(128, __Vdfg_Regularize_111);
    ::VlWide<4>/*127:0*/ __Vtemp_2;
    // Body
    vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_addr 
        = ((((1U != (::IData)(vlSelfRef.__VprimaryPorts.active_guest_isa)) 
             & ((::IData)(vlSelfRef.__VprimaryPorts.guest_vreg_idx) 
                >> 4U)) << 4U) | (0x0000000fU & (::IData)(vlSelfRef.__VprimaryPorts.guest_vreg_idx)));
    __Vdfg_Regularize_111[0U] = vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf
        [vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_addr][4U];
    __Vdfg_Regularize_111[1U] = vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf
        [vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_addr][5U];
    __Vdfg_Regularize_111[2U] = vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf
        [vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_addr][6U];
    __Vdfg_Regularize_111[3U] = vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf
        [vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_addr][7U];
    vlSelfRef.__VprimaryPorts.guest_vreg_rdata[0U] 
        = vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf
        [vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_addr][0U];
    vlSelfRef.__VprimaryPorts.guest_vreg_rdata[1U] 
        = vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf
        [vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_addr][1U];
    vlSelfRef.__VprimaryPorts.guest_vreg_rdata[2U] 
        = vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf
        [vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_addr][2U];
    vlSelfRef.__VprimaryPorts.guest_vreg_rdata[3U] 
        = vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf
        [vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_addr][3U];
    if ((1U == (::IData)(vlSelfRef.__VprimaryPorts.active_guest_isa))) {
        __Vtemp_2[0U] = __Vdfg_Regularize_111[0U];
        __Vtemp_2[1U] = __Vdfg_Regularize_111[1U];
        __Vtemp_2[2U] = __Vdfg_Regularize_111[2U];
        __Vtemp_2[3U] = __Vdfg_Regularize_111[3U];
    } else if ((2U == (::IData)(vlSelfRef.__VprimaryPorts.active_guest_isa))) {
        __Vtemp_2[0U] = 0U;
        __Vtemp_2[1U] = 0U;
        __Vtemp_2[2U] = 0U;
        __Vtemp_2[3U] = 0U;
    } else {
        __Vtemp_2[0U] = __Vdfg_Regularize_111[0U];
        __Vtemp_2[1U] = __Vdfg_Regularize_111[1U];
        __Vtemp_2[2U] = __Vdfg_Regularize_111[2U];
        __Vtemp_2[3U] = __Vdfg_Regularize_111[3U];
    }
    vlSelfRef.__VprimaryPorts.guest_vreg_rdata[4U] 
        = __Vtemp_2[0U];
    vlSelfRef.__VprimaryPorts.guest_vreg_rdata[5U] 
        = __Vtemp_2[1U];
    vlSelfRef.__VprimaryPorts.guest_vreg_rdata[6U] 
        = __Vtemp_2[2U];
    vlSelfRef.__VprimaryPorts.guest_vreg_rdata[7U] 
        = __Vtemp_2[3U];
}

void Vomnibus_rv64_core___024root___eval_body__ico(Vomnibus_rv64_core___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_rv64_core___024root___eval_body__ico\n"); );
    Vomnibus_rv64_core__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((((4ULL & vlSelfRef.__VicoTriggered[0U])) != 0ULL)) {
        {
            // Inlined CFunc: _ico_comb__TOP__0
            vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_byte_mask 
                = (((2U == (::IData)(vlSelfRef.__VprimaryPorts.active_guest_isa))
                     ? 0x000000000000ffffULL : 0x00000000ffffffffULL) 
                   | (- (::QData)((::IData)((1U == (::IData)(vlSelfRef.__VprimaryPorts.active_guest_isa))))));
        }
    }
    if ((((0x0000000000001004ULL & vlSelfRef.__VicoTriggered[0U])) != 0ULL)) {
        {
            // Inlined CFunc: _ico_comb__TOP__1
            ::VlWide<4>/*127:0*/ __Vinline_0__ico_comb__TOP__1___Vtemp_2;
            vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[0U] 
                = vlSelfRef.__VprimaryPorts.guest_vreg_wdata[0U];
            vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[1U] 
                = vlSelfRef.__VprimaryPorts.guest_vreg_wdata[1U];
            vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[2U] 
                = vlSelfRef.__VprimaryPorts.guest_vreg_wdata[2U];
            vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[3U] 
                = vlSelfRef.__VprimaryPorts.guest_vreg_wdata[3U];
            if ((1U == (::IData)(vlSelfRef.__VprimaryPorts.active_guest_isa))) {
                __Vinline_0__ico_comb__TOP__1___Vtemp_2[0U] 
                    = vlSelfRef.__VprimaryPorts.guest_vreg_wdata[4U];
                __Vinline_0__ico_comb__TOP__1___Vtemp_2[1U] 
                    = vlSelfRef.__VprimaryPorts.guest_vreg_wdata[5U];
                __Vinline_0__ico_comb__TOP__1___Vtemp_2[2U] 
                    = vlSelfRef.__VprimaryPorts.guest_vreg_wdata[6U];
                __Vinline_0__ico_comb__TOP__1___Vtemp_2[3U] 
                    = vlSelfRef.__VprimaryPorts.guest_vreg_wdata[7U];
            } else if ((2U == (::IData)(vlSelfRef.__VprimaryPorts.active_guest_isa))) {
                __Vinline_0__ico_comb__TOP__1___Vtemp_2[0U] = 0U;
                __Vinline_0__ico_comb__TOP__1___Vtemp_2[1U] = 0U;
                __Vinline_0__ico_comb__TOP__1___Vtemp_2[2U] = 0U;
                __Vinline_0__ico_comb__TOP__1___Vtemp_2[3U] = 0U;
            } else {
                __Vinline_0__ico_comb__TOP__1___Vtemp_2[0U] 
                    = vlSelfRef.__VprimaryPorts.guest_vreg_wdata[4U];
                __Vinline_0__ico_comb__TOP__1___Vtemp_2[1U] 
                    = vlSelfRef.__VprimaryPorts.guest_vreg_wdata[5U];
                __Vinline_0__ico_comb__TOP__1___Vtemp_2[2U] 
                    = vlSelfRef.__VprimaryPorts.guest_vreg_wdata[6U];
                __Vinline_0__ico_comb__TOP__1___Vtemp_2[3U] 
                    = vlSelfRef.__VprimaryPorts.guest_vreg_wdata[7U];
            }
            vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[4U] 
                = __Vinline_0__ico_comb__TOP__1___Vtemp_2[0U];
            vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[5U] 
                = __Vinline_0__ico_comb__TOP__1___Vtemp_2[1U];
            vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[6U] 
                = __Vinline_0__ico_comb__TOP__1___Vtemp_2[2U];
            vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[7U] 
                = __Vinline_0__ico_comb__TOP__1___Vtemp_2[3U];
            vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[8U] = 0U;
            vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[9U] = 0U;
            vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[10U] = 0U;
            vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[11U] = 0U;
            vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[12U] = 0U;
            vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[13U] = 0U;
            vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[14U] = 0U;
            vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[15U] = 0U;
        }
    }
    if ((((0x0000000000000010ULL & vlSelfRef.__VicoTriggered[0U])) != 0ULL)) {
        {
            // Inlined CFunc: _ico_comb__TOP__2
            vlSelfRef.__VprimaryPorts.csr_rdata = (
                                                   (0x07c0U 
                                                    == (::IData)(vlSelfRef.__VprimaryPorts.csr_addr))
                                                    ? vlSelfRef.omnibus_rv64_core__DOT__u_isa_ext__DOT__mem_mode_reg
                                                    : 
                                                   (vlSelfRef.omnibus_rv64_core__DOT__u_isa_ext__DOT__shadow_flags_reg 
                                                    & (- (::QData)((::IData)(
                                                                             (0x07c1U 
                                                                              == (::IData)(vlSelfRef.__VprimaryPorts.csr_addr)))))));
        }
    }
    if ((((0x0000000000000404ULL & vlSelfRef.__VicoTriggered[0U])) != 0ULL)) {
        Vomnibus_rv64_core___024root___ico_comb__TOP__3(vlSelf);
    }
    if ((((0x0000000000000080ULL & vlSelfRef.__VicoTriggered[0U])) != 0ULL)) {
        {
            // Inlined CFunc: _ico_comb__TOP__4
            vlSelfRef.__Vdfg_Regularize_108[0U] = (::IData)(vlSelfRef.__VprimaryPorts.alu_op_b);
            vlSelfRef.__Vdfg_Regularize_108[1U] = (::IData)(
                                                            (vlSelfRef.__VprimaryPorts.alu_op_b 
                                                             >> 0x00000020U));
            vlSelfRef.__Vdfg_Regularize_108[2U] = 0U;
        }
    }
    if ((((0x0000000000000040ULL & vlSelfRef.__VicoTriggered[0U])) != 0ULL)) {
        {
            // Inlined CFunc: _ico_comb__TOP__5
            vlSelfRef.__Vdfg_Regularize_109[0U] = (::IData)(vlSelfRef.__VprimaryPorts.alu_op_a);
            vlSelfRef.__Vdfg_Regularize_109[1U] = (::IData)(
                                                            (vlSelfRef.__VprimaryPorts.alu_op_a 
                                                             >> 0x00000020U));
            vlSelfRef.__Vdfg_Regularize_109[2U] = 0U;
        }
    }
    if ((((0x00000000000000c0ULL & vlSelfRef.__VicoTriggered[0U])) != 0ULL)) {
        {
            // Inlined CFunc: _ico_comb__TOP__6
            ::VlWide<3>/*95:0*/ __Vinline_0__ico_comb__TOP__6___Vtemp_2;
            ::VlWide<3>/*95:0*/ __Vinline_0__ico_comb__TOP__6___Vtemp_4;
            VL_SUB_W(3, __Vinline_0__ico_comb__TOP__6___Vtemp_2, vlSelfRef.__Vdfg_Regularize_109, vlSelfRef.__Vdfg_Regularize_108);
            vlSelfRef.__Vdfg_Regularize_107[0U] = __Vinline_0__ico_comb__TOP__6___Vtemp_2[0U];
            vlSelfRef.__Vdfg_Regularize_107[1U] = __Vinline_0__ico_comb__TOP__6___Vtemp_2[1U];
            vlSelfRef.__Vdfg_Regularize_107[2U] = (1U 
                                                   & __Vinline_0__ico_comb__TOP__6___Vtemp_2[2U]);
            VL_ADD_W(3, __Vinline_0__ico_comb__TOP__6___Vtemp_4, vlSelfRef.__Vdfg_Regularize_108, vlSelfRef.__Vdfg_Regularize_109);
            vlSelfRef.__Vdfg_Regularize_110[0U] = __Vinline_0__ico_comb__TOP__6___Vtemp_4[0U];
            vlSelfRef.__Vdfg_Regularize_110[1U] = __Vinline_0__ico_comb__TOP__6___Vtemp_4[1U];
            vlSelfRef.__Vdfg_Regularize_110[2U] = (1U 
                                                   & __Vinline_0__ico_comb__TOP__6___Vtemp_4[2U]);
        }
    }
    if ((((0x00000000000001c0ULL & vlSelfRef.__VicoTriggered[0U])) != 0ULL)) {
        {
            // Inlined CFunc: _ico_comb__TOP__7
            if (vlSelfRef.__VprimaryPorts.alu_sub_mode) {
                vlSelfRef.__Vdfg_Regularize_106[0U] 
                    = vlSelfRef.__Vdfg_Regularize_107[0U];
                vlSelfRef.__Vdfg_Regularize_106[1U] 
                    = vlSelfRef.__Vdfg_Regularize_107[1U];
                vlSelfRef.__Vdfg_Regularize_106[2U] 
                    = vlSelfRef.__Vdfg_Regularize_107[2U];
            } else {
                vlSelfRef.__Vdfg_Regularize_106[0U] 
                    = vlSelfRef.__Vdfg_Regularize_110[0U];
                vlSelfRef.__Vdfg_Regularize_106[1U] 
                    = vlSelfRef.__Vdfg_Regularize_110[1U];
                vlSelfRef.__Vdfg_Regularize_106[2U] 
                    = vlSelfRef.__Vdfg_Regularize_110[2U];
            }
            vlSelfRef.__VprimaryPorts.alu_result = 
                (((::QData)((::IData)(vlSelfRef.__Vdfg_Regularize_106[1U])) 
                  << 0x00000020U) | (::QData)((::IData)(vlSelfRef.__Vdfg_Regularize_106[0U])));
        }
    }
}

bool Vomnibus_rv64_core___024root___trigger_anySet__act(const ::VlUnpacked<::QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_rv64_core___024root___trigger_anySet__act\n"); );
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

extern const ::VlWide<16>/*511:0*/ Vomnibus_rv64_core__ConstPool__CONST_1;

void Vomnibus_rv64_core___024root___nba_sequent__TOP__0(Vomnibus_rv64_core___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_rv64_core___024root___nba_sequent__TOP__0\n"); );
    Vomnibus_rv64_core__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    ::VlWide<4>/*127:0*/ __Vdfg_Regularize_111;
    VL_ZERO_W(128, __Vdfg_Regularize_111);
    ::CData/*7:0*/ __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_2;
    __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_2 = 0;
    ::CData/*4:0*/ __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_3;
    __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_3 = 0;
    ::CData/*0:0*/ __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_4;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_4 = 0;
    ::CData/*7:0*/ __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_5;
    __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_5 = 0;
    ::CData/*4:0*/ __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_6;
    __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_6 = 0;
    ::CData/*0:0*/ __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_7;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_7 = 0;
    ::CData/*7:0*/ __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_8;
    __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_8 = 0;
    ::CData/*4:0*/ __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_9;
    __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_9 = 0;
    ::CData/*0:0*/ __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_10;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_10 = 0;
    ::CData/*7:0*/ __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_11;
    __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_11 = 0;
    ::CData/*4:0*/ __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_12;
    __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_12 = 0;
    ::CData/*0:0*/ __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_13;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_13 = 0;
    ::CData/*7:0*/ __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_14;
    __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_14 = 0;
    ::CData/*4:0*/ __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_15;
    __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_15 = 0;
    ::CData/*0:0*/ __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_16;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_16 = 0;
    ::CData/*7:0*/ __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_17;
    __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_17 = 0;
    ::CData/*4:0*/ __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_18;
    __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_18 = 0;
    ::CData/*0:0*/ __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_19;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_19 = 0;
    ::CData/*7:0*/ __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_20;
    __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_20 = 0;
    ::CData/*4:0*/ __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_21;
    __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_21 = 0;
    ::CData/*0:0*/ __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_22;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_22 = 0;
    ::CData/*7:0*/ __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_23;
    __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_23 = 0;
    ::CData/*4:0*/ __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_24;
    __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_24 = 0;
    ::CData/*0:0*/ __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_25;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_25 = 0;
    ::CData/*7:0*/ __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_26;
    __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_26 = 0;
    ::CData/*4:0*/ __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_27;
    __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_27 = 0;
    ::CData/*0:0*/ __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_28;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_28 = 0;
    ::CData/*7:0*/ __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_29;
    __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_29 = 0;
    ::CData/*4:0*/ __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_30;
    __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_30 = 0;
    ::CData/*0:0*/ __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_31;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_31 = 0;
    ::CData/*7:0*/ __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_32;
    __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_32 = 0;
    ::CData/*4:0*/ __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_33;
    __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_33 = 0;
    ::CData/*0:0*/ __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_34;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_34 = 0;
    ::CData/*7:0*/ __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_35;
    __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_35 = 0;
    ::CData/*4:0*/ __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_36;
    __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_36 = 0;
    ::CData/*0:0*/ __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_37;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_37 = 0;
    ::CData/*7:0*/ __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_38;
    __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_38 = 0;
    ::CData/*4:0*/ __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_39;
    __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_39 = 0;
    ::CData/*0:0*/ __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_40;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_40 = 0;
    ::CData/*7:0*/ __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_41;
    __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_41 = 0;
    ::CData/*4:0*/ __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_42;
    __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_42 = 0;
    ::CData/*0:0*/ __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_43;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_43 = 0;
    ::CData/*7:0*/ __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_44;
    __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_44 = 0;
    ::CData/*4:0*/ __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_45;
    __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_45 = 0;
    ::CData/*0:0*/ __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_46;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_46 = 0;
    ::CData/*7:0*/ __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_47;
    __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_47 = 0;
    ::CData/*4:0*/ __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_48;
    __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_48 = 0;
    ::CData/*0:0*/ __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_49;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_49 = 0;
    ::CData/*7:0*/ __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_50;
    __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_50 = 0;
    ::CData/*4:0*/ __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_51;
    __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_51 = 0;
    ::CData/*0:0*/ __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_52;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_52 = 0;
    ::CData/*7:0*/ __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_53;
    __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_53 = 0;
    ::CData/*4:0*/ __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_54;
    __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_54 = 0;
    ::CData/*0:0*/ __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_55;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_55 = 0;
    ::CData/*7:0*/ __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_56;
    __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_56 = 0;
    ::CData/*4:0*/ __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_57;
    __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_57 = 0;
    ::CData/*0:0*/ __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_58;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_58 = 0;
    ::CData/*7:0*/ __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_59;
    __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_59 = 0;
    ::CData/*4:0*/ __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_60;
    __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_60 = 0;
    ::CData/*0:0*/ __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_61;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_61 = 0;
    ::CData/*7:0*/ __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_62;
    __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_62 = 0;
    ::CData/*4:0*/ __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_63;
    __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_63 = 0;
    ::CData/*0:0*/ __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_64;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_64 = 0;
    ::CData/*7:0*/ __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_65;
    __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_65 = 0;
    ::CData/*4:0*/ __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_66;
    __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_66 = 0;
    ::CData/*0:0*/ __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_67;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_67 = 0;
    ::CData/*7:0*/ __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_68;
    __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_68 = 0;
    ::CData/*4:0*/ __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_69;
    __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_69 = 0;
    ::CData/*0:0*/ __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_70;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_70 = 0;
    ::CData/*7:0*/ __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_71;
    __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_71 = 0;
    ::CData/*4:0*/ __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_72;
    __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_72 = 0;
    ::CData/*0:0*/ __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_73;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_73 = 0;
    ::CData/*7:0*/ __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_74;
    __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_74 = 0;
    ::CData/*4:0*/ __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_75;
    __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_75 = 0;
    ::CData/*0:0*/ __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_76;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_76 = 0;
    ::CData/*7:0*/ __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_77;
    __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_77 = 0;
    ::CData/*4:0*/ __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_78;
    __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_78 = 0;
    ::CData/*0:0*/ __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_79;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_79 = 0;
    ::CData/*7:0*/ __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_80;
    __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_80 = 0;
    ::CData/*4:0*/ __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_81;
    __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_81 = 0;
    ::CData/*0:0*/ __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_82;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_82 = 0;
    ::CData/*7:0*/ __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_83;
    __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_83 = 0;
    ::CData/*4:0*/ __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_84;
    __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_84 = 0;
    ::CData/*0:0*/ __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_85;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_85 = 0;
    ::CData/*7:0*/ __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_86;
    __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_86 = 0;
    ::CData/*4:0*/ __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_87;
    __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_87 = 0;
    ::CData/*0:0*/ __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_88;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_88 = 0;
    ::CData/*7:0*/ __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_89;
    __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_89 = 0;
    ::CData/*4:0*/ __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_90;
    __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_90 = 0;
    ::CData/*0:0*/ __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_91;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_91 = 0;
    ::CData/*7:0*/ __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_92;
    __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_92 = 0;
    ::CData/*4:0*/ __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_93;
    __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_93 = 0;
    ::CData/*0:0*/ __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_94;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_94 = 0;
    ::CData/*7:0*/ __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_95;
    __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_95 = 0;
    ::CData/*4:0*/ __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_96;
    __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_96 = 0;
    ::CData/*0:0*/ __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_97;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_97 = 0;
    ::CData/*7:0*/ __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_98;
    __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_98 = 0;
    ::CData/*4:0*/ __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_99;
    __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_99 = 0;
    ::CData/*0:0*/ __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_100;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_100 = 0;
    ::CData/*7:0*/ __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_101;
    __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_101 = 0;
    ::CData/*4:0*/ __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_102;
    __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_102 = 0;
    ::CData/*0:0*/ __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_103;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_103 = 0;
    ::CData/*7:0*/ __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_104;
    __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_104 = 0;
    ::CData/*4:0*/ __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_105;
    __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_105 = 0;
    ::CData/*0:0*/ __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_106;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_106 = 0;
    ::CData/*7:0*/ __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_107;
    __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_107 = 0;
    ::CData/*4:0*/ __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_108;
    __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_108 = 0;
    ::CData/*0:0*/ __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_109;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_109 = 0;
    ::CData/*7:0*/ __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_110;
    __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_110 = 0;
    ::CData/*4:0*/ __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_111;
    __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_111 = 0;
    ::CData/*0:0*/ __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_112;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_112 = 0;
    ::CData/*7:0*/ __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_113;
    __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_113 = 0;
    ::CData/*4:0*/ __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_114;
    __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_114 = 0;
    ::CData/*0:0*/ __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_115;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_115 = 0;
    ::CData/*7:0*/ __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_116;
    __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_116 = 0;
    ::CData/*4:0*/ __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_117;
    __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_117 = 0;
    ::CData/*0:0*/ __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_118;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_118 = 0;
    ::CData/*7:0*/ __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_119;
    __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_119 = 0;
    ::CData/*4:0*/ __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_120;
    __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_120 = 0;
    ::CData/*0:0*/ __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_121;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_121 = 0;
    ::CData/*7:0*/ __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_122;
    __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_122 = 0;
    ::CData/*4:0*/ __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_123;
    __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_123 = 0;
    ::CData/*0:0*/ __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_124;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_124 = 0;
    ::CData/*7:0*/ __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_125;
    __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_125 = 0;
    ::CData/*4:0*/ __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_126;
    __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_126 = 0;
    ::CData/*0:0*/ __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_127;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_127 = 0;
    ::CData/*7:0*/ __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_128;
    __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_128 = 0;
    ::CData/*4:0*/ __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_129;
    __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_129 = 0;
    ::CData/*0:0*/ __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_130;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_130 = 0;
    ::CData/*7:0*/ __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_131;
    __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_131 = 0;
    ::CData/*4:0*/ __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_132;
    __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_132 = 0;
    ::CData/*0:0*/ __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_133;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_133 = 0;
    ::CData/*7:0*/ __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_134;
    __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_134 = 0;
    ::CData/*4:0*/ __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_135;
    __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_135 = 0;
    ::CData/*0:0*/ __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_136;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_136 = 0;
    ::CData/*7:0*/ __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_137;
    __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_137 = 0;
    ::CData/*4:0*/ __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_138;
    __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_138 = 0;
    ::CData/*0:0*/ __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_139;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_139 = 0;
    ::CData/*7:0*/ __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_140;
    __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_140 = 0;
    ::CData/*4:0*/ __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_141;
    __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_141 = 0;
    ::CData/*0:0*/ __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_142;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_142 = 0;
    ::CData/*7:0*/ __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_143;
    __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_143 = 0;
    ::CData/*4:0*/ __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_144;
    __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_144 = 0;
    ::CData/*0:0*/ __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_145;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_145 = 0;
    ::CData/*7:0*/ __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_146;
    __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_146 = 0;
    ::CData/*4:0*/ __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_147;
    __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_147 = 0;
    ::CData/*0:0*/ __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_148;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_148 = 0;
    ::CData/*7:0*/ __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_149;
    __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_149 = 0;
    ::CData/*4:0*/ __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_150;
    __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_150 = 0;
    ::CData/*0:0*/ __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_151;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_151 = 0;
    ::CData/*7:0*/ __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_152;
    __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_152 = 0;
    ::CData/*4:0*/ __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_153;
    __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_153 = 0;
    ::CData/*0:0*/ __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_154;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_154 = 0;
    ::CData/*7:0*/ __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_155;
    __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_155 = 0;
    ::CData/*4:0*/ __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_156;
    __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_156 = 0;
    ::CData/*0:0*/ __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_157;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_157 = 0;
    ::CData/*7:0*/ __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_158;
    __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_158 = 0;
    ::CData/*4:0*/ __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_159;
    __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_159 = 0;
    ::CData/*0:0*/ __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_160;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_160 = 0;
    ::CData/*7:0*/ __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_161;
    __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_161 = 0;
    ::CData/*4:0*/ __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_162;
    __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_162 = 0;
    ::CData/*0:0*/ __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_163;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_163 = 0;
    ::CData/*7:0*/ __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_164;
    __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_164 = 0;
    ::CData/*4:0*/ __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_165;
    __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_165 = 0;
    ::CData/*0:0*/ __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_166;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_166 = 0;
    ::CData/*7:0*/ __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_167;
    __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_167 = 0;
    ::CData/*4:0*/ __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_168;
    __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_168 = 0;
    ::CData/*0:0*/ __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_169;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_169 = 0;
    ::CData/*7:0*/ __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_170;
    __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_170 = 0;
    ::CData/*4:0*/ __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_171;
    __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_171 = 0;
    ::CData/*0:0*/ __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_172;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_172 = 0;
    ::CData/*7:0*/ __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_173;
    __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_173 = 0;
    ::CData/*4:0*/ __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_174;
    __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_174 = 0;
    ::CData/*0:0*/ __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_175;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_175 = 0;
    ::CData/*7:0*/ __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_176;
    __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_176 = 0;
    ::CData/*4:0*/ __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_177;
    __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_177 = 0;
    ::CData/*0:0*/ __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_178;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_178 = 0;
    ::CData/*7:0*/ __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_179;
    __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_179 = 0;
    ::CData/*4:0*/ __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_180;
    __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_180 = 0;
    ::CData/*0:0*/ __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_181;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_181 = 0;
    ::CData/*7:0*/ __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_182;
    __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_182 = 0;
    ::CData/*4:0*/ __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_183;
    __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_183 = 0;
    ::CData/*0:0*/ __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_184;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_184 = 0;
    ::CData/*7:0*/ __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_185;
    __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_185 = 0;
    ::CData/*4:0*/ __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_186;
    __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_186 = 0;
    ::CData/*0:0*/ __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_187;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_187 = 0;
    ::CData/*7:0*/ __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_188;
    __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_188 = 0;
    ::CData/*4:0*/ __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_189;
    __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_189 = 0;
    ::CData/*0:0*/ __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_190;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_190 = 0;
    ::CData/*7:0*/ __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_191;
    __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_191 = 0;
    ::CData/*4:0*/ __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_192;
    __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_192 = 0;
    ::CData/*0:0*/ __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_193;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_193 = 0;
    ::CData/*0:0*/ __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_194;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_194 = 0;
    ::VlWide<4>/*127:0*/ __Vtemp_2;
    // Body
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_4 = 0U;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_7 = 0U;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_10 = 0U;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_13 = 0U;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_16 = 0U;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_19 = 0U;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_22 = 0U;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_25 = 0U;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_28 = 0U;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_31 = 0U;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_34 = 0U;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_37 = 0U;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_40 = 0U;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_43 = 0U;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_46 = 0U;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_49 = 0U;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_52 = 0U;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_55 = 0U;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_58 = 0U;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_61 = 0U;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_64 = 0U;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_67 = 0U;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_70 = 0U;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_73 = 0U;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_76 = 0U;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_79 = 0U;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_82 = 0U;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_85 = 0U;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_88 = 0U;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_91 = 0U;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_94 = 0U;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_97 = 0U;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_100 = 0U;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_103 = 0U;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_106 = 0U;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_109 = 0U;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_112 = 0U;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_115 = 0U;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_118 = 0U;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_121 = 0U;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_124 = 0U;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_127 = 0U;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_130 = 0U;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_133 = 0U;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_136 = 0U;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_139 = 0U;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_142 = 0U;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_145 = 0U;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_148 = 0U;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_151 = 0U;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_154 = 0U;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_157 = 0U;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_160 = 0U;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_163 = 0U;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_166 = 0U;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_169 = 0U;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_172 = 0U;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_175 = 0U;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_178 = 0U;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_181 = 0U;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_184 = 0U;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_187 = 0U;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_190 = 0U;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_193 = 0U;
    __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_194 = 0U;
    if (vlSelfRef.__VprimaryPorts.rst_n) {
        if (vlSelfRef.__VprimaryPorts.vreg_we) {
            if ((1U & (::IData)(vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_byte_mask))) {
                __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_2 
                    = (0x000000ffU & vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[0U]);
                __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_3 
                    = vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_addr;
                __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_4 = 1U;
            }
            if ((1U & (::IData)((vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_byte_mask 
                                 >> 1U)))) {
                __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_5 
                    = (0x000000ffU & (vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[0U] 
                                      >> 8U));
                __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_6 
                    = vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_addr;
                __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_7 = 1U;
            }
            if ((1U & (::IData)((vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_byte_mask 
                                 >> 2U)))) {
                __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_8 
                    = (0x000000ffU & (vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[0U] 
                                      >> 0x00000010U));
                __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_9 
                    = vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_addr;
                __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_10 = 1U;
            }
            if ((1U & (::IData)((vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_byte_mask 
                                 >> 3U)))) {
                __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_11 
                    = (vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[0U] 
                       >> 0x00000018U);
                __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_12 
                    = vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_addr;
                __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_13 = 1U;
            }
            if ((1U & (::IData)((vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_byte_mask 
                                 >> 4U)))) {
                __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_14 
                    = (0x000000ffU & vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[1U]);
                __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_15 
                    = vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_addr;
                __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_16 = 1U;
            }
            if ((1U & (::IData)((vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_byte_mask 
                                 >> 5U)))) {
                __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_17 
                    = (0x000000ffU & (vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[1U] 
                                      >> 8U));
                __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_18 
                    = vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_addr;
                __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_19 = 1U;
            }
            if ((1U & (::IData)((vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_byte_mask 
                                 >> 6U)))) {
                __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_20 
                    = (0x000000ffU & (vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[1U] 
                                      >> 0x00000010U));
                __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_21 
                    = vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_addr;
                __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_22 = 1U;
            }
            if ((1U & (::IData)((vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_byte_mask 
                                 >> 7U)))) {
                __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_23 
                    = (vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[1U] 
                       >> 0x00000018U);
                __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_24 
                    = vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_addr;
                __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_25 = 1U;
            }
            if ((1U & (::IData)((vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_byte_mask 
                                 >> 8U)))) {
                __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_26 
                    = (0x000000ffU & vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[2U]);
                __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_27 
                    = vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_addr;
                __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_28 = 1U;
            }
            if ((1U & (::IData)((vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_byte_mask 
                                 >> 9U)))) {
                __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_29 
                    = (0x000000ffU & (vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[2U] 
                                      >> 8U));
                __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_30 
                    = vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_addr;
                __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_31 = 1U;
            }
            if ((1U & (::IData)((vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_byte_mask 
                                 >> 0x0aU)))) {
                __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_32 
                    = (0x000000ffU & (vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[2U] 
                                      >> 0x00000010U));
                __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_33 
                    = vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_addr;
                __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_34 = 1U;
            }
            if ((1U & (::IData)((vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_byte_mask 
                                 >> 0x0bU)))) {
                __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_35 
                    = (vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[2U] 
                       >> 0x00000018U);
                __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_36 
                    = vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_addr;
                __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_37 = 1U;
            }
            if ((1U & (::IData)((vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_byte_mask 
                                 >> 0x0cU)))) {
                __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_38 
                    = (0x000000ffU & vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[3U]);
                __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_39 
                    = vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_addr;
                __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_40 = 1U;
            }
            if ((1U & (::IData)((vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_byte_mask 
                                 >> 0x0dU)))) {
                __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_41 
                    = (0x000000ffU & (vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[3U] 
                                      >> 8U));
                __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_42 
                    = vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_addr;
                __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_43 = 1U;
            }
            if ((1U & (::IData)((vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_byte_mask 
                                 >> 0x0eU)))) {
                __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_44 
                    = (0x000000ffU & (vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[3U] 
                                      >> 0x00000010U));
                __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_45 
                    = vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_addr;
                __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_46 = 1U;
            }
            if ((1U & (::IData)((vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_byte_mask 
                                 >> 0x0fU)))) {
                __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_47 
                    = (vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[3U] 
                       >> 0x00000018U);
                __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_48 
                    = vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_addr;
                __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_49 = 1U;
            }
            if ((1U & (::IData)((vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_byte_mask 
                                 >> 0x10U)))) {
                __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_50 
                    = (0x000000ffU & vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[4U]);
                __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_51 
                    = vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_addr;
                __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_52 = 1U;
            }
            if ((1U & (::IData)((vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_byte_mask 
                                 >> 0x11U)))) {
                __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_53 
                    = (0x000000ffU & (vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[4U] 
                                      >> 8U));
                __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_54 
                    = vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_addr;
                __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_55 = 1U;
            }
            if ((1U & (::IData)((vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_byte_mask 
                                 >> 0x12U)))) {
                __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_56 
                    = (0x000000ffU & (vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[4U] 
                                      >> 0x00000010U));
                __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_57 
                    = vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_addr;
                __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_58 = 1U;
            }
            if ((1U & (::IData)((vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_byte_mask 
                                 >> 0x13U)))) {
                __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_59 
                    = (vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[4U] 
                       >> 0x00000018U);
                __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_60 
                    = vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_addr;
                __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_61 = 1U;
            }
            if ((1U & (::IData)((vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_byte_mask 
                                 >> 0x14U)))) {
                __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_62 
                    = (0x000000ffU & vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[5U]);
                __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_63 
                    = vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_addr;
                __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_64 = 1U;
            }
            if ((1U & (::IData)((vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_byte_mask 
                                 >> 0x15U)))) {
                __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_65 
                    = (0x000000ffU & (vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[5U] 
                                      >> 8U));
                __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_66 
                    = vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_addr;
                __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_67 = 1U;
            }
            if ((1U & (::IData)((vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_byte_mask 
                                 >> 0x16U)))) {
                __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_68 
                    = (0x000000ffU & (vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[5U] 
                                      >> 0x00000010U));
                __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_69 
                    = vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_addr;
                __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_70 = 1U;
            }
            if ((1U & (::IData)((vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_byte_mask 
                                 >> 0x17U)))) {
                __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_71 
                    = (vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[5U] 
                       >> 0x00000018U);
                __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_72 
                    = vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_addr;
                __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_73 = 1U;
            }
            if ((1U & (::IData)((vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_byte_mask 
                                 >> 0x18U)))) {
                __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_74 
                    = (0x000000ffU & vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[6U]);
                __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_75 
                    = vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_addr;
                __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_76 = 1U;
            }
            if ((1U & (::IData)((vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_byte_mask 
                                 >> 0x19U)))) {
                __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_77 
                    = (0x000000ffU & (vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[6U] 
                                      >> 8U));
                __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_78 
                    = vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_addr;
                __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_79 = 1U;
            }
            if ((1U & (::IData)((vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_byte_mask 
                                 >> 0x1aU)))) {
                __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_80 
                    = (0x000000ffU & (vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[6U] 
                                      >> 0x00000010U));
                __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_81 
                    = vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_addr;
                __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_82 = 1U;
            }
            if ((1U & (::IData)((vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_byte_mask 
                                 >> 0x1bU)))) {
                __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_83 
                    = (vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[6U] 
                       >> 0x00000018U);
                __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_84 
                    = vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_addr;
                __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_85 = 1U;
            }
            if ((1U & (::IData)((vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_byte_mask 
                                 >> 0x1cU)))) {
                __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_86 
                    = (0x000000ffU & vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[7U]);
                __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_87 
                    = vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_addr;
                __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_88 = 1U;
            }
            if ((1U & (::IData)((vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_byte_mask 
                                 >> 0x1dU)))) {
                __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_89 
                    = (0x000000ffU & (vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[7U] 
                                      >> 8U));
                __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_90 
                    = vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_addr;
                __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_91 = 1U;
            }
            if ((1U & (::IData)((vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_byte_mask 
                                 >> 0x1eU)))) {
                __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_92 
                    = (0x000000ffU & (vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[7U] 
                                      >> 0x00000010U));
                __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_93 
                    = vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_addr;
                __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_94 = 1U;
            }
            if ((1U & (::IData)((vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_byte_mask 
                                 >> 0x1fU)))) {
                __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_95 
                    = (vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[7U] 
                       >> 0x00000018U);
                __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_96 
                    = vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_addr;
                __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_97 = 1U;
            }
            if ((1U & (::IData)((vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_byte_mask 
                                 >> 0x20U)))) {
                __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_98 
                    = (0x000000ffU & vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[8U]);
                __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_99 
                    = vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_addr;
                __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_100 = 1U;
            }
            if ((1U & (::IData)((vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_byte_mask 
                                 >> 0x21U)))) {
                __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_101 
                    = (0x000000ffU & (vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[8U] 
                                      >> 8U));
                __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_102 
                    = vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_addr;
                __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_103 = 1U;
            }
            if ((1U & (::IData)((vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_byte_mask 
                                 >> 0x22U)))) {
                __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_104 
                    = (0x000000ffU & (vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[8U] 
                                      >> 0x00000010U));
                __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_105 
                    = vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_addr;
                __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_106 = 1U;
            }
            if ((1U & (::IData)((vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_byte_mask 
                                 >> 0x23U)))) {
                __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_107 
                    = (vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[8U] 
                       >> 0x00000018U);
                __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_108 
                    = vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_addr;
                __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_109 = 1U;
            }
            if ((1U & (::IData)((vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_byte_mask 
                                 >> 0x24U)))) {
                __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_110 
                    = (0x000000ffU & vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[9U]);
                __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_111 
                    = vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_addr;
                __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_112 = 1U;
            }
            if ((1U & (::IData)((vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_byte_mask 
                                 >> 0x25U)))) {
                __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_113 
                    = (0x000000ffU & (vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[9U] 
                                      >> 8U));
                __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_114 
                    = vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_addr;
                __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_115 = 1U;
            }
            if ((1U & (::IData)((vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_byte_mask 
                                 >> 0x26U)))) {
                __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_116 
                    = (0x000000ffU & (vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[9U] 
                                      >> 0x00000010U));
                __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_117 
                    = vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_addr;
                __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_118 = 1U;
            }
            if ((1U & (::IData)((vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_byte_mask 
                                 >> 0x27U)))) {
                __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_119 
                    = (vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[9U] 
                       >> 0x00000018U);
                __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_120 
                    = vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_addr;
                __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_121 = 1U;
            }
            if ((1U & (::IData)((vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_byte_mask 
                                 >> 0x28U)))) {
                __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_122 
                    = (0x000000ffU & vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[10U]);
                __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_123 
                    = vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_addr;
                __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_124 = 1U;
            }
            if ((1U & (::IData)((vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_byte_mask 
                                 >> 0x29U)))) {
                __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_125 
                    = (0x000000ffU & (vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[10U] 
                                      >> 8U));
                __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_126 
                    = vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_addr;
                __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_127 = 1U;
            }
            if ((1U & (::IData)((vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_byte_mask 
                                 >> 0x2aU)))) {
                __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_128 
                    = (0x000000ffU & (vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[10U] 
                                      >> 0x00000010U));
                __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_129 
                    = vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_addr;
                __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_130 = 1U;
            }
            if ((1U & (::IData)((vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_byte_mask 
                                 >> 0x2bU)))) {
                __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_131 
                    = (vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[10U] 
                       >> 0x00000018U);
                __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_132 
                    = vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_addr;
                __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_133 = 1U;
            }
            if ((1U & (::IData)((vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_byte_mask 
                                 >> 0x2cU)))) {
                __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_134 
                    = (0x000000ffU & vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[11U]);
                __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_135 
                    = vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_addr;
                __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_136 = 1U;
            }
            if ((1U & (::IData)((vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_byte_mask 
                                 >> 0x2dU)))) {
                __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_137 
                    = (0x000000ffU & (vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[11U] 
                                      >> 8U));
                __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_138 
                    = vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_addr;
                __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_139 = 1U;
            }
            if ((1U & (::IData)((vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_byte_mask 
                                 >> 0x2eU)))) {
                __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_140 
                    = (0x000000ffU & (vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[11U] 
                                      >> 0x00000010U));
                __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_141 
                    = vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_addr;
                __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_142 = 1U;
            }
            if ((1U & (::IData)((vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_byte_mask 
                                 >> 0x2fU)))) {
                __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_143 
                    = (vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[11U] 
                       >> 0x00000018U);
                __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_144 
                    = vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_addr;
                __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_145 = 1U;
            }
            if ((1U & (::IData)((vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_byte_mask 
                                 >> 0x30U)))) {
                __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_146 
                    = (0x000000ffU & vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[12U]);
                __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_147 
                    = vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_addr;
                __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_148 = 1U;
            }
            if ((1U & (::IData)((vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_byte_mask 
                                 >> 0x31U)))) {
                __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_149 
                    = (0x000000ffU & (vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[12U] 
                                      >> 8U));
                __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_150 
                    = vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_addr;
                __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_151 = 1U;
            }
            if ((1U & (::IData)((vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_byte_mask 
                                 >> 0x32U)))) {
                __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_152 
                    = (0x000000ffU & (vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[12U] 
                                      >> 0x00000010U));
                __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_153 
                    = vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_addr;
                __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_154 = 1U;
            }
            if ((1U & (::IData)((vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_byte_mask 
                                 >> 0x33U)))) {
                __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_155 
                    = (vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[12U] 
                       >> 0x00000018U);
                __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_156 
                    = vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_addr;
                __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_157 = 1U;
            }
            if ((1U & (::IData)((vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_byte_mask 
                                 >> 0x34U)))) {
                __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_158 
                    = (0x000000ffU & vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[13U]);
                __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_159 
                    = vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_addr;
                __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_160 = 1U;
            }
            if ((1U & (::IData)((vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_byte_mask 
                                 >> 0x35U)))) {
                __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_161 
                    = (0x000000ffU & (vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[13U] 
                                      >> 8U));
                __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_162 
                    = vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_addr;
                __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_163 = 1U;
            }
            if ((1U & (::IData)((vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_byte_mask 
                                 >> 0x36U)))) {
                __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_164 
                    = (0x000000ffU & (vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[13U] 
                                      >> 0x00000010U));
                __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_165 
                    = vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_addr;
                __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_166 = 1U;
            }
            if ((1U & (::IData)((vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_byte_mask 
                                 >> 0x37U)))) {
                __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_167 
                    = (vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[13U] 
                       >> 0x00000018U);
                __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_168 
                    = vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_addr;
                __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_169 = 1U;
            }
            if ((1U & (::IData)((vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_byte_mask 
                                 >> 0x38U)))) {
                __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_170 
                    = (0x000000ffU & vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[14U]);
                __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_171 
                    = vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_addr;
                __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_172 = 1U;
            }
            if ((1U & (::IData)((vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_byte_mask 
                                 >> 0x39U)))) {
                __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_173 
                    = (0x000000ffU & (vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[14U] 
                                      >> 8U));
                __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_174 
                    = vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_addr;
                __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_175 = 1U;
            }
            if ((1U & (::IData)((vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_byte_mask 
                                 >> 0x3aU)))) {
                __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_176 
                    = (0x000000ffU & (vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[14U] 
                                      >> 0x00000010U));
                __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_177 
                    = vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_addr;
                __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_178 = 1U;
            }
            if ((1U & (::IData)((vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_byte_mask 
                                 >> 0x3bU)))) {
                __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_179 
                    = (vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[14U] 
                       >> 0x00000018U);
                __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_180 
                    = vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_addr;
                __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_181 = 1U;
            }
            if ((1U & (::IData)((vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_byte_mask 
                                 >> 0x3cU)))) {
                __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_182 
                    = (0x000000ffU & vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[15U]);
                __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_183 
                    = vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_addr;
                __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_184 = 1U;
            }
            if ((1U & (::IData)((vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_byte_mask 
                                 >> 0x3dU)))) {
                __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_185 
                    = (0x000000ffU & (vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[15U] 
                                      >> 8U));
                __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_186 
                    = vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_addr;
                __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_187 = 1U;
            }
            if ((1U & (::IData)((vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_byte_mask 
                                 >> 0x3eU)))) {
                __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_188 
                    = (0x000000ffU & (vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[15U] 
                                      >> 0x00000010U));
                __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_189 
                    = vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_addr;
                __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_190 = 1U;
            }
            if ((1U & (::IData)((vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_byte_mask 
                                 >> 0x3fU)))) {
                __Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_191 
                    = (vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[15U] 
                       >> 0x00000018U);
                __Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_192 
                    = vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_addr;
                __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_193 = 1U;
            }
        }
        if (((::IData)(vlSelfRef.__VprimaryPorts.csr_we) 
             & (0x07c0U == (::IData)(vlSelfRef.__VprimaryPorts.csr_addr)))) {
            vlSelfRef.omnibus_rv64_core__DOT__u_isa_ext__DOT__mem_mode_reg 
                = (::QData)((::IData)((1U & (::IData)(vlSelfRef.__VprimaryPorts.csr_wdata))));
        }
        if (((::IData)(vlSelfRef.__VprimaryPorts.csr_we) 
             & (0x07c1U == (::IData)(vlSelfRef.__VprimaryPorts.csr_addr)))) {
            vlSelfRef.omnibus_rv64_core__DOT__u_isa_ext__DOT__shadow_flags_reg 
                = vlSelfRef.__VprimaryPorts.csr_wdata;
        } else if (vlSelfRef.__VprimaryPorts.flag_update_en) {
            vlSelfRef.omnibus_rv64_core__DOT__u_isa_ext__DOT__shadow_flags_reg 
                = ((0xfffffffffffffff0ULL & vlSelfRef.omnibus_rv64_core__DOT__u_isa_ext__DOT__shadow_flags_reg) 
                   | (::IData)((::IData)((((((::IData)(vlSelfRef.__VprimaryPorts.alu_sub_mode)
                                              ? (((1U 
                                                   & (::IData)(
                                                               (vlSelfRef.__VprimaryPorts.alu_op_a 
                                                                >> 0x0000003fU))) 
                                                  != 
                                                  (1U 
                                                   & (::IData)(
                                                               (vlSelfRef.__VprimaryPorts.alu_op_b 
                                                                >> 0x0000003fU)))) 
                                                 & ((1U 
                                                     & (::IData)(
                                                                 (vlSelfRef.__VprimaryPorts.alu_op_a 
                                                                  >> 0x0000003fU))) 
                                                    != 
                                                    (vlSelfRef.__Vdfg_Regularize_107[1U] 
                                                     >> 0x0000001fU)))
                                              : (((1U 
                                                   & (::IData)(
                                                               (vlSelfRef.__VprimaryPorts.alu_op_a 
                                                                >> 0x0000003fU))) 
                                                  == 
                                                  (1U 
                                                   & (::IData)(
                                                               (vlSelfRef.__VprimaryPorts.alu_op_b 
                                                                >> 0x0000003fU)))) 
                                                 & ((1U 
                                                     & (::IData)(
                                                                 (vlSelfRef.__VprimaryPorts.alu_op_a 
                                                                  >> 0x0000003fU))) 
                                                    != 
                                                    (vlSelfRef.__Vdfg_Regularize_110[1U] 
                                                     >> 0x0000001fU)))) 
                                            << 3U) 
                                           | (4U & 
                                              (vlSelfRef.__Vdfg_Regularize_106[2U] 
                                               << 2U))) 
                                          | (((0ULL 
                                               == vlSelfRef.__VprimaryPorts.alu_result) 
                                              << 1U) 
                                             | (vlSelfRef.__Vdfg_Regularize_106[1U] 
                                                >> 0x0000001fU))))));
        }
    } else {
        __Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_194 = 1U;
        vlSelfRef.omnibus_rv64_core__DOT__u_isa_ext__DOT__mem_mode_reg = 0ULL;
        vlSelfRef.omnibus_rv64_core__DOT__u_isa_ext__DOT__shadow_flags_reg = 0ULL;
    }
    if (__Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_4) {
        vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_3][0U] 
            = ((0xffffff00U & vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf
                [__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_3][0U]) 
               | (::IData)(__Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_2));
    }
    if (__Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_7) {
        vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_6][0U] 
            = ((0xffff00ffU & vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf
                [__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_6][0U]) 
               | ((::IData)(__Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_5) 
                  << 8U));
    }
    if (__Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_10) {
        vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_9][0U] 
            = ((0xff00ffffU & vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf
                [__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_9][0U]) 
               | ((::IData)(__Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_8) 
                  << 0x00000010U));
    }
    if (__Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_13) {
        vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_12][0U] 
            = ((0x00ffffffU & vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf
                [__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_12][0U]) 
               | ((::IData)(__Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_11) 
                  << 0x00000018U));
    }
    if (__Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_16) {
        vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_15][1U] 
            = ((0xffffff00U & vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf
                [__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_15][1U]) 
               | (::IData)(__Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_14));
    }
    if (__Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_19) {
        vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_18][1U] 
            = ((0xffff00ffU & vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf
                [__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_18][1U]) 
               | ((::IData)(__Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_17) 
                  << 8U));
    }
    if (__Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_22) {
        vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_21][1U] 
            = ((0xff00ffffU & vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf
                [__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_21][1U]) 
               | ((::IData)(__Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_20) 
                  << 0x00000010U));
    }
    if (__Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_25) {
        vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_24][1U] 
            = ((0x00ffffffU & vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf
                [__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_24][1U]) 
               | ((::IData)(__Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_23) 
                  << 0x00000018U));
    }
    if (__Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_28) {
        vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_27][2U] 
            = ((0xffffff00U & vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf
                [__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_27][2U]) 
               | (::IData)(__Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_26));
    }
    if (__Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_31) {
        vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_30][2U] 
            = ((0xffff00ffU & vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf
                [__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_30][2U]) 
               | ((::IData)(__Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_29) 
                  << 8U));
    }
    if (__Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_34) {
        vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_33][2U] 
            = ((0xff00ffffU & vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf
                [__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_33][2U]) 
               | ((::IData)(__Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_32) 
                  << 0x00000010U));
    }
    if (__Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_37) {
        vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_36][2U] 
            = ((0x00ffffffU & vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf
                [__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_36][2U]) 
               | ((::IData)(__Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_35) 
                  << 0x00000018U));
    }
    if (__Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_40) {
        vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_39][3U] 
            = ((0xffffff00U & vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf
                [__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_39][3U]) 
               | (::IData)(__Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_38));
    }
    if (__Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_43) {
        vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_42][3U] 
            = ((0xffff00ffU & vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf
                [__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_42][3U]) 
               | ((::IData)(__Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_41) 
                  << 8U));
    }
    if (__Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_46) {
        vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_45][3U] 
            = ((0xff00ffffU & vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf
                [__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_45][3U]) 
               | ((::IData)(__Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_44) 
                  << 0x00000010U));
    }
    if (__Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_49) {
        vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_48][3U] 
            = ((0x00ffffffU & vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf
                [__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_48][3U]) 
               | ((::IData)(__Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_47) 
                  << 0x00000018U));
    }
    if (__Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_52) {
        vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_51][4U] 
            = ((0xffffff00U & vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf
                [__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_51][4U]) 
               | (::IData)(__Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_50));
    }
    if (__Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_55) {
        vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_54][4U] 
            = ((0xffff00ffU & vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf
                [__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_54][4U]) 
               | ((::IData)(__Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_53) 
                  << 8U));
    }
    if (__Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_58) {
        vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_57][4U] 
            = ((0xff00ffffU & vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf
                [__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_57][4U]) 
               | ((::IData)(__Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_56) 
                  << 0x00000010U));
    }
    if (__Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_61) {
        vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_60][4U] 
            = ((0x00ffffffU & vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf
                [__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_60][4U]) 
               | ((::IData)(__Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_59) 
                  << 0x00000018U));
    }
    if (__Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_64) {
        vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_63][5U] 
            = ((0xffffff00U & vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf
                [__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_63][5U]) 
               | (::IData)(__Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_62));
    }
    if (__Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_67) {
        vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_66][5U] 
            = ((0xffff00ffU & vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf
                [__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_66][5U]) 
               | ((::IData)(__Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_65) 
                  << 8U));
    }
    if (__Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_70) {
        vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_69][5U] 
            = ((0xff00ffffU & vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf
                [__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_69][5U]) 
               | ((::IData)(__Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_68) 
                  << 0x00000010U));
    }
    if (__Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_73) {
        vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_72][5U] 
            = ((0x00ffffffU & vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf
                [__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_72][5U]) 
               | ((::IData)(__Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_71) 
                  << 0x00000018U));
    }
    if (__Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_76) {
        vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_75][6U] 
            = ((0xffffff00U & vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf
                [__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_75][6U]) 
               | (::IData)(__Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_74));
    }
    if (__Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_79) {
        vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_78][6U] 
            = ((0xffff00ffU & vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf
                [__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_78][6U]) 
               | ((::IData)(__Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_77) 
                  << 8U));
    }
    if (__Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_82) {
        vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_81][6U] 
            = ((0xff00ffffU & vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf
                [__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_81][6U]) 
               | ((::IData)(__Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_80) 
                  << 0x00000010U));
    }
    if (__Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_85) {
        vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_84][6U] 
            = ((0x00ffffffU & vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf
                [__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_84][6U]) 
               | ((::IData)(__Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_83) 
                  << 0x00000018U));
    }
    if (__Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_88) {
        vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_87][7U] 
            = ((0xffffff00U & vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf
                [__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_87][7U]) 
               | (::IData)(__Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_86));
    }
    if (__Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_91) {
        vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_90][7U] 
            = ((0xffff00ffU & vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf
                [__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_90][7U]) 
               | ((::IData)(__Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_89) 
                  << 8U));
    }
    if (__Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_94) {
        vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_93][7U] 
            = ((0xff00ffffU & vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf
                [__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_93][7U]) 
               | ((::IData)(__Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_92) 
                  << 0x00000010U));
    }
    if (__Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_97) {
        vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_96][7U] 
            = ((0x00ffffffU & vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf
                [__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_96][7U]) 
               | ((::IData)(__Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_95) 
                  << 0x00000018U));
    }
    if (__Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_100) {
        vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_99][8U] 
            = ((0xffffff00U & vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf
                [__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_99][8U]) 
               | (::IData)(__Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_98));
    }
    if (__Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_103) {
        vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_102][8U] 
            = ((0xffff00ffU & vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf
                [__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_102][8U]) 
               | ((::IData)(__Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_101) 
                  << 8U));
    }
    if (__Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_106) {
        vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_105][8U] 
            = ((0xff00ffffU & vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf
                [__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_105][8U]) 
               | ((::IData)(__Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_104) 
                  << 0x00000010U));
    }
    if (__Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_109) {
        vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_108][8U] 
            = ((0x00ffffffU & vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf
                [__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_108][8U]) 
               | ((::IData)(__Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_107) 
                  << 0x00000018U));
    }
    if (__Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_112) {
        vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_111][9U] 
            = ((0xffffff00U & vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf
                [__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_111][9U]) 
               | (::IData)(__Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_110));
    }
    if (__Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_115) {
        vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_114][9U] 
            = ((0xffff00ffU & vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf
                [__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_114][9U]) 
               | ((::IData)(__Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_113) 
                  << 8U));
    }
    if (__Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_118) {
        vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_117][9U] 
            = ((0xff00ffffU & vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf
                [__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_117][9U]) 
               | ((::IData)(__Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_116) 
                  << 0x00000010U));
    }
    if (__Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_121) {
        vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_120][9U] 
            = ((0x00ffffffU & vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf
                [__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_120][9U]) 
               | ((::IData)(__Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_119) 
                  << 0x00000018U));
    }
    if (__Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_124) {
        vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_123][10U] 
            = ((0xffffff00U & vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf
                [__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_123][10U]) 
               | (::IData)(__Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_122));
    }
    if (__Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_127) {
        vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_126][10U] 
            = ((0xffff00ffU & vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf
                [__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_126][10U]) 
               | ((::IData)(__Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_125) 
                  << 8U));
    }
    if (__Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_130) {
        vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_129][10U] 
            = ((0xff00ffffU & vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf
                [__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_129][10U]) 
               | ((::IData)(__Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_128) 
                  << 0x00000010U));
    }
    if (__Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_133) {
        vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_132][10U] 
            = ((0x00ffffffU & vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf
                [__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_132][10U]) 
               | ((::IData)(__Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_131) 
                  << 0x00000018U));
    }
    if (__Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_136) {
        vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_135][11U] 
            = ((0xffffff00U & vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf
                [__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_135][11U]) 
               | (::IData)(__Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_134));
    }
    if (__Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_139) {
        vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_138][11U] 
            = ((0xffff00ffU & vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf
                [__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_138][11U]) 
               | ((::IData)(__Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_137) 
                  << 8U));
    }
    if (__Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_142) {
        vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_141][11U] 
            = ((0xff00ffffU & vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf
                [__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_141][11U]) 
               | ((::IData)(__Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_140) 
                  << 0x00000010U));
    }
    if (__Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_145) {
        vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_144][11U] 
            = ((0x00ffffffU & vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf
                [__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_144][11U]) 
               | ((::IData)(__Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_143) 
                  << 0x00000018U));
    }
    if (__Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_148) {
        vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_147][12U] 
            = ((0xffffff00U & vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf
                [__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_147][12U]) 
               | (::IData)(__Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_146));
    }
    if (__Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_151) {
        vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_150][12U] 
            = ((0xffff00ffU & vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf
                [__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_150][12U]) 
               | ((::IData)(__Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_149) 
                  << 8U));
    }
    if (__Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_154) {
        vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_153][12U] 
            = ((0xff00ffffU & vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf
                [__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_153][12U]) 
               | ((::IData)(__Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_152) 
                  << 0x00000010U));
    }
    if (__Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_157) {
        vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_156][12U] 
            = ((0x00ffffffU & vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf
                [__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_156][12U]) 
               | ((::IData)(__Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_155) 
                  << 0x00000018U));
    }
    if (__Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_160) {
        vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_159][13U] 
            = ((0xffffff00U & vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf
                [__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_159][13U]) 
               | (::IData)(__Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_158));
    }
    if (__Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_163) {
        vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_162][13U] 
            = ((0xffff00ffU & vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf
                [__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_162][13U]) 
               | ((::IData)(__Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_161) 
                  << 8U));
    }
    if (__Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_166) {
        vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_165][13U] 
            = ((0xff00ffffU & vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf
                [__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_165][13U]) 
               | ((::IData)(__Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_164) 
                  << 0x00000010U));
    }
    if (__Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_169) {
        vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_168][13U] 
            = ((0x00ffffffU & vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf
                [__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_168][13U]) 
               | ((::IData)(__Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_167) 
                  << 0x00000018U));
    }
    if (__Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_172) {
        vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_171][14U] 
            = ((0xffffff00U & vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf
                [__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_171][14U]) 
               | (::IData)(__Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_170));
    }
    if (__Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_175) {
        vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_174][14U] 
            = ((0xffff00ffU & vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf
                [__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_174][14U]) 
               | ((::IData)(__Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_173) 
                  << 8U));
    }
    if (__Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_178) {
        vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_177][14U] 
            = ((0xff00ffffU & vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf
                [__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_177][14U]) 
               | ((::IData)(__Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_176) 
                  << 0x00000010U));
    }
    if (__Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_181) {
        vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_180][14U] 
            = ((0x00ffffffU & vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf
                [__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_180][14U]) 
               | ((::IData)(__Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_179) 
                  << 0x00000018U));
    }
    if (__Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_184) {
        vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_183][15U] 
            = ((0xffffff00U & vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf
                [__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_183][15U]) 
               | (::IData)(__Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_182));
    }
    if (__Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_187) {
        vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_186][15U] 
            = ((0xffff00ffU & vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf
                [__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_186][15U]) 
               | ((::IData)(__Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_185) 
                  << 8U));
    }
    if (__Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_190) {
        vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_189][15U] 
            = ((0xff00ffffU & vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf
                [__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_189][15U]) 
               | ((::IData)(__Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_188) 
                  << 0x00000010U));
    }
    if (__Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_193) {
        vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_192][15U] 
            = ((0x00ffffffU & vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf
                [__Vdly_Dim0__omnibus_rv64_core__DOT__rvv_vrf_192][15U]) 
               | ((::IData)(__Vdly_Val__omnibus_rv64_core__DOT__rvv_vrf_191) 
                  << 0x00000018U));
    }
    if (__Vdly_Set__omnibus_rv64_core__DOT__rvv_vrf_194) {
        VL_ASSIGN_W(512, vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[0U], Vomnibus_rv64_core__ConstPool__CONST_1);
        VL_ASSIGN_W(512, vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[1U], Vomnibus_rv64_core__ConstPool__CONST_1);
        VL_ASSIGN_W(512, vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[2U], Vomnibus_rv64_core__ConstPool__CONST_1);
        VL_ASSIGN_W(512, vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[3U], Vomnibus_rv64_core__ConstPool__CONST_1);
        VL_ASSIGN_W(512, vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[4U], Vomnibus_rv64_core__ConstPool__CONST_1);
        VL_ASSIGN_W(512, vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[5U], Vomnibus_rv64_core__ConstPool__CONST_1);
        VL_ASSIGN_W(512, vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[6U], Vomnibus_rv64_core__ConstPool__CONST_1);
        VL_ASSIGN_W(512, vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[7U], Vomnibus_rv64_core__ConstPool__CONST_1);
        VL_ASSIGN_W(512, vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[8U], Vomnibus_rv64_core__ConstPool__CONST_1);
        VL_ASSIGN_W(512, vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[9U], Vomnibus_rv64_core__ConstPool__CONST_1);
        VL_ASSIGN_W(512, vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[10U], Vomnibus_rv64_core__ConstPool__CONST_1);
        VL_ASSIGN_W(512, vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[11U], Vomnibus_rv64_core__ConstPool__CONST_1);
        VL_ASSIGN_W(512, vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[12U], Vomnibus_rv64_core__ConstPool__CONST_1);
        VL_ASSIGN_W(512, vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[13U], Vomnibus_rv64_core__ConstPool__CONST_1);
        VL_ASSIGN_W(512, vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[14U], Vomnibus_rv64_core__ConstPool__CONST_1);
        VL_ASSIGN_W(512, vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[15U], Vomnibus_rv64_core__ConstPool__CONST_1);
        VL_ASSIGN_W(512, vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[16U], Vomnibus_rv64_core__ConstPool__CONST_1);
        VL_ASSIGN_W(512, vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[17U], Vomnibus_rv64_core__ConstPool__CONST_1);
        VL_ASSIGN_W(512, vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[18U], Vomnibus_rv64_core__ConstPool__CONST_1);
        VL_ASSIGN_W(512, vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[19U], Vomnibus_rv64_core__ConstPool__CONST_1);
        VL_ASSIGN_W(512, vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[20U], Vomnibus_rv64_core__ConstPool__CONST_1);
        VL_ASSIGN_W(512, vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[21U], Vomnibus_rv64_core__ConstPool__CONST_1);
        VL_ASSIGN_W(512, vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[22U], Vomnibus_rv64_core__ConstPool__CONST_1);
        VL_ASSIGN_W(512, vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[23U], Vomnibus_rv64_core__ConstPool__CONST_1);
        VL_ASSIGN_W(512, vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[24U], Vomnibus_rv64_core__ConstPool__CONST_1);
        VL_ASSIGN_W(512, vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[25U], Vomnibus_rv64_core__ConstPool__CONST_1);
        VL_ASSIGN_W(512, vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[26U], Vomnibus_rv64_core__ConstPool__CONST_1);
        VL_ASSIGN_W(512, vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[27U], Vomnibus_rv64_core__ConstPool__CONST_1);
        VL_ASSIGN_W(512, vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[28U], Vomnibus_rv64_core__ConstPool__CONST_1);
        VL_ASSIGN_W(512, vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[29U], Vomnibus_rv64_core__ConstPool__CONST_1);
        VL_ASSIGN_W(512, vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[30U], Vomnibus_rv64_core__ConstPool__CONST_1);
        VL_ASSIGN_W(512, vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf[31U], Vomnibus_rv64_core__ConstPool__CONST_1);
    }
    __Vdfg_Regularize_111[0U] = vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf
        [vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_addr][4U];
    __Vdfg_Regularize_111[1U] = vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf
        [vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_addr][5U];
    __Vdfg_Regularize_111[2U] = vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf
        [vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_addr][6U];
    __Vdfg_Regularize_111[3U] = vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf
        [vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_addr][7U];
    vlSelfRef.__VprimaryPorts.tso_memory_en = (1U & (::IData)(vlSelfRef.omnibus_rv64_core__DOT__u_isa_ext__DOT__mem_mode_reg));
    vlSelfRef.__VprimaryPorts.csr_rdata = ((0x07c0U 
                                            == (::IData)(vlSelfRef.__VprimaryPorts.csr_addr))
                                            ? vlSelfRef.omnibus_rv64_core__DOT__u_isa_ext__DOT__mem_mode_reg
                                            : (vlSelfRef.omnibus_rv64_core__DOT__u_isa_ext__DOT__shadow_flags_reg 
                                               & (- (::QData)((::IData)(
                                                                        (0x07c1U 
                                                                         == (::IData)(vlSelfRef.__VprimaryPorts.csr_addr)))))));
    vlSelfRef.__VprimaryPorts.guest_vreg_rdata[0U] 
        = vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf
        [vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_addr][0U];
    vlSelfRef.__VprimaryPorts.guest_vreg_rdata[1U] 
        = vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf
        [vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_addr][1U];
    vlSelfRef.__VprimaryPorts.guest_vreg_rdata[2U] 
        = vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf
        [vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_addr][2U];
    vlSelfRef.__VprimaryPorts.guest_vreg_rdata[3U] 
        = vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf
        [vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_addr][3U];
    if ((1U == (::IData)(vlSelfRef.__VprimaryPorts.active_guest_isa))) {
        __Vtemp_2[0U] = __Vdfg_Regularize_111[0U];
        __Vtemp_2[1U] = __Vdfg_Regularize_111[1U];
        __Vtemp_2[2U] = __Vdfg_Regularize_111[2U];
        __Vtemp_2[3U] = __Vdfg_Regularize_111[3U];
    } else if ((2U == (::IData)(vlSelfRef.__VprimaryPorts.active_guest_isa))) {
        __Vtemp_2[0U] = 0U;
        __Vtemp_2[1U] = 0U;
        __Vtemp_2[2U] = 0U;
        __Vtemp_2[3U] = 0U;
    } else {
        __Vtemp_2[0U] = __Vdfg_Regularize_111[0U];
        __Vtemp_2[1U] = __Vdfg_Regularize_111[1U];
        __Vtemp_2[2U] = __Vdfg_Regularize_111[2U];
        __Vtemp_2[3U] = __Vdfg_Regularize_111[3U];
    }
    vlSelfRef.__VprimaryPorts.guest_vreg_rdata[4U] 
        = __Vtemp_2[0U];
    vlSelfRef.__VprimaryPorts.guest_vreg_rdata[5U] 
        = __Vtemp_2[1U];
    vlSelfRef.__VprimaryPorts.guest_vreg_rdata[6U] 
        = __Vtemp_2[2U];
    vlSelfRef.__VprimaryPorts.guest_vreg_rdata[7U] 
        = __Vtemp_2[3U];
}

void Vomnibus_rv64_core___024root___trigger_orInto__act_vec_vec(::VlUnpacked<::QData/*63:0*/, 1> &out, const ::VlUnpacked<::QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_rv64_core___024root___trigger_orInto__act_vec_vec\n"); );
    // Locals
    ::IData/*31:0*/ n;
    // Body
    n = 0U;
    do {
        out[n] = (out[n] | in[n]);
        n = ((::IData)(1U) + n);
    } while ((0U >= n));
}

void Vomnibus_rv64_core___024root___trigger_clear__act(::VlUnpacked<::QData/*63:0*/, 1> &out) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_rv64_core___024root___trigger_clear__act\n"); );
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
void Vomnibus_rv64_core___024root___eval_debug_assertions(Vomnibus_rv64_core___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_rv64_core___024root___eval_debug_assertions\n"); );
    Vomnibus_rv64_core__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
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
    if (VL_UNLIKELY(((vlSelfRef.__VprimaryPorts.active_guest_isa 
                      & 0xfcU)))) {
        Verilated::overWidthError("active_guest_isa");
    }
    if (VL_UNLIKELY(((vlSelfRef.__VprimaryPorts.csr_we 
                      & 0xfeU)))) {
        Verilated::overWidthError("csr_we");
    }
    if (VL_UNLIKELY(((vlSelfRef.__VprimaryPorts.csr_addr 
                      & 0xf000U)))) {
        Verilated::overWidthError("csr_addr");
    }
    if (VL_UNLIKELY(((vlSelfRef.__VprimaryPorts.alu_sub_mode 
                      & 0xfeU)))) {
        Verilated::overWidthError("alu_sub_mode");
    }
    if (VL_UNLIKELY(((vlSelfRef.__VprimaryPorts.flag_update_en 
                      & 0xfeU)))) {
        Verilated::overWidthError("flag_update_en");
    }
    if (VL_UNLIKELY(((vlSelfRef.__VprimaryPorts.guest_vreg_idx 
                      & 0xe0U)))) {
        Verilated::overWidthError("guest_vreg_idx");
    }
    if (VL_UNLIKELY(((vlSelfRef.__VprimaryPorts.vreg_we 
                      & 0xfeU)))) {
        Verilated::overWidthError("vreg_we");
    }
}
#endif  // VL_DEBUG
