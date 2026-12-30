// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Symbol table internal header
//
// Internal details; most calling programs do not need this header,
// unless using verilator public meta comments.

#ifndef VERILATED_VOMNIBUS_ISA_EXT__SYMS_H_
#define VERILATED_VOMNIBUS_ISA_EXT__SYMS_H_  // guard

#include "verilated.h"

// INCLUDE MODEL CLASS

#include "Vomnibus_isa_ext.h"

// INCLUDE MODULE CLASSES
#include "Vomnibus_isa_ext___024root.h"

// SYMS CLASS (contains all model state)
class alignas(VL_CACHE_LINE_BYTES) Vomnibus_isa_ext__Syms final : public VerilatedSyms {
  public:
    // INTERNAL STATE
    Vomnibus_isa_ext* const __Vm_modelp;
    const bool __Vm_isRoot;
    std::string __Vm_topNames[2];
    VlDeleter __Vm_deleter;
    bool& __Vm_didInit;

    // MODULE INSTANCE STATE
    union {
        struct {
            Vomnibus_isa_ext___024root     TOP;
        } vlInst;
    };

    // CONSTRUCTORS
    Vomnibus_isa_ext__Syms(VerilatedContext* contextp, Vomnibus_isa_ext* modelp, const char* namep, bool isRoot);
    ~Vomnibus_isa_ext__Syms();

    // METHODS
    const char* name() const { return vlInst.TOP.vlNamep; }
};

#endif  // guard
