// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design internal header
// See Vomnibus_decoder.h for the primary calling header

#ifndef VERILATED_VOMNIBUS_DECODER___024ROOT_H_
#define VERILATED_VOMNIBUS_DECODER___024ROOT_H_  // guard

#include "verilated.h"


class Vomnibus_decoder__Syms;

class alignas(VL_CACHE_LINE_BYTES) Vomnibus_decoder___024root final {
  public:

    // TOP LEVEL PORTS
    union {
        struct {
            VL_IN(inst,31,0);
            VL_OUT8(rs1,4,0);
            VL_OUT8(rs2,4,0);
            VL_OUT8(rd,4,0);
            VL_OUT16(csr_addr,11,0);
            VL_OUT8(csr_we,0,0);
            VL_OUT8(alu_sub_mode,0,0);
            VL_OUT8(flag_update_en,0,0);
            VL_OUT8(is_omnibus_custom,0,0);
            VL_OUT8(custom_funct3,2,0);
        } __VprimaryPorts;
    };

    // TRIVIALLY CONSTRUCTIBLE STATE
    ::IData/*31:0*/ __Vtrigprevexpr___TOP__inst__0;
    ::VlUnpacked<::QData/*63:0*/, 1> __VstlTriggered;
    ::VlUnpacked<::QData/*63:0*/, 2> __VicoTriggered;

    // INTERNAL VARIABLES
    Vomnibus_decoder__Syms* vlSymsp;
    const char* vlNamep;

    // CONSTRUCTORS
    Vomnibus_decoder___024root(Vomnibus_decoder__Syms* symsp, const char* namep);
    ~Vomnibus_decoder___024root();
    VL_UNCOPYABLE(Vomnibus_decoder___024root);
    VL_UNMOVABLE(Vomnibus_decoder___024root);

    // INTERNAL METHODS
};


#endif  // guard
