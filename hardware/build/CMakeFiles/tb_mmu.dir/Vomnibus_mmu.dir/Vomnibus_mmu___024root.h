// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design internal header
// See Vomnibus_mmu.h for the primary calling header

#ifndef VERILATED_VOMNIBUS_MMU___024ROOT_H_
#define VERILATED_VOMNIBUS_MMU___024ROOT_H_  // guard

#include "verilated.h"


class Vomnibus_mmu__Syms;

class alignas(VL_CACHE_LINE_BYTES) Vomnibus_mmu___024root final {
  public:

    // TOP LEVEL PORTS
    union {
        struct {
            VL_IN8(clk,0,0);
            VL_IN8(rst_n,0,0);
            VL_IN8(tlb_we,0,0);
            VL_IN8(tlb_slot,3,0);
            VL_IN64(cfg_gva_vpn,51,0);
            VL_IN64(cfg_hpa_ppn,51,0);
            VL_IN8(cfg_is_jit_code,0,0);
            VL_IN8(cfg_valid,0,0);
            VL_IN8(mem_req_valid,0,0);
            VL_IN8(mem_is_write,0,0);
            VL_IN64(guest_vaddr,63,0);
            VL_OUT8(tlb_hit,0,0);
            VL_OUT64(host_paddr,63,0);
            VL_OUT8(smc_trap_valid,0,0);
            VL_OUT64(smc_trap_gpa,63,0);
        } __VprimaryPorts;
    };

    // TRIVIALLY CONSTRUCTIBLE STATE
    ::CData/*0:0*/ __Vtrigprevexpr___TOP__clk__0;
    ::CData/*0:0*/ __Vtrigprevexpr___TOP__rst_n__0;
    ::CData/*0:0*/ __Vtrigprevexpr___TOP__tlb_we__0;
    ::CData/*3:0*/ __Vtrigprevexpr___TOP__tlb_slot__0;
    ::CData/*0:0*/ __Vtrigprevexpr___TOP__cfg_is_jit_code__0;
    ::CData/*0:0*/ __Vtrigprevexpr___TOP__cfg_valid__0;
    ::CData/*0:0*/ __Vtrigprevexpr___TOP__mem_req_valid__0;
    ::CData/*0:0*/ __Vtrigprevexpr___TOP__mem_is_write__0;
    ::CData/*0:0*/ __Vtrigprevexpr___TOP__clk__1;
    ::CData/*0:0*/ __Vtrigprevexpr___TOP__rst_n__1;
    ::SData/*15:0*/ omnibus_mmu__DOT__tlb_valid;
    ::SData/*15:0*/ omnibus_mmu__DOT__tlb_is_jit_code;
    ::SData/*15:0*/ omnibus_mmu__DOT__slot_match;
    ::QData/*51:0*/ __Vtrigprevexpr___TOP__cfg_gva_vpn__0;
    ::QData/*51:0*/ __Vtrigprevexpr___TOP__cfg_hpa_ppn__0;
    ::QData/*63:0*/ __Vtrigprevexpr___TOP__guest_vaddr__0;
    ::VlUnpacked<::QData/*51:0*/, 16> omnibus_mmu__DOT__tlb_gva_vpn;
    ::VlUnpacked<::QData/*51:0*/, 16> omnibus_mmu__DOT__tlb_hpa_ppn;
    ::VlUnpacked<::QData/*63:0*/, 1> __VstlTriggered;
    ::VlUnpacked<::QData/*63:0*/, 2> __VicoTriggered;
    ::VlUnpacked<::QData/*63:0*/, 1> __VactTriggered;
    ::VlUnpacked<::QData/*63:0*/, 1> __VnbaTriggered;

    // INTERNAL VARIABLES
    Vomnibus_mmu__Syms* vlSymsp;
    const char* vlNamep;

    // CONSTRUCTORS
    Vomnibus_mmu___024root(Vomnibus_mmu__Syms* symsp, const char* namep);
    ~Vomnibus_mmu___024root();
    VL_UNCOPYABLE(Vomnibus_mmu___024root);
    VL_UNMOVABLE(Vomnibus_mmu___024root);

    // INTERNAL METHODS
};


#endif  // guard
