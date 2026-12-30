// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Primary model header
//
// This header should be included by all source files instantiating the design.
// The class here is then constructed to instantiate the design.
// See the Verilator manual for examples.

#ifndef VERILATED_VOMNIBUS_SOC_H_
#define VERILATED_VOMNIBUS_SOC_H_  // guard

#include "verilated.h"
#include "svdpi.h"

class Vomnibus_soc__Syms;
class Vomnibus_soc___024root;

// This class is the main interface to the Verilated model
class alignas(VL_CACHE_LINE_BYTES) Vomnibus_soc VL_NOT_FINAL : public VerilatedModel {
    friend class Vomnibus_soc__Syms;
  private:
    // Symbol table holding complete model state (owned by this class)
    Vomnibus_soc__Syms* const vlSymsp;
    // Evaluation loop
    VerilatedEvalLoop m_evalLoop;

  public:

    // CONSTEXPR CAPABILITIES
    // Verilated with --trace?
    static constexpr bool traceCapable = false;

    // PORTS
    // The application code writes and reads these signals to
    // propagate new values into/out from the Verilated model.
    VL_IN8(&clk,0,0);
    VL_IN8(&rst_n,0,0);
    VL_IN8(&active_guest_isa,1,0);
    VL_IN(&imem_rdata,31,0);
    VL_OUT64(&imem_addr,63,0);
    VL_IN8(&tlb_we,0,0);
    VL_IN8(&tlb_slot,3,0);
    VL_IN64(&cfg_gva_vpn,51,0);
    VL_IN64(&cfg_hpa_ppn,51,0);
    VL_IN8(&cfg_is_jit_code,0,0);
    VL_IN8(&cfg_valid,0,0);
    VL_IN8(&dmem_req_valid,0,0);
    VL_IN8(&dmem_is_write,0,0);
    VL_IN64(&dmem_guest_vaddr,63,0);
    VL_IN64(&dmem_wdata,63,0);
    VL_OUT8(&smc_irq_pending,0,0);
    VL_OUT64(&smc_fault_gpa,63,0);
    VL_OUT8(&mmio_virtio_sel,0,0);
    VL_OUT8(&mmio_applesmc_sel,0,0);
    VL_OUT8(&mmio_boner_sel,0,0);
    VL_OUT(&boner_mmio_rdata,31,0);
    VL_OUT64(&translated_hpa,63,0);
    VL_OUT8(&tso_memory_en,0,0);
    VL_OUT64(&wb_rd_data,63,0);
    VL_OUT8(&wb_rd_addr,4,0);
    VL_OUT8(&wb_we,0,0);

    // CELLS
    // Public to allow access to /* verilator public */ items.
    // Otherwise the application code can consider these internals.

    // Root instance pointer to allow access to model internals,
    // including inlined /* verilator public_flat_* */ items.
    Vomnibus_soc___024root* const rootp;

    // CONSTRUCTORS
    /// Construct the model; called by application code
    /// If contextp is null, then the model will use the default global context
    /// If name is "", then makes a wrapper with a
    /// single model invisible with respect to DPI scope names.
    explicit Vomnibus_soc(VerilatedContext* contextp, const char* name = "TOP");
    explicit Vomnibus_soc(const char* name = "TOP");
    /// Destroy the model; called (often implicitly) by application code
    virtual ~Vomnibus_soc();
  private:
    VL_UNCOPYABLE(Vomnibus_soc);  ///< Copying not allowed

  protected:
    Vomnibus_soc(VerilatedContext* contextp, const char* name, bool isRoot);

  public:
    // API METHODS
    /// Evaluate the model.  Application must call when inputs change.
    void eval() { eval_step(); }
    /// Evaluate when calling multiple units/models per time step.
    void eval_step();
    /// Evaluate at end of a timestep for tracing, when using eval_step().
    /// Application must call after all eval() and before time changes.
    void eval_end_step() {}
    /// Simulation complete, run final blocks.  Application must call on completion.
    void final();
    /// Are there scheduled events to handle?
    bool eventsPending();
    /// Returns time at next time slot. Aborts if !eventsPending()
    uint64_t nextTimeSlot();
    /// Trace signals in the model; called by application code
    void trace(VerilatedTraceBaseC* tfp, int levels, int options = 0) { contextp()->trace(tfp, levels, options); }
    /// Retrieve name of this model instance (as passed to constructor).
    const char* name() const;

    // Abstract methods from VerilatedModel
    const char* hierName() const override final;
    const char* modelName() const override final;
    unsigned threads() const override final;
    /// Prepare for cloning the model at the process level (e.g. fork in Linux)
    /// Release necessary resources. Called before cloning.
    void prepareClone() const;
    /// Re-init after cloning the model at the process level (e.g. fork in Linux)
    /// Re-allocate necessary resources. Called after cloning.
    void atClone() const;
  private:

    // Internal functions - the model's evaluation entry points
    void evalBegin() override final;
    void evalEnd() override final;
    void evalStatic() override final;
    void evalInitial() override final;
    bool evalStl(bool firstIteration) override final;
    void evalSample() override final;
    bool evalIco(bool firstIteration) override final;
    bool evalAct() override final;
    bool evalInact() override final;
    bool evalNba() override final;
    bool evalObs() override final;
    bool evalReact() override final;
    void evalPostponed() override final;
    void evalFinal() override final;
    void dumpTriggersStl() override final;
    void dumpTriggersIco() override final;
    void dumpTriggersAct() override final;
    void dumpTriggersNba() override final;
    void dumpTriggersObs() override final;
    void dumpTriggersReact() override final;

    // Internal functions - trace registration
    void traceBaseModel(VerilatedTraceBaseC* tfp, int levels, int options);
};

#endif  // guard
