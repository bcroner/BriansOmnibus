// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vomnibus_quad_cluster.h for the primary calling header

#include "Vomnibus_quad_cluster__pch.h"

void Vomnibus_quad_cluster___024root___ctor_var_reset(Vomnibus_quad_cluster___024root* vlSelf);

void Vomnibus_quad_cluster___024root__ctor(Vomnibus_quad_cluster___024root* vlSelf, Vomnibus_quad_cluster__Syms* symsp, const char* namep) {
    vlSelf->vlSymsp = symsp;
    vlSelf->vlNamep = strdup(namep);
    // Construct members
    // Reset structure values
    Vomnibus_quad_cluster___024root___ctor_var_reset(vlSelf);
}

Vomnibus_quad_cluster___024root::Vomnibus_quad_cluster___024root(Vomnibus_quad_cluster__Syms* symsp, const char* namep) {
    Vomnibus_quad_cluster___024root__ctor(this, symsp, namep);
}

void Vomnibus_quad_cluster___024root__dtor(Vomnibus_quad_cluster___024root* vlSelf) {
    // Destroy members
    VL_DO_DANGLING(std::free(const_cast<char*>(vlSelf->vlNamep)), vlSelf->vlNamep);
}

Vomnibus_quad_cluster___024root::~Vomnibus_quad_cluster___024root() {
    Vomnibus_quad_cluster___024root__dtor(this);
}
