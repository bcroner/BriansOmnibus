// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vomnibus_rv64_cpu.h for the primary calling header

#include "Vomnibus_rv64_cpu__pch.h"

void Vomnibus_rv64_cpu___024root___eval_sample(Vomnibus_rv64_cpu___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_rv64_cpu___024root___eval_sample\n"); );
    Vomnibus_rv64_cpu__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vomnibus_rv64_cpu___024root___dump_triggers__ico(const ::VlUnpacked<::QData/*63:0*/, 2> &triggers, const ::std::string &tag);
#endif  // VL_DEBUG

bool Vomnibus_rv64_cpu___024root___eval_ico(Vomnibus_rv64_cpu___024root* vlSelf, ::CData/*0:0*/ firstIteration) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_rv64_cpu___024root___eval_ico\n"); );
    Vomnibus_rv64_cpu__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.__VicoTriggered[1U] = ((0xfffffffffffffffeULL 
                                      & vlSelfRef.__VicoTriggered[1U]) 
                                     | (::IData)((::IData)(firstIteration)));
    {
        // Inlined CFunc: _eval_triggers_vec__ico
        vlSelfRef.__VicoTriggered[0U] = (::QData)((::IData)(
                                                            ((((vlSelfRef.__VprimaryPorts.imem_rdata 
                                                                != vlSelfRef.__Vtrigprevexpr___TOP__imem_rdata__0) 
                                                               << 3U) 
                                                              | (((::IData)(vlSelfRef.__VprimaryPorts.active_guest_isa) 
                                                                  != (::IData)(vlSelfRef.__Vtrigprevexpr___TOP__active_guest_isa__0)) 
                                                                 << 2U)) 
                                                             | ((((::IData)(vlSelfRef.__VprimaryPorts.rst_n) 
                                                                  != (::IData)(vlSelfRef.__Vtrigprevexpr___TOP__rst_n__0)) 
                                                                 << 1U) 
                                                                | ((::IData)(vlSelfRef.__VprimaryPorts.clk) 
                                                                   != (::IData)(vlSelfRef.__Vtrigprevexpr___TOP__clk__0))))));
        vlSelfRef.__Vtrigprevexpr___TOP__clk__0 = vlSelfRef.__VprimaryPorts.clk;
        vlSelfRef.__Vtrigprevexpr___TOP__rst_n__0 = vlSelfRef.__VprimaryPorts.rst_n;
        vlSelfRef.__Vtrigprevexpr___TOP__active_guest_isa__0 
            = vlSelfRef.__VprimaryPorts.active_guest_isa;
        vlSelfRef.__Vtrigprevexpr___TOP__imem_rdata__0 
            = vlSelfRef.__VprimaryPorts.imem_rdata;
    }
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vomnibus_rv64_cpu___024root___dump_triggers__ico(vlSelfRef.__VicoTriggered, "ico"s);
    }
#endif
    return (0U);
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vomnibus_rv64_cpu___024root___dump_triggers__act(const ::VlUnpacked<::QData/*63:0*/, 1> &triggers, const ::std::string &tag);
#endif  // VL_DEBUG
void Vomnibus_rv64_cpu___024root___trigger_orInto__act_vec_vec(::VlUnpacked<::QData/*63:0*/, 1> &out, const ::VlUnpacked<::QData/*63:0*/, 1> &in);

bool Vomnibus_rv64_cpu___024root___eval_act(Vomnibus_rv64_cpu___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_rv64_cpu___024root___eval_act\n"); );
    Vomnibus_rv64_cpu__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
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
        Vomnibus_rv64_cpu___024root___dump_triggers__act(vlSelfRef.__VactTriggered, "act"s);
    }
#endif
    Vomnibus_rv64_cpu___024root___trigger_orInto__act_vec_vec(vlSelfRef.__VnbaTriggered, vlSelfRef.__VactTriggered);
    return (0U);
}

bool Vomnibus_rv64_cpu___024root___eval_inact(Vomnibus_rv64_cpu___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_rv64_cpu___024root___eval_inact\n"); );
    Vomnibus_rv64_cpu__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    return (0U);
}

bool Vomnibus_rv64_cpu___024root___trigger_anySet__act(const ::VlUnpacked<::QData/*63:0*/, 1> &in);
void Vomnibus_rv64_cpu___024root___nba_sequent__TOP__0(Vomnibus_rv64_cpu___024root* vlSelf);
void Vomnibus_rv64_cpu___024root___trigger_clear__act(::VlUnpacked<::QData/*63:0*/, 1> &out);

bool Vomnibus_rv64_cpu___024root___eval_nba(Vomnibus_rv64_cpu___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_rv64_cpu___024root___eval_nba\n"); );
    Vomnibus_rv64_cpu__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    ::CData/*0:0*/ __VnbaExecute;
    // Body
    __VnbaExecute = Vomnibus_rv64_cpu___024root___trigger_anySet__act(vlSelfRef.__VnbaTriggered);
    if (__VnbaExecute) {
        {
            // Inlined CFunc: _eval_body__nba
            if ((((3ULL & vlSelfRef.__VnbaTriggered[0U])) != 0ULL)) {
                Vomnibus_rv64_cpu___024root___nba_sequent__TOP__0(vlSelf);
            }
        }
        Vomnibus_rv64_cpu___024root___trigger_clear__act(vlSelfRef.__VnbaTriggered);
    }
    return (__VnbaExecute);
}

bool Vomnibus_rv64_cpu___024root___eval_obs(Vomnibus_rv64_cpu___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_rv64_cpu___024root___eval_obs\n"); );
    Vomnibus_rv64_cpu__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    return (0U);
}

bool Vomnibus_rv64_cpu___024root___eval_react(Vomnibus_rv64_cpu___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_rv64_cpu___024root___eval_react\n"); );
    Vomnibus_rv64_cpu__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    return (0U);
}

void Vomnibus_rv64_cpu___024root___eval_postponed(Vomnibus_rv64_cpu___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_rv64_cpu___024root___eval_postponed\n"); );
    Vomnibus_rv64_cpu__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

bool Vomnibus_rv64_cpu___024root___trigger_anySet__ico(const ::VlUnpacked<::QData/*63:0*/, 2> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_rv64_cpu___024root___trigger_anySet__ico\n"); );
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

bool Vomnibus_rv64_cpu___024root___trigger_anySet__act(const ::VlUnpacked<::QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_rv64_cpu___024root___trigger_anySet__act\n"); );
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

void Vomnibus_rv64_cpu___024root___nba_sequent__TOP__0(Vomnibus_rv64_cpu___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_rv64_cpu___024root___nba_sequent__TOP__0\n"); );
    Vomnibus_rv64_cpu__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    ::CData/*0:0*/ __Vdfg_Regularize_176;
    __Vdfg_Regularize_176 = 0;
    ::CData/*0:0*/ __Vdfg_Regularize_177;
    __Vdfg_Regularize_177 = 0;
    ::VlWide<3>/*64:0*/ __Vdfg_Regularize_179;
    VL_ZERO_W(65, __Vdfg_Regularize_179);
    ::VlWide<3>/*64:0*/ __Vdfg_Regularize_180;
    VL_ZERO_W(65, __Vdfg_Regularize_180);
    ::QData/*63:0*/ __Vdly_Val__omnibus_rv64_cpu__DOT__gpr_20;
    __Vdly_Val__omnibus_rv64_cpu__DOT__gpr_20 = 0;
    ::CData/*4:0*/ __Vdly_Dim0__omnibus_rv64_cpu__DOT__gpr_21;
    __Vdly_Dim0__omnibus_rv64_cpu__DOT__gpr_21 = 0;
    ::CData/*0:0*/ __Vdly_Set__omnibus_rv64_cpu__DOT__gpr_22;
    __Vdly_Set__omnibus_rv64_cpu__DOT__gpr_22 = 0;
    ::CData/*0:0*/ __Vdly_Set__omnibus_rv64_cpu__DOT__gpr_23;
    __Vdly_Set__omnibus_rv64_cpu__DOT__gpr_23 = 0;
    ::VlWide<3>/*95:0*/ __Vtemp_2;
    ::VlWide<3>/*95:0*/ __Vtemp_4;
    // Body
    __Vdly_Set__omnibus_rv64_cpu__DOT__gpr_22 = 0U;
    __Vdly_Set__omnibus_rv64_cpu__DOT__gpr_23 = 0U;
    vlSelfRef.__VprimaryPorts.wb_we = ((::IData)(vlSelfRef.__VprimaryPorts.rst_n) 
                                       && (::IData)(vlSelfRef.omnibus_rv64_cpu__DOT__mem_reg_we));
    if (vlSelfRef.__VprimaryPorts.rst_n) {
        vlSelfRef.omnibus_rv64_cpu__DOT__pc_reg = (4ULL 
                                                   + vlSelfRef.omnibus_rv64_cpu__DOT__pc_reg);
        if (((::IData)(vlSelfRef.omnibus_rv64_cpu__DOT__mem_reg_we) 
             & (0U != (::IData)(vlSelfRef.omnibus_rv64_cpu__DOT__mem_rd)))) {
            __Vdly_Val__omnibus_rv64_cpu__DOT__gpr_20 
                = vlSelfRef.omnibus_rv64_cpu__DOT__mem_alu_res;
            __Vdly_Dim0__omnibus_rv64_cpu__DOT__gpr_21 
                = vlSelfRef.omnibus_rv64_cpu__DOT__mem_rd;
            __Vdly_Set__omnibus_rv64_cpu__DOT__gpr_22 = 1U;
        }
        vlSelfRef.omnibus_rv64_cpu__DOT__ex_csr_addr 
            = (vlSelfRef.omnibus_rv64_cpu__DOT__if_id_inst 
               >> 0x00000014U);
        vlSelfRef.omnibus_rv64_cpu__DOT__ex_rs1 = (0x0000001fU 
                                                   & (vlSelfRef.omnibus_rv64_cpu__DOT__if_id_inst 
                                                      >> 0x0000000fU));
        vlSelfRef.omnibus_rv64_cpu__DOT__ex_rs2 = (0x0000001fU 
                                                   & (vlSelfRef.omnibus_rv64_cpu__DOT__if_id_inst 
                                                      >> 0x00000014U));
        if (((::IData)(vlSelfRef.omnibus_rv64_cpu__DOT__ex_csr_we) 
             & (0x07c0U == (::IData)(vlSelfRef.omnibus_rv64_cpu__DOT____Vcellinp__u_core__csr_addr)))) {
            vlSelfRef.omnibus_rv64_cpu__DOT__u_core__DOT__u_isa_ext__DOT__mem_mode_reg 
                = (::QData)((::IData)((1U & (::IData)(vlSelfRef.omnibus_rv64_cpu__DOT__fwd_a))));
        }
        vlSelfRef.omnibus_rv64_cpu__DOT__ex_op_a_raw 
            = ((0U == (0x0000001fU & (vlSelfRef.omnibus_rv64_cpu__DOT__if_id_inst 
                                      >> 0x0000000fU)))
                ? 0ULL : vlSelfRef.omnibus_rv64_cpu__DOT__gpr
               [(0x0000001fU & (vlSelfRef.omnibus_rv64_cpu__DOT__if_id_inst 
                                >> 0x0000000fU))]);
        vlSelfRef.omnibus_rv64_cpu__DOT__ex_op_b_raw 
            = ((0U == (0x0000001fU & (vlSelfRef.omnibus_rv64_cpu__DOT__if_id_inst 
                                      >> 0x00000014U)))
                ? 0ULL : vlSelfRef.omnibus_rv64_cpu__DOT__gpr
               [(0x0000001fU & (vlSelfRef.omnibus_rv64_cpu__DOT__if_id_inst 
                                >> 0x00000014U))]);
    } else {
        vlSelfRef.omnibus_rv64_cpu__DOT__pc_reg = 0ULL;
        __Vdly_Set__omnibus_rv64_cpu__DOT__gpr_23 = 1U;
        vlSelfRef.omnibus_rv64_cpu__DOT__u_core__DOT__u_isa_ext__DOT__mem_mode_reg = 0ULL;
    }
    if (__Vdly_Set__omnibus_rv64_cpu__DOT__gpr_22) {
        vlSelfRef.omnibus_rv64_cpu__DOT__gpr[__Vdly_Dim0__omnibus_rv64_cpu__DOT__gpr_21] 
            = __Vdly_Val__omnibus_rv64_cpu__DOT__gpr_20;
    }
    if (__Vdly_Set__omnibus_rv64_cpu__DOT__gpr_23) {
        vlSelfRef.omnibus_rv64_cpu__DOT__gpr[0U] = 0ULL;
        vlSelfRef.omnibus_rv64_cpu__DOT__gpr[1U] = 0ULL;
        vlSelfRef.omnibus_rv64_cpu__DOT__gpr[2U] = 0ULL;
        vlSelfRef.omnibus_rv64_cpu__DOT__gpr[3U] = 0ULL;
        vlSelfRef.omnibus_rv64_cpu__DOT__gpr[4U] = 0ULL;
        vlSelfRef.omnibus_rv64_cpu__DOT__gpr[5U] = 0ULL;
        vlSelfRef.omnibus_rv64_cpu__DOT__gpr[6U] = 0ULL;
        vlSelfRef.omnibus_rv64_cpu__DOT__gpr[7U] = 0ULL;
        vlSelfRef.omnibus_rv64_cpu__DOT__gpr[8U] = 0ULL;
        vlSelfRef.omnibus_rv64_cpu__DOT__gpr[9U] = 0ULL;
        vlSelfRef.omnibus_rv64_cpu__DOT__gpr[10U] = 0ULL;
        vlSelfRef.omnibus_rv64_cpu__DOT__gpr[11U] = 0ULL;
        vlSelfRef.omnibus_rv64_cpu__DOT__gpr[12U] = 0ULL;
        vlSelfRef.omnibus_rv64_cpu__DOT__gpr[13U] = 0ULL;
        vlSelfRef.omnibus_rv64_cpu__DOT__gpr[14U] = 0ULL;
        vlSelfRef.omnibus_rv64_cpu__DOT__gpr[15U] = 0ULL;
        vlSelfRef.omnibus_rv64_cpu__DOT__gpr[16U] = 0ULL;
        vlSelfRef.omnibus_rv64_cpu__DOT__gpr[17U] = 0ULL;
        vlSelfRef.omnibus_rv64_cpu__DOT__gpr[18U] = 0ULL;
        vlSelfRef.omnibus_rv64_cpu__DOT__gpr[19U] = 0ULL;
        vlSelfRef.omnibus_rv64_cpu__DOT__gpr[20U] = 0ULL;
        vlSelfRef.omnibus_rv64_cpu__DOT__gpr[21U] = 0ULL;
        vlSelfRef.omnibus_rv64_cpu__DOT__gpr[22U] = 0ULL;
        vlSelfRef.omnibus_rv64_cpu__DOT__gpr[23U] = 0ULL;
        vlSelfRef.omnibus_rv64_cpu__DOT__gpr[24U] = 0ULL;
        vlSelfRef.omnibus_rv64_cpu__DOT__gpr[25U] = 0ULL;
        vlSelfRef.omnibus_rv64_cpu__DOT__gpr[26U] = 0ULL;
        vlSelfRef.omnibus_rv64_cpu__DOT__gpr[27U] = 0ULL;
        vlSelfRef.omnibus_rv64_cpu__DOT__gpr[28U] = 0ULL;
        vlSelfRef.omnibus_rv64_cpu__DOT__gpr[29U] = 0ULL;
        vlSelfRef.omnibus_rv64_cpu__DOT__gpr[30U] = 0ULL;
        vlSelfRef.omnibus_rv64_cpu__DOT__gpr[31U] = 0ULL;
        vlSelfRef.omnibus_rv64_cpu__DOT__gpr[1U] = 0x0000000000000019ULL;
        vlSelfRef.omnibus_rv64_cpu__DOT__gpr[2U] = 0x0000000000000011ULL;
    }
    vlSelfRef.__VprimaryPorts.imem_addr = vlSelfRef.omnibus_rv64_cpu__DOT__pc_reg;
    vlSelfRef.__VprimaryPorts.tso_memory_en = (1U & (::IData)(vlSelfRef.omnibus_rv64_cpu__DOT__u_core__DOT__u_isa_ext__DOT__mem_mode_reg));
    vlSelfRef.omnibus_rv64_cpu__DOT__mem_reg_we = ((::IData)(vlSelfRef.__VprimaryPorts.rst_n) 
                                                   && (::IData)(vlSelfRef.omnibus_rv64_cpu__DOT__ex_reg_we));
    if (vlSelfRef.__VprimaryPorts.rst_n) {
        vlSelfRef.__VprimaryPorts.wb_rd_data = vlSelfRef.omnibus_rv64_cpu__DOT__mem_alu_res;
        if (((::IData)(vlSelfRef.omnibus_rv64_cpu__DOT__ex_csr_we) 
             & (0x07c1U == (::IData)(vlSelfRef.omnibus_rv64_cpu__DOT____Vcellinp__u_core__csr_addr)))) {
            vlSelfRef.omnibus_rv64_cpu__DOT__u_core__DOT__u_isa_ext__DOT__shadow_flags_reg 
                = vlSelfRef.omnibus_rv64_cpu__DOT__fwd_a;
        } else if (vlSelfRef.omnibus_rv64_cpu__DOT__ex_flag_en) {
            vlSelfRef.omnibus_rv64_cpu__DOT__u_core__DOT__u_isa_ext__DOT__shadow_flags_reg 
                = ((0xfffffffffffffff0ULL & vlSelfRef.omnibus_rv64_cpu__DOT__u_core__DOT__u_isa_ext__DOT__shadow_flags_reg) 
                   | (::IData)((::IData)((((((::IData)(vlSelfRef.omnibus_rv64_cpu__DOT__ex_sub_mode)
                                              ? (((1U 
                                                   & (::IData)(
                                                               (vlSelfRef.omnibus_rv64_cpu__DOT__fwd_a 
                                                                >> 0x0000003fU))) 
                                                  != 
                                                  (1U 
                                                   & (::IData)(
                                                               (vlSelfRef.omnibus_rv64_cpu__DOT__fwd_b 
                                                                >> 0x0000003fU)))) 
                                                 & ((1U 
                                                     & (::IData)(
                                                                 (vlSelfRef.omnibus_rv64_cpu__DOT__fwd_a 
                                                                  >> 0x0000003fU))) 
                                                    != 
                                                    (vlSelfRef.__Vdfg_Regularize_178[1U] 
                                                     >> 0x0000001fU)))
                                              : (((1U 
                                                   & (::IData)(
                                                               (vlSelfRef.omnibus_rv64_cpu__DOT__fwd_a 
                                                                >> 0x0000003fU))) 
                                                  == 
                                                  (1U 
                                                   & (::IData)(
                                                               (vlSelfRef.omnibus_rv64_cpu__DOT__fwd_b 
                                                                >> 0x0000003fU)))) 
                                                 & ((1U 
                                                     & (::IData)(
                                                                 (vlSelfRef.omnibus_rv64_cpu__DOT__fwd_a 
                                                                  >> 0x0000003fU))) 
                                                    != 
                                                    (vlSelfRef.__Vdfg_Regularize_181[1U] 
                                                     >> 0x0000001fU)))) 
                                            << 3U) 
                                           | (4U & 
                                              (vlSelfRef.__Vdfg_Regularize_173[2U] 
                                               << 2U))) 
                                          | (((0ULL 
                                               == (
                                                   ((::QData)((::IData)(vlSelfRef.__Vdfg_Regularize_173[1U])) 
                                                    << 0x00000020U) 
                                                   | (::QData)((::IData)(vlSelfRef.__Vdfg_Regularize_173[0U])))) 
                                              << 1U) 
                                             | (vlSelfRef.__Vdfg_Regularize_173[1U] 
                                                >> 0x0000001fU))))));
        }
    } else {
        vlSelfRef.omnibus_rv64_cpu__DOT__u_core__DOT__u_isa_ext__DOT__shadow_flags_reg = 0ULL;
    }
    vlSelfRef.omnibus_rv64_cpu__DOT__ex_csr_we = ((::IData)(vlSelfRef.__VprimaryPorts.rst_n) 
                                                  && (::IData)(vlSelfRef.omnibus_rv64_cpu__DOT__u_dec__DOT__csr_we));
    vlSelfRef.omnibus_rv64_cpu__DOT__ex_flag_en = ((::IData)(vlSelfRef.__VprimaryPorts.rst_n) 
                                                   && ((0x33U 
                                                        != 
                                                        (0x0000007fU 
                                                         & vlSelfRef.omnibus_rv64_cpu__DOT__if_id_inst)) 
                                                       & (::IData)(vlSelfRef.__Vdfg_Regularize_175)));
    vlSelfRef.__VprimaryPorts.wb_rd_addr = ((::IData)(vlSelfRef.__VprimaryPorts.rst_n)
                                             ? (::IData)(vlSelfRef.omnibus_rv64_cpu__DOT__mem_rd)
                                             : 0U);
    __Vdfg_Regularize_177 = ((::IData)(vlSelfRef.__VprimaryPorts.wb_we) 
                             & (0U != (::IData)(vlSelfRef.__VprimaryPorts.wb_rd_addr)));
    vlSelfRef.omnibus_rv64_cpu__DOT__ex_reg_we = ((::IData)(vlSelfRef.__VprimaryPorts.rst_n) 
                                                  && ((0U 
                                                       != 
                                                       (0x0000001fU 
                                                        & (vlSelfRef.omnibus_rv64_cpu__DOT__if_id_inst 
                                                           >> 7U))) 
                                                      & (~ (::IData)(vlSelfRef.omnibus_rv64_cpu__DOT__u_dec__DOT__csr_we))));
    if (vlSelfRef.__VprimaryPorts.rst_n) {
        vlSelfRef.omnibus_rv64_cpu__DOT__mem_alu_res 
            = (((::QData)((::IData)(vlSelfRef.__Vdfg_Regularize_173[1U])) 
                << 0x00000020U) | (::QData)((::IData)(vlSelfRef.__Vdfg_Regularize_173[0U])));
        vlSelfRef.omnibus_rv64_cpu__DOT__ex_sub_mode 
            = ((0x33U == (0x0000007fU & vlSelfRef.omnibus_rv64_cpu__DOT__if_id_inst))
                ? (::IData)((0x40000000U == (0xfe007000U 
                                             & vlSelfRef.omnibus_rv64_cpu__DOT__if_id_inst)))
                : ((vlSelfRef.omnibus_rv64_cpu__DOT__if_id_inst 
                    >> 0x0000000cU) & (::IData)(vlSelfRef.__Vdfg_Regularize_175)));
        vlSelfRef.omnibus_rv64_cpu__DOT__mem_rd = vlSelfRef.omnibus_rv64_cpu__DOT__ex_rd;
        vlSelfRef.omnibus_rv64_cpu__DOT__ex_rd = (0x0000001fU 
                                                  & (vlSelfRef.omnibus_rv64_cpu__DOT__if_id_inst 
                                                     >> 7U));
        vlSelfRef.omnibus_rv64_cpu__DOT__if_id_inst 
            = vlSelfRef.__VprimaryPorts.imem_rdata;
    } else {
        vlSelfRef.omnibus_rv64_cpu__DOT__mem_rd = 0U;
        vlSelfRef.omnibus_rv64_cpu__DOT__ex_rd = 0U;
        vlSelfRef.omnibus_rv64_cpu__DOT__if_id_inst = 0x00000013U;
    }
    vlSelfRef.omnibus_rv64_cpu__DOT____Vcellinp__u_core__csr_addr 
        = ((::IData)(vlSelfRef.omnibus_rv64_cpu__DOT__ex_csr_we)
            ? (::IData)(vlSelfRef.omnibus_rv64_cpu__DOT__ex_csr_addr)
            : 0x07c1U);
    __Vdfg_Regularize_176 = ((::IData)(vlSelfRef.omnibus_rv64_cpu__DOT__mem_reg_we) 
                             & (0U != (::IData)(vlSelfRef.omnibus_rv64_cpu__DOT__mem_rd)));
    vlSelfRef.__VprimaryPorts.shadow_flags_out = ((0x07c0U 
                                                   == (::IData)(vlSelfRef.omnibus_rv64_cpu__DOT____Vcellinp__u_core__csr_addr))
                                                   ? vlSelfRef.omnibus_rv64_cpu__DOT__u_core__DOT__u_isa_ext__DOT__mem_mode_reg
                                                   : 
                                                  (vlSelfRef.omnibus_rv64_cpu__DOT__u_core__DOT__u_isa_ext__DOT__shadow_flags_reg 
                                                   & (- (::QData)((::IData)(
                                                                            (0x07c1U 
                                                                             == (::IData)(vlSelfRef.omnibus_rv64_cpu__DOT____Vcellinp__u_core__csr_addr)))))));
    vlSelfRef.omnibus_rv64_cpu__DOT__fwd_a = ((((::IData)(vlSelfRef.omnibus_rv64_cpu__DOT__ex_rs1) 
                                                == (::IData)(vlSelfRef.omnibus_rv64_cpu__DOT__mem_rd)) 
                                               & (::IData)(__Vdfg_Regularize_176))
                                               ? vlSelfRef.omnibus_rv64_cpu__DOT__mem_alu_res
                                               : ((
                                                   ((::IData)(vlSelfRef.omnibus_rv64_cpu__DOT__ex_rs1) 
                                                    == (::IData)(vlSelfRef.__VprimaryPorts.wb_rd_addr)) 
                                                   & (::IData)(__Vdfg_Regularize_177))
                                                   ? vlSelfRef.__VprimaryPorts.wb_rd_data
                                                   : vlSelfRef.omnibus_rv64_cpu__DOT__ex_op_a_raw));
    vlSelfRef.omnibus_rv64_cpu__DOT__fwd_b = ((((::IData)(vlSelfRef.omnibus_rv64_cpu__DOT__mem_rd) 
                                                == (::IData)(vlSelfRef.omnibus_rv64_cpu__DOT__ex_rs2)) 
                                               & (::IData)(__Vdfg_Regularize_176))
                                               ? vlSelfRef.omnibus_rv64_cpu__DOT__mem_alu_res
                                               : ((
                                                   ((::IData)(vlSelfRef.__VprimaryPorts.wb_rd_addr) 
                                                    == (::IData)(vlSelfRef.omnibus_rv64_cpu__DOT__ex_rs2)) 
                                                   & (::IData)(__Vdfg_Regularize_177))
                                                   ? vlSelfRef.__VprimaryPorts.wb_rd_data
                                                   : vlSelfRef.omnibus_rv64_cpu__DOT__ex_op_b_raw));
    __Vdfg_Regularize_180[0U] = (::IData)(vlSelfRef.omnibus_rv64_cpu__DOT__fwd_a);
    __Vdfg_Regularize_180[1U] = (::IData)((vlSelfRef.omnibus_rv64_cpu__DOT__fwd_a 
                                           >> 0x00000020U));
    __Vdfg_Regularize_180[2U] = 0U;
    __Vdfg_Regularize_179[0U] = (::IData)(vlSelfRef.omnibus_rv64_cpu__DOT__fwd_b);
    __Vdfg_Regularize_179[1U] = (::IData)((vlSelfRef.omnibus_rv64_cpu__DOT__fwd_b 
                                           >> 0x00000020U));
    __Vdfg_Regularize_179[2U] = 0U;
    VL_SUB_W(3, __Vtemp_2, __Vdfg_Regularize_180, __Vdfg_Regularize_179);
    vlSelfRef.__Vdfg_Regularize_178[0U] = __Vtemp_2[0U];
    vlSelfRef.__Vdfg_Regularize_178[1U] = __Vtemp_2[1U];
    vlSelfRef.__Vdfg_Regularize_178[2U] = (1U & __Vtemp_2[2U]);
    VL_ADD_W(3, __Vtemp_4, __Vdfg_Regularize_179, __Vdfg_Regularize_180);
    vlSelfRef.__Vdfg_Regularize_181[0U] = __Vtemp_4[0U];
    vlSelfRef.__Vdfg_Regularize_181[1U] = __Vtemp_4[1U];
    vlSelfRef.__Vdfg_Regularize_181[2U] = (1U & __Vtemp_4[2U]);
    if (vlSelfRef.omnibus_rv64_cpu__DOT__ex_sub_mode) {
        vlSelfRef.__Vdfg_Regularize_173[0U] = vlSelfRef.__Vdfg_Regularize_178[0U];
        vlSelfRef.__Vdfg_Regularize_173[1U] = vlSelfRef.__Vdfg_Regularize_178[1U];
        vlSelfRef.__Vdfg_Regularize_173[2U] = vlSelfRef.__Vdfg_Regularize_178[2U];
    } else {
        vlSelfRef.__Vdfg_Regularize_173[0U] = vlSelfRef.__Vdfg_Regularize_181[0U];
        vlSelfRef.__Vdfg_Regularize_173[1U] = vlSelfRef.__Vdfg_Regularize_181[1U];
        vlSelfRef.__Vdfg_Regularize_173[2U] = vlSelfRef.__Vdfg_Regularize_181[2U];
    }
    vlSelfRef.omnibus_rv64_cpu__DOT__u_dec__DOT__csr_we 
        = ((0x33U != (0x0000007fU & vlSelfRef.omnibus_rv64_cpu__DOT__if_id_inst)) 
           & ((0x73U == (0x0000007fU & vlSelfRef.omnibus_rv64_cpu__DOT__if_id_inst)) 
              & ((1U == (7U & (vlSelfRef.omnibus_rv64_cpu__DOT__if_id_inst 
                               >> 0x0000000cU))) | 
                 ((2U == (7U & (vlSelfRef.omnibus_rv64_cpu__DOT__if_id_inst 
                                >> 0x0000000cU))) | 
                  (3U == (7U & (vlSelfRef.omnibus_rv64_cpu__DOT__if_id_inst 
                                >> 0x0000000cU)))))));
    vlSelfRef.__Vdfg_Regularize_175 = ((0x73U != (0x0000007fU 
                                                  & vlSelfRef.omnibus_rv64_cpu__DOT__if_id_inst)) 
                                       & (0x0bU == 
                                          (0x0000007fU 
                                           & vlSelfRef.omnibus_rv64_cpu__DOT__if_id_inst)));
}

void Vomnibus_rv64_cpu___024root___trigger_orInto__act_vec_vec(::VlUnpacked<::QData/*63:0*/, 1> &out, const ::VlUnpacked<::QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_rv64_cpu___024root___trigger_orInto__act_vec_vec\n"); );
    // Locals
    ::IData/*31:0*/ n;
    // Body
    n = 0U;
    do {
        out[n] = (out[n] | in[n]);
        n = ((::IData)(1U) + n);
    } while ((0U >= n));
}

void Vomnibus_rv64_cpu___024root___trigger_clear__act(::VlUnpacked<::QData/*63:0*/, 1> &out) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_rv64_cpu___024root___trigger_clear__act\n"); );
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
void Vomnibus_rv64_cpu___024root___eval_debug_assertions(Vomnibus_rv64_cpu___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_rv64_cpu___024root___eval_debug_assertions\n"); );
    Vomnibus_rv64_cpu__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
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
}
#endif  // VL_DEBUG
