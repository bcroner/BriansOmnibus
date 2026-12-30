// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vomnibus_vector_bridge.h for the primary calling header

#include "Vomnibus_vector_bridge__pch.h"

void Vomnibus_vector_bridge___024root___eval_sample(Vomnibus_vector_bridge___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_vector_bridge___024root___eval_sample\n"); );
    Vomnibus_vector_bridge__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

void Vomnibus_vector_bridge___024root___eval_triggers_vec__ico(Vomnibus_vector_bridge___024root* vlSelf);
#ifdef VL_DEBUG
VL_ATTR_COLD void Vomnibus_vector_bridge___024root___dump_triggers__ico(const ::VlUnpacked<::QData/*63:0*/, 2> &triggers, const ::std::string &tag);
#endif  // VL_DEBUG
bool Vomnibus_vector_bridge___024root___trigger_anySet__ico(const ::VlUnpacked<::QData/*63:0*/, 2> &in);
void Vomnibus_vector_bridge___024root___eval_body__ico(Vomnibus_vector_bridge___024root* vlSelf);

bool Vomnibus_vector_bridge___024root___eval_ico(Vomnibus_vector_bridge___024root* vlSelf, ::CData/*0:0*/ firstIteration) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_vector_bridge___024root___eval_ico\n"); );
    Vomnibus_vector_bridge__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    ::CData/*0:0*/ __VicoExecute;
    // Body
    vlSelfRef.__VicoTriggered[1U] = ((0xfffffffffffffffeULL 
                                      & vlSelfRef.__VicoTriggered[1U]) 
                                     | (::IData)((::IData)(firstIteration)));
    Vomnibus_vector_bridge___024root___eval_triggers_vec__ico(vlSelf);
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vomnibus_vector_bridge___024root___dump_triggers__ico(vlSelfRef.__VicoTriggered, "ico"s);
    }
#endif
    __VicoExecute = Vomnibus_vector_bridge___024root___trigger_anySet__ico(vlSelfRef.__VicoTriggered);
    if (__VicoExecute) {
        Vomnibus_vector_bridge___024root___eval_body__ico(vlSelf);
    }
    return (__VicoExecute);
}

bool Vomnibus_vector_bridge___024root___eval_act(Vomnibus_vector_bridge___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_vector_bridge___024root___eval_act\n"); );
    Vomnibus_vector_bridge__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    return (0U);
}

bool Vomnibus_vector_bridge___024root___eval_inact(Vomnibus_vector_bridge___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_vector_bridge___024root___eval_inact\n"); );
    Vomnibus_vector_bridge__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    return (0U);
}

bool Vomnibus_vector_bridge___024root___eval_nba(Vomnibus_vector_bridge___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_vector_bridge___024root___eval_nba\n"); );
    Vomnibus_vector_bridge__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    return (0U);
}

bool Vomnibus_vector_bridge___024root___eval_obs(Vomnibus_vector_bridge___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_vector_bridge___024root___eval_obs\n"); );
    Vomnibus_vector_bridge__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    return (0U);
}

bool Vomnibus_vector_bridge___024root___eval_react(Vomnibus_vector_bridge___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_vector_bridge___024root___eval_react\n"); );
    Vomnibus_vector_bridge__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    return (0U);
}

void Vomnibus_vector_bridge___024root___eval_postponed(Vomnibus_vector_bridge___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_vector_bridge___024root___eval_postponed\n"); );
    Vomnibus_vector_bridge__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

void Vomnibus_vector_bridge___024root___eval_triggers_vec__ico(Vomnibus_vector_bridge___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_vector_bridge___024root___eval_triggers_vec__ico\n"); );
    Vomnibus_vector_bridge__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.__VicoTriggered[0U] = (::QData)((::IData)(
                                                        ((((0U 
                                                            != 
                                                            ((((((((((((((((vlSelfRef.__VprimaryPorts.rvv_vreg_rdata[0U] 
                                                                            ^ vlSelfRef.__Vtrigprevexpr___TOP__rvv_vreg_rdata__0[0U]) 
                                                                           | (vlSelfRef.__VprimaryPorts.rvv_vreg_rdata[1U] 
                                                                              ^ vlSelfRef.__Vtrigprevexpr___TOP__rvv_vreg_rdata__0[1U])) 
                                                                          | (vlSelfRef.__VprimaryPorts.rvv_vreg_rdata[2U] 
                                                                             ^ vlSelfRef.__Vtrigprevexpr___TOP__rvv_vreg_rdata__0[2U])) 
                                                                         | (vlSelfRef.__VprimaryPorts.rvv_vreg_rdata[3U] 
                                                                            ^ vlSelfRef.__Vtrigprevexpr___TOP__rvv_vreg_rdata__0[3U])) 
                                                                        | (vlSelfRef.__VprimaryPorts.rvv_vreg_rdata[4U] 
                                                                           ^ vlSelfRef.__Vtrigprevexpr___TOP__rvv_vreg_rdata__0[4U])) 
                                                                       | (vlSelfRef.__VprimaryPorts.rvv_vreg_rdata[5U] 
                                                                          ^ vlSelfRef.__Vtrigprevexpr___TOP__rvv_vreg_rdata__0[5U])) 
                                                                      | (vlSelfRef.__VprimaryPorts.rvv_vreg_rdata[6U] 
                                                                         ^ vlSelfRef.__Vtrigprevexpr___TOP__rvv_vreg_rdata__0[6U])) 
                                                                     | (vlSelfRef.__VprimaryPorts.rvv_vreg_rdata[7U] 
                                                                        ^ vlSelfRef.__Vtrigprevexpr___TOP__rvv_vreg_rdata__0[7U])) 
                                                                    | (vlSelfRef.__VprimaryPorts.rvv_vreg_rdata[8U] 
                                                                       ^ vlSelfRef.__Vtrigprevexpr___TOP__rvv_vreg_rdata__0[8U])) 
                                                                   | (vlSelfRef.__VprimaryPorts.rvv_vreg_rdata[9U] 
                                                                      ^ vlSelfRef.__Vtrigprevexpr___TOP__rvv_vreg_rdata__0[9U])) 
                                                                  | (vlSelfRef.__VprimaryPorts.rvv_vreg_rdata[10U] 
                                                                     ^ vlSelfRef.__Vtrigprevexpr___TOP__rvv_vreg_rdata__0[10U])) 
                                                                 | (vlSelfRef.__VprimaryPorts.rvv_vreg_rdata[11U] 
                                                                    ^ vlSelfRef.__Vtrigprevexpr___TOP__rvv_vreg_rdata__0[11U])) 
                                                                | (vlSelfRef.__VprimaryPorts.rvv_vreg_rdata[12U] 
                                                                   ^ vlSelfRef.__Vtrigprevexpr___TOP__rvv_vreg_rdata__0[12U])) 
                                                               | (vlSelfRef.__VprimaryPorts.rvv_vreg_rdata[13U] 
                                                                  ^ vlSelfRef.__Vtrigprevexpr___TOP__rvv_vreg_rdata__0[13U])) 
                                                              | (vlSelfRef.__VprimaryPorts.rvv_vreg_rdata[14U] 
                                                                 ^ vlSelfRef.__Vtrigprevexpr___TOP__rvv_vreg_rdata__0[14U])) 
                                                             | (vlSelfRef.__VprimaryPorts.rvv_vreg_rdata[15U] 
                                                                ^ vlSelfRef.__Vtrigprevexpr___TOP__rvv_vreg_rdata__0[15U]))) 
                                                           << 6U) 
                                                          | (((0U 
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
                                                              << 5U) 
                                                             | (((::IData)(vlSelfRef.__VprimaryPorts.guest_vreg_idx) 
                                                                 != (::IData)(vlSelfRef.__Vtrigprevexpr___TOP__guest_vreg_idx__0)) 
                                                                << 4U))) 
                                                         | (((((::IData)(vlSelfRef.__VprimaryPorts.guest_isa_mode) 
                                                               != (::IData)(vlSelfRef.__Vtrigprevexpr___TOP__guest_isa_mode__0)) 
                                                              << 3U) 
                                                             | (((::IData)(vlSelfRef.__VprimaryPorts.vreg_we) 
                                                                 != (::IData)(vlSelfRef.__Vtrigprevexpr___TOP__vreg_we__0)) 
                                                                << 2U)) 
                                                            | ((((::IData)(vlSelfRef.__VprimaryPorts.rst_n) 
                                                                 != (::IData)(vlSelfRef.__Vtrigprevexpr___TOP__rst_n__0)) 
                                                                << 1U) 
                                                               | ((::IData)(vlSelfRef.__VprimaryPorts.clk) 
                                                                  != (::IData)(vlSelfRef.__Vtrigprevexpr___TOP__clk__0)))))));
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

bool Vomnibus_vector_bridge___024root___trigger_anySet__ico(const ::VlUnpacked<::QData/*63:0*/, 2> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_vector_bridge___024root___trigger_anySet__ico\n"); );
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

void Vomnibus_vector_bridge___024root___eval_body__ico(Vomnibus_vector_bridge___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_vector_bridge___024root___eval_body__ico\n"); );
    Vomnibus_vector_bridge__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((((4ULL & vlSelfRef.__VicoTriggered[0U])) != 0ULL)) {
        {
            // Inlined CFunc: _ico_comb__TOP__0
            vlSelfRef.__VprimaryPorts.rvv_vreg_we = vlSelfRef.__VprimaryPorts.vreg_we;
        }
    }
    if ((((8ULL & vlSelfRef.__VicoTriggered[0U])) != 0ULL)) {
        {
            // Inlined CFunc: _ico_comb__TOP__1
            vlSelfRef.__VprimaryPorts.rvv_byte_mask 
                = (((2U == (::IData)(vlSelfRef.__VprimaryPorts.guest_isa_mode))
                     ? 0x000000000000ffffULL : 0x00000000ffffffffULL) 
                   | (- (::QData)((::IData)((1U == (::IData)(vlSelfRef.__VprimaryPorts.guest_isa_mode))))));
        }
    }
    if ((((0x0000000000000018ULL & vlSelfRef.__VicoTriggered[0U])) != 0ULL)) {
        {
            // Inlined CFunc: _ico_comb__TOP__2
            vlSelfRef.__VprimaryPorts.rvv_vreg_addr 
                = ((((1U != (::IData)(vlSelfRef.__VprimaryPorts.guest_isa_mode)) 
                     & ((::IData)(vlSelfRef.__VprimaryPorts.guest_vreg_idx) 
                        >> 4U)) << 4U) | (0x0000000fU 
                                          & (::IData)(vlSelfRef.__VprimaryPorts.guest_vreg_idx)));
        }
    }
    if ((((0x0000000000000028ULL & vlSelfRef.__VicoTriggered[0U])) != 0ULL)) {
        {
            // Inlined CFunc: _ico_comb__TOP__3
            ::VlWide<4>/*127:0*/ __Vinline_0__ico_comb__TOP__3___Vtemp_2;
            vlSelfRef.__VprimaryPorts.rvv_vreg_wdata[0U] 
                = vlSelfRef.__VprimaryPorts.guest_vreg_wdata[0U];
            vlSelfRef.__VprimaryPorts.rvv_vreg_wdata[1U] 
                = vlSelfRef.__VprimaryPorts.guest_vreg_wdata[1U];
            vlSelfRef.__VprimaryPorts.rvv_vreg_wdata[2U] 
                = vlSelfRef.__VprimaryPorts.guest_vreg_wdata[2U];
            vlSelfRef.__VprimaryPorts.rvv_vreg_wdata[3U] 
                = vlSelfRef.__VprimaryPorts.guest_vreg_wdata[3U];
            if ((1U == (::IData)(vlSelfRef.__VprimaryPorts.guest_isa_mode))) {
                __Vinline_0__ico_comb__TOP__3___Vtemp_2[0U] 
                    = vlSelfRef.__VprimaryPorts.guest_vreg_wdata[4U];
                __Vinline_0__ico_comb__TOP__3___Vtemp_2[1U] 
                    = vlSelfRef.__VprimaryPorts.guest_vreg_wdata[5U];
                __Vinline_0__ico_comb__TOP__3___Vtemp_2[2U] 
                    = vlSelfRef.__VprimaryPorts.guest_vreg_wdata[6U];
                __Vinline_0__ico_comb__TOP__3___Vtemp_2[3U] 
                    = vlSelfRef.__VprimaryPorts.guest_vreg_wdata[7U];
            } else if ((2U == (::IData)(vlSelfRef.__VprimaryPorts.guest_isa_mode))) {
                __Vinline_0__ico_comb__TOP__3___Vtemp_2[0U] = 0U;
                __Vinline_0__ico_comb__TOP__3___Vtemp_2[1U] = 0U;
                __Vinline_0__ico_comb__TOP__3___Vtemp_2[2U] = 0U;
                __Vinline_0__ico_comb__TOP__3___Vtemp_2[3U] = 0U;
            } else {
                __Vinline_0__ico_comb__TOP__3___Vtemp_2[0U] 
                    = vlSelfRef.__VprimaryPorts.guest_vreg_wdata[4U];
                __Vinline_0__ico_comb__TOP__3___Vtemp_2[1U] 
                    = vlSelfRef.__VprimaryPorts.guest_vreg_wdata[5U];
                __Vinline_0__ico_comb__TOP__3___Vtemp_2[2U] 
                    = vlSelfRef.__VprimaryPorts.guest_vreg_wdata[6U];
                __Vinline_0__ico_comb__TOP__3___Vtemp_2[3U] 
                    = vlSelfRef.__VprimaryPorts.guest_vreg_wdata[7U];
            }
            vlSelfRef.__VprimaryPorts.rvv_vreg_wdata[4U] 
                = __Vinline_0__ico_comb__TOP__3___Vtemp_2[0U];
            vlSelfRef.__VprimaryPorts.rvv_vreg_wdata[5U] 
                = __Vinline_0__ico_comb__TOP__3___Vtemp_2[1U];
            vlSelfRef.__VprimaryPorts.rvv_vreg_wdata[6U] 
                = __Vinline_0__ico_comb__TOP__3___Vtemp_2[2U];
            vlSelfRef.__VprimaryPorts.rvv_vreg_wdata[7U] 
                = __Vinline_0__ico_comb__TOP__3___Vtemp_2[3U];
            vlSelfRef.__VprimaryPorts.rvv_vreg_wdata[8U] = 0U;
            vlSelfRef.__VprimaryPorts.rvv_vreg_wdata[9U] = 0U;
            vlSelfRef.__VprimaryPorts.rvv_vreg_wdata[10U] = 0U;
            vlSelfRef.__VprimaryPorts.rvv_vreg_wdata[11U] = 0U;
            vlSelfRef.__VprimaryPorts.rvv_vreg_wdata[12U] = 0U;
            vlSelfRef.__VprimaryPorts.rvv_vreg_wdata[13U] = 0U;
            vlSelfRef.__VprimaryPorts.rvv_vreg_wdata[14U] = 0U;
            vlSelfRef.__VprimaryPorts.rvv_vreg_wdata[15U] = 0U;
        }
    }
    if ((((0x0000000000000048ULL & vlSelfRef.__VicoTriggered[0U])) != 0ULL)) {
        {
            // Inlined CFunc: _ico_comb__TOP__4
            ::VlWide<4>/*127:0*/ __Vinline_0__ico_comb__TOP__4___Vtemp_2;
            vlSelfRef.__VprimaryPorts.guest_vreg_rdata[0U] 
                = vlSelfRef.__VprimaryPorts.rvv_vreg_rdata[0U];
            vlSelfRef.__VprimaryPorts.guest_vreg_rdata[1U] 
                = vlSelfRef.__VprimaryPorts.rvv_vreg_rdata[1U];
            vlSelfRef.__VprimaryPorts.guest_vreg_rdata[2U] 
                = vlSelfRef.__VprimaryPorts.rvv_vreg_rdata[2U];
            vlSelfRef.__VprimaryPorts.guest_vreg_rdata[3U] 
                = vlSelfRef.__VprimaryPorts.rvv_vreg_rdata[3U];
            if ((1U == (::IData)(vlSelfRef.__VprimaryPorts.guest_isa_mode))) {
                __Vinline_0__ico_comb__TOP__4___Vtemp_2[0U] 
                    = vlSelfRef.__VprimaryPorts.rvv_vreg_rdata[4U];
                __Vinline_0__ico_comb__TOP__4___Vtemp_2[1U] 
                    = vlSelfRef.__VprimaryPorts.rvv_vreg_rdata[5U];
                __Vinline_0__ico_comb__TOP__4___Vtemp_2[2U] 
                    = vlSelfRef.__VprimaryPorts.rvv_vreg_rdata[6U];
                __Vinline_0__ico_comb__TOP__4___Vtemp_2[3U] 
                    = vlSelfRef.__VprimaryPorts.rvv_vreg_rdata[7U];
            } else if ((2U == (::IData)(vlSelfRef.__VprimaryPorts.guest_isa_mode))) {
                __Vinline_0__ico_comb__TOP__4___Vtemp_2[0U] = 0U;
                __Vinline_0__ico_comb__TOP__4___Vtemp_2[1U] = 0U;
                __Vinline_0__ico_comb__TOP__4___Vtemp_2[2U] = 0U;
                __Vinline_0__ico_comb__TOP__4___Vtemp_2[3U] = 0U;
            } else {
                __Vinline_0__ico_comb__TOP__4___Vtemp_2[0U] 
                    = vlSelfRef.__VprimaryPorts.rvv_vreg_rdata[4U];
                __Vinline_0__ico_comb__TOP__4___Vtemp_2[1U] 
                    = vlSelfRef.__VprimaryPorts.rvv_vreg_rdata[5U];
                __Vinline_0__ico_comb__TOP__4___Vtemp_2[2U] 
                    = vlSelfRef.__VprimaryPorts.rvv_vreg_rdata[6U];
                __Vinline_0__ico_comb__TOP__4___Vtemp_2[3U] 
                    = vlSelfRef.__VprimaryPorts.rvv_vreg_rdata[7U];
            }
            vlSelfRef.__VprimaryPorts.guest_vreg_rdata[4U] 
                = __Vinline_0__ico_comb__TOP__4___Vtemp_2[0U];
            vlSelfRef.__VprimaryPorts.guest_vreg_rdata[5U] 
                = __Vinline_0__ico_comb__TOP__4___Vtemp_2[1U];
            vlSelfRef.__VprimaryPorts.guest_vreg_rdata[6U] 
                = __Vinline_0__ico_comb__TOP__4___Vtemp_2[2U];
            vlSelfRef.__VprimaryPorts.guest_vreg_rdata[7U] 
                = __Vinline_0__ico_comb__TOP__4___Vtemp_2[3U];
        }
    }
}

#ifdef VL_DEBUG
void Vomnibus_vector_bridge___024root___eval_debug_assertions(Vomnibus_vector_bridge___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_vector_bridge___024root___eval_debug_assertions\n"); );
    Vomnibus_vector_bridge__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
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
    if (VL_UNLIKELY(((vlSelfRef.__VprimaryPorts.vreg_we 
                      & 0xfeU)))) {
        Verilated::overWidthError("vreg_we");
    }
    if (VL_UNLIKELY(((vlSelfRef.__VprimaryPorts.guest_isa_mode 
                      & 0xfcU)))) {
        Verilated::overWidthError("guest_isa_mode");
    }
    if (VL_UNLIKELY(((vlSelfRef.__VprimaryPorts.guest_vreg_idx 
                      & 0xe0U)))) {
        Verilated::overWidthError("guest_vreg_idx");
    }
}
#endif  // VL_DEBUG
