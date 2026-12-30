// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design internal header
// See Vomnibus_vector_bridge.h for the primary calling header

#ifndef VERILATED_VOMNIBUS_VECTOR_BRIDGE___024ROOT_H_
#define VERILATED_VOMNIBUS_VECTOR_BRIDGE___024ROOT_H_  // guard

#include "verilated.h"


class Vomnibus_vector_bridge__Syms;

class alignas(VL_CACHE_LINE_BYTES) Vomnibus_vector_bridge___024root final {
  public:

    // TOP LEVEL PORTS
    union {
        struct {
            VL_IN8(clk,0,0);
            VL_IN8(rst_n,0,0);
            VL_IN8(vreg_we,0,0);
            VL_IN8(guest_isa_mode,1,0);
            VL_IN8(guest_vreg_idx,4,0);
            VL_INW(guest_vreg_wdata,255,0,8);
            VL_OUTW(guest_vreg_rdata,255,0,8);
            VL_OUT8(rvv_vreg_addr,4,0);
            VL_OUT8(rvv_vreg_we,0,0);
            VL_OUTW(rvv_vreg_wdata,511,0,16);
            VL_OUT64(rvv_byte_mask,63,0);
            VL_INW(rvv_vreg_rdata,511,0,16);
        } __VprimaryPorts;
    };

    // TRIVIALLY CONSTRUCTIBLE STATE
    ::CData/*0:0*/ __Vtrigprevexpr___TOP__clk__0;
    ::CData/*0:0*/ __Vtrigprevexpr___TOP__rst_n__0;
    ::CData/*0:0*/ __Vtrigprevexpr___TOP__vreg_we__0;
    ::CData/*1:0*/ __Vtrigprevexpr___TOP__guest_isa_mode__0;
    ::CData/*4:0*/ __Vtrigprevexpr___TOP__guest_vreg_idx__0;
    ::VlWide<8>/*255:0*/ __Vtrigprevexpr___TOP__guest_vreg_wdata__0;
    ::VlWide<16>/*511:0*/ __Vtrigprevexpr___TOP__rvv_vreg_rdata__0;
    ::VlUnpacked<::QData/*63:0*/, 1> __VstlTriggered;
    ::VlUnpacked<::QData/*63:0*/, 2> __VicoTriggered;

    // INTERNAL VARIABLES
    Vomnibus_vector_bridge__Syms* vlSymsp;
    const char* vlNamep;

    // CONSTRUCTORS
    Vomnibus_vector_bridge___024root(Vomnibus_vector_bridge__Syms* symsp, const char* namep);
    ~Vomnibus_vector_bridge___024root();
    VL_UNCOPYABLE(Vomnibus_vector_bridge___024root);
    VL_UNMOVABLE(Vomnibus_vector_bridge___024root);

    // INTERNAL METHODS
};


#endif  // guard
