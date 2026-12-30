// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vomnibus_vector_bridge.h for the primary calling header

#include "Vomnibus_vector_bridge__pch.h"

VL_ATTR_COLD void Vomnibus_vector_bridge___024root___eval_static(Vomnibus_vector_bridge___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_vector_bridge___024root___eval_static\n"); );
    Vomnibus_vector_bridge__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.__Vtrigprevexpr___TOP__clk__0 = vlSelfRef.__VprimaryPorts.clk;
    vlSelfRef.__Vtrigprevexpr___TOP__rst_n__0 = vlSelfRef.__VprimaryPorts.rst_n;
    vlSelfRef.__Vtrigprevexpr___TOP__vreg_we__0 = vlSelfRef.__VprimaryPorts.vreg_we;
    vlSelfRef.__Vtrigprevexpr___TOP__guest_isa_mode__0 
        = vlSelfRef.__VprimaryPorts.guest_isa_mode;
    vlSelfRef.__Vtrigprevexpr___TOP__guest_vreg_idx__0 
        = vlSelfRef.__VprimaryPorts.guest_vreg_idx;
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
    vlSelfRef.__Vtrigprevexpr___TOP__rvv_vreg_rdata__0[0U] 
        = vlSelfRef.__VprimaryPorts.rvv_vreg_rdata[0U];
    vlSelfRef.__Vtrigprevexpr___TOP__rvv_vreg_rdata__0[1U] 
        = vlSelfRef.__VprimaryPorts.rvv_vreg_rdata[1U];
    vlSelfRef.__Vtrigprevexpr___TOP__rvv_vreg_rdata__0[2U] 
        = vlSelfRef.__VprimaryPorts.rvv_vreg_rdata[2U];
    vlSelfRef.__Vtrigprevexpr___TOP__rvv_vreg_rdata__0[3U] 
        = vlSelfRef.__VprimaryPorts.rvv_vreg_rdata[3U];
    vlSelfRef.__Vtrigprevexpr___TOP__rvv_vreg_rdata__0[4U] 
        = vlSelfRef.__VprimaryPorts.rvv_vreg_rdata[4U];
    vlSelfRef.__Vtrigprevexpr___TOP__rvv_vreg_rdata__0[5U] 
        = vlSelfRef.__VprimaryPorts.rvv_vreg_rdata[5U];
    vlSelfRef.__Vtrigprevexpr___TOP__rvv_vreg_rdata__0[6U] 
        = vlSelfRef.__VprimaryPorts.rvv_vreg_rdata[6U];
    vlSelfRef.__Vtrigprevexpr___TOP__rvv_vreg_rdata__0[7U] 
        = vlSelfRef.__VprimaryPorts.rvv_vreg_rdata[7U];
    vlSelfRef.__Vtrigprevexpr___TOP__rvv_vreg_rdata__0[8U] 
        = vlSelfRef.__VprimaryPorts.rvv_vreg_rdata[8U];
    vlSelfRef.__Vtrigprevexpr___TOP__rvv_vreg_rdata__0[9U] 
        = vlSelfRef.__VprimaryPorts.rvv_vreg_rdata[9U];
    vlSelfRef.__Vtrigprevexpr___TOP__rvv_vreg_rdata__0[10U] 
        = vlSelfRef.__VprimaryPorts.rvv_vreg_rdata[10U];
    vlSelfRef.__Vtrigprevexpr___TOP__rvv_vreg_rdata__0[11U] 
        = vlSelfRef.__VprimaryPorts.rvv_vreg_rdata[11U];
    vlSelfRef.__Vtrigprevexpr___TOP__rvv_vreg_rdata__0[12U] 
        = vlSelfRef.__VprimaryPorts.rvv_vreg_rdata[12U];
    vlSelfRef.__Vtrigprevexpr___TOP__rvv_vreg_rdata__0[13U] 
        = vlSelfRef.__VprimaryPorts.rvv_vreg_rdata[13U];
    vlSelfRef.__Vtrigprevexpr___TOP__rvv_vreg_rdata__0[14U] 
        = vlSelfRef.__VprimaryPorts.rvv_vreg_rdata[14U];
    vlSelfRef.__Vtrigprevexpr___TOP__rvv_vreg_rdata__0[15U] 
        = vlSelfRef.__VprimaryPorts.rvv_vreg_rdata[15U];
}

VL_ATTR_COLD void Vomnibus_vector_bridge___024root___eval_initial(Vomnibus_vector_bridge___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_vector_bridge___024root___eval_initial\n"); );
    Vomnibus_vector_bridge__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vomnibus_vector_bridge___024root___dump_triggers__stl(const ::VlUnpacked<::QData/*63:0*/, 1> &triggers, const ::std::string &tag);
#endif  // VL_DEBUG
VL_ATTR_COLD bool Vomnibus_vector_bridge___024root___trigger_anySet__stl(const ::VlUnpacked<::QData/*63:0*/, 1> &in);
VL_ATTR_COLD void Vomnibus_vector_bridge___024root___stl_comb__TOP__0(Vomnibus_vector_bridge___024root* vlSelf);

VL_ATTR_COLD bool Vomnibus_vector_bridge___024root___eval_stl(Vomnibus_vector_bridge___024root* vlSelf, ::CData/*0:0*/ firstIteration) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_vector_bridge___024root___eval_stl\n"); );
    Vomnibus_vector_bridge__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    ::CData/*0:0*/ __VstlExecute;
    // Body
    vlSelfRef.__VstlTriggered[0U] = ((0xfffffffffffffffeULL 
                                      & vlSelfRef.__VstlTriggered[0U]) 
                                     | (::IData)((::IData)(firstIteration)));
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vomnibus_vector_bridge___024root___dump_triggers__stl(vlSelfRef.__VstlTriggered, "stl"s);
    }
#endif
    __VstlExecute = Vomnibus_vector_bridge___024root___trigger_anySet__stl(vlSelfRef.__VstlTriggered);
    if (__VstlExecute) {
        {
            // Inlined CFunc: _eval_body__stl
            if ((((1ULL & vlSelfRef.__VstlTriggered[0U])) != 0ULL)) {
                Vomnibus_vector_bridge___024root___stl_comb__TOP__0(vlSelf);
            }
        }
    }
    return (__VstlExecute);
}

VL_ATTR_COLD void Vomnibus_vector_bridge___024root___eval_dump_triggers__stl(Vomnibus_vector_bridge___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_vector_bridge___024root___eval_dump_triggers__stl\n"); );
    Vomnibus_vector_bridge__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
#ifdef VL_DEBUG
    Vomnibus_vector_bridge___024root___dump_triggers__stl(vlSelfRef.__VstlTriggered, "stl"s);
#endif
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vomnibus_vector_bridge___024root___dump_triggers__ico(const ::VlUnpacked<::QData/*63:0*/, 2> &triggers, const ::std::string &tag);
#endif  // VL_DEBUG

VL_ATTR_COLD void Vomnibus_vector_bridge___024root___eval_dump_triggers__ico(Vomnibus_vector_bridge___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_vector_bridge___024root___eval_dump_triggers__ico\n"); );
    Vomnibus_vector_bridge__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
#ifdef VL_DEBUG
    Vomnibus_vector_bridge___024root___dump_triggers__ico(vlSelfRef.__VicoTriggered, "ico"s);
#endif
}

VL_ATTR_COLD void Vomnibus_vector_bridge___024root___eval_dump_triggers__act(Vomnibus_vector_bridge___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_vector_bridge___024root___eval_dump_triggers__act\n"); );
    Vomnibus_vector_bridge__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

VL_ATTR_COLD void Vomnibus_vector_bridge___024root___eval_dump_triggers__nba(Vomnibus_vector_bridge___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_vector_bridge___024root___eval_dump_triggers__nba\n"); );
    Vomnibus_vector_bridge__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

VL_ATTR_COLD void Vomnibus_vector_bridge___024root___eval_dump_triggers__obs(Vomnibus_vector_bridge___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_vector_bridge___024root___eval_dump_triggers__obs\n"); );
    Vomnibus_vector_bridge__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

VL_ATTR_COLD void Vomnibus_vector_bridge___024root___eval_dump_triggers__react(Vomnibus_vector_bridge___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_vector_bridge___024root___eval_dump_triggers__react\n"); );
    Vomnibus_vector_bridge__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

VL_ATTR_COLD void Vomnibus_vector_bridge___024root___eval_final(Vomnibus_vector_bridge___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_vector_bridge___024root___eval_final\n"); );
    Vomnibus_vector_bridge__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vomnibus_vector_bridge___024root___dump_triggers__stl(const ::VlUnpacked<::QData/*63:0*/, 1> &triggers, const ::std::string &tag) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_vector_bridge___024root___dump_triggers__stl\n"); );
    // Body
    if ((1U & (~ (::IData)(Vomnibus_vector_bridge___024root___trigger_anySet__stl(triggers))))) {
        VL_DBG_MSGS("         No '" + tag + "' region triggers active\n");
    }
    if ((1U & (::IData)(triggers[0U]))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 0 is active: Internal 'stl' trigger - first iteration\n");
    }
}
#endif  // VL_DEBUG

VL_ATTR_COLD bool Vomnibus_vector_bridge___024root___trigger_anySet__stl(const ::VlUnpacked<::QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_vector_bridge___024root___trigger_anySet__stl\n"); );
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

VL_ATTR_COLD void Vomnibus_vector_bridge___024root___stl_comb__TOP__0(Vomnibus_vector_bridge___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_vector_bridge___024root___stl_comb__TOP__0\n"); );
    Vomnibus_vector_bridge__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    ::VlWide<4>/*127:0*/ __Vtemp_2;
    ::VlWide<4>/*127:0*/ __Vtemp_4;
    // Body
    vlSelfRef.__VprimaryPorts.rvv_vreg_we = vlSelfRef.__VprimaryPorts.vreg_we;
    vlSelfRef.__VprimaryPorts.rvv_byte_mask = (((2U 
                                                 == (::IData)(vlSelfRef.__VprimaryPorts.guest_isa_mode))
                                                 ? 0x000000000000ffffULL
                                                 : 0x00000000ffffffffULL) 
                                               | (- (::QData)((::IData)(
                                                                        (1U 
                                                                         == (::IData)(vlSelfRef.__VprimaryPorts.guest_isa_mode))))));
    vlSelfRef.__VprimaryPorts.rvv_vreg_addr = ((((1U 
                                                  != (::IData)(vlSelfRef.__VprimaryPorts.guest_isa_mode)) 
                                                 & ((::IData)(vlSelfRef.__VprimaryPorts.guest_vreg_idx) 
                                                    >> 4U)) 
                                                << 4U) 
                                               | (0x0000000fU 
                                                  & (::IData)(vlSelfRef.__VprimaryPorts.guest_vreg_idx)));
    vlSelfRef.__VprimaryPorts.rvv_vreg_wdata[0U] = vlSelfRef.__VprimaryPorts.guest_vreg_wdata[0U];
    vlSelfRef.__VprimaryPorts.rvv_vreg_wdata[1U] = vlSelfRef.__VprimaryPorts.guest_vreg_wdata[1U];
    vlSelfRef.__VprimaryPorts.rvv_vreg_wdata[2U] = vlSelfRef.__VprimaryPorts.guest_vreg_wdata[2U];
    vlSelfRef.__VprimaryPorts.rvv_vreg_wdata[3U] = vlSelfRef.__VprimaryPorts.guest_vreg_wdata[3U];
    if ((1U == (::IData)(vlSelfRef.__VprimaryPorts.guest_isa_mode))) {
        __Vtemp_2[0U] = vlSelfRef.__VprimaryPorts.guest_vreg_wdata[4U];
        __Vtemp_2[1U] = vlSelfRef.__VprimaryPorts.guest_vreg_wdata[5U];
        __Vtemp_2[2U] = vlSelfRef.__VprimaryPorts.guest_vreg_wdata[6U];
        __Vtemp_2[3U] = vlSelfRef.__VprimaryPorts.guest_vreg_wdata[7U];
        __Vtemp_4[0U] = vlSelfRef.__VprimaryPorts.rvv_vreg_rdata[4U];
        __Vtemp_4[1U] = vlSelfRef.__VprimaryPorts.rvv_vreg_rdata[5U];
        __Vtemp_4[2U] = vlSelfRef.__VprimaryPorts.rvv_vreg_rdata[6U];
        __Vtemp_4[3U] = vlSelfRef.__VprimaryPorts.rvv_vreg_rdata[7U];
    } else if ((2U == (::IData)(vlSelfRef.__VprimaryPorts.guest_isa_mode))) {
        __Vtemp_2[0U] = 0U;
        __Vtemp_2[1U] = 0U;
        __Vtemp_2[2U] = 0U;
        __Vtemp_2[3U] = 0U;
        __Vtemp_4[0U] = 0U;
        __Vtemp_4[1U] = 0U;
        __Vtemp_4[2U] = 0U;
        __Vtemp_4[3U] = 0U;
    } else {
        __Vtemp_2[0U] = vlSelfRef.__VprimaryPorts.guest_vreg_wdata[4U];
        __Vtemp_2[1U] = vlSelfRef.__VprimaryPorts.guest_vreg_wdata[5U];
        __Vtemp_2[2U] = vlSelfRef.__VprimaryPorts.guest_vreg_wdata[6U];
        __Vtemp_2[3U] = vlSelfRef.__VprimaryPorts.guest_vreg_wdata[7U];
        __Vtemp_4[0U] = vlSelfRef.__VprimaryPorts.rvv_vreg_rdata[4U];
        __Vtemp_4[1U] = vlSelfRef.__VprimaryPorts.rvv_vreg_rdata[5U];
        __Vtemp_4[2U] = vlSelfRef.__VprimaryPorts.rvv_vreg_rdata[6U];
        __Vtemp_4[3U] = vlSelfRef.__VprimaryPorts.rvv_vreg_rdata[7U];
    }
    vlSelfRef.__VprimaryPorts.rvv_vreg_wdata[4U] = __Vtemp_2[0U];
    vlSelfRef.__VprimaryPorts.rvv_vreg_wdata[5U] = __Vtemp_2[1U];
    vlSelfRef.__VprimaryPorts.rvv_vreg_wdata[6U] = __Vtemp_2[2U];
    vlSelfRef.__VprimaryPorts.rvv_vreg_wdata[7U] = __Vtemp_2[3U];
    vlSelfRef.__VprimaryPorts.rvv_vreg_wdata[8U] = 0U;
    vlSelfRef.__VprimaryPorts.rvv_vreg_wdata[9U] = 0U;
    vlSelfRef.__VprimaryPorts.rvv_vreg_wdata[10U] = 0U;
    vlSelfRef.__VprimaryPorts.rvv_vreg_wdata[11U] = 0U;
    vlSelfRef.__VprimaryPorts.rvv_vreg_wdata[12U] = 0U;
    vlSelfRef.__VprimaryPorts.rvv_vreg_wdata[13U] = 0U;
    vlSelfRef.__VprimaryPorts.rvv_vreg_wdata[14U] = 0U;
    vlSelfRef.__VprimaryPorts.rvv_vreg_wdata[15U] = 0U;
    vlSelfRef.__VprimaryPorts.guest_vreg_rdata[0U] 
        = vlSelfRef.__VprimaryPorts.rvv_vreg_rdata[0U];
    vlSelfRef.__VprimaryPorts.guest_vreg_rdata[1U] 
        = vlSelfRef.__VprimaryPorts.rvv_vreg_rdata[1U];
    vlSelfRef.__VprimaryPorts.guest_vreg_rdata[2U] 
        = vlSelfRef.__VprimaryPorts.rvv_vreg_rdata[2U];
    vlSelfRef.__VprimaryPorts.guest_vreg_rdata[3U] 
        = vlSelfRef.__VprimaryPorts.rvv_vreg_rdata[3U];
    vlSelfRef.__VprimaryPorts.guest_vreg_rdata[4U] 
        = __Vtemp_4[0U];
    vlSelfRef.__VprimaryPorts.guest_vreg_rdata[5U] 
        = __Vtemp_4[1U];
    vlSelfRef.__VprimaryPorts.guest_vreg_rdata[6U] 
        = __Vtemp_4[2U];
    vlSelfRef.__VprimaryPorts.guest_vreg_rdata[7U] 
        = __Vtemp_4[3U];
}

bool Vomnibus_vector_bridge___024root___trigger_anySet__ico(const ::VlUnpacked<::QData/*63:0*/, 2> &in);

#ifdef VL_DEBUG
VL_ATTR_COLD void Vomnibus_vector_bridge___024root___dump_triggers__ico(const ::VlUnpacked<::QData/*63:0*/, 2> &triggers, const ::std::string &tag) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_vector_bridge___024root___dump_triggers__ico\n"); );
    // Body
    if ((1U & (~ (::IData)(Vomnibus_vector_bridge___024root___trigger_anySet__ico(triggers))))) {
        VL_DBG_MSGS("         No '" + tag + "' region triggers active\n");
    }
    if ((1U & (::IData)(triggers[0U]))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 0 is active: @( clk)\n");
    }
    if ((1U & (::IData)((triggers[0U] >> 1U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 1 is active: @( rst_n)\n");
    }
    if ((1U & (::IData)((triggers[0U] >> 2U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 2 is active: @( vreg_we)\n");
    }
    if ((1U & (::IData)((triggers[0U] >> 3U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 3 is active: @( guest_isa_mode)\n");
    }
    if ((1U & (::IData)((triggers[0U] >> 4U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 4 is active: @( guest_vreg_idx)\n");
    }
    if ((1U & (::IData)((triggers[0U] >> 5U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 5 is active: @( guest_vreg_wdata)\n");
    }
    if ((1U & (::IData)((triggers[0U] >> 6U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 6 is active: @( rvv_vreg_rdata)\n");
    }
    if ((1U & (::IData)(triggers[1U]))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 64 is active: Internal 'ico' trigger - first iteration\n");
    }
}
#endif  // VL_DEBUG

VL_ATTR_COLD void Vomnibus_vector_bridge___024root___ctor_var_reset(Vomnibus_vector_bridge___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_vector_bridge___024root___ctor_var_reset\n"); );
    Vomnibus_vector_bridge__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    const uint64_t __VscopeHash = VL_MURMUR64_HASH(vlSelf->vlNamep);
    vlSelf->__VprimaryPorts.clk = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 16707436170211756652ull);
    vlSelf->__VprimaryPorts.rst_n = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 1638864771569018232ull);
    vlSelf->__VprimaryPorts.vreg_we = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 1400712832593343146ull);
    vlSelf->__VprimaryPorts.guest_isa_mode = VL_SCOPED_RAND_RESET_I(2, __VscopeHash, 9431161110413597673ull);
    vlSelf->__VprimaryPorts.guest_vreg_idx = VL_SCOPED_RAND_RESET_I(5, __VscopeHash, 1916168811088507239ull);
    VL_SCOPED_RAND_RESET_W(256, vlSelf->__VprimaryPorts.guest_vreg_wdata, __VscopeHash, 9982157321486471594ull);
    VL_SCOPED_RAND_RESET_W(256, vlSelf->__VprimaryPorts.guest_vreg_rdata, __VscopeHash, 8004410319209302417ull);
    vlSelf->__VprimaryPorts.rvv_vreg_addr = VL_SCOPED_RAND_RESET_I(5, __VscopeHash, 15699382022941870575ull);
    vlSelf->__VprimaryPorts.rvv_vreg_we = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 13289174439169896025ull);
    VL_SCOPED_RAND_RESET_W(512, vlSelf->__VprimaryPorts.rvv_vreg_wdata, __VscopeHash, 16950885303698162931ull);
    vlSelf->__VprimaryPorts.rvv_byte_mask = VL_SCOPED_RAND_RESET_Q(64, __VscopeHash, 5232306705323292141ull);
    VL_SCOPED_RAND_RESET_W(512, vlSelf->__VprimaryPorts.rvv_vreg_rdata, __VscopeHash, 14995602040966571826ull);
    vlSelf->__VstlTriggered[0] = 0;
    VL_UNPACKED_FILL(vlSelf->__VstlTriggered.data(), sizeof(vlSelf->__VstlTriggered[0]), 1);
    vlSelf->__VicoTriggered[0] = 0;
    VL_UNPACKED_FILL(vlSelf->__VicoTriggered.data(), sizeof(vlSelf->__VicoTriggered[0]), 2);
    vlSelf->__Vtrigprevexpr___TOP__clk__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__rst_n__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__vreg_we__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__guest_isa_mode__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__guest_vreg_idx__0 = 0;
    VL_ZERO_W(256, vlSelf->__Vtrigprevexpr___TOP__guest_vreg_wdata__0);
    VL_ZERO_W(512, vlSelf->__Vtrigprevexpr___TOP__rvv_vreg_rdata__0);
}
