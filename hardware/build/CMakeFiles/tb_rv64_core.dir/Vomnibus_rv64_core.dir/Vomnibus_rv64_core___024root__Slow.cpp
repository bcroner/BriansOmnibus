// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vomnibus_rv64_core.h for the primary calling header

#include "Vomnibus_rv64_core__pch.h"

void Vomnibus_rv64_core___024root___ctor_var_reset(Vomnibus_rv64_core___024root* vlSelf);

void Vomnibus_rv64_core___024root__ctor(Vomnibus_rv64_core___024root* vlSelf, Vomnibus_rv64_core__Syms* symsp, const char* namep) {
    vlSelf->vlSymsp = symsp;
    vlSelf->vlNamep = strdup(namep);
    // Construct members
    // Reset structure values
    Vomnibus_rv64_core___024root___ctor_var_reset(vlSelf);
}

Vomnibus_rv64_core___024root::Vomnibus_rv64_core___024root(Vomnibus_rv64_core__Syms* symsp, const char* namep) {
    Vomnibus_rv64_core___024root__ctor(this, symsp, namep);
}

void Vomnibus_rv64_core___024root__dtor(Vomnibus_rv64_core___024root* vlSelf) {
    // Destroy members
    VL_DO_DANGLING(std::free(const_cast<char*>(vlSelf->vlNamep)), vlSelf->vlNamep);
}

Vomnibus_rv64_core___024root::~Vomnibus_rv64_core___024root() {
    Vomnibus_rv64_core___024root__dtor(this);
}
