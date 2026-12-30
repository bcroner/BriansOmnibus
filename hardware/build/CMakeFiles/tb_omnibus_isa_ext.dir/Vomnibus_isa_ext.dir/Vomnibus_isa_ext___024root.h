// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design internal header
// See Vomnibus_isa_ext.h for the primary calling header

#ifndef VERILATED_VOMNIBUS_ISA_EXT___024ROOT_H_
#define VERILATED_VOMNIBUS_ISA_EXT___024ROOT_H_  // guard

#include "verilated.h"


class Vomnibus_isa_ext__Syms;

class alignas(VL_CACHE_LINE_BYTES) Vomnibus_isa_ext___024root final {
  public:

    // TOP LEVEL PORTS
    union {
        struct {
            VL_IN8(clk,0,0);
            VL_IN8(rst_n,0,0);
            VL_IN8(csr_we,0,0);
            VL_IN8(flag_update_en,0,0);
            VL_IN16(csr_addr,11,0);
            VL_IN64(csr_wdata,63,0);
            VL_OUT64(csr_rdata,63,0);
            VL_IN8(alu_zero,0,0);
            VL_IN8(alu_sign,0,0);
            VL_IN8(alu_carry,0,0);
            VL_IN8(alu_overflow,0,0);
            VL_OUT8(tso_mode_active,0,0);
        } __VprimaryPorts;
    };

    // TRIVIALLY CONSTRUCTIBLE STATE
    ::CData/*0:0*/ __Vtrigprevexpr___TOP__clk__0;
    ::CData/*0:0*/ __Vtrigprevexpr___TOP__rst_n__0;
    ::CData/*0:0*/ __Vtrigprevexpr___TOP__csr_we__0;
    ::CData/*0:0*/ __Vtrigprevexpr___TOP__flag_update_en__0;
    ::CData/*0:0*/ __Vtrigprevexpr___TOP__alu_zero__0;
    ::CData/*0:0*/ __Vtrigprevexpr___TOP__alu_sign__0;
    ::CData/*0:0*/ __Vtrigprevexpr___TOP__alu_carry__0;
    ::CData/*0:0*/ __Vtrigprevexpr___TOP__alu_overflow__0;
    ::CData/*0:0*/ __Vtrigprevexpr___TOP__clk__1;
    ::CData/*0:0*/ __Vtrigprevexpr___TOP__rst_n__1;
    ::SData/*11:0*/ __Vtrigprevexpr___TOP__csr_addr__0;
    ::QData/*63:0*/ omnibus_isa_ext__DOT__mem_mode_reg;
    ::QData/*63:0*/ omnibus_isa_ext__DOT__shadow_flags_reg;
    ::QData/*63:0*/ __Vtrigprevexpr___TOP__csr_wdata__0;
    ::VlUnpacked<::QData/*63:0*/, 1> __VstlTriggered;
    ::VlUnpacked<::QData/*63:0*/, 2> __VicoTriggered;
    ::VlUnpacked<::QData/*63:0*/, 1> __VactTriggered;
    ::VlUnpacked<::QData/*63:0*/, 1> __VnbaTriggered;

    // INTERNAL VARIABLES
    Vomnibus_isa_ext__Syms* vlSymsp;
    const char* vlNamep;

    // CONSTRUCTORS
    Vomnibus_isa_ext___024root(Vomnibus_isa_ext__Syms* symsp, const char* namep);
    ~Vomnibus_isa_ext___024root();
    VL_UNCOPYABLE(Vomnibus_isa_ext___024root);
    VL_UNMOVABLE(Vomnibus_isa_ext___024root);

    // INTERNAL METHODS
};


#endif  // guard
