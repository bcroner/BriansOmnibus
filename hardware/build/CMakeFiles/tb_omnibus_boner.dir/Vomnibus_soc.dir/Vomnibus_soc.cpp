// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Model implementation (design independent parts)

#include "Vomnibus_soc__pch.h"

//============================================================
// Constructors

Vomnibus_soc::Vomnibus_soc(VerilatedContext* _vcontextp__, const char* _vcname__)
    : Vomnibus_soc{_vcontextp__, _vcname__, true} {}

Vomnibus_soc::Vomnibus_soc(VerilatedContext* _vcontextp__, const char* _vcname__, bool _vcisRoot__)
    : VerilatedModel{*_vcontextp__}
    , vlSymsp{new Vomnibus_soc__Syms(contextp(), this, _vcname__, _vcisRoot__)}
    , m_evalLoop{*this, /*convergeLimit:*/ 10000}
    , clk{vlSymsp->vlInst.TOP.__VprimaryPorts.clk}
    , rst_n{vlSymsp->vlInst.TOP.__VprimaryPorts.rst_n}
    , active_guest_isa{vlSymsp->vlInst.TOP.__VprimaryPorts.active_guest_isa}
    , imem_rdata{vlSymsp->vlInst.TOP.__VprimaryPorts.imem_rdata}
    , imem_addr{vlSymsp->vlInst.TOP.__VprimaryPorts.imem_addr}
    , tlb_we{vlSymsp->vlInst.TOP.__VprimaryPorts.tlb_we}
    , tlb_slot{vlSymsp->vlInst.TOP.__VprimaryPorts.tlb_slot}
    , cfg_gva_vpn{vlSymsp->vlInst.TOP.__VprimaryPorts.cfg_gva_vpn}
    , cfg_hpa_ppn{vlSymsp->vlInst.TOP.__VprimaryPorts.cfg_hpa_ppn}
    , cfg_is_jit_code{vlSymsp->vlInst.TOP.__VprimaryPorts.cfg_is_jit_code}
    , cfg_valid{vlSymsp->vlInst.TOP.__VprimaryPorts.cfg_valid}
    , dmem_req_valid{vlSymsp->vlInst.TOP.__VprimaryPorts.dmem_req_valid}
    , dmem_is_write{vlSymsp->vlInst.TOP.__VprimaryPorts.dmem_is_write}
    , dmem_guest_vaddr{vlSymsp->vlInst.TOP.__VprimaryPorts.dmem_guest_vaddr}
    , dmem_wdata{vlSymsp->vlInst.TOP.__VprimaryPorts.dmem_wdata}
    , smc_irq_pending{vlSymsp->vlInst.TOP.__VprimaryPorts.smc_irq_pending}
    , smc_fault_gpa{vlSymsp->vlInst.TOP.__VprimaryPorts.smc_fault_gpa}
    , mmio_virtio_sel{vlSymsp->vlInst.TOP.__VprimaryPorts.mmio_virtio_sel}
    , mmio_applesmc_sel{vlSymsp->vlInst.TOP.__VprimaryPorts.mmio_applesmc_sel}
    , mmio_boner_sel{vlSymsp->vlInst.TOP.__VprimaryPorts.mmio_boner_sel}
    , boner_mmio_rdata{vlSymsp->vlInst.TOP.__VprimaryPorts.boner_mmio_rdata}
    , translated_hpa{vlSymsp->vlInst.TOP.__VprimaryPorts.translated_hpa}
    , tso_memory_en{vlSymsp->vlInst.TOP.__VprimaryPorts.tso_memory_en}
    , wb_rd_data{vlSymsp->vlInst.TOP.__VprimaryPorts.wb_rd_data}
    , wb_rd_addr{vlSymsp->vlInst.TOP.__VprimaryPorts.wb_rd_addr}
    , wb_we{vlSymsp->vlInst.TOP.__VprimaryPorts.wb_we}
    , rootp{&(vlSymsp->vlInst.TOP)}
{
    // Register model with the context
    contextp()->addModel(this);
}

Vomnibus_soc::Vomnibus_soc(const char* _vcname__)
    : Vomnibus_soc(Verilated::threadContextp(), _vcname__)
{
}

//============================================================
// Destructor

Vomnibus_soc::~Vomnibus_soc() {
    delete vlSymsp;
}

//============================================================
// Evaluation function

#ifdef VL_DEBUG
void Vomnibus_soc___024root___eval_debug_assertions(Vomnibus_soc___024root* vlSelf);
#endif  // VL_DEBUG
VL_ATTR_COLD void Vomnibus_soc___024root___eval_static(Vomnibus_soc___024root* vlSelf);
VL_ATTR_COLD void Vomnibus_soc___024root___eval_initial(Vomnibus_soc___024root* vlSelf);
VL_ATTR_COLD bool Vomnibus_soc___024root___eval_stl(Vomnibus_soc___024root* vlSelf, ::CData/*0:0*/ firstIteration);
void Vomnibus_soc___024root___eval_sample(Vomnibus_soc___024root* vlSelf);
bool Vomnibus_soc___024root___eval_ico(Vomnibus_soc___024root* vlSelf, ::CData/*0:0*/ firstIteration);
bool Vomnibus_soc___024root___eval_act(Vomnibus_soc___024root* vlSelf);
bool Vomnibus_soc___024root___eval_inact(Vomnibus_soc___024root* vlSelf);
bool Vomnibus_soc___024root___eval_nba(Vomnibus_soc___024root* vlSelf);
bool Vomnibus_soc___024root___eval_obs(Vomnibus_soc___024root* vlSelf);
bool Vomnibus_soc___024root___eval_react(Vomnibus_soc___024root* vlSelf);
void Vomnibus_soc___024root___eval_postponed(Vomnibus_soc___024root* vlSelf);
VL_ATTR_COLD void Vomnibus_soc___024root___eval_final(Vomnibus_soc___024root* vlSelf);
VL_ATTR_COLD void Vomnibus_soc___024root___eval_dump_triggers__stl(Vomnibus_soc___024root* vlSelf);
VL_ATTR_COLD void Vomnibus_soc___024root___eval_dump_triggers__ico(Vomnibus_soc___024root* vlSelf);
VL_ATTR_COLD void Vomnibus_soc___024root___eval_dump_triggers__act(Vomnibus_soc___024root* vlSelf);
VL_ATTR_COLD void Vomnibus_soc___024root___eval_dump_triggers__nba(Vomnibus_soc___024root* vlSelf);
VL_ATTR_COLD void Vomnibus_soc___024root___eval_dump_triggers__obs(Vomnibus_soc___024root* vlSelf);
VL_ATTR_COLD void Vomnibus_soc___024root___eval_dump_triggers__react(Vomnibus_soc___024root* vlSelf);

void Vomnibus_soc::eval_step() {
    VL_DEBUG_IF(VL_DBG_MSGF("+++++TOP Evaluate Vomnibus_soc::eval_step\n"); );
    m_evalLoop.eval();
}

void Vomnibus_soc::evalBegin() {
#ifdef VL_DEBUG
    // Debug assertions
    Vomnibus_soc___024root___eval_debug_assertions(&(vlSymsp->vlInst.TOP));
#endif  // VL_DEBUG
    vlSymsp->__Vm_deleter.deleteAll();
}

void Vomnibus_soc::evalEnd() {
    // Evaluate cleanup
    Verilated::endOfEval(vlSymsp->__Vm_evalMsgQp);
}

void Vomnibus_soc::evalStatic() {
    Vomnibus_soc___024root___eval_static(&(vlSymsp->vlInst.TOP));
}

void Vomnibus_soc::evalInitial() {
    Vomnibus_soc___024root___eval_initial(&(vlSymsp->vlInst.TOP));
}

bool Vomnibus_soc::evalStl(bool firstIteration) {
    return Vomnibus_soc___024root___eval_stl(&(vlSymsp->vlInst.TOP), firstIteration);
}

void Vomnibus_soc::evalSample() {
    Vomnibus_soc___024root___eval_sample(&(vlSymsp->vlInst.TOP));
}

bool Vomnibus_soc::evalIco(bool firstIteration) {
    return Vomnibus_soc___024root___eval_ico(&(vlSymsp->vlInst.TOP), firstIteration);
}

bool Vomnibus_soc::evalAct() {
    return Vomnibus_soc___024root___eval_act(&(vlSymsp->vlInst.TOP));
}

bool Vomnibus_soc::evalInact() {
    return Vomnibus_soc___024root___eval_inact(&(vlSymsp->vlInst.TOP));
}

bool Vomnibus_soc::evalNba() {
    return Vomnibus_soc___024root___eval_nba(&(vlSymsp->vlInst.TOP));
}

bool Vomnibus_soc::evalObs() {
    return Vomnibus_soc___024root___eval_obs(&(vlSymsp->vlInst.TOP));
}

bool Vomnibus_soc::evalReact() {
    return Vomnibus_soc___024root___eval_react(&(vlSymsp->vlInst.TOP));
}

void Vomnibus_soc::evalPostponed() {
    Vomnibus_soc___024root___eval_postponed(&(vlSymsp->vlInst.TOP));
}

void Vomnibus_soc::evalFinal() {
    Vomnibus_soc___024root___eval_final(&(vlSymsp->vlInst.TOP));
}

VL_ATTR_COLD void Vomnibus_soc::dumpTriggersStl() {
    Vomnibus_soc___024root___eval_dump_triggers__stl(&(vlSymsp->vlInst.TOP));
}

VL_ATTR_COLD void Vomnibus_soc::dumpTriggersIco() {
    Vomnibus_soc___024root___eval_dump_triggers__ico(&(vlSymsp->vlInst.TOP));
}

VL_ATTR_COLD void Vomnibus_soc::dumpTriggersAct() {
    Vomnibus_soc___024root___eval_dump_triggers__act(&(vlSymsp->vlInst.TOP));
}

VL_ATTR_COLD void Vomnibus_soc::dumpTriggersNba() {
    Vomnibus_soc___024root___eval_dump_triggers__nba(&(vlSymsp->vlInst.TOP));
}

VL_ATTR_COLD void Vomnibus_soc::dumpTriggersObs() {
    Vomnibus_soc___024root___eval_dump_triggers__obs(&(vlSymsp->vlInst.TOP));
}

VL_ATTR_COLD void Vomnibus_soc::dumpTriggersReact() {
    Vomnibus_soc___024root___eval_dump_triggers__react(&(vlSymsp->vlInst.TOP));
}

//============================================================
// Events and timing
bool Vomnibus_soc::eventsPending() { return false; }

uint64_t Vomnibus_soc::nextTimeSlot() {
    VL_FATAL_MT(__FILE__, __LINE__, "", "No delays in the design");
    return 0;
}

//============================================================
// Utilities

const char* Vomnibus_soc::name() const {
    return vlSymsp->name();
}

//============================================================
// Invoke final blocks

VL_ATTR_COLD void Vomnibus_soc::final() {
    contextp()->executingFinal(true);
    evalFinal();
    contextp()->executingFinal(false);
}

//============================================================
// Implementations of abstract methods from VerilatedModel

const char* Vomnibus_soc::hierName() const { return vlSymsp->name(); }
const char* Vomnibus_soc::modelName() const { return "Vomnibus_soc"; }
unsigned Vomnibus_soc::threads() const { return 1; }
void Vomnibus_soc::prepareClone() const { contextp()->prepareClone(); }
void Vomnibus_soc::atClone() const {
    contextp()->threadPoolpOnClone();
}
