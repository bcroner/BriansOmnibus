// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vomnibus_rv64_cpu.h for the primary calling header

#include "Vomnibus_rv64_cpu__pch.h"

VL_ATTR_COLD void Vomnibus_rv64_cpu___024root___eval_static(Vomnibus_rv64_cpu___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_rv64_cpu___024root___eval_static\n"); );
    Vomnibus_rv64_cpu__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.__Vtrigprevexpr___TOP__clk__0 = vlSelfRef.__VprimaryPorts.clk;
    vlSelfRef.__Vtrigprevexpr___TOP__rst_n__0 = vlSelfRef.__VprimaryPorts.rst_n;
    vlSelfRef.__Vtrigprevexpr___TOP__active_guest_isa__0 
        = vlSelfRef.__VprimaryPorts.active_guest_isa;
    vlSelfRef.__Vtrigprevexpr___TOP__imem_rdata__0 
        = vlSelfRef.__VprimaryPorts.imem_rdata;
    vlSelfRef.__Vtrigprevexpr___TOP__clk__1 = vlSelfRef.__VprimaryPorts.clk;
    vlSelfRef.__Vtrigprevexpr___TOP__rst_n__1 = vlSelfRef.__VprimaryPorts.rst_n;
}

VL_ATTR_COLD void Vomnibus_rv64_cpu___024root___eval_initial(Vomnibus_rv64_cpu___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_rv64_cpu___024root___eval_initial\n"); );
    Vomnibus_rv64_cpu__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vomnibus_rv64_cpu___024root___dump_triggers__stl(const ::VlUnpacked<::QData/*63:0*/, 1> &triggers, const ::std::string &tag);
#endif  // VL_DEBUG
VL_ATTR_COLD bool Vomnibus_rv64_cpu___024root___trigger_anySet__stl(const ::VlUnpacked<::QData/*63:0*/, 1> &in);
VL_ATTR_COLD void Vomnibus_rv64_cpu___024root___stl_comb__TOP__0(Vomnibus_rv64_cpu___024root* vlSelf);

VL_ATTR_COLD bool Vomnibus_rv64_cpu___024root___eval_stl(Vomnibus_rv64_cpu___024root* vlSelf, ::CData/*0:0*/ firstIteration) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_rv64_cpu___024root___eval_stl\n"); );
    Vomnibus_rv64_cpu__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    ::CData/*0:0*/ __VstlExecute;
    // Body
    vlSelfRef.__VstlTriggered[0U] = ((0xfffffffffffffffeULL 
                                      & vlSelfRef.__VstlTriggered[0U]) 
                                     | (::IData)((::IData)(firstIteration)));
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vomnibus_rv64_cpu___024root___dump_triggers__stl(vlSelfRef.__VstlTriggered, "stl"s);
    }
#endif
    __VstlExecute = Vomnibus_rv64_cpu___024root___trigger_anySet__stl(vlSelfRef.__VstlTriggered);
    if (__VstlExecute) {
        {
            // Inlined CFunc: _eval_body__stl
            if ((((1ULL & vlSelfRef.__VstlTriggered[0U])) != 0ULL)) {
                Vomnibus_rv64_cpu___024root___stl_comb__TOP__0(vlSelf);
            }
        }
    }
    return (__VstlExecute);
}

VL_ATTR_COLD void Vomnibus_rv64_cpu___024root___eval_dump_triggers__stl(Vomnibus_rv64_cpu___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_rv64_cpu___024root___eval_dump_triggers__stl\n"); );
    Vomnibus_rv64_cpu__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
#ifdef VL_DEBUG
    Vomnibus_rv64_cpu___024root___dump_triggers__stl(vlSelfRef.__VstlTriggered, "stl"s);
#endif
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vomnibus_rv64_cpu___024root___dump_triggers__ico(const ::VlUnpacked<::QData/*63:0*/, 2> &triggers, const ::std::string &tag);
#endif  // VL_DEBUG

VL_ATTR_COLD void Vomnibus_rv64_cpu___024root___eval_dump_triggers__ico(Vomnibus_rv64_cpu___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_rv64_cpu___024root___eval_dump_triggers__ico\n"); );
    Vomnibus_rv64_cpu__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
#ifdef VL_DEBUG
    Vomnibus_rv64_cpu___024root___dump_triggers__ico(vlSelfRef.__VicoTriggered, "ico"s);
#endif
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vomnibus_rv64_cpu___024root___dump_triggers__act(const ::VlUnpacked<::QData/*63:0*/, 1> &triggers, const ::std::string &tag);
#endif  // VL_DEBUG

VL_ATTR_COLD void Vomnibus_rv64_cpu___024root___eval_dump_triggers__act(Vomnibus_rv64_cpu___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_rv64_cpu___024root___eval_dump_triggers__act\n"); );
    Vomnibus_rv64_cpu__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
#ifdef VL_DEBUG
    Vomnibus_rv64_cpu___024root___dump_triggers__act(vlSelfRef.__VactTriggered, "act"s);
#endif
}

VL_ATTR_COLD void Vomnibus_rv64_cpu___024root___eval_dump_triggers__nba(Vomnibus_rv64_cpu___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_rv64_cpu___024root___eval_dump_triggers__nba\n"); );
    Vomnibus_rv64_cpu__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
#ifdef VL_DEBUG
    Vomnibus_rv64_cpu___024root___dump_triggers__act(vlSelfRef.__VnbaTriggered, "nba"s);
#endif
}

VL_ATTR_COLD void Vomnibus_rv64_cpu___024root___eval_dump_triggers__obs(Vomnibus_rv64_cpu___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_rv64_cpu___024root___eval_dump_triggers__obs\n"); );
    Vomnibus_rv64_cpu__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

VL_ATTR_COLD void Vomnibus_rv64_cpu___024root___eval_dump_triggers__react(Vomnibus_rv64_cpu___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_rv64_cpu___024root___eval_dump_triggers__react\n"); );
    Vomnibus_rv64_cpu__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

VL_ATTR_COLD void Vomnibus_rv64_cpu___024root___eval_final(Vomnibus_rv64_cpu___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_rv64_cpu___024root___eval_final\n"); );
    Vomnibus_rv64_cpu__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vomnibus_rv64_cpu___024root___dump_triggers__stl(const ::VlUnpacked<::QData/*63:0*/, 1> &triggers, const ::std::string &tag) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_rv64_cpu___024root___dump_triggers__stl\n"); );
    // Body
    if ((1U & (~ (::IData)(Vomnibus_rv64_cpu___024root___trigger_anySet__stl(triggers))))) {
        VL_DBG_MSGS("         No '" + tag + "' region triggers active\n");
    }
    if ((1U & (::IData)(triggers[0U]))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 0 is active: Internal 'stl' trigger - first iteration\n");
    }
}
#endif  // VL_DEBUG

VL_ATTR_COLD bool Vomnibus_rv64_cpu___024root___trigger_anySet__stl(const ::VlUnpacked<::QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_rv64_cpu___024root___trigger_anySet__stl\n"); );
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

VL_ATTR_COLD void Vomnibus_rv64_cpu___024root___stl_comb__TOP__0(Vomnibus_rv64_cpu___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_rv64_cpu___024root___stl_comb__TOP__0\n"); );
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
    ::VlWide<3>/*95:0*/ __Vtemp_2;
    ::VlWide<3>/*95:0*/ __Vtemp_4;
    // Body
    vlSelfRef.__VprimaryPorts.imem_addr = vlSelfRef.omnibus_rv64_cpu__DOT__pc_reg;
    vlSelfRef.omnibus_rv64_cpu__DOT__u_dec__DOT__csr_we 
        = ((0x33U != (0x0000007fU & vlSelfRef.omnibus_rv64_cpu__DOT__if_id_inst)) 
           & ((0x73U == (0x0000007fU & vlSelfRef.omnibus_rv64_cpu__DOT__if_id_inst)) 
              & ((1U == (7U & (vlSelfRef.omnibus_rv64_cpu__DOT__if_id_inst 
                               >> 0x0000000cU))) | 
                 ((2U == (7U & (vlSelfRef.omnibus_rv64_cpu__DOT__if_id_inst 
                                >> 0x0000000cU))) | 
                  (3U == (7U & (vlSelfRef.omnibus_rv64_cpu__DOT__if_id_inst 
                                >> 0x0000000cU)))))));
    vlSelfRef.__VprimaryPorts.tso_memory_en = (1U & (::IData)(vlSelfRef.omnibus_rv64_cpu__DOT__u_core__DOT__u_isa_ext__DOT__mem_mode_reg));
    vlSelfRef.__Vdfg_Regularize_175 = ((0x73U != (0x0000007fU 
                                                  & vlSelfRef.omnibus_rv64_cpu__DOT__if_id_inst)) 
                                       & (0x0bU == 
                                          (0x0000007fU 
                                           & vlSelfRef.omnibus_rv64_cpu__DOT__if_id_inst)));
    vlSelfRef.omnibus_rv64_cpu__DOT____Vcellinp__u_core__csr_addr 
        = ((::IData)(vlSelfRef.omnibus_rv64_cpu__DOT__ex_csr_we)
            ? (::IData)(vlSelfRef.omnibus_rv64_cpu__DOT__ex_csr_addr)
            : 0x07c1U);
    __Vdfg_Regularize_176 = ((::IData)(vlSelfRef.omnibus_rv64_cpu__DOT__mem_reg_we) 
                             & (0U != (::IData)(vlSelfRef.omnibus_rv64_cpu__DOT__mem_rd)));
    __Vdfg_Regularize_177 = ((::IData)(vlSelfRef.__VprimaryPorts.wb_we) 
                             & (0U != (::IData)(vlSelfRef.__VprimaryPorts.wb_rd_addr)));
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
}

bool Vomnibus_rv64_cpu___024root___trigger_anySet__ico(const ::VlUnpacked<::QData/*63:0*/, 2> &in);

#ifdef VL_DEBUG
VL_ATTR_COLD void Vomnibus_rv64_cpu___024root___dump_triggers__ico(const ::VlUnpacked<::QData/*63:0*/, 2> &triggers, const ::std::string &tag) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_rv64_cpu___024root___dump_triggers__ico\n"); );
    // Body
    if ((1U & (~ (::IData)(Vomnibus_rv64_cpu___024root___trigger_anySet__ico(triggers))))) {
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
        VL_DBG_MSGS("         '" + tag + "' region trigger index 3 is active: @( imem_rdata)\n");
    }
    if ((1U & (::IData)(triggers[1U]))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 64 is active: Internal 'ico' trigger - first iteration\n");
    }
}
#endif  // VL_DEBUG

bool Vomnibus_rv64_cpu___024root___trigger_anySet__act(const ::VlUnpacked<::QData/*63:0*/, 1> &in);

#ifdef VL_DEBUG
VL_ATTR_COLD void Vomnibus_rv64_cpu___024root___dump_triggers__act(const ::VlUnpacked<::QData/*63:0*/, 1> &triggers, const ::std::string &tag) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_rv64_cpu___024root___dump_triggers__act\n"); );
    // Body
    if ((1U & (~ (::IData)(Vomnibus_rv64_cpu___024root___trigger_anySet__act(triggers))))) {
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

VL_ATTR_COLD void Vomnibus_rv64_cpu___024root___ctor_var_reset(Vomnibus_rv64_cpu___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_rv64_cpu___024root___ctor_var_reset\n"); );
    Vomnibus_rv64_cpu__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    const uint64_t __VscopeHash = VL_MURMUR64_HASH(vlSelf->vlNamep);
    vlSelf->__VprimaryPorts.clk = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 16707436170211756652ull);
    vlSelf->__VprimaryPorts.rst_n = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 1638864771569018232ull);
    vlSelf->__VprimaryPorts.active_guest_isa = VL_SCOPED_RAND_RESET_I(2, __VscopeHash, 17497805502387132354ull);
    vlSelf->__VprimaryPorts.imem_rdata = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 8971493894096535516ull);
    vlSelf->__VprimaryPorts.imem_addr = VL_SCOPED_RAND_RESET_Q(64, __VscopeHash, 3458333758007846314ull);
    vlSelf->__VprimaryPorts.wb_rd_data = VL_SCOPED_RAND_RESET_Q(64, __VscopeHash, 987182046825476797ull);
    vlSelf->__VprimaryPorts.wb_rd_addr = VL_SCOPED_RAND_RESET_I(5, __VscopeHash, 9775491640259341223ull);
    vlSelf->__VprimaryPorts.wb_we = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 16175036910730537885ull);
    vlSelf->__VprimaryPorts.tso_memory_en = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 4407092915272229822ull);
    vlSelf->__VprimaryPorts.shadow_flags_out = VL_SCOPED_RAND_RESET_Q(64, __VscopeHash, 9410126219507494920ull);
    vlSelf->omnibus_rv64_cpu__DOT__pc_reg = VL_SCOPED_RAND_RESET_Q(64, __VscopeHash, 2205743197820037232ull);
    vlSelf->omnibus_rv64_cpu__DOT__if_id_inst = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 13265470047215369577ull);
    vlSelf->omnibus_rv64_cpu__DOT__gpr[0] = VL_SCOPED_RAND_RESET_Q(64, __VscopeHash, 1039316379765882976ull);
    VL_UNPACKED_FILL(vlSelf->omnibus_rv64_cpu__DOT__gpr.data(), sizeof(vlSelf->omnibus_rv64_cpu__DOT__gpr[0]), 32);
    vlSelf->omnibus_rv64_cpu__DOT__ex_rs1 = VL_SCOPED_RAND_RESET_I(5, __VscopeHash, 16659283806565453038ull);
    vlSelf->omnibus_rv64_cpu__DOT__ex_rs2 = VL_SCOPED_RAND_RESET_I(5, __VscopeHash, 8115362906304820900ull);
    vlSelf->omnibus_rv64_cpu__DOT__ex_rd = VL_SCOPED_RAND_RESET_I(5, __VscopeHash, 17381114465130438691ull);
    vlSelf->omnibus_rv64_cpu__DOT__ex_op_a_raw = VL_SCOPED_RAND_RESET_Q(64, __VscopeHash, 7065502743015785072ull);
    vlSelf->omnibus_rv64_cpu__DOT__ex_op_b_raw = VL_SCOPED_RAND_RESET_Q(64, __VscopeHash, 14918485936293220394ull);
    vlSelf->omnibus_rv64_cpu__DOT__ex_csr_addr = VL_SCOPED_RAND_RESET_I(12, __VscopeHash, 13674185021293194487ull);
    vlSelf->omnibus_rv64_cpu__DOT__ex_csr_we = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 13202612953944237779ull);
    vlSelf->omnibus_rv64_cpu__DOT__ex_sub_mode = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 3149143834514454875ull);
    vlSelf->omnibus_rv64_cpu__DOT__ex_flag_en = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 15803858668810069053ull);
    vlSelf->omnibus_rv64_cpu__DOT__ex_reg_we = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 4505296482247707634ull);
    vlSelf->omnibus_rv64_cpu__DOT__mem_rd = VL_SCOPED_RAND_RESET_I(5, __VscopeHash, 15930505769455071331ull);
    vlSelf->omnibus_rv64_cpu__DOT__mem_alu_res = VL_SCOPED_RAND_RESET_Q(64, __VscopeHash, 684472276718170748ull);
    vlSelf->omnibus_rv64_cpu__DOT__mem_reg_we = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 17760241529323206555ull);
    vlSelf->omnibus_rv64_cpu__DOT__fwd_a = VL_SCOPED_RAND_RESET_Q(64, __VscopeHash, 12500256144658643651ull);
    vlSelf->omnibus_rv64_cpu__DOT__fwd_b = VL_SCOPED_RAND_RESET_Q(64, __VscopeHash, 15431086775341093485ull);
    vlSelf->omnibus_rv64_cpu__DOT____Vcellinp__u_core__csr_addr = 0;
    vlSelf->omnibus_rv64_cpu__DOT__u_core__DOT__u_isa_ext__DOT__mem_mode_reg = VL_SCOPED_RAND_RESET_Q(64, __VscopeHash, 3420250806494967626ull);
    vlSelf->omnibus_rv64_cpu__DOT__u_core__DOT__u_isa_ext__DOT__shadow_flags_reg = VL_SCOPED_RAND_RESET_Q(64, __VscopeHash, 11976773696163150611ull);
    vlSelf->omnibus_rv64_cpu__DOT__u_dec__DOT__csr_we = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 3940869968573372067ull);
    VL_ZERO_W(65, vlSelf->__Vdfg_Regularize_173);
    vlSelf->__Vdfg_Regularize_175 = 0;
    VL_ZERO_W(65, vlSelf->__Vdfg_Regularize_178);
    VL_ZERO_W(65, vlSelf->__Vdfg_Regularize_181);
    vlSelf->__VstlTriggered[0] = 0;
    VL_UNPACKED_FILL(vlSelf->__VstlTriggered.data(), sizeof(vlSelf->__VstlTriggered[0]), 1);
    vlSelf->__VicoTriggered[0] = 0;
    VL_UNPACKED_FILL(vlSelf->__VicoTriggered.data(), sizeof(vlSelf->__VicoTriggered[0]), 2);
    vlSelf->__Vtrigprevexpr___TOP__clk__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__rst_n__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__active_guest_isa__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__imem_rdata__0 = 0;
    vlSelf->__VactTriggered[0] = 0;
    VL_UNPACKED_FILL(vlSelf->__VactTriggered.data(), sizeof(vlSelf->__VactTriggered[0]), 1);
    vlSelf->__Vtrigprevexpr___TOP__clk__1 = 0;
    vlSelf->__Vtrigprevexpr___TOP__rst_n__1 = 0;
    vlSelf->__VnbaTriggered[0] = 0;
    VL_UNPACKED_FILL(vlSelf->__VnbaTriggered.data(), sizeof(vlSelf->__VnbaTriggered[0]), 1);
}
