// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Symbol table internal header
//
// Internal details; most calling programs do not need this header,
// unless using verilator public meta comments.

#ifndef VERILATED_VOMNIBUS_SOC__SYMS_H_
#define VERILATED_VOMNIBUS_SOC__SYMS_H_  // guard

#include "verilated.h"

// INCLUDE MODEL CLASS

#include "Vomnibus_soc.h"

// INCLUDE MODULE CLASSES
#include "Vomnibus_soc___024root.h"

// DPI TYPES for DPI Export callbacks (Internal use)

// SYMS CLASS (contains all model state)
class alignas(VL_CACHE_LINE_BYTES) Vomnibus_soc__Syms final : public VerilatedSyms {
  public:
    // INTERNAL STATE
    Vomnibus_soc* const __Vm_modelp;
    const bool __Vm_isRoot;
    std::string __Vm_topNames[2];
    VlDeleter __Vm_deleter;
    bool& __Vm_didInit;

    // MODULE INSTANCE STATE
    union {
        struct {
            Vomnibus_soc___024root         TOP;
        } vlInst;
    };

    // SCOPE NAMES
    ::VerilatedScope* __Vscopep_omnibus_soc__u_boner_mmio__u_cluster;
    ::VerilatedScope* __Vscopep_omnibus_soc__u_boner_mmio__u_cluster__gen_cluster_cores__BRA__0__KET____u_core;
    ::VerilatedScope* __Vscopep_omnibus_soc__u_boner_mmio__u_cluster__gen_cluster_cores__BRA__1__KET____u_core;
    ::VerilatedScope* __Vscopep_omnibus_soc__u_boner_mmio__u_cluster__gen_cluster_cores__BRA__2__KET____u_core;
    ::VerilatedScope* __Vscopep_omnibus_soc__u_boner_mmio__u_cluster__gen_cluster_cores__BRA__3__KET____u_core;

    // CONSTRUCTORS
    Vomnibus_soc__Syms(VerilatedContext* contextp, Vomnibus_soc* modelp, const char* namep, bool isRoot);
    ~Vomnibus_soc__Syms();

    // METHODS
    const char* name() const { return vlInst.TOP.vlNamep; }
};

#endif  // guard
