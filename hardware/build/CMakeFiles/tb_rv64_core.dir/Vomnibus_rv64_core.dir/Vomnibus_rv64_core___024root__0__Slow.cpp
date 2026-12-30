// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vomnibus_rv64_core.h for the primary calling header

#include "Vomnibus_rv64_core__pch.h"

VL_ATTR_COLD void Vomnibus_rv64_core___024root___eval_static(Vomnibus_rv64_core___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_rv64_core___024root___eval_static\n"); );
    Vomnibus_rv64_core__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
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
    vlSelfRef.__Vtrigprevexpr___TOP__clk__1 = vlSelfRef.__VprimaryPorts.clk;
    vlSelfRef.__Vtrigprevexpr___TOP__rst_n__1 = vlSelfRef.__VprimaryPorts.rst_n;
}

VL_ATTR_COLD void Vomnibus_rv64_core___024root___eval_initial(Vomnibus_rv64_core___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_rv64_core___024root___eval_initial\n"); );
    Vomnibus_rv64_core__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vomnibus_rv64_core___024root___dump_triggers__stl(const ::VlUnpacked<::QData/*63:0*/, 1> &triggers, const ::std::string &tag);
#endif  // VL_DEBUG
VL_ATTR_COLD bool Vomnibus_rv64_core___024root___trigger_anySet__stl(const ::VlUnpacked<::QData/*63:0*/, 1> &in);
VL_ATTR_COLD void Vomnibus_rv64_core___024root___stl_comb__TOP__0(Vomnibus_rv64_core___024root* vlSelf);

VL_ATTR_COLD bool Vomnibus_rv64_core___024root___eval_stl(Vomnibus_rv64_core___024root* vlSelf, ::CData/*0:0*/ firstIteration) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_rv64_core___024root___eval_stl\n"); );
    Vomnibus_rv64_core__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    ::CData/*0:0*/ __VstlExecute;
    // Body
    vlSelfRef.__VstlTriggered[0U] = ((0xfffffffffffffffeULL 
                                      & vlSelfRef.__VstlTriggered[0U]) 
                                     | (::IData)((::IData)(firstIteration)));
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vomnibus_rv64_core___024root___dump_triggers__stl(vlSelfRef.__VstlTriggered, "stl"s);
    }
#endif
    __VstlExecute = Vomnibus_rv64_core___024root___trigger_anySet__stl(vlSelfRef.__VstlTriggered);
    if (__VstlExecute) {
        {
            // Inlined CFunc: _eval_body__stl
            if ((((1ULL & vlSelfRef.__VstlTriggered[0U])) != 0ULL)) {
                Vomnibus_rv64_core___024root___stl_comb__TOP__0(vlSelf);
            }
        }
    }
    return (__VstlExecute);
}

VL_ATTR_COLD void Vomnibus_rv64_core___024root___eval_dump_triggers__stl(Vomnibus_rv64_core___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_rv64_core___024root___eval_dump_triggers__stl\n"); );
    Vomnibus_rv64_core__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
#ifdef VL_DEBUG
    Vomnibus_rv64_core___024root___dump_triggers__stl(vlSelfRef.__VstlTriggered, "stl"s);
#endif
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vomnibus_rv64_core___024root___dump_triggers__ico(const ::VlUnpacked<::QData/*63:0*/, 2> &triggers, const ::std::string &tag);
#endif  // VL_DEBUG

VL_ATTR_COLD void Vomnibus_rv64_core___024root___eval_dump_triggers__ico(Vomnibus_rv64_core___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_rv64_core___024root___eval_dump_triggers__ico\n"); );
    Vomnibus_rv64_core__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
#ifdef VL_DEBUG
    Vomnibus_rv64_core___024root___dump_triggers__ico(vlSelfRef.__VicoTriggered, "ico"s);
#endif
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vomnibus_rv64_core___024root___dump_triggers__act(const ::VlUnpacked<::QData/*63:0*/, 1> &triggers, const ::std::string &tag);
#endif  // VL_DEBUG

VL_ATTR_COLD void Vomnibus_rv64_core___024root___eval_dump_triggers__act(Vomnibus_rv64_core___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_rv64_core___024root___eval_dump_triggers__act\n"); );
    Vomnibus_rv64_core__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
#ifdef VL_DEBUG
    Vomnibus_rv64_core___024root___dump_triggers__act(vlSelfRef.__VactTriggered, "act"s);
#endif
}

VL_ATTR_COLD void Vomnibus_rv64_core___024root___eval_dump_triggers__nba(Vomnibus_rv64_core___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_rv64_core___024root___eval_dump_triggers__nba\n"); );
    Vomnibus_rv64_core__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
#ifdef VL_DEBUG
    Vomnibus_rv64_core___024root___dump_triggers__act(vlSelfRef.__VnbaTriggered, "nba"s);
#endif
}

VL_ATTR_COLD void Vomnibus_rv64_core___024root___eval_dump_triggers__obs(Vomnibus_rv64_core___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_rv64_core___024root___eval_dump_triggers__obs\n"); );
    Vomnibus_rv64_core__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

VL_ATTR_COLD void Vomnibus_rv64_core___024root___eval_dump_triggers__react(Vomnibus_rv64_core___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_rv64_core___024root___eval_dump_triggers__react\n"); );
    Vomnibus_rv64_core__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

VL_ATTR_COLD void Vomnibus_rv64_core___024root___eval_final(Vomnibus_rv64_core___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_rv64_core___024root___eval_final\n"); );
    Vomnibus_rv64_core__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vomnibus_rv64_core___024root___dump_triggers__stl(const ::VlUnpacked<::QData/*63:0*/, 1> &triggers, const ::std::string &tag) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_rv64_core___024root___dump_triggers__stl\n"); );
    // Body
    if ((1U & (~ (::IData)(Vomnibus_rv64_core___024root___trigger_anySet__stl(triggers))))) {
        VL_DBG_MSGS("         No '" + tag + "' region triggers active\n");
    }
    if ((1U & (::IData)(triggers[0U]))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 0 is active: Internal 'stl' trigger - first iteration\n");
    }
}
#endif  // VL_DEBUG

VL_ATTR_COLD bool Vomnibus_rv64_core___024root___trigger_anySet__stl(const ::VlUnpacked<::QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_rv64_core___024root___trigger_anySet__stl\n"); );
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

VL_ATTR_COLD void Vomnibus_rv64_core___024root___stl_comb__TOP__0(Vomnibus_rv64_core___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_rv64_core___024root___stl_comb__TOP__0\n"); );
    Vomnibus_rv64_core__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    ::VlWide<4>/*127:0*/ __Vdfg_Regularize_111;
    VL_ZERO_W(128, __Vdfg_Regularize_111);
    ::VlWide<4>/*127:0*/ __Vtemp_2;
    ::VlWide<3>/*95:0*/ __Vtemp_4;
    ::VlWide<3>/*95:0*/ __Vtemp_6;
    ::VlWide<4>/*127:0*/ __Vtemp_8;
    // Body
    vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_byte_mask 
        = (((2U == (::IData)(vlSelfRef.__VprimaryPorts.active_guest_isa))
             ? 0x000000000000ffffULL : 0x00000000ffffffffULL) 
           | (- (::QData)((::IData)((1U == (::IData)(vlSelfRef.__VprimaryPorts.active_guest_isa))))));
    vlSelfRef.__VprimaryPorts.tso_memory_en = (1U & (::IData)(vlSelfRef.omnibus_rv64_core__DOT__u_isa_ext__DOT__mem_mode_reg));
    vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[0U] 
        = vlSelfRef.__VprimaryPorts.guest_vreg_wdata[0U];
    vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[1U] 
        = vlSelfRef.__VprimaryPorts.guest_vreg_wdata[1U];
    vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[2U] 
        = vlSelfRef.__VprimaryPorts.guest_vreg_wdata[2U];
    vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[3U] 
        = vlSelfRef.__VprimaryPorts.guest_vreg_wdata[3U];
    if ((1U == (::IData)(vlSelfRef.__VprimaryPorts.active_guest_isa))) {
        __Vtemp_2[0U] = vlSelfRef.__VprimaryPorts.guest_vreg_wdata[4U];
        __Vtemp_2[1U] = vlSelfRef.__VprimaryPorts.guest_vreg_wdata[5U];
        __Vtemp_2[2U] = vlSelfRef.__VprimaryPorts.guest_vreg_wdata[6U];
        __Vtemp_2[3U] = vlSelfRef.__VprimaryPorts.guest_vreg_wdata[7U];
    } else if ((2U == (::IData)(vlSelfRef.__VprimaryPorts.active_guest_isa))) {
        __Vtemp_2[0U] = 0U;
        __Vtemp_2[1U] = 0U;
        __Vtemp_2[2U] = 0U;
        __Vtemp_2[3U] = 0U;
    } else {
        __Vtemp_2[0U] = vlSelfRef.__VprimaryPorts.guest_vreg_wdata[4U];
        __Vtemp_2[1U] = vlSelfRef.__VprimaryPorts.guest_vreg_wdata[5U];
        __Vtemp_2[2U] = vlSelfRef.__VprimaryPorts.guest_vreg_wdata[6U];
        __Vtemp_2[3U] = vlSelfRef.__VprimaryPorts.guest_vreg_wdata[7U];
    }
    vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[4U] 
        = __Vtemp_2[0U];
    vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[5U] 
        = __Vtemp_2[1U];
    vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[6U] 
        = __Vtemp_2[2U];
    vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[7U] 
        = __Vtemp_2[3U];
    vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[8U] = 0U;
    vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[9U] = 0U;
    vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[10U] = 0U;
    vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[11U] = 0U;
    vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[12U] = 0U;
    vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[13U] = 0U;
    vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[14U] = 0U;
    vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata[15U] = 0U;
    vlSelfRef.__VprimaryPorts.csr_rdata = ((0x07c0U 
                                            == (::IData)(vlSelfRef.__VprimaryPorts.csr_addr))
                                            ? vlSelfRef.omnibus_rv64_core__DOT__u_isa_ext__DOT__mem_mode_reg
                                            : (vlSelfRef.omnibus_rv64_core__DOT__u_isa_ext__DOT__shadow_flags_reg 
                                               & (- (::QData)((::IData)(
                                                                        (0x07c1U 
                                                                         == (::IData)(vlSelfRef.__VprimaryPorts.csr_addr)))))));
    vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_addr 
        = ((((1U != (::IData)(vlSelfRef.__VprimaryPorts.active_guest_isa)) 
             & ((::IData)(vlSelfRef.__VprimaryPorts.guest_vreg_idx) 
                >> 4U)) << 4U) | (0x0000000fU & (::IData)(vlSelfRef.__VprimaryPorts.guest_vreg_idx)));
    vlSelfRef.__Vdfg_Regularize_108[0U] = (::IData)(vlSelfRef.__VprimaryPorts.alu_op_b);
    vlSelfRef.__Vdfg_Regularize_108[1U] = (::IData)(
                                                    (vlSelfRef.__VprimaryPorts.alu_op_b 
                                                     >> 0x00000020U));
    vlSelfRef.__Vdfg_Regularize_108[2U] = 0U;
    vlSelfRef.__Vdfg_Regularize_109[0U] = (::IData)(vlSelfRef.__VprimaryPorts.alu_op_a);
    vlSelfRef.__Vdfg_Regularize_109[1U] = (::IData)(
                                                    (vlSelfRef.__VprimaryPorts.alu_op_a 
                                                     >> 0x00000020U));
    vlSelfRef.__Vdfg_Regularize_109[2U] = 0U;
    __Vdfg_Regularize_111[0U] = vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf
        [vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_addr][4U];
    __Vdfg_Regularize_111[1U] = vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf
        [vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_addr][5U];
    __Vdfg_Regularize_111[2U] = vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf
        [vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_addr][6U];
    __Vdfg_Regularize_111[3U] = vlSelfRef.omnibus_rv64_core__DOT__rvv_vrf
        [vlSelfRef.omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_addr][7U];
    if ((1U == (::IData)(vlSelfRef.__VprimaryPorts.active_guest_isa))) {
        __Vtemp_8[0U] = __Vdfg_Regularize_111[0U];
        __Vtemp_8[1U] = __Vdfg_Regularize_111[1U];
        __Vtemp_8[2U] = __Vdfg_Regularize_111[2U];
        __Vtemp_8[3U] = __Vdfg_Regularize_111[3U];
    } else if ((2U == (::IData)(vlSelfRef.__VprimaryPorts.active_guest_isa))) {
        __Vtemp_8[0U] = 0U;
        __Vtemp_8[1U] = 0U;
        __Vtemp_8[2U] = 0U;
        __Vtemp_8[3U] = 0U;
    } else {
        __Vtemp_8[0U] = __Vdfg_Regularize_111[0U];
        __Vtemp_8[1U] = __Vdfg_Regularize_111[1U];
        __Vtemp_8[2U] = __Vdfg_Regularize_111[2U];
        __Vtemp_8[3U] = __Vdfg_Regularize_111[3U];
    }
    VL_SUB_W(3, __Vtemp_4, vlSelfRef.__Vdfg_Regularize_109, vlSelfRef.__Vdfg_Regularize_108);
    vlSelfRef.__Vdfg_Regularize_107[0U] = __Vtemp_4[0U];
    vlSelfRef.__Vdfg_Regularize_107[1U] = __Vtemp_4[1U];
    vlSelfRef.__Vdfg_Regularize_107[2U] = (1U & __Vtemp_4[2U]);
    VL_ADD_W(3, __Vtemp_6, vlSelfRef.__Vdfg_Regularize_108, vlSelfRef.__Vdfg_Regularize_109);
    vlSelfRef.__Vdfg_Regularize_110[0U] = __Vtemp_6[0U];
    vlSelfRef.__Vdfg_Regularize_110[1U] = __Vtemp_6[1U];
    vlSelfRef.__Vdfg_Regularize_110[2U] = (1U & __Vtemp_6[2U]);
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
    vlSelfRef.__VprimaryPorts.guest_vreg_rdata[4U] 
        = __Vtemp_8[0U];
    vlSelfRef.__VprimaryPorts.guest_vreg_rdata[5U] 
        = __Vtemp_8[1U];
    vlSelfRef.__VprimaryPorts.guest_vreg_rdata[6U] 
        = __Vtemp_8[2U];
    vlSelfRef.__VprimaryPorts.guest_vreg_rdata[7U] 
        = __Vtemp_8[3U];
    if (vlSelfRef.__VprimaryPorts.alu_sub_mode) {
        vlSelfRef.__Vdfg_Regularize_106[0U] = vlSelfRef.__Vdfg_Regularize_107[0U];
        vlSelfRef.__Vdfg_Regularize_106[1U] = vlSelfRef.__Vdfg_Regularize_107[1U];
        vlSelfRef.__Vdfg_Regularize_106[2U] = vlSelfRef.__Vdfg_Regularize_107[2U];
    } else {
        vlSelfRef.__Vdfg_Regularize_106[0U] = vlSelfRef.__Vdfg_Regularize_110[0U];
        vlSelfRef.__Vdfg_Regularize_106[1U] = vlSelfRef.__Vdfg_Regularize_110[1U];
        vlSelfRef.__Vdfg_Regularize_106[2U] = vlSelfRef.__Vdfg_Regularize_110[2U];
    }
    vlSelfRef.__VprimaryPorts.alu_result = (((::QData)((::IData)(vlSelfRef.__Vdfg_Regularize_106[1U])) 
                                             << 0x00000020U) 
                                            | (::QData)((::IData)(vlSelfRef.__Vdfg_Regularize_106[0U])));
}

bool Vomnibus_rv64_core___024root___trigger_anySet__ico(const ::VlUnpacked<::QData/*63:0*/, 2> &in);

#ifdef VL_DEBUG
VL_ATTR_COLD void Vomnibus_rv64_core___024root___dump_triggers__ico(const ::VlUnpacked<::QData/*63:0*/, 2> &triggers, const ::std::string &tag) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_rv64_core___024root___dump_triggers__ico\n"); );
    // Body
    if ((1U & (~ (::IData)(Vomnibus_rv64_core___024root___trigger_anySet__ico(triggers))))) {
        VL_DBG_MSGS("         No '" + tag + "' region triggers active\n");
    }
    if ((1U & (::IData)(triggers[0U]))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 0 is active: @( clk)\n");
    }
    if ((1U & (::IData)((triggers[0U] >> 1U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 1 is active: @( rst_n)\n");
    }
    if ((1U & (::IData)((triggers[0U] >> 2U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 2 is active: @( active_guest_isa)\n");
    }
    if ((1U & (::IData)((triggers[0U] >> 3U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 3 is active: @( csr_we)\n");
    }
    if ((1U & (::IData)((triggers[0U] >> 4U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 4 is active: @( csr_addr)\n");
    }
    if ((1U & (::IData)((triggers[0U] >> 5U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 5 is active: @( csr_wdata)\n");
    }
    if ((1U & (::IData)((triggers[0U] >> 6U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 6 is active: @( alu_op_a)\n");
    }
    if ((1U & (::IData)((triggers[0U] >> 7U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 7 is active: @( alu_op_b)\n");
    }
    if ((1U & (::IData)((triggers[0U] >> 8U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 8 is active: @( alu_sub_mode)\n");
    }
    if ((1U & (::IData)((triggers[0U] >> 9U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 9 is active: @( flag_update_en)\n");
    }
    if ((1U & (::IData)((triggers[0U] >> 0x0000000aU)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 10 is active: @( guest_vreg_idx)\n");
    }
    if ((1U & (::IData)((triggers[0U] >> 0x0000000bU)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 11 is active: @( vreg_we)\n");
    }
    if ((1U & (::IData)((triggers[0U] >> 0x0000000cU)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 12 is active: @( guest_vreg_wdata)\n");
    }
    if ((1U & (::IData)(triggers[1U]))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 64 is active: Internal 'ico' trigger - first iteration\n");
    }
}
#endif  // VL_DEBUG

bool Vomnibus_rv64_core___024root___trigger_anySet__act(const ::VlUnpacked<::QData/*63:0*/, 1> &in);

#ifdef VL_DEBUG
VL_ATTR_COLD void Vomnibus_rv64_core___024root___dump_triggers__act(const ::VlUnpacked<::QData/*63:0*/, 1> &triggers, const ::std::string &tag) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_rv64_core___024root___dump_triggers__act\n"); );
    // Body
    if ((1U & (~ (::IData)(Vomnibus_rv64_core___024root___trigger_anySet__act(triggers))))) {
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

VL_ATTR_COLD void Vomnibus_rv64_core___024root___ctor_var_reset(Vomnibus_rv64_core___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_rv64_core___024root___ctor_var_reset\n"); );
    Vomnibus_rv64_core__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    const uint64_t __VscopeHash = VL_MURMUR64_HASH(vlSelf->vlNamep);
    vlSelf->__VprimaryPorts.clk = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 16707436170211756652ull);
    vlSelf->__VprimaryPorts.rst_n = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 1638864771569018232ull);
    vlSelf->__VprimaryPorts.active_guest_isa = VL_SCOPED_RAND_RESET_I(2, __VscopeHash, 17497805502387132354ull);
    vlSelf->__VprimaryPorts.csr_we = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 17572232473588034262ull);
    vlSelf->__VprimaryPorts.csr_addr = VL_SCOPED_RAND_RESET_I(12, __VscopeHash, 7898632209201321389ull);
    vlSelf->__VprimaryPorts.csr_wdata = VL_SCOPED_RAND_RESET_Q(64, __VscopeHash, 6382147037310304714ull);
    vlSelf->__VprimaryPorts.csr_rdata = VL_SCOPED_RAND_RESET_Q(64, __VscopeHash, 8686967141507380524ull);
    vlSelf->__VprimaryPorts.alu_op_a = VL_SCOPED_RAND_RESET_Q(64, __VscopeHash, 17652825417157633781ull);
    vlSelf->__VprimaryPorts.alu_op_b = VL_SCOPED_RAND_RESET_Q(64, __VscopeHash, 6449805841123417152ull);
    vlSelf->__VprimaryPorts.alu_sub_mode = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 6550159221053025932ull);
    vlSelf->__VprimaryPorts.flag_update_en = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 13619385828461954349ull);
    vlSelf->__VprimaryPorts.alu_result = VL_SCOPED_RAND_RESET_Q(64, __VscopeHash, 15326351562492354909ull);
    vlSelf->__VprimaryPorts.tso_memory_en = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 4407092915272229822ull);
    vlSelf->__VprimaryPorts.guest_vreg_idx = VL_SCOPED_RAND_RESET_I(5, __VscopeHash, 1916168811088507239ull);
    vlSelf->__VprimaryPorts.vreg_we = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 1400712832593343146ull);
    VL_SCOPED_RAND_RESET_W(256, vlSelf->__VprimaryPorts.guest_vreg_wdata, __VscopeHash, 9982157321486471594ull);
    VL_SCOPED_RAND_RESET_W(256, vlSelf->__VprimaryPorts.guest_vreg_rdata, __VscopeHash, 8004410319209302417ull);
    VL_SCOPED_RAND_RESET_W(512, vlSelf->omnibus_rv64_core__DOT__rvv_vrf[0], __VscopeHash, 13359002112080274624ull);
    VL_UNPACKED_FILL(vlSelf->omnibus_rv64_core__DOT__rvv_vrf.data(), sizeof(vlSelf->omnibus_rv64_core__DOT__rvv_vrf[0]), 32);
    vlSelf->omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_addr = VL_SCOPED_RAND_RESET_I(5, __VscopeHash, 2603033328166575795ull);
    VL_SCOPED_RAND_RESET_W(512, vlSelf->omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata, __VscopeHash, 4345337976346042161ull);
    vlSelf->omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_byte_mask = VL_SCOPED_RAND_RESET_Q(64, __VscopeHash, 3928208625365887321ull);
    vlSelf->omnibus_rv64_core__DOT__u_isa_ext__DOT__mem_mode_reg = VL_SCOPED_RAND_RESET_Q(64, __VscopeHash, 14809318466437248681ull);
    vlSelf->omnibus_rv64_core__DOT__u_isa_ext__DOT__shadow_flags_reg = VL_SCOPED_RAND_RESET_Q(64, __VscopeHash, 6544256631351292481ull);
    VL_ZERO_W(65, vlSelf->__Vdfg_Regularize_106);
    VL_ZERO_W(65, vlSelf->__Vdfg_Regularize_107);
    VL_ZERO_W(65, vlSelf->__Vdfg_Regularize_108);
    VL_ZERO_W(65, vlSelf->__Vdfg_Regularize_109);
    VL_ZERO_W(65, vlSelf->__Vdfg_Regularize_110);
    vlSelf->__VstlTriggered[0] = 0;
    VL_UNPACKED_FILL(vlSelf->__VstlTriggered.data(), sizeof(vlSelf->__VstlTriggered[0]), 1);
    vlSelf->__VicoTriggered[0] = 0;
    VL_UNPACKED_FILL(vlSelf->__VicoTriggered.data(), sizeof(vlSelf->__VicoTriggered[0]), 2);
    vlSelf->__Vtrigprevexpr___TOP__clk__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__rst_n__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__active_guest_isa__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__csr_we__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__csr_addr__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__csr_wdata__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__alu_op_a__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__alu_op_b__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__alu_sub_mode__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__flag_update_en__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__guest_vreg_idx__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__vreg_we__0 = 0;
    VL_ZERO_W(256, vlSelf->__Vtrigprevexpr___TOP__guest_vreg_wdata__0);
    vlSelf->__VactTriggered[0] = 0;
    VL_UNPACKED_FILL(vlSelf->__VactTriggered.data(), sizeof(vlSelf->__VactTriggered[0]), 1);
    vlSelf->__Vtrigprevexpr___TOP__clk__1 = 0;
    vlSelf->__Vtrigprevexpr___TOP__rst_n__1 = 0;
    vlSelf->__VnbaTriggered[0] = 0;
    VL_UNPACKED_FILL(vlSelf->__VnbaTriggered.data(), sizeof(vlSelf->__VnbaTriggered[0]), 1);
}
