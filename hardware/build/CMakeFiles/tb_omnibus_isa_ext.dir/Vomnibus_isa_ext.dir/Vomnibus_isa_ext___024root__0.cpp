// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vomnibus_isa_ext.h for the primary calling header

#include "Vomnibus_isa_ext__pch.h"

void Vomnibus_isa_ext___024root___eval_sample(Vomnibus_isa_ext___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_isa_ext___024root___eval_sample\n"); );
    Vomnibus_isa_ext__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vomnibus_isa_ext___024root___dump_triggers__ico(const ::VlUnpacked<::QData/*63:0*/, 2> &triggers, const ::std::string &tag);
#endif  // VL_DEBUG
bool Vomnibus_isa_ext___024root___trigger_anySet__ico(const ::VlUnpacked<::QData/*63:0*/, 2> &in);

bool Vomnibus_isa_ext___024root___eval_ico(Vomnibus_isa_ext___024root* vlSelf, ::CData/*0:0*/ firstIteration) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_isa_ext___024root___eval_ico\n"); );
    Vomnibus_isa_ext__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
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
                                                            (((((::IData)(vlSelfRef.__VprimaryPorts.alu_overflow) 
                                                                != (::IData)(vlSelfRef.__Vtrigprevexpr___TOP__alu_overflow__0)) 
                                                               << 9U) 
                                                              | (((::IData)(vlSelfRef.__VprimaryPorts.alu_carry) 
                                                                  != (::IData)(vlSelfRef.__Vtrigprevexpr___TOP__alu_carry__0)) 
                                                                 << 8U)) 
                                                             | (((((((::IData)(vlSelfRef.__VprimaryPorts.alu_sign) 
                                                                     != (::IData)(vlSelfRef.__Vtrigprevexpr___TOP__alu_sign__0)) 
                                                                    << 3U) 
                                                                   | (((::IData)(vlSelfRef.__VprimaryPorts.alu_zero) 
                                                                       != (::IData)(vlSelfRef.__Vtrigprevexpr___TOP__alu_zero__0)) 
                                                                      << 2U)) 
                                                                  | (((vlSelfRef.__VprimaryPorts.csr_wdata 
                                                                       != vlSelfRef.__Vtrigprevexpr___TOP__csr_wdata__0) 
                                                                      << 1U) 
                                                                     | ((::IData)(vlSelfRef.__VprimaryPorts.csr_addr) 
                                                                        != (::IData)(vlSelfRef.__Vtrigprevexpr___TOP__csr_addr__0)))) 
                                                                 << 4U) 
                                                                | (((((::IData)(vlSelfRef.__VprimaryPorts.flag_update_en) 
                                                                      != (::IData)(vlSelfRef.__Vtrigprevexpr___TOP__flag_update_en__0)) 
                                                                     << 3U) 
                                                                    | (((::IData)(vlSelfRef.__VprimaryPorts.csr_we) 
                                                                        != (::IData)(vlSelfRef.__Vtrigprevexpr___TOP__csr_we__0)) 
                                                                       << 2U)) 
                                                                   | ((((::IData)(vlSelfRef.__VprimaryPorts.rst_n) 
                                                                        != (::IData)(vlSelfRef.__Vtrigprevexpr___TOP__rst_n__0)) 
                                                                       << 1U) 
                                                                      | ((::IData)(vlSelfRef.__VprimaryPorts.clk) 
                                                                         != (::IData)(vlSelfRef.__Vtrigprevexpr___TOP__clk__0))))))));
        vlSelfRef.__Vtrigprevexpr___TOP__clk__0 = vlSelfRef.__VprimaryPorts.clk;
        vlSelfRef.__Vtrigprevexpr___TOP__rst_n__0 = vlSelfRef.__VprimaryPorts.rst_n;
        vlSelfRef.__Vtrigprevexpr___TOP__csr_we__0 
            = vlSelfRef.__VprimaryPorts.csr_we;
        vlSelfRef.__Vtrigprevexpr___TOP__flag_update_en__0 
            = vlSelfRef.__VprimaryPorts.flag_update_en;
        vlSelfRef.__Vtrigprevexpr___TOP__csr_addr__0 
            = vlSelfRef.__VprimaryPorts.csr_addr;
        vlSelfRef.__Vtrigprevexpr___TOP__csr_wdata__0 
            = vlSelfRef.__VprimaryPorts.csr_wdata;
        vlSelfRef.__Vtrigprevexpr___TOP__alu_zero__0 
            = vlSelfRef.__VprimaryPorts.alu_zero;
        vlSelfRef.__Vtrigprevexpr___TOP__alu_sign__0 
            = vlSelfRef.__VprimaryPorts.alu_sign;
        vlSelfRef.__Vtrigprevexpr___TOP__alu_carry__0 
            = vlSelfRef.__VprimaryPorts.alu_carry;
        vlSelfRef.__Vtrigprevexpr___TOP__alu_overflow__0 
            = vlSelfRef.__VprimaryPorts.alu_overflow;
    }
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vomnibus_isa_ext___024root___dump_triggers__ico(vlSelfRef.__VicoTriggered, "ico"s);
    }
#endif
    __VicoExecute = Vomnibus_isa_ext___024root___trigger_anySet__ico(vlSelfRef.__VicoTriggered);
    if (__VicoExecute) {
        {
            // Inlined CFunc: _eval_body__ico
            if ((((0x0000000000000010ULL & vlSelfRef.__VicoTriggered[0U])) != 0ULL)) {
                {
                    // Inlined CFunc: _ico_comb__TOP__0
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
    return (__VicoExecute);
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vomnibus_isa_ext___024root___dump_triggers__act(const ::VlUnpacked<::QData/*63:0*/, 1> &triggers, const ::std::string &tag);
#endif  // VL_DEBUG
void Vomnibus_isa_ext___024root___trigger_orInto__act_vec_vec(::VlUnpacked<::QData/*63:0*/, 1> &out, const ::VlUnpacked<::QData/*63:0*/, 1> &in);

bool Vomnibus_isa_ext___024root___eval_act(Vomnibus_isa_ext___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_isa_ext___024root___eval_act\n"); );
    Vomnibus_isa_ext__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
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
        Vomnibus_isa_ext___024root___dump_triggers__act(vlSelfRef.__VactTriggered, "act"s);
    }
#endif
    Vomnibus_isa_ext___024root___trigger_orInto__act_vec_vec(vlSelfRef.__VnbaTriggered, vlSelfRef.__VactTriggered);
    return (0U);
}

bool Vomnibus_isa_ext___024root___eval_inact(Vomnibus_isa_ext___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_isa_ext___024root___eval_inact\n"); );
    Vomnibus_isa_ext__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    return (0U);
}

bool Vomnibus_isa_ext___024root___trigger_anySet__act(const ::VlUnpacked<::QData/*63:0*/, 1> &in);
void Vomnibus_isa_ext___024root___trigger_clear__act(::VlUnpacked<::QData/*63:0*/, 1> &out);

bool Vomnibus_isa_ext___024root___eval_nba(Vomnibus_isa_ext___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_isa_ext___024root___eval_nba\n"); );
    Vomnibus_isa_ext__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    ::CData/*0:0*/ __VnbaExecute;
    // Body
    __VnbaExecute = Vomnibus_isa_ext___024root___trigger_anySet__act(vlSelfRef.__VnbaTriggered);
    if (__VnbaExecute) {
        {
            // Inlined CFunc: _eval_body__nba
            if ((((3ULL & vlSelfRef.__VnbaTriggered[0U])) != 0ULL)) {
                {
                    // Inlined CFunc: _nba_sequent__TOP__0
                    if (vlSelfRef.__VprimaryPorts.rst_n) {
                        if (((::IData)(vlSelfRef.__VprimaryPorts.csr_we) 
                             & (0x07c0U == (::IData)(vlSelfRef.__VprimaryPorts.csr_addr)))) {
                            vlSelfRef.omnibus_isa_ext__DOT__mem_mode_reg 
                                = (::QData)((::IData)(
                                                      (1U 
                                                       & (::IData)(vlSelfRef.__VprimaryPorts.csr_wdata))));
                        }
                        if (((::IData)(vlSelfRef.__VprimaryPorts.csr_we) 
                             & (0x07c1U == (::IData)(vlSelfRef.__VprimaryPorts.csr_addr)))) {
                            vlSelfRef.omnibus_isa_ext__DOT__shadow_flags_reg 
                                = vlSelfRef.__VprimaryPorts.csr_wdata;
                        } else if (vlSelfRef.__VprimaryPorts.flag_update_en) {
                            vlSelfRef.omnibus_isa_ext__DOT__shadow_flags_reg 
                                = ((0xfffffffffffffff0ULL 
                                    & vlSelfRef.omnibus_isa_ext__DOT__shadow_flags_reg) 
                                   | (::IData)((::IData)(
                                                         ((((::IData)(vlSelfRef.__VprimaryPorts.alu_overflow) 
                                                            << 3U) 
                                                           | ((::IData)(vlSelfRef.__VprimaryPorts.alu_carry) 
                                                              << 2U)) 
                                                          | (((::IData)(vlSelfRef.__VprimaryPorts.alu_zero) 
                                                              << 1U) 
                                                             | (::IData)(vlSelfRef.__VprimaryPorts.alu_sign))))));
                        }
                    } else {
                        vlSelfRef.omnibus_isa_ext__DOT__mem_mode_reg = 0ULL;
                        vlSelfRef.omnibus_isa_ext__DOT__shadow_flags_reg = 0ULL;
                    }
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
        Vomnibus_isa_ext___024root___trigger_clear__act(vlSelfRef.__VnbaTriggered);
    }
    return (__VnbaExecute);
}

bool Vomnibus_isa_ext___024root___eval_obs(Vomnibus_isa_ext___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_isa_ext___024root___eval_obs\n"); );
    Vomnibus_isa_ext__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    return (0U);
}

bool Vomnibus_isa_ext___024root___eval_react(Vomnibus_isa_ext___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_isa_ext___024root___eval_react\n"); );
    Vomnibus_isa_ext__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    return (0U);
}

void Vomnibus_isa_ext___024root___eval_postponed(Vomnibus_isa_ext___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_isa_ext___024root___eval_postponed\n"); );
    Vomnibus_isa_ext__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

bool Vomnibus_isa_ext___024root___trigger_anySet__ico(const ::VlUnpacked<::QData/*63:0*/, 2> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_isa_ext___024root___trigger_anySet__ico\n"); );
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

bool Vomnibus_isa_ext___024root___trigger_anySet__act(const ::VlUnpacked<::QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_isa_ext___024root___trigger_anySet__act\n"); );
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

void Vomnibus_isa_ext___024root___trigger_orInto__act_vec_vec(::VlUnpacked<::QData/*63:0*/, 1> &out, const ::VlUnpacked<::QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_isa_ext___024root___trigger_orInto__act_vec_vec\n"); );
    // Locals
    ::IData/*31:0*/ n;
    // Body
    n = 0U;
    do {
        out[n] = (out[n] | in[n]);
        n = ((::IData)(1U) + n);
    } while ((0U >= n));
}

void Vomnibus_isa_ext___024root___trigger_clear__act(::VlUnpacked<::QData/*63:0*/, 1> &out) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_isa_ext___024root___trigger_clear__act\n"); );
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
void Vomnibus_isa_ext___024root___eval_debug_assertions(Vomnibus_isa_ext___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_isa_ext___024root___eval_debug_assertions\n"); );
    Vomnibus_isa_ext__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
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
    if (VL_UNLIKELY(((vlSelfRef.__VprimaryPorts.csr_we 
                      & 0xfeU)))) {
        Verilated::overWidthError("csr_we");
    }
    if (VL_UNLIKELY(((vlSelfRef.__VprimaryPorts.flag_update_en 
                      & 0xfeU)))) {
        Verilated::overWidthError("flag_update_en");
    }
    if (VL_UNLIKELY(((vlSelfRef.__VprimaryPorts.csr_addr 
                      & 0xf000U)))) {
        Verilated::overWidthError("csr_addr");
    }
    if (VL_UNLIKELY(((vlSelfRef.__VprimaryPorts.alu_zero 
                      & 0xfeU)))) {
        Verilated::overWidthError("alu_zero");
    }
    if (VL_UNLIKELY(((vlSelfRef.__VprimaryPorts.alu_sign 
                      & 0xfeU)))) {
        Verilated::overWidthError("alu_sign");
    }
    if (VL_UNLIKELY(((vlSelfRef.__VprimaryPorts.alu_carry 
                      & 0xfeU)))) {
        Verilated::overWidthError("alu_carry");
    }
    if (VL_UNLIKELY(((vlSelfRef.__VprimaryPorts.alu_overflow 
                      & 0xfeU)))) {
        Verilated::overWidthError("alu_overflow");
    }
}
#endif  // VL_DEBUG
