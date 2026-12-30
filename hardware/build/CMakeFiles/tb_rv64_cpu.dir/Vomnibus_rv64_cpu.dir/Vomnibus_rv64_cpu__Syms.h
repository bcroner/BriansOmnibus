// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Symbol table internal header
//
// Internal details; most calling programs do not need this header,
// unless using verilator public meta comments.

#ifndef VERILATED_VOMNIBUS_RV64_CPU__SYMS_H_
#define VERILATED_VOMNIBUS_RV64_CPU__SYMS_H_  // guard

#include "verilated.h"

// INCLUDE MODEL CLASS

#include "Vomnibus_rv64_cpu.h"

// INCLUDE MODULE CLASSES
#include "Vomnibus_rv64_cpu___024root.h"

// SYMS CLASS (contains all model state)
class alignas(VL_CACHE_LINE_BYTES) Vomnibus_rv64_cpu__Syms final : public VerilatedSyms {
  public:
    // INTERNAL STATE
    Vomnibus_rv64_cpu* const __Vm_modelp;
    const bool __Vm_isRoot;
    std::string __Vm_topNames[2];
    VlDeleter __Vm_deleter;
    bool& __Vm_didInit;

    // MODULE INSTANCE STATE
    union {
        struct {
            Vomnibus_rv64_cpu___024root    TOP;
        } vlInst;
    };

    // CONSTRUCTORS
    Vomnibus_rv64_cpu__Syms(VerilatedContext* contextp, Vomnibus_rv64_cpu* modelp, const char* namep, bool isRoot);
    ~Vomnibus_rv64_cpu__Syms();

    // METHODS
    const char* name() const { return vlInst.TOP.vlNamep; }
};

#endif  // guard
