// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vomnibus_quad_cluster.h for the primary calling header

#include "Vomnibus_quad_cluster__pch.h"

VL_ATTR_COLD void Vomnibus_quad_cluster___024root___eval_static(Vomnibus_quad_cluster___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_quad_cluster___024root___eval_static\n"); );
    Vomnibus_quad_cluster__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.__Vtrigprevexpr___TOP__clk__0 = vlSelfRef.__VprimaryPorts.clk;
    vlSelfRef.__Vtrigprevexpr___TOP__rst_n__0 = vlSelfRef.__VprimaryPorts.rst_n;
    vlSelfRef.__Vtrigprevexpr___TOP__tlb_we__0 = vlSelfRef.__VprimaryPorts.tlb_we;
    vlSelfRef.__Vtrigprevexpr___TOP__tlb_slot__0 = vlSelfRef.__VprimaryPorts.tlb_slot;
    vlSelfRef.__Vtrigprevexpr___TOP__cfg_gva_vpn__0 
        = vlSelfRef.__VprimaryPorts.cfg_gva_vpn;
    vlSelfRef.__Vtrigprevexpr___TOP__cfg_hpa_ppn__0 
        = vlSelfRef.__VprimaryPorts.cfg_hpa_ppn;
    vlSelfRef.__Vtrigprevexpr___TOP__cfg_is_jit_code__0 
        = vlSelfRef.__VprimaryPorts.cfg_is_jit_code;
    vlSelfRef.__Vtrigprevexpr___TOP__cfg_valid__0 = vlSelfRef.__VprimaryPorts.cfg_valid;
    vlSelfRef.__Vtrigprevexpr___TOP__bus_master_id__0 
        = vlSelfRef.__VprimaryPorts.bus_master_id;
    vlSelfRef.__Vtrigprevexpr___TOP__dmem_req_valid__0 
        = vlSelfRef.__VprimaryPorts.dmem_req_valid;
    vlSelfRef.__Vtrigprevexpr___TOP__dmem_is_write__0 
        = vlSelfRef.__VprimaryPorts.dmem_is_write;
    vlSelfRef.__Vtrigprevexpr___TOP__dmem_guest_vaddr__0 
        = vlSelfRef.__VprimaryPorts.dmem_guest_vaddr;
    vlSelfRef.__Vtrigprevexpr___TOP__dmem_wdata__0 
        = vlSelfRef.__VprimaryPorts.dmem_wdata;
    vlSelfRef.__Vtrigprevexpr___TOP__clk__1 = vlSelfRef.__VprimaryPorts.clk;
    vlSelfRef.__Vtrigprevexpr___TOP__rst_n__1 = vlSelfRef.__VprimaryPorts.rst_n;
}

VL_ATTR_COLD void Vomnibus_quad_cluster___024root___eval_initial(Vomnibus_quad_cluster___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_quad_cluster___024root___eval_initial\n"); );
    Vomnibus_quad_cluster__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vomnibus_quad_cluster___024root___dump_triggers__stl(const ::VlUnpacked<::QData/*63:0*/, 1> &triggers, const ::std::string &tag);
#endif  // VL_DEBUG
VL_ATTR_COLD bool Vomnibus_quad_cluster___024root___trigger_anySet__stl(const ::VlUnpacked<::QData/*63:0*/, 1> &in);
VL_ATTR_COLD void Vomnibus_quad_cluster___024root___stl_comb__TOP__0(Vomnibus_quad_cluster___024root* vlSelf);

VL_ATTR_COLD bool Vomnibus_quad_cluster___024root___eval_stl(Vomnibus_quad_cluster___024root* vlSelf, ::CData/*0:0*/ firstIteration) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_quad_cluster___024root___eval_stl\n"); );
    Vomnibus_quad_cluster__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    ::CData/*0:0*/ __VstlExecute;
    // Body
    vlSelfRef.__VstlTriggered[0U] = ((0xfffffffffffffffeULL 
                                      & vlSelfRef.__VstlTriggered[0U]) 
                                     | (::IData)((::IData)(firstIteration)));
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vomnibus_quad_cluster___024root___dump_triggers__stl(vlSelfRef.__VstlTriggered, "stl"s);
    }
#endif
    __VstlExecute = Vomnibus_quad_cluster___024root___trigger_anySet__stl(vlSelfRef.__VstlTriggered);
    if (__VstlExecute) {
        {
            // Inlined CFunc: _eval_body__stl
            if ((((1ULL & vlSelfRef.__VstlTriggered[0U])) != 0ULL)) {
                Vomnibus_quad_cluster___024root___stl_comb__TOP__0(vlSelf);
            }
        }
    }
    return (__VstlExecute);
}

VL_ATTR_COLD void Vomnibus_quad_cluster___024root___eval_dump_triggers__stl(Vomnibus_quad_cluster___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_quad_cluster___024root___eval_dump_triggers__stl\n"); );
    Vomnibus_quad_cluster__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
#ifdef VL_DEBUG
    Vomnibus_quad_cluster___024root___dump_triggers__stl(vlSelfRef.__VstlTriggered, "stl"s);
#endif
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vomnibus_quad_cluster___024root___dump_triggers__ico(const ::VlUnpacked<::QData/*63:0*/, 2> &triggers, const ::std::string &tag);
#endif  // VL_DEBUG

VL_ATTR_COLD void Vomnibus_quad_cluster___024root___eval_dump_triggers__ico(Vomnibus_quad_cluster___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_quad_cluster___024root___eval_dump_triggers__ico\n"); );
    Vomnibus_quad_cluster__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
#ifdef VL_DEBUG
    Vomnibus_quad_cluster___024root___dump_triggers__ico(vlSelfRef.__VicoTriggered, "ico"s);
#endif
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vomnibus_quad_cluster___024root___dump_triggers__act(const ::VlUnpacked<::QData/*63:0*/, 1> &triggers, const ::std::string &tag);
#endif  // VL_DEBUG

VL_ATTR_COLD void Vomnibus_quad_cluster___024root___eval_dump_triggers__act(Vomnibus_quad_cluster___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_quad_cluster___024root___eval_dump_triggers__act\n"); );
    Vomnibus_quad_cluster__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
#ifdef VL_DEBUG
    Vomnibus_quad_cluster___024root___dump_triggers__act(vlSelfRef.__VactTriggered, "act"s);
#endif
}

VL_ATTR_COLD void Vomnibus_quad_cluster___024root___eval_dump_triggers__nba(Vomnibus_quad_cluster___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_quad_cluster___024root___eval_dump_triggers__nba\n"); );
    Vomnibus_quad_cluster__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
#ifdef VL_DEBUG
    Vomnibus_quad_cluster___024root___dump_triggers__act(vlSelfRef.__VnbaTriggered, "nba"s);
#endif
}

VL_ATTR_COLD void Vomnibus_quad_cluster___024root___eval_dump_triggers__obs(Vomnibus_quad_cluster___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_quad_cluster___024root___eval_dump_triggers__obs\n"); );
    Vomnibus_quad_cluster__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

VL_ATTR_COLD void Vomnibus_quad_cluster___024root___eval_dump_triggers__react(Vomnibus_quad_cluster___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_quad_cluster___024root___eval_dump_triggers__react\n"); );
    Vomnibus_quad_cluster__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

VL_ATTR_COLD void Vomnibus_quad_cluster___024root___eval_final(Vomnibus_quad_cluster___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_quad_cluster___024root___eval_final\n"); );
    Vomnibus_quad_cluster__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vomnibus_quad_cluster___024root___dump_triggers__stl(const ::VlUnpacked<::QData/*63:0*/, 1> &triggers, const ::std::string &tag) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_quad_cluster___024root___dump_triggers__stl\n"); );
    // Body
    if ((1U & (~ (::IData)(Vomnibus_quad_cluster___024root___trigger_anySet__stl(triggers))))) {
        VL_DBG_MSGS("         No '" + tag + "' region triggers active\n");
    }
    if ((1U & (::IData)(triggers[0U]))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 0 is active: Internal 'stl' trigger - first iteration\n");
    }
}
#endif  // VL_DEBUG

VL_ATTR_COLD bool Vomnibus_quad_cluster___024root___trigger_anySet__stl(const ::VlUnpacked<::QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_quad_cluster___024root___trigger_anySet__stl\n"); );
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

VL_ATTR_COLD void Vomnibus_quad_cluster___024root___stl_comb__TOP__0(Vomnibus_quad_cluster___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_quad_cluster___024root___stl_comb__TOP__0\n"); );
    Vomnibus_quad_cluster__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    ::CData/*0:0*/ __Vdfg_Regularize_744;
    __Vdfg_Regularize_744 = 0;
    ::CData/*0:0*/ __Vdfg_Regularize_745;
    __Vdfg_Regularize_745 = 0;
    ::CData/*0:0*/ __Vdfg_Regularize_747;
    __Vdfg_Regularize_747 = 0;
    ::CData/*0:0*/ __Vdfg_Regularize_748;
    __Vdfg_Regularize_748 = 0;
    ::CData/*0:0*/ __Vdfg_Regularize_750;
    __Vdfg_Regularize_750 = 0;
    ::CData/*0:0*/ __Vdfg_Regularize_751;
    __Vdfg_Regularize_751 = 0;
    ::CData/*0:0*/ __Vdfg_Regularize_753;
    __Vdfg_Regularize_753 = 0;
    ::CData/*0:0*/ __Vdfg_Regularize_754;
    __Vdfg_Regularize_754 = 0;
    // Body
    vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__u_dec__DOT__csr_we 
        = ((0x33U != (0x0000007fU & vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__if_id_inst)) 
           & ((0x73U == (0x0000007fU & vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__if_id_inst)) 
              & ((1U == (7U & (vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__if_id_inst 
                               >> 0x0000000cU))) | 
                 ((2U == (7U & (vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__if_id_inst 
                                >> 0x0000000cU))) | 
                  (3U == (7U & (vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__if_id_inst 
                                >> 0x0000000cU)))))));
    vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__u_dec__DOT__csr_we 
        = ((0x33U != (0x0000007fU & vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__if_id_inst)) 
           & ((0x73U == (0x0000007fU & vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__if_id_inst)) 
              & ((1U == (7U & (vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__if_id_inst 
                               >> 0x0000000cU))) | 
                 ((2U == (7U & (vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__if_id_inst 
                                >> 0x0000000cU))) | 
                  (3U == (7U & (vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__if_id_inst 
                                >> 0x0000000cU)))))));
    vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__u_dec__DOT__csr_we 
        = ((0x33U != (0x0000007fU & vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__if_id_inst)) 
           & ((0x73U == (0x0000007fU & vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__if_id_inst)) 
              & ((1U == (7U & (vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__if_id_inst 
                               >> 0x0000000cU))) | 
                 ((2U == (7U & (vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__if_id_inst 
                                >> 0x0000000cU))) | 
                  (3U == (7U & (vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__if_id_inst 
                                >> 0x0000000cU)))))));
    vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__u_dec__DOT__csr_we 
        = ((0x33U != (0x0000007fU & vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__if_id_inst)) 
           & ((0x73U == (0x0000007fU & vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__if_id_inst)) 
              & ((1U == (7U & (vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__if_id_inst 
                               >> 0x0000000cU))) | 
                 ((2U == (7U & (vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__if_id_inst 
                                >> 0x0000000cU))) | 
                  (3U == (7U & (vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__if_id_inst 
                                >> 0x0000000cU)))))));
    vlSelfRef.__VprimaryPorts.core_tso_en = ((((2U 
                                                & ((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__u_core__DOT__u_isa_ext__DOT__mem_mode_reg) 
                                                   << 1U)) 
                                               | (1U 
                                                  & (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__u_core__DOT__u_isa_ext__DOT__mem_mode_reg))) 
                                              << 2U) 
                                             | ((2U 
                                                 & ((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__u_core__DOT__u_isa_ext__DOT__mem_mode_reg) 
                                                    << 1U)) 
                                                | (1U 
                                                   & (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__u_core__DOT__u_isa_ext__DOT__mem_mode_reg))));
    vlSelfRef.__VprimaryPorts.core_wb_we = ((((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__wb_we) 
                                              << 3U) 
                                             | ((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__wb_we) 
                                                << 2U)) 
                                            | (((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__wb_we) 
                                                << 1U) 
                                               | (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__wb_we)));
    vlSelfRef.__VprimaryPorts.core_wb_addr[0U] = vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__wb_rd_addr;
    vlSelfRef.__VprimaryPorts.core_wb_addr[1U] = vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__wb_rd_addr;
    vlSelfRef.__VprimaryPorts.core_wb_addr[2U] = vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__wb_rd_addr;
    vlSelfRef.__VprimaryPorts.core_wb_addr[3U] = vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__wb_rd_addr;
    vlSelfRef.__VprimaryPorts.core_wb_data[0U] = vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__wb_rd_data;
    vlSelfRef.__VprimaryPorts.core_wb_data[1U] = vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__wb_rd_data;
    vlSelfRef.__VprimaryPorts.core_wb_data[2U] = vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__wb_rd_data;
    vlSelfRef.__VprimaryPorts.core_wb_data[3U] = vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__wb_rd_data;
    vlSelfRef.__VprimaryPorts.core_imem_addr[0U] = vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__pc_reg;
    vlSelfRef.__VprimaryPorts.core_imem_addr[1U] = vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__pc_reg;
    vlSelfRef.__VprimaryPorts.core_imem_addr[2U] = vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__pc_reg;
    vlSelfRef.__VprimaryPorts.core_imem_addr[3U] = vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__pc_reg;
    vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__slot_match 
        = ((- (::IData)((::IData)(vlSelfRef.__VprimaryPorts.dmem_req_valid))) 
           & ((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_valid) 
              & ((((((((vlSelfRef.__VprimaryPorts.dmem_guest_vaddr 
                        >> 0x0000000cU) == vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_gva_vpn[15U]) 
                      << 3U) | (((vlSelfRef.__VprimaryPorts.dmem_guest_vaddr 
                                  >> 0x0000000cU) == vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_gva_vpn[14U]) 
                                << 2U)) | ((((vlSelfRef.__VprimaryPorts.dmem_guest_vaddr 
                                              >> 0x0000000cU) 
                                             == vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_gva_vpn[13U]) 
                                            << 1U) 
                                           | ((vlSelfRef.__VprimaryPorts.dmem_guest_vaddr 
                                               >> 0x0000000cU) 
                                              == vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_gva_vpn[12U]))) 
                   << 0x0000000cU) | ((((((vlSelfRef.__VprimaryPorts.dmem_guest_vaddr 
                                           >> 0x0000000cU) 
                                          == vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_gva_vpn[11U]) 
                                         << 3U) | (
                                                   ((vlSelfRef.__VprimaryPorts.dmem_guest_vaddr 
                                                     >> 0x0000000cU) 
                                                    == vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_gva_vpn[10U]) 
                                                   << 2U)) 
                                       | ((((vlSelfRef.__VprimaryPorts.dmem_guest_vaddr 
                                             >> 0x0000000cU) 
                                            == vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_gva_vpn[9U]) 
                                           << 1U) | 
                                          ((vlSelfRef.__VprimaryPorts.dmem_guest_vaddr 
                                            >> 0x0000000cU) 
                                           == vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_gva_vpn[8U]))) 
                                      << 8U)) | (((
                                                   ((((vlSelfRef.__VprimaryPorts.dmem_guest_vaddr 
                                                       >> 0x0000000cU) 
                                                      == vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_gva_vpn[7U]) 
                                                     << 3U) 
                                                    | (((vlSelfRef.__VprimaryPorts.dmem_guest_vaddr 
                                                         >> 0x0000000cU) 
                                                        == vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_gva_vpn[6U]) 
                                                       << 2U)) 
                                                   | ((((vlSelfRef.__VprimaryPorts.dmem_guest_vaddr 
                                                         >> 0x0000000cU) 
                                                        == vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_gva_vpn[5U]) 
                                                       << 1U) 
                                                      | ((vlSelfRef.__VprimaryPorts.dmem_guest_vaddr 
                                                          >> 0x0000000cU) 
                                                         == vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_gva_vpn[4U]))) 
                                                  << 4U) 
                                                 | (((((vlSelfRef.__VprimaryPorts.dmem_guest_vaddr 
                                                        >> 0x0000000cU) 
                                                       == vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_gva_vpn[3U]) 
                                                      << 3U) 
                                                     | (((vlSelfRef.__VprimaryPorts.dmem_guest_vaddr 
                                                          >> 0x0000000cU) 
                                                         == vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_gva_vpn[2U]) 
                                                        << 2U)) 
                                                    | ((((vlSelfRef.__VprimaryPorts.dmem_guest_vaddr 
                                                          >> 0x0000000cU) 
                                                         == vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_gva_vpn[1U]) 
                                                        << 1U) 
                                                       | ((vlSelfRef.__VprimaryPorts.dmem_guest_vaddr 
                                                           >> 0x0000000cU) 
                                                          == vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_gva_vpn[0U])))))));
    __Vdfg_Regularize_744 = ((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__mem_reg_we) 
                             & (0U != (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__mem_rd)));
    __Vdfg_Regularize_745 = ((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__wb_we) 
                             & (0U != (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__wb_rd_addr)));
    __Vdfg_Regularize_747 = ((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__mem_reg_we) 
                             & (0U != (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__mem_rd)));
    __Vdfg_Regularize_748 = ((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__wb_we) 
                             & (0U != (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__wb_rd_addr)));
    __Vdfg_Regularize_750 = ((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__mem_reg_we) 
                             & (0U != (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__mem_rd)));
    __Vdfg_Regularize_751 = ((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__wb_we) 
                             & (0U != (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__wb_rd_addr)));
    __Vdfg_Regularize_753 = ((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__mem_reg_we) 
                             & (0U != (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__mem_rd)));
    __Vdfg_Regularize_754 = ((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__wb_we) 
                             & (0U != (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__wb_rd_addr)));
    vlSelfRef.__VprimaryPorts.snoop_invalidate_mask 
        = (0x0000000fU & ((~ ((::IData)(1U) << (::IData)(vlSelfRef.__VprimaryPorts.bus_master_id))) 
                          & (- (::IData)(((::IData)(vlSelfRef.__VprimaryPorts.dmem_is_write) 
                                          & ((::IData)(vlSelfRef.__VprimaryPorts.dmem_req_valid) 
                                             & (0U 
                                                != (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__slot_match))))))));
    vlSelfRef.__VprimaryPorts.cluster_smc_irq = 0U;
    vlSelfRef.__VprimaryPorts.cluster_smc_gpa = 0ULL;
    if ((::IData)((0U != (0x00ffU & (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__slot_match))))) {
        vlSelfRef.__VprimaryPorts.cluster_smc_irq = 
            ((1U & (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__slot_match))
              ? ((::IData)(vlSelfRef.__VprimaryPorts.dmem_is_write) 
                 & (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_is_jit_code))
              : ((2U & (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__slot_match))
                  ? ((::IData)(vlSelfRef.__VprimaryPorts.dmem_is_write) 
                     & ((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_is_jit_code) 
                        >> 1U)) : ((4U & (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__slot_match))
                                    ? ((::IData)(vlSelfRef.__VprimaryPorts.dmem_is_write) 
                                       & ((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_is_jit_code) 
                                          >> 2U)) : 
                                   ((8U & (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__slot_match))
                                     ? ((::IData)(vlSelfRef.__VprimaryPorts.dmem_is_write) 
                                        & ((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_is_jit_code) 
                                           >> 3U)) : 
                                    ((0x00000010U & (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__slot_match))
                                      ? ((::IData)(vlSelfRef.__VprimaryPorts.dmem_is_write) 
                                         & ((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_is_jit_code) 
                                            >> 4U))
                                      : ((0x00000020U 
                                          & (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__slot_match))
                                          ? ((::IData)(vlSelfRef.__VprimaryPorts.dmem_is_write) 
                                             & ((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_is_jit_code) 
                                                >> 5U))
                                          : ((0x00000040U 
                                              & (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__slot_match))
                                              ? ((::IData)(vlSelfRef.__VprimaryPorts.dmem_is_write) 
                                                 & ((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_is_jit_code) 
                                                    >> 6U))
                                              : ((::IData)(vlSelfRef.__VprimaryPorts.dmem_is_write) 
                                                 & ((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_is_jit_code) 
                                                    >> 7U)))))))));
    } else if ((::IData)((0U != (0xff00U & (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__slot_match))))) {
        vlSelfRef.__VprimaryPorts.cluster_smc_irq = 
            ((0x00000100U & (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__slot_match))
              ? ((::IData)(vlSelfRef.__VprimaryPorts.dmem_is_write) 
                 & ((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_is_jit_code) 
                    >> 8U)) : ((0x00000200U & (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__slot_match))
                                ? ((::IData)(vlSelfRef.__VprimaryPorts.dmem_is_write) 
                                   & ((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_is_jit_code) 
                                      >> 9U)) : ((0x00000400U 
                                                  & (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__slot_match))
                                                  ? 
                                                 ((::IData)(vlSelfRef.__VprimaryPorts.dmem_is_write) 
                                                  & ((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_is_jit_code) 
                                                     >> 0x0aU))
                                                  : 
                                                 ((0x00000800U 
                                                   & (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__slot_match))
                                                   ? 
                                                  ((::IData)(vlSelfRef.__VprimaryPorts.dmem_is_write) 
                                                   & ((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_is_jit_code) 
                                                      >> 0x0bU))
                                                   : 
                                                  ((0x00001000U 
                                                    & (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__slot_match))
                                                    ? 
                                                   ((::IData)(vlSelfRef.__VprimaryPorts.dmem_is_write) 
                                                    & ((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_is_jit_code) 
                                                       >> 0x0cU))
                                                    : 
                                                   ((0x00002000U 
                                                     & (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__slot_match))
                                                     ? 
                                                    ((::IData)(vlSelfRef.__VprimaryPorts.dmem_is_write) 
                                                     & ((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_is_jit_code) 
                                                        >> 0x0dU))
                                                     : 
                                                    ((0x00004000U 
                                                      & (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__slot_match))
                                                      ? 
                                                     ((::IData)(vlSelfRef.__VprimaryPorts.dmem_is_write) 
                                                      & ((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_is_jit_code) 
                                                         >> 0x0eU))
                                                      : 
                                                     ((::IData)(vlSelfRef.__VprimaryPorts.dmem_is_write) 
                                                      & ((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_is_jit_code) 
                                                         >> 0x0fU)))))))));
    }
    if (vlSelfRef.__VprimaryPorts.cluster_smc_irq) {
        vlSelfRef.__VprimaryPorts.cluster_smc_gpa = vlSelfRef.__VprimaryPorts.dmem_guest_vaddr;
    }
    vlSelfRef.__Vdfg_Regularize_765[0U] = (::IData)(
                                                    ((((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__mem_rd) 
                                                       == (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__ex_rs2)) 
                                                      & (::IData)(__Vdfg_Regularize_744))
                                                      ? vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__mem_alu_res
                                                      : 
                                                     ((((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__wb_rd_addr) 
                                                        == (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__ex_rs2)) 
                                                       & (::IData)(__Vdfg_Regularize_745))
                                                       ? vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__wb_rd_data
                                                       : vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__ex_op_b_raw)));
    vlSelfRef.__Vdfg_Regularize_765[1U] = (::IData)(
                                                    (((((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__mem_rd) 
                                                        == (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__ex_rs2)) 
                                                       & (::IData)(__Vdfg_Regularize_744))
                                                       ? vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__mem_alu_res
                                                       : 
                                                      ((((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__wb_rd_addr) 
                                                         == (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__ex_rs2)) 
                                                        & (::IData)(__Vdfg_Regularize_745))
                                                        ? vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__wb_rd_data
                                                        : vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__ex_op_b_raw)) 
                                                     >> 0x00000020U));
    vlSelfRef.__Vdfg_Regularize_765[2U] = 0U;
    vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__fwd_a 
        = ((((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__ex_rs1) 
             == (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__mem_rd)) 
            & (::IData)(__Vdfg_Regularize_744)) ? vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__mem_alu_res
            : ((((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__wb_rd_addr) 
                 == (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__ex_rs1)) 
                & (::IData)(__Vdfg_Regularize_745))
                ? vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__wb_rd_data
                : vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__ex_op_a_raw));
    vlSelfRef.__Vdfg_Regularize_762[0U] = (::IData)(
                                                    ((((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__mem_rd) 
                                                       == (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__ex_rs2)) 
                                                      & (::IData)(__Vdfg_Regularize_747))
                                                      ? vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__mem_alu_res
                                                      : 
                                                     ((((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__wb_rd_addr) 
                                                        == (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__ex_rs2)) 
                                                       & (::IData)(__Vdfg_Regularize_748))
                                                       ? vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__wb_rd_data
                                                       : vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__ex_op_b_raw)));
    vlSelfRef.__Vdfg_Regularize_762[1U] = (::IData)(
                                                    (((((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__mem_rd) 
                                                        == (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__ex_rs2)) 
                                                       & (::IData)(__Vdfg_Regularize_747))
                                                       ? vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__mem_alu_res
                                                       : 
                                                      ((((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__wb_rd_addr) 
                                                         == (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__ex_rs2)) 
                                                        & (::IData)(__Vdfg_Regularize_748))
                                                        ? vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__wb_rd_data
                                                        : vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__ex_op_b_raw)) 
                                                     >> 0x00000020U));
    vlSelfRef.__Vdfg_Regularize_762[2U] = 0U;
    vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__fwd_a 
        = ((((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__ex_rs1) 
             == (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__mem_rd)) 
            & (::IData)(__Vdfg_Regularize_747)) ? vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__mem_alu_res
            : ((((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__wb_rd_addr) 
                 == (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__ex_rs1)) 
                & (::IData)(__Vdfg_Regularize_748))
                ? vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__wb_rd_data
                : vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__ex_op_a_raw));
    vlSelfRef.__Vdfg_Regularize_759[0U] = (::IData)(
                                                    ((((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__mem_rd) 
                                                       == (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__ex_rs2)) 
                                                      & (::IData)(__Vdfg_Regularize_750))
                                                      ? vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__mem_alu_res
                                                      : 
                                                     ((((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__wb_rd_addr) 
                                                        == (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__ex_rs2)) 
                                                       & (::IData)(__Vdfg_Regularize_751))
                                                       ? vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__wb_rd_data
                                                       : vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__ex_op_b_raw)));
    vlSelfRef.__Vdfg_Regularize_759[1U] = (::IData)(
                                                    (((((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__mem_rd) 
                                                        == (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__ex_rs2)) 
                                                       & (::IData)(__Vdfg_Regularize_750))
                                                       ? vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__mem_alu_res
                                                       : 
                                                      ((((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__wb_rd_addr) 
                                                         == (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__ex_rs2)) 
                                                        & (::IData)(__Vdfg_Regularize_751))
                                                        ? vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__wb_rd_data
                                                        : vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__ex_op_b_raw)) 
                                                     >> 0x00000020U));
    vlSelfRef.__Vdfg_Regularize_759[2U] = 0U;
    vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__fwd_a 
        = ((((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__ex_rs1) 
             == (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__mem_rd)) 
            & (::IData)(__Vdfg_Regularize_750)) ? vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__mem_alu_res
            : ((((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__wb_rd_addr) 
                 == (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__ex_rs1)) 
                & (::IData)(__Vdfg_Regularize_751))
                ? vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__wb_rd_data
                : vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__ex_op_a_raw));
    vlSelfRef.__Vdfg_Regularize_756[0U] = (::IData)(
                                                    ((((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__mem_rd) 
                                                       == (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__ex_rs2)) 
                                                      & (::IData)(__Vdfg_Regularize_753))
                                                      ? vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__mem_alu_res
                                                      : 
                                                     ((((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__wb_rd_addr) 
                                                        == (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__ex_rs2)) 
                                                       & (::IData)(__Vdfg_Regularize_754))
                                                       ? vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__wb_rd_data
                                                       : vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__ex_op_b_raw)));
    vlSelfRef.__Vdfg_Regularize_756[1U] = (::IData)(
                                                    (((((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__mem_rd) 
                                                        == (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__ex_rs2)) 
                                                       & (::IData)(__Vdfg_Regularize_753))
                                                       ? vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__mem_alu_res
                                                       : 
                                                      ((((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__wb_rd_addr) 
                                                         == (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__ex_rs2)) 
                                                        & (::IData)(__Vdfg_Regularize_754))
                                                        ? vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__wb_rd_data
                                                        : vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__ex_op_b_raw)) 
                                                     >> 0x00000020U));
    vlSelfRef.__Vdfg_Regularize_756[2U] = 0U;
    vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__fwd_a 
        = ((((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__ex_rs1) 
             == (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__mem_rd)) 
            & (::IData)(__Vdfg_Regularize_753)) ? vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__mem_alu_res
            : ((((::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__wb_rd_addr) 
                 == (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__ex_rs1)) 
                & (::IData)(__Vdfg_Regularize_754))
                ? vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__wb_rd_data
                : vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__ex_op_a_raw));
    vlSelfRef.__Vdfg_Regularize_766[0U] = (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__fwd_a);
    vlSelfRef.__Vdfg_Regularize_766[1U] = (::IData)(
                                                    (vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__fwd_a 
                                                     >> 0x00000020U));
    vlSelfRef.__Vdfg_Regularize_766[2U] = 0U;
    vlSelfRef.__Vdfg_Regularize_763[0U] = (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__fwd_a);
    vlSelfRef.__Vdfg_Regularize_763[1U] = (::IData)(
                                                    (vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__fwd_a 
                                                     >> 0x00000020U));
    vlSelfRef.__Vdfg_Regularize_763[2U] = 0U;
    vlSelfRef.__Vdfg_Regularize_760[0U] = (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__fwd_a);
    vlSelfRef.__Vdfg_Regularize_760[1U] = (::IData)(
                                                    (vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__fwd_a 
                                                     >> 0x00000020U));
    vlSelfRef.__Vdfg_Regularize_760[2U] = 0U;
    vlSelfRef.__Vdfg_Regularize_757[0U] = (::IData)(vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__fwd_a);
    vlSelfRef.__Vdfg_Regularize_757[1U] = (::IData)(
                                                    (vlSelfRef.omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__fwd_a 
                                                     >> 0x00000020U));
    vlSelfRef.__Vdfg_Regularize_757[2U] = 0U;
}

bool Vomnibus_quad_cluster___024root___trigger_anySet__ico(const ::VlUnpacked<::QData/*63:0*/, 2> &in);

#ifdef VL_DEBUG
VL_ATTR_COLD void Vomnibus_quad_cluster___024root___dump_triggers__ico(const ::VlUnpacked<::QData/*63:0*/, 2> &triggers, const ::std::string &tag) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_quad_cluster___024root___dump_triggers__ico\n"); );
    // Body
    if ((1U & (~ (::IData)(Vomnibus_quad_cluster___024root___trigger_anySet__ico(triggers))))) {
        VL_DBG_MSGS("         No '" + tag + "' region triggers active\n");
    }
    if ((1U & (::IData)(triggers[0U]))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 0 is active: @( clk)\n");
    }
    if ((1U & (::IData)((triggers[0U] >> 1U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 1 is active: @( rst_n)\n");
    }
    if ((1U & (::IData)((triggers[0U] >> 2U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 2 is active: @( tlb_we)\n");
    }
    if ((1U & (::IData)((triggers[0U] >> 3U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 3 is active: @( tlb_slot)\n");
    }
    if ((1U & (::IData)((triggers[0U] >> 4U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 4 is active: @( cfg_gva_vpn)\n");
    }
    if ((1U & (::IData)((triggers[0U] >> 5U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 5 is active: @( cfg_hpa_ppn)\n");
    }
    if ((1U & (::IData)((triggers[0U] >> 6U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 6 is active: @( cfg_is_jit_code)\n");
    }
    if ((1U & (::IData)((triggers[0U] >> 7U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 7 is active: @( cfg_valid)\n");
    }
    if ((1U & (::IData)((triggers[0U] >> 8U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 8 is active: @( bus_master_id)\n");
    }
    if ((1U & (::IData)((triggers[0U] >> 9U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 9 is active: @( dmem_req_valid)\n");
    }
    if ((1U & (::IData)((triggers[0U] >> 0x0000000aU)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 10 is active: @( dmem_is_write)\n");
    }
    if ((1U & (::IData)((triggers[0U] >> 0x0000000bU)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 11 is active: @( dmem_guest_vaddr)\n");
    }
    if ((1U & (::IData)((triggers[0U] >> 0x0000000cU)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 12 is active: @( dmem_wdata)\n");
    }
    if ((1U & (::IData)(triggers[1U]))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 64 is active: Internal 'ico' trigger - first iteration\n");
    }
}
#endif  // VL_DEBUG

bool Vomnibus_quad_cluster___024root___trigger_anySet__act(const ::VlUnpacked<::QData/*63:0*/, 1> &in);

#ifdef VL_DEBUG
VL_ATTR_COLD void Vomnibus_quad_cluster___024root___dump_triggers__act(const ::VlUnpacked<::QData/*63:0*/, 1> &triggers, const ::std::string &tag) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_quad_cluster___024root___dump_triggers__act\n"); );
    // Body
    if ((1U & (~ (::IData)(Vomnibus_quad_cluster___024root___trigger_anySet__act(triggers))))) {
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

VL_ATTR_COLD void Vomnibus_quad_cluster___024root___ctor_var_reset(Vomnibus_quad_cluster___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_quad_cluster___024root___ctor_var_reset\n"); );
    Vomnibus_quad_cluster__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    const uint64_t __VscopeHash = VL_MURMUR64_HASH(vlSelf->vlNamep);
    vlSelf->__VprimaryPorts.clk = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 16707436170211756652ull);
    vlSelf->__VprimaryPorts.rst_n = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 1638864771569018232ull);
    vlSelf->__VprimaryPorts.core_guest_isa[0] = VL_SCOPED_RAND_RESET_I(2, __VscopeHash, 10969136192760221423ull);
    VL_UNPACKED_FILL(vlSelf->__VprimaryPorts.core_guest_isa.data(), sizeof(vlSelf->__VprimaryPorts.core_guest_isa[0]), 4);
    vlSelf->__VprimaryPorts.core_imem_rdata[0] = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 16230735416368882214ull);
    VL_UNPACKED_FILL(vlSelf->__VprimaryPorts.core_imem_rdata.data(), sizeof(vlSelf->__VprimaryPorts.core_imem_rdata[0]), 4);
    vlSelf->__VprimaryPorts.core_imem_addr[0] = VL_SCOPED_RAND_RESET_Q(64, __VscopeHash, 925808644606762847ull);
    VL_UNPACKED_FILL(vlSelf->__VprimaryPorts.core_imem_addr.data(), sizeof(vlSelf->__VprimaryPorts.core_imem_addr[0]), 4);
    vlSelf->__VprimaryPorts.tlb_we = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 8741559366070667129ull);
    vlSelf->__VprimaryPorts.tlb_slot = VL_SCOPED_RAND_RESET_I(4, __VscopeHash, 13578255687741161770ull);
    vlSelf->__VprimaryPorts.cfg_gva_vpn = VL_SCOPED_RAND_RESET_Q(52, __VscopeHash, 18373459366972564052ull);
    vlSelf->__VprimaryPorts.cfg_hpa_ppn = VL_SCOPED_RAND_RESET_Q(52, __VscopeHash, 990614150890539514ull);
    vlSelf->__VprimaryPorts.cfg_is_jit_code = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 7162674741020704406ull);
    vlSelf->__VprimaryPorts.cfg_valid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 6248242304995844936ull);
    vlSelf->__VprimaryPorts.bus_master_id = VL_SCOPED_RAND_RESET_I(2, __VscopeHash, 10138262838519341022ull);
    vlSelf->__VprimaryPorts.dmem_req_valid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 11163449224025498003ull);
    vlSelf->__VprimaryPorts.dmem_is_write = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 7892384459745835731ull);
    vlSelf->__VprimaryPorts.dmem_guest_vaddr = VL_SCOPED_RAND_RESET_Q(64, __VscopeHash, 2899196661625599351ull);
    vlSelf->__VprimaryPorts.dmem_wdata = VL_SCOPED_RAND_RESET_Q(64, __VscopeHash, 14835905180964925233ull);
    vlSelf->__VprimaryPorts.core_wb_data[0] = VL_SCOPED_RAND_RESET_Q(64, __VscopeHash, 6627641758099476358ull);
    VL_UNPACKED_FILL(vlSelf->__VprimaryPorts.core_wb_data.data(), sizeof(vlSelf->__VprimaryPorts.core_wb_data[0]), 4);
    vlSelf->__VprimaryPorts.core_wb_addr[0] = VL_SCOPED_RAND_RESET_I(5, __VscopeHash, 8148417936485346614ull);
    VL_UNPACKED_FILL(vlSelf->__VprimaryPorts.core_wb_addr.data(), sizeof(vlSelf->__VprimaryPorts.core_wb_addr[0]), 4);
    vlSelf->__VprimaryPorts.core_wb_we = VL_SCOPED_RAND_RESET_I(4, __VscopeHash, 17978205125443702964ull);
    vlSelf->__VprimaryPorts.core_tso_en = VL_SCOPED_RAND_RESET_I(4, __VscopeHash, 15366838870727941648ull);
    vlSelf->__VprimaryPorts.cluster_smc_irq = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 14368704690858626921ull);
    vlSelf->__VprimaryPorts.cluster_smc_gpa = VL_SCOPED_RAND_RESET_Q(64, __VscopeHash, 16324210751504564925ull);
    vlSelf->__VprimaryPorts.snoop_invalidate_mask = VL_SCOPED_RAND_RESET_I(4, __VscopeHash, 6832262372407834570ull);
    vlSelf->omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__wb_rd_data = VL_SCOPED_RAND_RESET_Q(64, __VscopeHash, 15534970545521867247ull);
    vlSelf->omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__wb_rd_addr = VL_SCOPED_RAND_RESET_I(5, __VscopeHash, 6800160390102564122ull);
    vlSelf->omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__wb_we = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 637891668747145080ull);
    vlSelf->omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__pc_reg = VL_SCOPED_RAND_RESET_Q(64, __VscopeHash, 11221627517373481610ull);
    vlSelf->omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__if_id_inst = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 10887940618059984429ull);
    vlSelf->omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__gpr[0] = VL_SCOPED_RAND_RESET_Q(64, __VscopeHash, 770319383034446753ull);
    VL_UNPACKED_FILL(vlSelf->omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__gpr.data(), sizeof(vlSelf->omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__gpr[0]), 32);
    vlSelf->omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__ex_rs1 = VL_SCOPED_RAND_RESET_I(5, __VscopeHash, 5833203025515984625ull);
    vlSelf->omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__ex_rs2 = VL_SCOPED_RAND_RESET_I(5, __VscopeHash, 16825023050557278552ull);
    vlSelf->omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__ex_rd = VL_SCOPED_RAND_RESET_I(5, __VscopeHash, 1921923246456269143ull);
    vlSelf->omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__ex_op_a_raw = VL_SCOPED_RAND_RESET_Q(64, __VscopeHash, 1060133161797050024ull);
    vlSelf->omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__ex_op_b_raw = VL_SCOPED_RAND_RESET_Q(64, __VscopeHash, 17175740204273815244ull);
    vlSelf->omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__ex_csr_addr = VL_SCOPED_RAND_RESET_I(12, __VscopeHash, 901412647137284925ull);
    vlSelf->omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__ex_csr_we = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 6282082849558626509ull);
    vlSelf->omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__ex_sub_mode = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 13587887115062402613ull);
    vlSelf->omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__ex_reg_we = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 16020228421596282682ull);
    vlSelf->omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__mem_rd = VL_SCOPED_RAND_RESET_I(5, __VscopeHash, 18140455854914945165ull);
    vlSelf->omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__mem_alu_res = VL_SCOPED_RAND_RESET_Q(64, __VscopeHash, 6729084513711734102ull);
    vlSelf->omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__mem_reg_we = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 8968030121029743049ull);
    vlSelf->omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__fwd_a = VL_SCOPED_RAND_RESET_Q(64, __VscopeHash, 151840351343506235ull);
    vlSelf->omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__u_core__DOT__u_isa_ext__DOT__mem_mode_reg = VL_SCOPED_RAND_RESET_Q(64, __VscopeHash, 17352309116983931621ull);
    vlSelf->omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__u_dec__DOT__csr_we = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 13341803559476720653ull);
    vlSelf->omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__wb_rd_data = VL_SCOPED_RAND_RESET_Q(64, __VscopeHash, 11253045457068798213ull);
    vlSelf->omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__wb_rd_addr = VL_SCOPED_RAND_RESET_I(5, __VscopeHash, 15460033907937598701ull);
    vlSelf->omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__wb_we = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 17277618738268239284ull);
    vlSelf->omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__pc_reg = VL_SCOPED_RAND_RESET_Q(64, __VscopeHash, 13815753447907220536ull);
    vlSelf->omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__if_id_inst = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 1768222961019276415ull);
    vlSelf->omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__gpr[0] = VL_SCOPED_RAND_RESET_Q(64, __VscopeHash, 9219638446083505243ull);
    VL_UNPACKED_FILL(vlSelf->omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__gpr.data(), sizeof(vlSelf->omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__gpr[0]), 32);
    vlSelf->omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__ex_rs1 = VL_SCOPED_RAND_RESET_I(5, __VscopeHash, 10861562359714931325ull);
    vlSelf->omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__ex_rs2 = VL_SCOPED_RAND_RESET_I(5, __VscopeHash, 5068329733503173339ull);
    vlSelf->omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__ex_rd = VL_SCOPED_RAND_RESET_I(5, __VscopeHash, 338901242514207822ull);
    vlSelf->omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__ex_op_a_raw = VL_SCOPED_RAND_RESET_Q(64, __VscopeHash, 9953748238917865098ull);
    vlSelf->omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__ex_op_b_raw = VL_SCOPED_RAND_RESET_Q(64, __VscopeHash, 11915206976601988987ull);
    vlSelf->omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__ex_csr_addr = VL_SCOPED_RAND_RESET_I(12, __VscopeHash, 13275655124726215864ull);
    vlSelf->omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__ex_csr_we = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 855272925511810614ull);
    vlSelf->omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__ex_sub_mode = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 12313513703411700691ull);
    vlSelf->omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__ex_reg_we = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 1085331980535807508ull);
    vlSelf->omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__mem_rd = VL_SCOPED_RAND_RESET_I(5, __VscopeHash, 9475023859229515356ull);
    vlSelf->omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__mem_alu_res = VL_SCOPED_RAND_RESET_Q(64, __VscopeHash, 17778817995515279212ull);
    vlSelf->omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__mem_reg_we = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 302390033719429951ull);
    vlSelf->omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__fwd_a = VL_SCOPED_RAND_RESET_Q(64, __VscopeHash, 13834156185250456284ull);
    vlSelf->omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__u_core__DOT__u_isa_ext__DOT__mem_mode_reg = VL_SCOPED_RAND_RESET_Q(64, __VscopeHash, 2106611556914574557ull);
    vlSelf->omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__u_dec__DOT__csr_we = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 13131640599028912008ull);
    vlSelf->omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__wb_rd_data = VL_SCOPED_RAND_RESET_Q(64, __VscopeHash, 11065638584065531367ull);
    vlSelf->omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__wb_rd_addr = VL_SCOPED_RAND_RESET_I(5, __VscopeHash, 7519240364629848640ull);
    vlSelf->omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__wb_we = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 4088339008629993393ull);
    vlSelf->omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__pc_reg = VL_SCOPED_RAND_RESET_Q(64, __VscopeHash, 16894007022116419199ull);
    vlSelf->omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__if_id_inst = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 10867927686812553656ull);
    vlSelf->omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__gpr[0] = VL_SCOPED_RAND_RESET_Q(64, __VscopeHash, 6307560256390599932ull);
    VL_UNPACKED_FILL(vlSelf->omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__gpr.data(), sizeof(vlSelf->omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__gpr[0]), 32);
    vlSelf->omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__ex_rs1 = VL_SCOPED_RAND_RESET_I(5, __VscopeHash, 8097058429709018620ull);
    vlSelf->omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__ex_rs2 = VL_SCOPED_RAND_RESET_I(5, __VscopeHash, 9880994111855913131ull);
    vlSelf->omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__ex_rd = VL_SCOPED_RAND_RESET_I(5, __VscopeHash, 11211637041847905075ull);
    vlSelf->omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__ex_op_a_raw = VL_SCOPED_RAND_RESET_Q(64, __VscopeHash, 12010646405633234394ull);
    vlSelf->omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__ex_op_b_raw = VL_SCOPED_RAND_RESET_Q(64, __VscopeHash, 6076904576142418660ull);
    vlSelf->omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__ex_csr_addr = VL_SCOPED_RAND_RESET_I(12, __VscopeHash, 1289611018139684409ull);
    vlSelf->omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__ex_csr_we = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 8429700066294746345ull);
    vlSelf->omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__ex_sub_mode = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 201808013956822195ull);
    vlSelf->omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__ex_reg_we = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 6284984089299778509ull);
    vlSelf->omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__mem_rd = VL_SCOPED_RAND_RESET_I(5, __VscopeHash, 14754178036485650566ull);
    vlSelf->omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__mem_alu_res = VL_SCOPED_RAND_RESET_Q(64, __VscopeHash, 15548765374180325606ull);
    vlSelf->omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__mem_reg_we = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 9138317533604040071ull);
    vlSelf->omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__fwd_a = VL_SCOPED_RAND_RESET_Q(64, __VscopeHash, 6542905256639204340ull);
    vlSelf->omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__u_core__DOT__u_isa_ext__DOT__mem_mode_reg = VL_SCOPED_RAND_RESET_Q(64, __VscopeHash, 2285897110085008989ull);
    vlSelf->omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__u_dec__DOT__csr_we = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 7106392986822839993ull);
    vlSelf->omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__wb_rd_data = VL_SCOPED_RAND_RESET_Q(64, __VscopeHash, 1583052887480189867ull);
    vlSelf->omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__wb_rd_addr = VL_SCOPED_RAND_RESET_I(5, __VscopeHash, 5023164156712725623ull);
    vlSelf->omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__wb_we = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 6102706377050356670ull);
    vlSelf->omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__pc_reg = VL_SCOPED_RAND_RESET_Q(64, __VscopeHash, 17715848166415047018ull);
    vlSelf->omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__if_id_inst = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 12173005980587561682ull);
    vlSelf->omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__gpr[0] = VL_SCOPED_RAND_RESET_Q(64, __VscopeHash, 18133734015506900229ull);
    VL_UNPACKED_FILL(vlSelf->omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__gpr.data(), sizeof(vlSelf->omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__gpr[0]), 32);
    vlSelf->omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__ex_rs1 = VL_SCOPED_RAND_RESET_I(5, __VscopeHash, 12909138496535466373ull);
    vlSelf->omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__ex_rs2 = VL_SCOPED_RAND_RESET_I(5, __VscopeHash, 8405322147277175352ull);
    vlSelf->omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__ex_rd = VL_SCOPED_RAND_RESET_I(5, __VscopeHash, 2413562300201728520ull);
    vlSelf->omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__ex_op_a_raw = VL_SCOPED_RAND_RESET_Q(64, __VscopeHash, 3378815119841909843ull);
    vlSelf->omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__ex_op_b_raw = VL_SCOPED_RAND_RESET_Q(64, __VscopeHash, 3977646664082319644ull);
    vlSelf->omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__ex_csr_addr = VL_SCOPED_RAND_RESET_I(12, __VscopeHash, 13020980728400698300ull);
    vlSelf->omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__ex_csr_we = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 2485148426833922148ull);
    vlSelf->omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__ex_sub_mode = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 15624103100705000167ull);
    vlSelf->omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__ex_reg_we = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 8632231609544960879ull);
    vlSelf->omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__mem_rd = VL_SCOPED_RAND_RESET_I(5, __VscopeHash, 4004776891608138993ull);
    vlSelf->omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__mem_alu_res = VL_SCOPED_RAND_RESET_Q(64, __VscopeHash, 11867982221351530578ull);
    vlSelf->omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__mem_reg_we = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 3000542078784562743ull);
    vlSelf->omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__fwd_a = VL_SCOPED_RAND_RESET_Q(64, __VscopeHash, 4872157506252263824ull);
    vlSelf->omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__u_core__DOT__u_isa_ext__DOT__mem_mode_reg = VL_SCOPED_RAND_RESET_Q(64, __VscopeHash, 671134350159368317ull);
    vlSelf->omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__u_dec__DOT__csr_we = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 10925027173417619853ull);
    vlSelf->omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_valid = VL_SCOPED_RAND_RESET_I(16, __VscopeHash, 20695592207236475ull);
    vlSelf->omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_is_jit_code = VL_SCOPED_RAND_RESET_I(16, __VscopeHash, 14071694682291509754ull);
    vlSelf->omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_gva_vpn[0] = VL_SCOPED_RAND_RESET_Q(52, __VscopeHash, 12204200686692532208ull);
    VL_UNPACKED_FILL(vlSelf->omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_gva_vpn.data(), sizeof(vlSelf->omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_gva_vpn[0]), 16);
    vlSelf->omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__slot_match = VL_SCOPED_RAND_RESET_I(16, __VscopeHash, 9559598080091742168ull);
    VL_ZERO_W(65, vlSelf->__Vdfg_Regularize_756);
    VL_ZERO_W(65, vlSelf->__Vdfg_Regularize_757);
    VL_ZERO_W(65, vlSelf->__Vdfg_Regularize_759);
    VL_ZERO_W(65, vlSelf->__Vdfg_Regularize_760);
    VL_ZERO_W(65, vlSelf->__Vdfg_Regularize_762);
    VL_ZERO_W(65, vlSelf->__Vdfg_Regularize_763);
    VL_ZERO_W(65, vlSelf->__Vdfg_Regularize_765);
    VL_ZERO_W(65, vlSelf->__Vdfg_Regularize_766);
    vlSelf->__VstlTriggered[0] = 0;
    VL_UNPACKED_FILL(vlSelf->__VstlTriggered.data(), sizeof(vlSelf->__VstlTriggered[0]), 1);
    vlSelf->__VicoTriggered[0] = 0;
    VL_UNPACKED_FILL(vlSelf->__VicoTriggered.data(), sizeof(vlSelf->__VicoTriggered[0]), 2);
    vlSelf->__Vtrigprevexpr___TOP__clk__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__rst_n__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__tlb_we__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__tlb_slot__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__cfg_gva_vpn__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__cfg_hpa_ppn__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__cfg_is_jit_code__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__cfg_valid__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__bus_master_id__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__dmem_req_valid__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__dmem_is_write__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__dmem_guest_vaddr__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__dmem_wdata__0 = 0;
    vlSelf->__VactTriggered[0] = 0;
    VL_UNPACKED_FILL(vlSelf->__VactTriggered.data(), sizeof(vlSelf->__VactTriggered[0]), 1);
    vlSelf->__Vtrigprevexpr___TOP__clk__1 = 0;
    vlSelf->__Vtrigprevexpr___TOP__rst_n__1 = 0;
    vlSelf->__VnbaTriggered[0] = 0;
    VL_UNPACKED_FILL(vlSelf->__VnbaTriggered.data(), sizeof(vlSelf->__VnbaTriggered[0]), 1);
}
