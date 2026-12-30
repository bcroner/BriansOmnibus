// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vomnibus_decoder.h for the primary calling header

#include "Vomnibus_decoder__pch.h"

void Vomnibus_decoder___024root___eval_sample(Vomnibus_decoder___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_decoder___024root___eval_sample\n"); );
    Vomnibus_decoder__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vomnibus_decoder___024root___dump_triggers__ico(const ::VlUnpacked<::QData/*63:0*/, 2> &triggers, const ::std::string &tag);
#endif  // VL_DEBUG
bool Vomnibus_decoder___024root___trigger_anySet__ico(const ::VlUnpacked<::QData/*63:0*/, 2> &in);
void Vomnibus_decoder___024root___ico_comb__TOP__0(Vomnibus_decoder___024root* vlSelf);

bool Vomnibus_decoder___024root___eval_ico(Vomnibus_decoder___024root* vlSelf, ::CData/*0:0*/ firstIteration) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_decoder___024root___eval_ico\n"); );
    Vomnibus_decoder__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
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
                                                            (vlSelfRef.__VprimaryPorts.inst 
                                                             != vlSelfRef.__Vtrigprevexpr___TOP__inst__0)));
        vlSelfRef.__Vtrigprevexpr___TOP__inst__0 = vlSelfRef.__VprimaryPorts.inst;
    }
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vomnibus_decoder___024root___dump_triggers__ico(vlSelfRef.__VicoTriggered, "ico"s);
    }
#endif
    __VicoExecute = Vomnibus_decoder___024root___trigger_anySet__ico(vlSelfRef.__VicoTriggered);
    if (__VicoExecute) {
        {
            // Inlined CFunc: _eval_body__ico
            if ((((1ULL & vlSelfRef.__VicoTriggered[0U])) != 0ULL)) {
                Vomnibus_decoder___024root___ico_comb__TOP__0(vlSelf);
            }
        }
    }
    return (__VicoExecute);
}

bool Vomnibus_decoder___024root___eval_act(Vomnibus_decoder___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_decoder___024root___eval_act\n"); );
    Vomnibus_decoder__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    return (0U);
}

bool Vomnibus_decoder___024root___eval_inact(Vomnibus_decoder___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_decoder___024root___eval_inact\n"); );
    Vomnibus_decoder__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    return (0U);
}

bool Vomnibus_decoder___024root___eval_nba(Vomnibus_decoder___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_decoder___024root___eval_nba\n"); );
    Vomnibus_decoder__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    return (0U);
}

bool Vomnibus_decoder___024root___eval_obs(Vomnibus_decoder___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_decoder___024root___eval_obs\n"); );
    Vomnibus_decoder__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    return (0U);
}

bool Vomnibus_decoder___024root___eval_react(Vomnibus_decoder___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_decoder___024root___eval_react\n"); );
    Vomnibus_decoder__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    return (0U);
}

void Vomnibus_decoder___024root___eval_postponed(Vomnibus_decoder___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_decoder___024root___eval_postponed\n"); );
    Vomnibus_decoder__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

bool Vomnibus_decoder___024root___trigger_anySet__ico(const ::VlUnpacked<::QData/*63:0*/, 2> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_decoder___024root___trigger_anySet__ico\n"); );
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

void Vomnibus_decoder___024root___ico_comb__TOP__0(Vomnibus_decoder___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_decoder___024root___ico_comb__TOP__0\n"); );
    Vomnibus_decoder__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    ::CData/*0:0*/ __Vdfg_Regularize_104;
    __Vdfg_Regularize_104 = 0;
    // Body
    vlSelfRef.__VprimaryPorts.rd = (0x0000001fU & (vlSelfRef.__VprimaryPorts.inst 
                                                   >> 7U));
    vlSelfRef.__VprimaryPorts.rs1 = (0x0000001fU & 
                                     (vlSelfRef.__VprimaryPorts.inst 
                                      >> 0x0000000fU));
    vlSelfRef.__VprimaryPorts.rs2 = (0x0000001fU & 
                                     (vlSelfRef.__VprimaryPorts.inst 
                                      >> 0x00000014U));
    vlSelfRef.__VprimaryPorts.csr_addr = (vlSelfRef.__VprimaryPorts.inst 
                                          >> 0x00000014U);
    vlSelfRef.__VprimaryPorts.custom_funct3 = (7U & 
                                               (vlSelfRef.__VprimaryPorts.inst 
                                                >> 0x0000000cU));
    __Vdfg_Regularize_104 = ((0x73U != (0x0000007fU 
                                        & vlSelfRef.__VprimaryPorts.inst)) 
                             & (0x0bU == (0x0000007fU 
                                          & vlSelfRef.__VprimaryPorts.inst)));
    vlSelfRef.__VprimaryPorts.csr_we = ((0x33U != (0x0000007fU 
                                                   & vlSelfRef.__VprimaryPorts.inst)) 
                                        & ((0x73U == 
                                            (0x0000007fU 
                                             & vlSelfRef.__VprimaryPorts.inst)) 
                                           & ((1U == (::IData)(vlSelfRef.__VprimaryPorts.custom_funct3)) 
                                              | ((2U 
                                                  == (::IData)(vlSelfRef.__VprimaryPorts.custom_funct3)) 
                                                 | (3U 
                                                    == (::IData)(vlSelfRef.__VprimaryPorts.custom_funct3))))));
    vlSelfRef.__VprimaryPorts.alu_sub_mode = ((0x33U 
                                               == (0x0000007fU 
                                                   & vlSelfRef.__VprimaryPorts.inst))
                                               ? ((0U 
                                                   == (::IData)(vlSelfRef.__VprimaryPorts.custom_funct3)) 
                                                  & (0x20U 
                                                     == 
                                                     (vlSelfRef.__VprimaryPorts.inst 
                                                      >> 0x00000019U)))
                                               : ((vlSelfRef.__VprimaryPorts.inst 
                                                   >> 0x0000000cU) 
                                                  & (::IData)(__Vdfg_Regularize_104)));
    vlSelfRef.__VprimaryPorts.flag_update_en = ((0x33U 
                                                 != 
                                                 (0x0000007fU 
                                                  & vlSelfRef.__VprimaryPorts.inst)) 
                                                & (::IData)(__Vdfg_Regularize_104));
    vlSelfRef.__VprimaryPorts.is_omnibus_custom = vlSelfRef.__VprimaryPorts.flag_update_en;
}

#ifdef VL_DEBUG
void Vomnibus_decoder___024root___eval_debug_assertions(Vomnibus_decoder___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_decoder___024root___eval_debug_assertions\n"); );
    Vomnibus_decoder__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}
#endif  // VL_DEBUG
