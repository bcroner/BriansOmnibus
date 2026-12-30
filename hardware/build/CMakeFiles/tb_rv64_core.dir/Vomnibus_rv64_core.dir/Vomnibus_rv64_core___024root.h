// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design internal header
// See Vomnibus_rv64_core.h for the primary calling header

#ifndef VERILATED_VOMNIBUS_RV64_CORE___024ROOT_H_
#define VERILATED_VOMNIBUS_RV64_CORE___024ROOT_H_  // guard

#include "verilated.h"


class Vomnibus_rv64_core__Syms;

class alignas(VL_CACHE_LINE_BYTES) Vomnibus_rv64_core___024root final {
  public:

    // TOP LEVEL PORTS
    union {
        struct {
            VL_IN8(clk,0,0);
            VL_IN8(rst_n,0,0);
            VL_IN8(active_guest_isa,1,0);
            VL_IN8(csr_we,0,0);
            VL_IN16(csr_addr,11,0);
            VL_IN64(csr_wdata,63,0);
            VL_OUT64(csr_rdata,63,0);
            VL_IN64(alu_op_a,63,0);
            VL_IN64(alu_op_b,63,0);
            VL_IN8(alu_sub_mode,0,0);
            VL_IN8(flag_update_en,0,0);
            VL_OUT64(alu_result,63,0);
            VL_OUT8(tso_memory_en,0,0);
            VL_IN8(guest_vreg_idx,4,0);
            VL_IN8(vreg_we,0,0);
            VL_INW(guest_vreg_wdata,255,0,8);
            VL_OUTW(guest_vreg_rdata,255,0,8);
        } __VprimaryPorts;
    };

    // TRIVIALLY CONSTRUCTIBLE STATE
    ::CData/*4:0*/ omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_addr;
    ::CData/*0:0*/ __Vtrigprevexpr___TOP__clk__0;
    ::CData/*0:0*/ __Vtrigprevexpr___TOP__rst_n__0;
    ::CData/*1:0*/ __Vtrigprevexpr___TOP__active_guest_isa__0;
    ::CData/*0:0*/ __Vtrigprevexpr___TOP__csr_we__0;
    ::CData/*0:0*/ __Vtrigprevexpr___TOP__alu_sub_mode__0;
    ::CData/*0:0*/ __Vtrigprevexpr___TOP__flag_update_en__0;
    ::CData/*4:0*/ __Vtrigprevexpr___TOP__guest_vreg_idx__0;
    ::CData/*0:0*/ __Vtrigprevexpr___TOP__vreg_we__0;
    ::CData/*0:0*/ __Vtrigprevexpr___TOP__clk__1;
    ::CData/*0:0*/ __Vtrigprevexpr___TOP__rst_n__1;
    ::SData/*11:0*/ __Vtrigprevexpr___TOP__csr_addr__0;
    ::VlWide<16>/*511:0*/ omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_vreg_wdata;
    ::VlWide<3>/*64:0*/ __Vdfg_Regularize_106;
    ::VlWide<3>/*64:0*/ __Vdfg_Regularize_107;
    ::VlWide<3>/*64:0*/ __Vdfg_Regularize_108;
    ::VlWide<3>/*64:0*/ __Vdfg_Regularize_109;
    ::VlWide<3>/*64:0*/ __Vdfg_Regularize_110;
    ::VlWide<8>/*255:0*/ __Vtrigprevexpr___TOP__guest_vreg_wdata__0;
    ::QData/*63:0*/ omnibus_rv64_core__DOT__u_vec_bridge__DOT__rvv_byte_mask;
    ::QData/*63:0*/ omnibus_rv64_core__DOT__u_isa_ext__DOT__mem_mode_reg;
    ::QData/*63:0*/ omnibus_rv64_core__DOT__u_isa_ext__DOT__shadow_flags_reg;
    ::QData/*63:0*/ __Vtrigprevexpr___TOP__csr_wdata__0;
    ::QData/*63:0*/ __Vtrigprevexpr___TOP__alu_op_a__0;
    ::QData/*63:0*/ __Vtrigprevexpr___TOP__alu_op_b__0;
    ::VlUnpacked<::VlWide<16>/*511:0*/, 32> omnibus_rv64_core__DOT__rvv_vrf;
    ::VlUnpacked<::QData/*63:0*/, 1> __VstlTriggered;
    ::VlUnpacked<::QData/*63:0*/, 2> __VicoTriggered;
    ::VlUnpacked<::QData/*63:0*/, 1> __VactTriggered;
    ::VlUnpacked<::QData/*63:0*/, 1> __VnbaTriggered;

    // INTERNAL VARIABLES
    Vomnibus_rv64_core__Syms* vlSymsp;
    const char* vlNamep;

    // CONSTRUCTORS
    Vomnibus_rv64_core___024root(Vomnibus_rv64_core__Syms* symsp, const char* namep);
    ~Vomnibus_rv64_core___024root();
    VL_UNCOPYABLE(Vomnibus_rv64_core___024root);
    VL_UNMOVABLE(Vomnibus_rv64_core___024root);

    // INTERNAL METHODS
};


#endif  // guard
