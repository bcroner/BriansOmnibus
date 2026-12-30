// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vomnibus_isa_ext.h for the primary calling header

#include "Vomnibus_isa_ext__pch.h"

void Vomnibus_isa_ext___024root___ctor_var_reset(Vomnibus_isa_ext___024root* vlSelf);

void Vomnibus_isa_ext___024root__ctor(Vomnibus_isa_ext___024root* vlSelf, Vomnibus_isa_ext__Syms* symsp, const char* namep) {
    vlSelf->vlSymsp = symsp;
    vlSelf->vlNamep = strdup(namep);
    // Construct members
    // Reset structure values
    Vomnibus_isa_ext___024root___ctor_var_reset(vlSelf);
}

Vomnibus_isa_ext___024root::Vomnibus_isa_ext___024root(Vomnibus_isa_ext__Syms* symsp, const char* namep) {
    Vomnibus_isa_ext___024root__ctor(this, symsp, namep);
}

void Vomnibus_isa_ext___024root__dtor(Vomnibus_isa_ext___024root* vlSelf) {
    // Destroy members
    VL_DO_DANGLING(std::free(const_cast<char*>(vlSelf->vlNamep)), vlSelf->vlNamep);
}

Vomnibus_isa_ext___024root::~Vomnibus_isa_ext___024root() {
    Vomnibus_isa_ext___024root__dtor(this);
}
