// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vomnibus_mmu.h for the primary calling header

#include "Vomnibus_mmu__pch.h"

void Vomnibus_mmu___024root___ctor_var_reset(Vomnibus_mmu___024root* vlSelf);

void Vomnibus_mmu___024root__ctor(Vomnibus_mmu___024root* vlSelf, Vomnibus_mmu__Syms* symsp, const char* namep) {
    vlSelf->vlSymsp = symsp;
    vlSelf->vlNamep = strdup(namep);
    // Construct members
    // Reset structure values
    Vomnibus_mmu___024root___ctor_var_reset(vlSelf);
}

Vomnibus_mmu___024root::Vomnibus_mmu___024root(Vomnibus_mmu__Syms* symsp, const char* namep) {
    Vomnibus_mmu___024root__ctor(this, symsp, namep);
}

void Vomnibus_mmu___024root__dtor(Vomnibus_mmu___024root* vlSelf) {
    // Destroy members
    VL_DO_DANGLING(std::free(const_cast<char*>(vlSelf->vlNamep)), vlSelf->vlNamep);
}

Vomnibus_mmu___024root::~Vomnibus_mmu___024root() {
    Vomnibus_mmu___024root__dtor(this);
}
