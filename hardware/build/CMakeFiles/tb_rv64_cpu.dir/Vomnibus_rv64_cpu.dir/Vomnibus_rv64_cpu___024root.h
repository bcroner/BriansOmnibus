// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design internal header
// See Vomnibus_rv64_cpu.h for the primary calling header

#ifndef VERILATED_VOMNIBUS_RV64_CPU___024ROOT_H_
#define VERILATED_VOMNIBUS_RV64_CPU___024ROOT_H_  // guard

#include "verilated.h"


class Vomnibus_rv64_cpu__Syms;

class alignas(VL_CACHE_LINE_BYTES) Vomnibus_rv64_cpu___024root final {
  public:

    // TOP LEVEL PORTS
    union {
        struct {
            VL_IN8(clk,0,0);
            VL_IN8(rst_n,0,0);
            VL_IN8(active_guest_isa,1,0);
            VL_IN(imem_rdata,31,0);
            VL_OUT64(imem_addr,63,0);
            VL_OUT64(wb_rd_data,63,0);
            VL_OUT8(wb_rd_addr,4,0);
            VL_OUT8(wb_we,0,0);
            VL_OUT8(tso_memory_en,0,0);
            VL_OUT64(shadow_flags_out,63,0);
        } __VprimaryPorts;
    };

    // TRIVIALLY CONSTRUCTIBLE STATE
    ::CData/*4:0*/ omnibus_rv64_cpu__DOT__ex_rs1;
    ::CData/*4:0*/ omnibus_rv64_cpu__DOT__ex_rs2;
    ::CData/*4:0*/ omnibus_rv64_cpu__DOT__ex_rd;
    ::CData/*0:0*/ omnibus_rv64_cpu__DOT__ex_csr_we;
    ::CData/*0:0*/ omnibus_rv64_cpu__DOT__ex_sub_mode;
    ::CData/*0:0*/ omnibus_rv64_cpu__DOT__ex_flag_en;
    ::CData/*0:0*/ omnibus_rv64_cpu__DOT__ex_reg_we;
    ::CData/*4:0*/ omnibus_rv64_cpu__DOT__mem_rd;
    ::CData/*0:0*/ omnibus_rv64_cpu__DOT__mem_reg_we;
    ::CData/*0:0*/ omnibus_rv64_cpu__DOT__u_dec__DOT__csr_we;
    ::CData/*0:0*/ __Vdfg_Regularize_175;
    ::CData/*0:0*/ __Vtrigprevexpr___TOP__clk__0;
    ::CData/*0:0*/ __Vtrigprevexpr___TOP__rst_n__0;
    ::CData/*1:0*/ __Vtrigprevexpr___TOP__active_guest_isa__0;
    ::CData/*0:0*/ __Vtrigprevexpr___TOP__clk__1;
    ::CData/*0:0*/ __Vtrigprevexpr___TOP__rst_n__1;
    ::SData/*11:0*/ omnibus_rv64_cpu__DOT__ex_csr_addr;
    ::SData/*11:0*/ omnibus_rv64_cpu__DOT____Vcellinp__u_core__csr_addr;
    ::IData/*31:0*/ omnibus_rv64_cpu__DOT__if_id_inst;
    ::VlWide<3>/*64:0*/ __Vdfg_Regularize_173;
    ::VlWide<3>/*64:0*/ __Vdfg_Regularize_178;
    ::VlWide<3>/*64:0*/ __Vdfg_Regularize_181;
    ::IData/*31:0*/ __Vtrigprevexpr___TOP__imem_rdata__0;
    ::QData/*63:0*/ omnibus_rv64_cpu__DOT__pc_reg;
    ::QData/*63:0*/ omnibus_rv64_cpu__DOT__ex_op_a_raw;
    ::QData/*63:0*/ omnibus_rv64_cpu__DOT__ex_op_b_raw;
    ::QData/*63:0*/ omnibus_rv64_cpu__DOT__mem_alu_res;
    ::QData/*63:0*/ omnibus_rv64_cpu__DOT__fwd_a;
    ::QData/*63:0*/ omnibus_rv64_cpu__DOT__fwd_b;
    ::QData/*63:0*/ omnibus_rv64_cpu__DOT__u_core__DOT__u_isa_ext__DOT__mem_mode_reg;
    ::QData/*63:0*/ omnibus_rv64_cpu__DOT__u_core__DOT__u_isa_ext__DOT__shadow_flags_reg;
    ::VlUnpacked<::QData/*63:0*/, 32> omnibus_rv64_cpu__DOT__gpr;
    ::VlUnpacked<::QData/*63:0*/, 1> __VstlTriggered;
    ::VlUnpacked<::QData/*63:0*/, 2> __VicoTriggered;
    ::VlUnpacked<::QData/*63:0*/, 1> __VactTriggered;
    ::VlUnpacked<::QData/*63:0*/, 1> __VnbaTriggered;

    // INTERNAL VARIABLES
    Vomnibus_rv64_cpu__Syms* vlSymsp;
    const char* vlNamep;

    // CONSTRUCTORS
    Vomnibus_rv64_cpu___024root(Vomnibus_rv64_cpu__Syms* symsp, const char* namep);
    ~Vomnibus_rv64_cpu___024root();
    VL_UNCOPYABLE(Vomnibus_rv64_cpu___024root);
    VL_UNMOVABLE(Vomnibus_rv64_cpu___024root);

    // INTERNAL METHODS
};


#endif  // guard
