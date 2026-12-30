// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design internal header
// See Vomnibus_soc.h for the primary calling header

#ifndef VERILATED_VOMNIBUS_SOC___024ROOT_H_
#define VERILATED_VOMNIBUS_SOC___024ROOT_H_  // guard

#include "verilated.h"


class Vomnibus_soc__Syms;

class alignas(VL_CACHE_LINE_BYTES) Vomnibus_soc___024root final {
  public:

    // TOP LEVEL PORTS
    union {
        struct {
            VL_IN8(clk,0,0);
            VL_IN8(rst_n,0,0);
            VL_IN8(active_guest_isa,1,0);
            VL_IN(imem_rdata,31,0);
            VL_OUT64(imem_addr,63,0);
            VL_IN8(tlb_we,0,0);
            VL_IN8(tlb_slot,3,0);
            VL_IN64(cfg_gva_vpn,51,0);
            VL_IN64(cfg_hpa_ppn,51,0);
            VL_IN8(cfg_is_jit_code,0,0);
            VL_IN8(cfg_valid,0,0);
            VL_IN8(dmem_req_valid,0,0);
            VL_IN8(dmem_is_write,0,0);
            VL_IN64(dmem_guest_vaddr,63,0);
            VL_IN64(dmem_wdata,63,0);
            VL_OUT8(smc_irq_pending,0,0);
            VL_OUT64(smc_fault_gpa,63,0);
            VL_OUT8(mmio_virtio_sel,0,0);
            VL_OUT8(mmio_applesmc_sel,0,0);
            VL_OUT8(mmio_boner_sel,0,0);
            VL_OUT(boner_mmio_rdata,31,0);
            VL_OUT64(translated_hpa,63,0);
            VL_OUT8(tso_memory_en,0,0);
            VL_OUT64(wb_rd_data,63,0);
            VL_OUT8(wb_rd_addr,4,0);
            VL_OUT8(wb_we,0,0);
        } __VprimaryPorts;
    };

    // TRIVIALLY CONSTRUCTIBLE STATE
    // Anonymous structures to workaround compiler member-count bugs
    struct {
        ::CData/*0:0*/ omnibus_soc__DOT__u_boner_mmio__DOT__s_axi_bvalid;
        ::CData/*0:0*/ omnibus_soc__DOT__u_boner_mmio__DOT__s_axi_rvalid;
        ::CData/*0:0*/ omnibus_soc__DOT__u_boner_mmio__DOT__soft_rst_n;
        ::CData/*0:0*/ omnibus_soc__DOT__u_boner_mmio__DOT__snoop_sticky;
        ::CData/*0:0*/ omnibus_soc__DOT__u_boner_mmio__DOT__host_l1_we_pulse;
        ::CData/*3:0*/ omnibus_soc__DOT__u_boner_mmio__DOT__irq_reg;
        ::CData/*3:0*/ omnibus_soc__DOT__u_boner_mmio__DOT__dma_core_mask;
        ::CData/*7:0*/ omnibus_soc__DOT__u_boner_mmio__DOT__dma_sram_widx;
        ::CData/*4:0*/ omnibus_soc__DOT__u_boner_mmio__DOT__dma_dst_vreg_base;
        ::CData/*4:0*/ omnibus_soc__DOT__u_boner_mmio__DOT__last_vreg_idx;
        ::CData/*0:0*/ omnibus_soc__DOT__u_boner_mmio__DOT__dma_start_pulse;
        ::CData/*0:0*/ omnibus_soc__DOT__u_boner_mmio__DOT__dma_done_sticky;
        ::CData/*0:0*/ omnibus_soc__DOT__u_boner_mmio__DOT____Vcellinp__u_dma_2sat__rst_n;
        ::CData/*0:0*/ omnibus_soc__DOT__u_boner_mmio__DOT__aw_fire;
        ::CData/*0:0*/ omnibus_soc__DOT__u_boner_mmio__DOT__ar_fire;
        ::CData/*3:0*/ omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__l1_req_grant;
        ::CData/*0:0*/ omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__snoop_valid;
        ::CData/*1:0*/ omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__rr_ptr;
        ::CData/*1:0*/ omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__grant_idx;
        ::CData/*0:0*/ omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__any_req;
        ::CData/*0:0*/ omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__gen_cluster_cores__BRA__3__KET____DOT__u_core__DOT____VlemCall_8__eval_3sat;
        ::CData/*0:0*/ omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__gen_cluster_cores__BRA__3__KET____DOT__u_core__DOT__halted;
        ::CData/*7:0*/ omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__gen_cluster_cores__BRA__3__KET____DOT__u_core__DOT__vload_widx;
        ::CData/*0:0*/ omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__gen_cluster_cores__BRA__2__KET____DOT__u_core__DOT____VlemCall_8__eval_3sat;
        ::CData/*0:0*/ omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__gen_cluster_cores__BRA__2__KET____DOT__u_core__DOT__halted;
        ::CData/*7:0*/ omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__gen_cluster_cores__BRA__2__KET____DOT__u_core__DOT__vload_widx;
        ::CData/*0:0*/ omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__gen_cluster_cores__BRA__1__KET____DOT__u_core__DOT____VlemCall_8__eval_3sat;
        ::CData/*0:0*/ omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__gen_cluster_cores__BRA__1__KET____DOT__u_core__DOT__halted;
        ::CData/*7:0*/ omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__gen_cluster_cores__BRA__1__KET____DOT__u_core__DOT__vload_widx;
        ::CData/*0:0*/ omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__gen_cluster_cores__BRA__0__KET____DOT__u_core__DOT____VlemCall_8__eval_3sat;
        ::CData/*0:0*/ omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__gen_cluster_cores__BRA__0__KET____DOT__u_core__DOT__halted;
        ::CData/*7:0*/ omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__gen_cluster_cores__BRA__0__KET____DOT__u_core__DOT__vload_widx;
        ::CData/*0:0*/ omnibus_soc__DOT__u_boner_mmio__DOT__u_dma_2sat__DOT__dma_done;
        ::CData/*0:0*/ omnibus_soc__DOT__u_boner_mmio__DOT__u_dma_2sat__DOT__vreg_wr_en;
        ::CData/*4:0*/ omnibus_soc__DOT__u_boner_mmio__DOT__u_dma_2sat__DOT__vreg_wr_idx;
        ::CData/*1:0*/ omnibus_soc__DOT__u_boner_mmio__DOT__u_dma_2sat__DOT__state;
        ::CData/*4:0*/ omnibus_soc__DOT__u_boner_mmio__DOT__u_dma_2sat__DOT__cur_vreg;
        ::CData/*2:0*/ omnibus_soc__DOT__u_boner_mmio__DOT__u_dma_2sat__DOT__lane_cnt;
        ::CData/*4:0*/ omnibus_soc__DOT__u_cpu__DOT__ex_rs1;
        ::CData/*4:0*/ omnibus_soc__DOT__u_cpu__DOT__ex_rs2;
        ::CData/*4:0*/ omnibus_soc__DOT__u_cpu__DOT__ex_rd;
        ::CData/*0:0*/ omnibus_soc__DOT__u_cpu__DOT__ex_csr_we;
        ::CData/*0:0*/ omnibus_soc__DOT__u_cpu__DOT__ex_sub_mode;
        ::CData/*0:0*/ omnibus_soc__DOT__u_cpu__DOT__ex_reg_we;
        ::CData/*4:0*/ omnibus_soc__DOT__u_cpu__DOT__mem_rd;
        ::CData/*0:0*/ omnibus_soc__DOT__u_cpu__DOT__mem_reg_we;
        ::CData/*0:0*/ omnibus_soc__DOT__u_cpu__DOT__u_dec__DOT__csr_we;
        ::CData/*6:0*/ __Vdfg_Regularize_740;
        ::CData/*6:0*/ __Vdfg_Regularize_741;
        ::CData/*6:0*/ __Vdfg_Regularize_742;
        ::CData/*6:0*/ __Vdfg_Regularize_743;
        ::CData/*4:0*/ __Vdfg_Regularize_744;
        ::CData/*4:0*/ __Vdfg_Regularize_745;
        ::CData/*4:0*/ __Vdfg_Regularize_746;
        ::CData/*4:0*/ __Vdfg_Regularize_747;
        ::CData/*2:0*/ __Vdfg_Regularize_748;
        ::CData/*2:0*/ __Vdfg_Regularize_749;
        ::CData/*2:0*/ __Vdfg_Regularize_750;
        ::CData/*2:0*/ __Vdfg_Regularize_751;
        ::CData/*4:0*/ __Vdfg_Regularize_752;
        ::CData/*4:0*/ __Vdfg_Regularize_753;
        ::CData/*4:0*/ __Vdfg_Regularize_754;
        ::CData/*4:0*/ __Vdfg_Regularize_755;
        ::CData/*4:0*/ __Vdfg_Regularize_760;
    };
    struct {
        ::CData/*4:0*/ __Vdfg_Regularize_761;
        ::CData/*4:0*/ __Vdfg_Regularize_762;
        ::CData/*4:0*/ __Vdfg_Regularize_763;
        ::CData/*3:0*/ __Vdfg_Regularize_764;
        ::CData/*1:0*/ __Vdfg_Regularize_765;
        ::CData/*1:0*/ __Vdfg_Regularize_766;
        ::CData/*1:0*/ __Vdfg_Regularize_767;
        ::CData/*1:0*/ __Vdfg_Regularize_768;
        ::CData/*1:0*/ __Vdfg_Regularize_769;
        ::CData/*0:0*/ __Vdfg_Regularize_770;
        ::CData/*0:0*/ __Vdfg_Regularize_772;
        ::CData/*0:0*/ __Vdfg_Regularize_773;
        ::CData/*0:0*/ __Vdfg_Regularize_774;
        ::CData/*0:0*/ __Vdfg_Regularize_775;
        ::CData/*1:0*/ __Vdfg_Regularize_776;
        ::CData/*7:0*/ __Vdfg_Regularize_777;
        ::CData/*1:0*/ __Vdly__omnibus_soc__DOT__u_boner_mmio__DOT__u_dma_2sat__DOT__state_67;
        ::CData/*7:0*/ __Vdly_Dim0__omnibus_soc__DOT__u_boner_mmio__DOT__dma_sram_77;
        ::CData/*0:0*/ __Vdly_Set__omnibus_soc__DOT__u_boner_mmio__DOT__dma_sram_78;
        ::CData/*0:0*/ __Vtrigprevexpr___TOP__clk__0;
        ::CData/*0:0*/ __Vtrigprevexpr___TOP__rst_n__0;
        ::CData/*1:0*/ __Vtrigprevexpr___TOP__active_guest_isa__0;
        ::CData/*0:0*/ __Vtrigprevexpr___TOP__tlb_we__0;
        ::CData/*3:0*/ __Vtrigprevexpr___TOP__tlb_slot__0;
        ::CData/*0:0*/ __Vtrigprevexpr___TOP__cfg_is_jit_code__0;
        ::CData/*0:0*/ __Vtrigprevexpr___TOP__cfg_valid__0;
        ::CData/*0:0*/ __Vtrigprevexpr___TOP__dmem_req_valid__0;
        ::CData/*0:0*/ __Vtrigprevexpr___TOP__dmem_is_write__0;
        ::CData/*0:0*/ __Vtrigprevexpr___TOP__clk__1;
        ::CData/*0:0*/ __Vtrigprevexpr___TOP__rst_n__1;
        ::CData/*0:0*/ __Vtrigprevexpr___TOP__omnibus_soc__DOT__u_boner_mmio__DOT____Vcellinp__u_dma_2sat__rst_n__0;
        ::SData/*15:0*/ omnibus_soc__DOT__u_boner_mmio__DOT__dma_base_addr;
        ::SData/*15:0*/ omnibus_soc__DOT__u_boner_mmio__DOT__dma_edge_count;
        ::SData/*15:0*/ omnibus_soc__DOT__u_boner_mmio__DOT__u_dma_2sat__DOT__edges_streamed;
        ::SData/*15:0*/ omnibus_soc__DOT__u_boner_mmio__DOT__u_dma_2sat__DOT__cur_addr;
        ::SData/*15:0*/ omnibus_soc__DOT__u_boner_mmio__DOT__u_dma_2sat__DOT__rem_edges;
        ::SData/*11:0*/ omnibus_soc__DOT__u_cpu__DOT__ex_csr_addr;
        ::SData/*15:0*/ omnibus_soc__DOT__u_mmu__DOT__tlb_valid;
        ::SData/*15:0*/ omnibus_soc__DOT__u_mmu__DOT__tlb_is_jit_code;
        ::SData/*15:0*/ omnibus_soc__DOT__u_mmu__DOT__slot_match;
        ::SData/*11:0*/ __Vdfg_Regularize_756;
        ::SData/*11:0*/ __Vdfg_Regularize_757;
        ::SData/*11:0*/ __Vdfg_Regularize_758;
        ::SData/*11:0*/ __Vdfg_Regularize_759;
        ::SData/*15:0*/ __Vdly__omnibus_soc__DOT__u_boner_mmio__DOT__u_dma_2sat__DOT__cur_addr_74;
        ::IData/*31:0*/ omnibus_soc__DOT__u_boner_mmio__DOT__host_l1_addr_lo;
        ::IData/*31:0*/ omnibus_soc__DOT__u_boner_mmio__DOT__host_l1_wdata_lo;
        ::IData/*31:0*/ omnibus_soc__DOT__u_boner_mmio__DOT__host_l1_wdata_hi;
        ::IData/*31:0*/ omnibus_soc__DOT__u_boner_mmio__DOT__mem_rd_data;
        ::VlWide<8>/*255:0*/ omnibus_soc__DOT__u_boner_mmio__DOT__last_vreg_data;
        ::IData/*31:0*/ omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__m;
        ::VlWide<8>/*255:0*/ omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__gen_cluster_cores__BRA__3__KET____DOT__u_core__DOT__next_trues;
        ::VlWide<8>/*255:0*/ omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__gen_cluster_cores__BRA__3__KET____DOT__u_core__DOT__next_falses;
        ::VlWide<8>/*255:0*/ omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__gen_cluster_cores__BRA__3__KET____DOT__u_core__DOT__z_advanced;
        ::VlWide<8>/*255:0*/ omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__gen_cluster_cores__BRA__2__KET____DOT__u_core__DOT__next_trues;
        ::VlWide<8>/*255:0*/ omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__gen_cluster_cores__BRA__2__KET____DOT__u_core__DOT__next_falses;
        ::VlWide<8>/*255:0*/ omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__gen_cluster_cores__BRA__2__KET____DOT__u_core__DOT__z_advanced;
        ::VlWide<8>/*255:0*/ omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__gen_cluster_cores__BRA__1__KET____DOT__u_core__DOT__next_trues;
        ::VlWide<8>/*255:0*/ omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__gen_cluster_cores__BRA__1__KET____DOT__u_core__DOT__next_falses;
        ::VlWide<8>/*255:0*/ omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__gen_cluster_cores__BRA__1__KET____DOT__u_core__DOT__z_advanced;
        ::VlWide<8>/*255:0*/ omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__gen_cluster_cores__BRA__0__KET____DOT__u_core__DOT__next_trues;
        ::VlWide<8>/*255:0*/ omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__gen_cluster_cores__BRA__0__KET____DOT__u_core__DOT__next_falses;
        ::VlWide<8>/*255:0*/ omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__gen_cluster_cores__BRA__0__KET____DOT__u_core__DOT__z_advanced;
        ::VlWide<8>/*255:0*/ omnibus_soc__DOT__u_boner_mmio__DOT__u_dma_2sat__DOT__vreg_wr_data;
    };
    struct {
        ::VlWide<8>/*255:0*/ omnibus_soc__DOT__u_boner_mmio__DOT__u_dma_2sat__DOT__pack_buf;
        ::VlWide<8>/*255:0*/ omnibus_soc__DOT__u_boner_mmio__DOT__u_dma_2sat__DOT__unnamedblk1__DOT__next_buf;
        ::IData/*31:0*/ omnibus_soc__DOT__u_cpu__DOT__if_id_inst;
        ::VlWide<3>/*64:0*/ __Vdfg_Regularize_781;
        ::VlWide<3>/*64:0*/ __Vdfg_Regularize_782;
        ::IData/*31:0*/ __Vdly_Val__omnibus_soc__DOT__u_boner_mmio__DOT__dma_sram_76;
        ::IData/*31:0*/ __Vtrigprevexpr___TOP__imem_rdata__0;
        ::QData/*63:0*/ omnibus_soc__DOT__u_boner_mmio__DOT__last_snoop_addr;
        ::QData/*63:0*/ omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__snoop_addr;
        ::QData/*63:0*/ omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__sel_addr;
        ::QData/*63:0*/ omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__gen_cluster_cores__BRA__3__KET____DOT__u_core__DOT____VlemCall_9__bdb_delta_pack;
        ::QData/*63:0*/ omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__gen_cluster_cores__BRA__3__KET____DOT__u_core__DOT__pc;
        ::QData/*63:0*/ omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__gen_cluster_cores__BRA__3__KET____DOT__u_core__DOT__mepc;
        ::QData/*63:0*/ omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__gen_cluster_cores__BRA__3__KET____DOT__u_core__DOT__mcause;
        ::QData/*63:0*/ omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__gen_cluster_cores__BRA__3__KET____DOT__u_core__DOT__mtvec;
        ::QData/*63:0*/ omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__gen_cluster_cores__BRA__3__KET____DOT__u_core__DOT__ix_advanced;
        ::QData/*63:0*/ omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__gen_cluster_cores__BRA__2__KET____DOT__u_core__DOT____VlemCall_9__bdb_delta_pack;
        ::QData/*63:0*/ omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__gen_cluster_cores__BRA__2__KET____DOT__u_core__DOT__pc;
        ::QData/*63:0*/ omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__gen_cluster_cores__BRA__2__KET____DOT__u_core__DOT__mepc;
        ::QData/*63:0*/ omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__gen_cluster_cores__BRA__2__KET____DOT__u_core__DOT__mcause;
        ::QData/*63:0*/ omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__gen_cluster_cores__BRA__2__KET____DOT__u_core__DOT__mtvec;
        ::QData/*63:0*/ omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__gen_cluster_cores__BRA__2__KET____DOT__u_core__DOT__ix_advanced;
        ::QData/*63:0*/ omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__gen_cluster_cores__BRA__1__KET____DOT__u_core__DOT____VlemCall_9__bdb_delta_pack;
        ::QData/*63:0*/ omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__gen_cluster_cores__BRA__1__KET____DOT__u_core__DOT__pc;
        ::QData/*63:0*/ omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__gen_cluster_cores__BRA__1__KET____DOT__u_core__DOT__mepc;
        ::QData/*63:0*/ omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__gen_cluster_cores__BRA__1__KET____DOT__u_core__DOT__mcause;
        ::QData/*63:0*/ omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__gen_cluster_cores__BRA__1__KET____DOT__u_core__DOT__mtvec;
        ::QData/*63:0*/ omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__gen_cluster_cores__BRA__1__KET____DOT__u_core__DOT__ix_advanced;
        ::QData/*63:0*/ omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__gen_cluster_cores__BRA__0__KET____DOT__u_core__DOT____VlemCall_9__bdb_delta_pack;
        ::QData/*63:0*/ omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__gen_cluster_cores__BRA__0__KET____DOT__u_core__DOT__pc;
        ::QData/*63:0*/ omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__gen_cluster_cores__BRA__0__KET____DOT__u_core__DOT__mepc;
        ::QData/*63:0*/ omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__gen_cluster_cores__BRA__0__KET____DOT__u_core__DOT__mcause;
        ::QData/*63:0*/ omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__gen_cluster_cores__BRA__0__KET____DOT__u_core__DOT__mtvec;
        ::QData/*63:0*/ omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__gen_cluster_cores__BRA__0__KET____DOT__u_core__DOT__ix_advanced;
        ::QData/*63:0*/ omnibus_soc__DOT__u_cpu__DOT__pc_reg;
        ::QData/*63:0*/ omnibus_soc__DOT__u_cpu__DOT__ex_op_a_raw;
        ::QData/*63:0*/ omnibus_soc__DOT__u_cpu__DOT__ex_op_b_raw;
        ::QData/*63:0*/ omnibus_soc__DOT__u_cpu__DOT__mem_alu_res;
        ::QData/*63:0*/ omnibus_soc__DOT__u_cpu__DOT__fwd_a;
        ::QData/*63:0*/ omnibus_soc__DOT__u_cpu__DOT__u_core__DOT__u_isa_ext__DOT__mem_mode_reg;
        ::QData/*51:0*/ __Vtrigprevexpr___TOP__cfg_gva_vpn__0;
        ::QData/*51:0*/ __Vtrigprevexpr___TOP__cfg_hpa_ppn__0;
        ::QData/*63:0*/ __Vtrigprevexpr___TOP__dmem_guest_vaddr__0;
        ::QData/*63:0*/ __Vtrigprevexpr___TOP__dmem_wdata__0;
        ::VlUnpacked<::IData/*31:0*/, 256> omnibus_soc__DOT__u_boner_mmio__DOT__dma_sram;
        ::VlUnpacked<::QData/*63:0*/, 256> omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__shared_l1;
        ::VlUnpacked<::QData/*63:0*/, 32> omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__gen_cluster_cores__BRA__3__KET____DOT__u_core__DOT__regs;
        ::VlUnpacked<::VlWide<8>/*255:0*/, 32> omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__gen_cluster_cores__BRA__3__KET____DOT__u_core__DOT__vregs;
        ::VlUnpacked<::IData/*31:0*/, 256> omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__gen_cluster_cores__BRA__3__KET____DOT__u_core__DOT__imem;
        ::VlUnpacked<::IData/*31:0*/, 256> omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__gen_cluster_cores__BRA__3__KET____DOT__u_core__DOT__dmem;
        ::VlUnpacked<::QData/*63:0*/, 32> omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__gen_cluster_cores__BRA__2__KET____DOT__u_core__DOT__regs;
        ::VlUnpacked<::VlWide<8>/*255:0*/, 32> omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__gen_cluster_cores__BRA__2__KET____DOT__u_core__DOT__vregs;
        ::VlUnpacked<::IData/*31:0*/, 256> omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__gen_cluster_cores__BRA__2__KET____DOT__u_core__DOT__imem;
        ::VlUnpacked<::IData/*31:0*/, 256> omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__gen_cluster_cores__BRA__2__KET____DOT__u_core__DOT__dmem;
        ::VlUnpacked<::QData/*63:0*/, 32> omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__gen_cluster_cores__BRA__1__KET____DOT__u_core__DOT__regs;
        ::VlUnpacked<::VlWide<8>/*255:0*/, 32> omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__gen_cluster_cores__BRA__1__KET____DOT__u_core__DOT__vregs;
        ::VlUnpacked<::IData/*31:0*/, 256> omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__gen_cluster_cores__BRA__1__KET____DOT__u_core__DOT__imem;
        ::VlUnpacked<::IData/*31:0*/, 256> omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__gen_cluster_cores__BRA__1__KET____DOT__u_core__DOT__dmem;
        ::VlUnpacked<::QData/*63:0*/, 32> omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__gen_cluster_cores__BRA__0__KET____DOT__u_core__DOT__regs;
        ::VlUnpacked<::VlWide<8>/*255:0*/, 32> omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__gen_cluster_cores__BRA__0__KET____DOT__u_core__DOT__vregs;
        ::VlUnpacked<::IData/*31:0*/, 256> omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__gen_cluster_cores__BRA__0__KET____DOT__u_core__DOT__imem;
        ::VlUnpacked<::IData/*31:0*/, 256> omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__gen_cluster_cores__BRA__0__KET____DOT__u_core__DOT__dmem;
        ::VlUnpacked<::QData/*63:0*/, 32> omnibus_soc__DOT__u_cpu__DOT__gpr;
        ::VlUnpacked<::QData/*51:0*/, 16> omnibus_soc__DOT__u_mmu__DOT__tlb_gva_vpn;
    };
    struct {
        ::VlUnpacked<::QData/*51:0*/, 16> omnibus_soc__DOT__u_mmu__DOT__tlb_hpa_ppn;
        ::VlUnpacked<::QData/*63:0*/, 1> __VstlTriggered;
        ::VlUnpacked<::QData/*63:0*/, 2> __VicoTriggered;
        ::VlUnpacked<::QData/*63:0*/, 1> __VactTriggered;
        ::VlUnpacked<::QData/*63:0*/, 1> __VnbaTriggered;
    };

    // NOT TRIVIALLY CONSTRUCTIBLE STATE
    union {
        struct {
            ::VlNBACommitQueue<::VlUnpacked<::QData/*63:0*/, 256>, false, ::QData/*63:0*/, 1> __Vdly_CommitQueue__omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__shared_l1_43;
        } __Vnontrivs;
    };

    // INTERNAL VARIABLES
    Vomnibus_soc__Syms* vlSymsp;
    const char* vlNamep;

    // CONSTRUCTORS
    Vomnibus_soc___024root(Vomnibus_soc__Syms* symsp, const char* namep);
    ~Vomnibus_soc___024root();
    VL_UNCOPYABLE(Vomnibus_soc___024root);
    VL_UNMOVABLE(Vomnibus_soc___024root);

    // INTERNAL METHODS
};


#endif  // guard
