// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vomnibus_isa_ext.h for the primary calling header

#include "Vomnibus_isa_ext__pch.h"

VL_ATTR_COLD void Vomnibus_isa_ext___024root___eval_static(Vomnibus_isa_ext___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_isa_ext___024root___eval_static\n"); );
    Vomnibus_isa_ext__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.__Vtrigprevexpr___TOP__clk__0 = vlSelfRef.__VprimaryPorts.clk;
    vlSelfRef.__Vtrigprevexpr___TOP__rst_n__0 = vlSelfRef.__VprimaryPorts.rst_n;
    vlSelfRef.__Vtrigprevexpr___TOP__csr_we__0 = vlSelfRef.__VprimaryPorts.csr_we;
    vlSelfRef.__Vtrigprevexpr___TOP__flag_update_en__0 
        = vlSelfRef.__VprimaryPorts.flag_update_en;
    vlSelfRef.__Vtrigprevexpr___TOP__csr_addr__0 = vlSelfRef.__VprimaryPorts.csr_addr;
    vlSelfRef.__Vtrigprevexpr___TOP__csr_wdata__0 = vlSelfRef.__VprimaryPorts.csr_wdata;
    vlSelfRef.__Vtrigprevexpr___TOP__alu_zero__0 = vlSelfRef.__VprimaryPorts.alu_zero;
    vlSelfRef.__Vtrigprevexpr___TOP__alu_sign__0 = vlSelfRef.__VprimaryPorts.alu_sign;
    vlSelfRef.__Vtrigprevexpr___TOP__alu_carry__0 = vlSelfRef.__VprimaryPorts.alu_carry;
    vlSelfRef.__Vtrigprevexpr___TOP__alu_overflow__0 
        = vlSelfRef.__VprimaryPorts.alu_overflow;
    vlSelfRef.__Vtrigprevexpr___TOP__clk__1 = vlSelfRef.__VprimaryPorts.clk;
    vlSelfRef.__Vtrigprevexpr___TOP__rst_n__1 = vlSelfRef.__VprimaryPorts.rst_n;
}

VL_ATTR_COLD void Vomnibus_isa_ext___024root___eval_initial(Vomnibus_isa_ext___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_isa_ext___024root___eval_initial\n"); );
    Vomnibus_isa_ext__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vomnibus_isa_ext___024root___dump_triggers__stl(const ::VlUnpacked<::QData/*63:0*/, 1> &triggers, const ::std::string &tag);
#endif  // VL_DEBUG
VL_ATTR_COLD bool Vomnibus_isa_ext___024root___trigger_anySet__stl(const ::VlUnpacked<::QData/*63:0*/, 1> &in);

VL_ATTR_COLD bool Vomnibus_isa_ext___024root___eval_stl(Vomnibus_isa_ext___024root* vlSelf, ::CData/*0:0*/ firstIteration) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_isa_ext___024root___eval_stl\n"); );
    Vomnibus_isa_ext__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    ::CData/*0:0*/ __VstlExecute;
    // Body
    vlSelfRef.__VstlTriggered[0U] = ((0xfffffffffffffffeULL 
                                      & vlSelfRef.__VstlTriggered[0U]) 
                                     | (::IData)((::IData)(firstIteration)));
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vomnibus_isa_ext___024root___dump_triggers__stl(vlSelfRef.__VstlTriggered, "stl"s);
    }
#endif
    __VstlExecute = Vomnibus_isa_ext___024root___trigger_anySet__stl(vlSelfRef.__VstlTriggered);
    if (__VstlExecute) {
        {
            // Inlined CFunc: _eval_body__stl
            if ((((1ULL & vlSelfRef.__VstlTriggered[0U])) != 0ULL)) {
                {
                    // Inlined CFunc: _stl_comb__TOP__0
                    vlSelfRef.__VprimaryPorts.tso_mode_active 
                        = (1U & (::IData)(vlSelfRef.omnibus_isa_ext__DOT__mem_mode_reg));
                    vlSelfRef.__VprimaryPorts.csr_rdata 
                        = ((0x07c0U == (::IData)(vlSelfRef.__VprimaryPorts.csr_addr))
                            ? vlSelfRef.omnibus_isa_ext__DOT__mem_mode_reg
                            : (vlSelfRef.omnibus_isa_ext__DOT__shadow_flags_reg 
                               & (- (::QData)((::IData)(
                                                        (0x07c1U 
                                                         == (::IData)(vlSelfRef.__VprimaryPorts.csr_addr)))))));
                }
            }
        }
    }
    return (__VstlExecute);
}

VL_ATTR_COLD void Vomnibus_isa_ext___024root___eval_dump_triggers__stl(Vomnibus_isa_ext___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_isa_ext___024root___eval_dump_triggers__stl\n"); );
    Vomnibus_isa_ext__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
#ifdef VL_DEBUG
    Vomnibus_isa_ext___024root___dump_triggers__stl(vlSelfRef.__VstlTriggered, "stl"s);
#endif
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vomnibus_isa_ext___024root___dump_triggers__ico(const ::VlUnpacked<::QData/*63:0*/, 2> &triggers, const ::std::string &tag);
#endif  // VL_DEBUG

VL_ATTR_COLD void Vomnibus_isa_ext___024root___eval_dump_triggers__ico(Vomnibus_isa_ext___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_isa_ext___024root___eval_dump_triggers__ico\n"); );
    Vomnibus_isa_ext__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
#ifdef VL_DEBUG
    Vomnibus_isa_ext___024root___dump_triggers__ico(vlSelfRef.__VicoTriggered, "ico"s);
#endif
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vomnibus_isa_ext___024root___dump_triggers__act(const ::VlUnpacked<::QData/*63:0*/, 1> &triggers, const ::std::string &tag);
#endif  // VL_DEBUG

VL_ATTR_COLD void Vomnibus_isa_ext___024root___eval_dump_triggers__act(Vomnibus_isa_ext___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_isa_ext___024root___eval_dump_triggers__act\n"); );
    Vomnibus_isa_ext__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
#ifdef VL_DEBUG
    Vomnibus_isa_ext___024root___dump_triggers__act(vlSelfRef.__VactTriggered, "act"s);
#endif
}

VL_ATTR_COLD void Vomnibus_isa_ext___024root___eval_dump_triggers__nba(Vomnibus_isa_ext___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_isa_ext___024root___eval_dump_triggers__nba\n"); );
    Vomnibus_isa_ext__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
#ifdef VL_DEBUG
    Vomnibus_isa_ext___024root___dump_triggers__act(vlSelfRef.__VnbaTriggered, "nba"s);
#endif
}

VL_ATTR_COLD void Vomnibus_isa_ext___024root___eval_dump_triggers__obs(Vomnibus_isa_ext___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_isa_ext___024root___eval_dump_triggers__obs\n"); );
    Vomnibus_isa_ext__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

VL_ATTR_COLD void Vomnibus_isa_ext___024root___eval_dump_triggers__react(Vomnibus_isa_ext___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_isa_ext___024root___eval_dump_triggers__react\n"); );
    Vomnibus_isa_ext__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

VL_ATTR_COLD void Vomnibus_isa_ext___024root___eval_final(Vomnibus_isa_ext___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_isa_ext___024root___eval_final\n"); );
    Vomnibus_isa_ext__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vomnibus_isa_ext___024root___dump_triggers__stl(const ::VlUnpacked<::QData/*63:0*/, 1> &triggers, const ::std::string &tag) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_isa_ext___024root___dump_triggers__stl\n"); );
    // Body
    if ((1U & (~ (::IData)(Vomnibus_isa_ext___024root___trigger_anySet__stl(triggers))))) {
        VL_DBG_MSGS("         No '" + tag + "' region triggers active\n");
    }
    if ((1U & (::IData)(triggers[0U]))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 0 is active: Internal 'stl' trigger - first iteration\n");
    }
}
#endif  // VL_DEBUG

VL_ATTR_COLD bool Vomnibus_isa_ext___024root___trigger_anySet__stl(const ::VlUnpacked<::QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_isa_ext___024root___trigger_anySet__stl\n"); );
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

bool Vomnibus_isa_ext___024root___trigger_anySet__ico(const ::VlUnpacked<::QData/*63:0*/, 2> &in);

#ifdef VL_DEBUG
VL_ATTR_COLD void Vomnibus_isa_ext___024root___dump_triggers__ico(const ::VlUnpacked<::QData/*63:0*/, 2> &triggers, const ::std::string &tag) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_isa_ext___024root___dump_triggers__ico\n"); );
    // Body
    if ((1U & (~ (::IData)(Vomnibus_isa_ext___024root___trigger_anySet__ico(triggers))))) {
        VL_DBG_MSGS("         No '" + tag + "' region triggers active\n");
    }
    if ((1U & (::IData)(triggers[0U]))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 0 is active: @( clk)\n");
    }
    if ((1U & (::IData)((triggers[0U] >> 1U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 1 is active: @( rst_n)\n");
    }
    if ((1U & (::IData)((triggers[0U] >> 2U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 2 is active: @( csr_we)\n");
    }
    if ((1U & (::IData)((triggers[0U] >> 3U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 3 is active: @( flag_update_en)\n");
    }
    if ((1U & (::IData)((triggers[0U] >> 4U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 4 is active: @( csr_addr)\n");
    }
    if ((1U & (::IData)((triggers[0U] >> 5U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 5 is active: @( csr_wdata)\n");
    }
    if ((1U & (::IData)((triggers[0U] >> 6U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 6 is active: @( alu_zero)\n");
    }
    if ((1U & (::IData)((triggers[0U] >> 7U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 7 is active: @( alu_sign)\n");
    }
    if ((1U & (::IData)((triggers[0U] >> 8U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 8 is active: @( alu_carry)\n");
    }
    if ((1U & (::IData)((triggers[0U] >> 9U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 9 is active: @( alu_overflow)\n");
    }
    if ((1U & (::IData)(triggers[1U]))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 64 is active: Internal 'ico' trigger - first iteration\n");
    }
}
#endif  // VL_DEBUG

bool Vomnibus_isa_ext___024root___trigger_anySet__act(const ::VlUnpacked<::QData/*63:0*/, 1> &in);

#ifdef VL_DEBUG
VL_ATTR_COLD void Vomnibus_isa_ext___024root___dump_triggers__act(const ::VlUnpacked<::QData/*63:0*/, 1> &triggers, const ::std::string &tag) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_isa_ext___024root___dump_triggers__act\n"); );
    // Body
    if ((1U & (~ (::IData)(Vomnibus_isa_ext___024root___trigger_anySet__act(triggers))))) {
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

VL_ATTR_COLD void Vomnibus_isa_ext___024root___ctor_var_reset(Vomnibus_isa_ext___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_isa_ext___024root___ctor_var_reset\n"); );
    Vomnibus_isa_ext__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    const uint64_t __VscopeHash = VL_MURMUR64_HASH(vlSelf->vlNamep);
    vlSelf->__VprimaryPorts.clk = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 16707436170211756652ull);
    vlSelf->__VprimaryPorts.rst_n = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 1638864771569018232ull);
    vlSelf->__VprimaryPorts.csr_we = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 17572232473588034262ull);
    vlSelf->__VprimaryPorts.flag_update_en = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 13619385828461954349ull);
    vlSelf->__VprimaryPorts.csr_addr = VL_SCOPED_RAND_RESET_I(12, __VscopeHash, 7898632209201321389ull);
    vlSelf->__VprimaryPorts.csr_wdata = VL_SCOPED_RAND_RESET_Q(64, __VscopeHash, 6382147037310304714ull);
    vlSelf->__VprimaryPorts.csr_rdata = VL_SCOPED_RAND_RESET_Q(64, __VscopeHash, 8686967141507380524ull);
    vlSelf->__VprimaryPorts.alu_zero = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 6877900235479524133ull);
    vlSelf->__VprimaryPorts.alu_sign = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 15864228599321966374ull);
    vlSelf->__VprimaryPorts.alu_carry = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 1292884359594329333ull);
    vlSelf->__VprimaryPorts.alu_overflow = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 391625454724976043ull);
    vlSelf->__VprimaryPorts.tso_mode_active = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 7502835981182017275ull);
    vlSelf->omnibus_isa_ext__DOT__mem_mode_reg = VL_SCOPED_RAND_RESET_Q(64, __VscopeHash, 472697125238029053ull);
    vlSelf->omnibus_isa_ext__DOT__shadow_flags_reg = VL_SCOPED_RAND_RESET_Q(64, __VscopeHash, 6237900707327647282ull);
    vlSelf->__VstlTriggered[0] = 0;
    VL_UNPACKED_FILL(vlSelf->__VstlTriggered.data(), sizeof(vlSelf->__VstlTriggered[0]), 1);
    vlSelf->__VicoTriggered[0] = 0;
    VL_UNPACKED_FILL(vlSelf->__VicoTriggered.data(), sizeof(vlSelf->__VicoTriggered[0]), 2);
    vlSelf->__Vtrigprevexpr___TOP__clk__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__rst_n__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__csr_we__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__flag_update_en__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__csr_addr__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__csr_wdata__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__alu_zero__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__alu_sign__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__alu_carry__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__alu_overflow__0 = 0;
    vlSelf->__VactTriggered[0] = 0;
    VL_UNPACKED_FILL(vlSelf->__VactTriggered.data(), sizeof(vlSelf->__VactTriggered[0]), 1);
    vlSelf->__Vtrigprevexpr___TOP__clk__1 = 0;
    vlSelf->__Vtrigprevexpr___TOP__rst_n__1 = 0;
    vlSelf->__VnbaTriggered[0] = 0;
    VL_UNPACKED_FILL(vlSelf->__VnbaTriggered.data(), sizeof(vlSelf->__VnbaTriggered[0]), 1);
}
