// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design internal header
// See Vomnibus_quad_cluster.h for the primary calling header

#ifndef VERILATED_VOMNIBUS_QUAD_CLUSTER___024ROOT_H_
#define VERILATED_VOMNIBUS_QUAD_CLUSTER___024ROOT_H_  // guard

#include "verilated.h"


class Vomnibus_quad_cluster__Syms;

class alignas(VL_CACHE_LINE_BYTES) Vomnibus_quad_cluster___024root final {
  public:

    // TOP LEVEL PORTS
    union {
        struct {
            VL_IN8(clk,0,0);
            VL_IN8(rst_n,0,0);
            ::VlUnpacked<::CData/*1:0*/, 4> core_guest_isa;
            ::VlUnpacked<::IData/*31:0*/, 4> core_imem_rdata;
            ::VlUnpacked<::QData/*63:0*/, 4> core_imem_addr;
            VL_IN8(tlb_we,0,0);
            VL_IN8(tlb_slot,3,0);
            VL_IN64(cfg_gva_vpn,51,0);
            VL_IN64(cfg_hpa_ppn,51,0);
            VL_IN8(cfg_is_jit_code,0,0);
            VL_IN8(cfg_valid,0,0);
            VL_IN8(bus_master_id,1,0);
            VL_IN8(dmem_req_valid,0,0);
            VL_IN8(dmem_is_write,0,0);
            VL_IN64(dmem_guest_vaddr,63,0);
            VL_IN64(dmem_wdata,63,0);
            ::VlUnpacked<::QData/*63:0*/, 4> core_wb_data;
            ::VlUnpacked<::CData/*4:0*/, 4> core_wb_addr;
            VL_OUT8(core_wb_we,3,0);
            VL_OUT8(core_tso_en,3,0);
            VL_OUT8(cluster_smc_irq,0,0);
            VL_OUT64(cluster_smc_gpa,63,0);
            VL_OUT8(snoop_invalidate_mask,3,0);
        } __VprimaryPorts;
    };

    // TRIVIALLY CONSTRUCTIBLE STATE
    // Anonymous structures to workaround compiler member-count bugs
    struct {
        ::CData/*4:0*/ omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__wb_rd_addr;
        ::CData/*0:0*/ omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__wb_we;
        ::CData/*4:0*/ omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__ex_rs1;
        ::CData/*4:0*/ omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__ex_rs2;
        ::CData/*4:0*/ omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__ex_rd;
        ::CData/*0:0*/ omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__ex_csr_we;
        ::CData/*0:0*/ omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__ex_sub_mode;
        ::CData/*0:0*/ omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__ex_reg_we;
        ::CData/*4:0*/ omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__mem_rd;
        ::CData/*0:0*/ omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__mem_reg_we;
        ::CData/*0:0*/ omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__u_dec__DOT__csr_we;
        ::CData/*4:0*/ omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__wb_rd_addr;
        ::CData/*0:0*/ omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__wb_we;
        ::CData/*4:0*/ omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__ex_rs1;
        ::CData/*4:0*/ omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__ex_rs2;
        ::CData/*4:0*/ omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__ex_rd;
        ::CData/*0:0*/ omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__ex_csr_we;
        ::CData/*0:0*/ omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__ex_sub_mode;
        ::CData/*0:0*/ omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__ex_reg_we;
        ::CData/*4:0*/ omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__mem_rd;
        ::CData/*0:0*/ omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__mem_reg_we;
        ::CData/*0:0*/ omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__u_dec__DOT__csr_we;
        ::CData/*4:0*/ omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__wb_rd_addr;
        ::CData/*0:0*/ omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__wb_we;
        ::CData/*4:0*/ omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__ex_rs1;
        ::CData/*4:0*/ omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__ex_rs2;
        ::CData/*4:0*/ omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__ex_rd;
        ::CData/*0:0*/ omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__ex_csr_we;
        ::CData/*0:0*/ omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__ex_sub_mode;
        ::CData/*0:0*/ omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__ex_reg_we;
        ::CData/*4:0*/ omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__mem_rd;
        ::CData/*0:0*/ omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__mem_reg_we;
        ::CData/*0:0*/ omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__u_dec__DOT__csr_we;
        ::CData/*4:0*/ omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__wb_rd_addr;
        ::CData/*0:0*/ omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__wb_we;
        ::CData/*4:0*/ omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__ex_rs1;
        ::CData/*4:0*/ omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__ex_rs2;
        ::CData/*4:0*/ omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__ex_rd;
        ::CData/*0:0*/ omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__ex_csr_we;
        ::CData/*0:0*/ omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__ex_sub_mode;
        ::CData/*0:0*/ omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__ex_reg_we;
        ::CData/*4:0*/ omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__mem_rd;
        ::CData/*0:0*/ omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__mem_reg_we;
        ::CData/*0:0*/ omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__u_dec__DOT__csr_we;
        ::CData/*0:0*/ __Vtrigprevexpr___TOP__clk__0;
        ::CData/*0:0*/ __Vtrigprevexpr___TOP__rst_n__0;
        ::CData/*0:0*/ __Vtrigprevexpr___TOP__tlb_we__0;
        ::CData/*3:0*/ __Vtrigprevexpr___TOP__tlb_slot__0;
        ::CData/*0:0*/ __Vtrigprevexpr___TOP__cfg_is_jit_code__0;
        ::CData/*0:0*/ __Vtrigprevexpr___TOP__cfg_valid__0;
        ::CData/*1:0*/ __Vtrigprevexpr___TOP__bus_master_id__0;
        ::CData/*0:0*/ __Vtrigprevexpr___TOP__dmem_req_valid__0;
        ::CData/*0:0*/ __Vtrigprevexpr___TOP__dmem_is_write__0;
        ::CData/*0:0*/ __Vtrigprevexpr___TOP__clk__1;
        ::CData/*0:0*/ __Vtrigprevexpr___TOP__rst_n__1;
        ::SData/*11:0*/ omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__ex_csr_addr;
        ::SData/*11:0*/ omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__ex_csr_addr;
        ::SData/*11:0*/ omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__ex_csr_addr;
        ::SData/*11:0*/ omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__ex_csr_addr;
        ::SData/*15:0*/ omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_valid;
        ::SData/*15:0*/ omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_is_jit_code;
        ::SData/*15:0*/ omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__slot_match;
        ::IData/*31:0*/ omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__if_id_inst;
        ::IData/*31:0*/ omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__if_id_inst;
    };
    struct {
        ::IData/*31:0*/ omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__if_id_inst;
        ::IData/*31:0*/ omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__if_id_inst;
        ::VlWide<3>/*64:0*/ __Vdfg_Regularize_756;
        ::VlWide<3>/*64:0*/ __Vdfg_Regularize_757;
        ::VlWide<3>/*64:0*/ __Vdfg_Regularize_759;
        ::VlWide<3>/*64:0*/ __Vdfg_Regularize_760;
        ::VlWide<3>/*64:0*/ __Vdfg_Regularize_762;
        ::VlWide<3>/*64:0*/ __Vdfg_Regularize_763;
        ::VlWide<3>/*64:0*/ __Vdfg_Regularize_765;
        ::VlWide<3>/*64:0*/ __Vdfg_Regularize_766;
        ::QData/*63:0*/ omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__wb_rd_data;
        ::QData/*63:0*/ omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__pc_reg;
        ::QData/*63:0*/ omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__ex_op_a_raw;
        ::QData/*63:0*/ omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__ex_op_b_raw;
        ::QData/*63:0*/ omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__mem_alu_res;
        ::QData/*63:0*/ omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__fwd_a;
        ::QData/*63:0*/ omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__u_core__DOT__u_isa_ext__DOT__mem_mode_reg;
        ::QData/*63:0*/ omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__wb_rd_data;
        ::QData/*63:0*/ omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__pc_reg;
        ::QData/*63:0*/ omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__ex_op_a_raw;
        ::QData/*63:0*/ omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__ex_op_b_raw;
        ::QData/*63:0*/ omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__mem_alu_res;
        ::QData/*63:0*/ omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__fwd_a;
        ::QData/*63:0*/ omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__u_core__DOT__u_isa_ext__DOT__mem_mode_reg;
        ::QData/*63:0*/ omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__wb_rd_data;
        ::QData/*63:0*/ omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__pc_reg;
        ::QData/*63:0*/ omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__ex_op_a_raw;
        ::QData/*63:0*/ omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__ex_op_b_raw;
        ::QData/*63:0*/ omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__mem_alu_res;
        ::QData/*63:0*/ omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__fwd_a;
        ::QData/*63:0*/ omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__u_core__DOT__u_isa_ext__DOT__mem_mode_reg;
        ::QData/*63:0*/ omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__wb_rd_data;
        ::QData/*63:0*/ omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__pc_reg;
        ::QData/*63:0*/ omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__ex_op_a_raw;
        ::QData/*63:0*/ omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__ex_op_b_raw;
        ::QData/*63:0*/ omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__mem_alu_res;
        ::QData/*63:0*/ omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__fwd_a;
        ::QData/*63:0*/ omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__u_core__DOT__u_isa_ext__DOT__mem_mode_reg;
        ::QData/*51:0*/ __Vtrigprevexpr___TOP__cfg_gva_vpn__0;
        ::QData/*51:0*/ __Vtrigprevexpr___TOP__cfg_hpa_ppn__0;
        ::QData/*63:0*/ __Vtrigprevexpr___TOP__dmem_guest_vaddr__0;
        ::QData/*63:0*/ __Vtrigprevexpr___TOP__dmem_wdata__0;
        ::VlUnpacked<::QData/*63:0*/, 32> omnibus_quad_cluster__DOT__gen_cores__BRA__3__KET____DOT__u_core__DOT__gpr;
        ::VlUnpacked<::QData/*63:0*/, 32> omnibus_quad_cluster__DOT__gen_cores__BRA__2__KET____DOT__u_core__DOT__gpr;
        ::VlUnpacked<::QData/*63:0*/, 32> omnibus_quad_cluster__DOT__gen_cores__BRA__1__KET____DOT__u_core__DOT__gpr;
        ::VlUnpacked<::QData/*63:0*/, 32> omnibus_quad_cluster__DOT__gen_cores__BRA__0__KET____DOT__u_core__DOT__gpr;
        ::VlUnpacked<::QData/*51:0*/, 16> omnibus_quad_cluster__DOT__u_cluster_mmu__DOT__tlb_gva_vpn;
        ::VlUnpacked<::QData/*63:0*/, 1> __VstlTriggered;
        ::VlUnpacked<::QData/*63:0*/, 2> __VicoTriggered;
        ::VlUnpacked<::QData/*63:0*/, 1> __VactTriggered;
        ::VlUnpacked<::QData/*63:0*/, 1> __VnbaTriggered;
    };

    // INTERNAL VARIABLES
    Vomnibus_quad_cluster__Syms* vlSymsp;
    const char* vlNamep;

    // CONSTRUCTORS
    Vomnibus_quad_cluster___024root(Vomnibus_quad_cluster__Syms* symsp, const char* namep);
    ~Vomnibus_quad_cluster___024root();
    VL_UNCOPYABLE(Vomnibus_quad_cluster___024root);
    VL_UNMOVABLE(Vomnibus_quad_cluster___024root);

    // INTERNAL METHODS
};


#endif  // guard
