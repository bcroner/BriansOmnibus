// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Symbol table internal header
//
// Internal details; most calling programs do not need this header,
// unless using verilator public meta comments.

#ifndef VERILATED_VOMNIBUS_VECTOR_BRIDGE__SYMS_H_
#define VERILATED_VOMNIBUS_VECTOR_BRIDGE__SYMS_H_  // guard

#include "verilated.h"

// INCLUDE MODEL CLASS

#include "Vomnibus_vector_bridge.h"

// INCLUDE MODULE CLASSES
#include "Vomnibus_vector_bridge___024root.h"

// SYMS CLASS (contains all model state)
class alignas(VL_CACHE_LINE_BYTES) Vomnibus_vector_bridge__Syms final : public VerilatedSyms {
  public:
    // INTERNAL STATE
    Vomnibus_vector_bridge* const __Vm_modelp;
    const bool __Vm_isRoot;
    std::string __Vm_topNames[2];
    VlDeleter __Vm_deleter;
    bool& __Vm_didInit;

    // MODULE INSTANCE STATE
    union {
        struct {
            Vomnibus_vector_bridge___024root TOP;
        } vlInst;
    };

    // CONSTRUCTORS
    Vomnibus_vector_bridge__Syms(VerilatedContext* contextp, Vomnibus_vector_bridge* modelp, const char* namep, bool isRoot);
    ~Vomnibus_vector_bridge__Syms();

    // METHODS
    const char* name() const { return vlInst.TOP.vlNamep; }
};

#endif  // guard
