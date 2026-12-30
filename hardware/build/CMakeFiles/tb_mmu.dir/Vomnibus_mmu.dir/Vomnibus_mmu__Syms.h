// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Symbol table internal header
//
// Internal details; most calling programs do not need this header,
// unless using verilator public meta comments.

#ifndef VERILATED_VOMNIBUS_MMU__SYMS_H_
#define VERILATED_VOMNIBUS_MMU__SYMS_H_  // guard

#include "verilated.h"

// INCLUDE MODEL CLASS

#include "Vomnibus_mmu.h"

// INCLUDE MODULE CLASSES
#include "Vomnibus_mmu___024root.h"

// SYMS CLASS (contains all model state)
class alignas(VL_CACHE_LINE_BYTES) Vomnibus_mmu__Syms final : public VerilatedSyms {
  public:
    // INTERNAL STATE
    Vomnibus_mmu* const __Vm_modelp;
    const bool __Vm_isRoot;
    std::string __Vm_topNames[2];
    VlDeleter __Vm_deleter;
    bool& __Vm_didInit;

    // MODULE INSTANCE STATE
    union {
        struct {
            Vomnibus_mmu___024root         TOP;
        } vlInst;
    };

    // CONSTRUCTORS
    Vomnibus_mmu__Syms(VerilatedContext* contextp, Vomnibus_mmu* modelp, const char* namep, bool isRoot);
    ~Vomnibus_mmu__Syms();

    // METHODS
    const char* name() const { return vlInst.TOP.vlNamep; }
};

#endif  // guard
