// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Symbol table internal header
//
// Internal details; most calling programs do not need this header,
// unless using verilator public meta comments.

#ifndef VERILATED_VOMNIBUS_QUAD_CLUSTER__SYMS_H_
#define VERILATED_VOMNIBUS_QUAD_CLUSTER__SYMS_H_  // guard

#include "verilated.h"

// INCLUDE MODEL CLASS

#include "Vomnibus_quad_cluster.h"

// INCLUDE MODULE CLASSES
#include "Vomnibus_quad_cluster___024root.h"

// SYMS CLASS (contains all model state)
class alignas(VL_CACHE_LINE_BYTES) Vomnibus_quad_cluster__Syms final : public VerilatedSyms {
  public:
    // INTERNAL STATE
    Vomnibus_quad_cluster* const __Vm_modelp;
    const bool __Vm_isRoot;
    std::string __Vm_topNames[2];
    VlDeleter __Vm_deleter;
    bool& __Vm_didInit;

    // MODULE INSTANCE STATE
    union {
        struct {
            Vomnibus_quad_cluster___024root TOP;
        } vlInst;
    };

    // CONSTRUCTORS
    Vomnibus_quad_cluster__Syms(VerilatedContext* contextp, Vomnibus_quad_cluster* modelp, const char* namep, bool isRoot);
    ~Vomnibus_quad_cluster__Syms();

    // METHODS
    const char* name() const { return vlInst.TOP.vlNamep; }
};

#endif  // guard
