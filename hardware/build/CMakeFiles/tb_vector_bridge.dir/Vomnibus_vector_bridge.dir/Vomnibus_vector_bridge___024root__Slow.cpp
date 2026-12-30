// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vomnibus_vector_bridge.h for the primary calling header

#include "Vomnibus_vector_bridge__pch.h"

void Vomnibus_vector_bridge___024root___ctor_var_reset(Vomnibus_vector_bridge___024root* vlSelf);

void Vomnibus_vector_bridge___024root__ctor(Vomnibus_vector_bridge___024root* vlSelf, Vomnibus_vector_bridge__Syms* symsp, const char* namep) {
    vlSelf->vlSymsp = symsp;
    vlSelf->vlNamep = strdup(namep);
    // Construct members
    // Reset structure values
    Vomnibus_vector_bridge___024root___ctor_var_reset(vlSelf);
}

Vomnibus_vector_bridge___024root::Vomnibus_vector_bridge___024root(Vomnibus_vector_bridge__Syms* symsp, const char* namep) {
    Vomnibus_vector_bridge___024root__ctor(this, symsp, namep);
}

void Vomnibus_vector_bridge___024root__dtor(Vomnibus_vector_bridge___024root* vlSelf) {
    // Destroy members
    VL_DO_DANGLING(std::free(const_cast<char*>(vlSelf->vlNamep)), vlSelf->vlNamep);
}

Vomnibus_vector_bridge___024root::~Vomnibus_vector_bridge___024root() {
    Vomnibus_vector_bridge___024root__dtor(this);
}
