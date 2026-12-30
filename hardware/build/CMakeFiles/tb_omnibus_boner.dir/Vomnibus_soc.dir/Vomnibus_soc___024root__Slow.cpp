// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vomnibus_soc.h for the primary calling header

#include "Vomnibus_soc__pch.h"

void Vomnibus_soc___024root___ctor_var_reset(Vomnibus_soc___024root* vlSelf);

void Vomnibus_soc___024root__ctor(Vomnibus_soc___024root* vlSelf, Vomnibus_soc__Syms* symsp, const char* namep) {
    vlSelf->vlSymsp = symsp;
    vlSelf->vlNamep = strdup(namep);
    // Construct members
    VL_INPLACE_CONSTRUCT(vlSelf->__Vnontrivs.__Vdly_CommitQueue__omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__shared_l1_43);
    // Reset structure values
    Vomnibus_soc___024root___ctor_var_reset(vlSelf);
}

Vomnibus_soc___024root::Vomnibus_soc___024root(Vomnibus_soc__Syms* symsp, const char* namep) {
    Vomnibus_soc___024root__ctor(this, symsp, namep);
}

void Vomnibus_soc___024root__dtor(Vomnibus_soc___024root* vlSelf) {
    // Destroy members
    VL_INPLACE_DESTRUCT(vlSelf->__Vnontrivs.__Vdly_CommitQueue__omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__shared_l1_43);
    VL_DO_DANGLING(std::free(const_cast<char*>(vlSelf->vlNamep)), vlSelf->vlNamep);
}

Vomnibus_soc___024root::~Vomnibus_soc___024root() {
    Vomnibus_soc___024root__dtor(this);
}
