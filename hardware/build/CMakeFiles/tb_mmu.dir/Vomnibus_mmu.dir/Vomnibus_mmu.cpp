// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Model implementation (design independent parts)

#include "Vomnibus_mmu__pch.h"

//============================================================
// Constructors

Vomnibus_mmu::Vomnibus_mmu(VerilatedContext* _vcontextp__, const char* _vcname__)
    : Vomnibus_mmu{_vcontextp__, _vcname__, true} {}

Vomnibus_mmu::Vomnibus_mmu(VerilatedContext* _vcontextp__, const char* _vcname__, bool _vcisRoot__)
    : VerilatedModel{*_vcontextp__}
    , vlSymsp{new Vomnibus_mmu__Syms(contextp(), this, _vcname__, _vcisRoot__)}
    , m_evalLoop{*this, /*convergeLimit:*/ 10000}
    , clk{vlSymsp->vlInst.TOP.__VprimaryPorts.clk}
    , rst_n{vlSymsp->vlInst.TOP.__VprimaryPorts.rst_n}
    , tlb_we{vlSymsp->vlInst.TOP.__VprimaryPorts.tlb_we}
    , tlb_slot{vlSymsp->vlInst.TOP.__VprimaryPorts.tlb_slot}
    , cfg_gva_vpn{vlSymsp->vlInst.TOP.__VprimaryPorts.cfg_gva_vpn}
    , cfg_hpa_ppn{vlSymsp->vlInst.TOP.__VprimaryPorts.cfg_hpa_ppn}
    , cfg_is_jit_code{vlSymsp->vlInst.TOP.__VprimaryPorts.cfg_is_jit_code}
    , cfg_valid{vlSymsp->vlInst.TOP.__VprimaryPorts.cfg_valid}
    , mem_req_valid{vlSymsp->vlInst.TOP.__VprimaryPorts.mem_req_valid}
    , mem_is_write{vlSymsp->vlInst.TOP.__VprimaryPorts.mem_is_write}
    , guest_vaddr{vlSymsp->vlInst.TOP.__VprimaryPorts.guest_vaddr}
    , tlb_hit{vlSymsp->vlInst.TOP.__VprimaryPorts.tlb_hit}
    , host_paddr{vlSymsp->vlInst.TOP.__VprimaryPorts.host_paddr}
    , smc_trap_valid{vlSymsp->vlInst.TOP.__VprimaryPorts.smc_trap_valid}
    , smc_trap_gpa{vlSymsp->vlInst.TOP.__VprimaryPorts.smc_trap_gpa}
    , rootp{&(vlSymsp->vlInst.TOP)}
{
    // Register model with the context
    contextp()->addModel(this);
}

Vomnibus_mmu::Vomnibus_mmu(const char* _vcname__)
    : Vomnibus_mmu(Verilated::threadContextp(), _vcname__)
{
}

//============================================================
// Destructor

Vomnibus_mmu::~Vomnibus_mmu() {
    delete vlSymsp;
}

//============================================================
// Evaluation function

#ifdef VL_DEBUG
void Vomnibus_mmu___024root___eval_debug_assertions(Vomnibus_mmu___024root* vlSelf);
#endif  // VL_DEBUG
VL_ATTR_COLD void Vomnibus_mmu___024root___eval_static(Vomnibus_mmu___024root* vlSelf);
VL_ATTR_COLD void Vomnibus_mmu___024root___eval_initial(Vomnibus_mmu___024root* vlSelf);
VL_ATTR_COLD bool Vomnibus_mmu___024root___eval_stl(Vomnibus_mmu___024root* vlSelf, ::CData/*0:0*/ firstIteration);
void Vomnibus_mmu___024root___eval_sample(Vomnibus_mmu___024root* vlSelf);
bool Vomnibus_mmu___024root___eval_ico(Vomnibus_mmu___024root* vlSelf, ::CData/*0:0*/ firstIteration);
bool Vomnibus_mmu___024root___eval_act(Vomnibus_mmu___024root* vlSelf);
bool Vomnibus_mmu___024root___eval_inact(Vomnibus_mmu___024root* vlSelf);
bool Vomnibus_mmu___024root___eval_nba(Vomnibus_mmu___024root* vlSelf);
bool Vomnibus_mmu___024root___eval_obs(Vomnibus_mmu___024root* vlSelf);
bool Vomnibus_mmu___024root___eval_react(Vomnibus_mmu___024root* vlSelf);
void Vomnibus_mmu___024root___eval_postponed(Vomnibus_mmu___024root* vlSelf);
VL_ATTR_COLD void Vomnibus_mmu___024root___eval_final(Vomnibus_mmu___024root* vlSelf);
VL_ATTR_COLD void Vomnibus_mmu___024root___eval_dump_triggers__stl(Vomnibus_mmu___024root* vlSelf);
VL_ATTR_COLD void Vomnibus_mmu___024root___eval_dump_triggers__ico(Vomnibus_mmu___024root* vlSelf);
VL_ATTR_COLD void Vomnibus_mmu___024root___eval_dump_triggers__act(Vomnibus_mmu___024root* vlSelf);
VL_ATTR_COLD void Vomnibus_mmu___024root___eval_dump_triggers__nba(Vomnibus_mmu___024root* vlSelf);
VL_ATTR_COLD void Vomnibus_mmu___024root___eval_dump_triggers__obs(Vomnibus_mmu___024root* vlSelf);
VL_ATTR_COLD void Vomnibus_mmu___024root___eval_dump_triggers__react(Vomnibus_mmu___024root* vlSelf);

void Vomnibus_mmu::eval_step() {
    VL_DEBUG_IF(VL_DBG_MSGF("+++++TOP Evaluate Vomnibus_mmu::eval_step\n"); );
    m_evalLoop.eval();
}

void Vomnibus_mmu::evalBegin() {
#ifdef VL_DEBUG
    // Debug assertions
    Vomnibus_mmu___024root___eval_debug_assertions(&(vlSymsp->vlInst.TOP));
#endif  // VL_DEBUG
    vlSymsp->__Vm_deleter.deleteAll();
}

void Vomnibus_mmu::evalEnd() {
    // Evaluate cleanup
    Verilated::endOfEval(vlSymsp->__Vm_evalMsgQp);
}

void Vomnibus_mmu::evalStatic() {
    Vomnibus_mmu___024root___eval_static(&(vlSymsp->vlInst.TOP));
}

void Vomnibus_mmu::evalInitial() {
    Vomnibus_mmu___024root___eval_initial(&(vlSymsp->vlInst.TOP));
}

bool Vomnibus_mmu::evalStl(bool firstIteration) {
    return Vomnibus_mmu___024root___eval_stl(&(vlSymsp->vlInst.TOP), firstIteration);
}

void Vomnibus_mmu::evalSample() {
    Vomnibus_mmu___024root___eval_sample(&(vlSymsp->vlInst.TOP));
}

bool Vomnibus_mmu::evalIco(bool firstIteration) {
    return Vomnibus_mmu___024root___eval_ico(&(vlSymsp->vlInst.TOP), firstIteration);
}

bool Vomnibus_mmu::evalAct() {
    return Vomnibus_mmu___024root___eval_act(&(vlSymsp->vlInst.TOP));
}

bool Vomnibus_mmu::evalInact() {
    return Vomnibus_mmu___024root___eval_inact(&(vlSymsp->vlInst.TOP));
}

bool Vomnibus_mmu::evalNba() {
    return Vomnibus_mmu___024root___eval_nba(&(vlSymsp->vlInst.TOP));
}

bool Vomnibus_mmu::evalObs() {
    return Vomnibus_mmu___024root___eval_obs(&(vlSymsp->vlInst.TOP));
}

bool Vomnibus_mmu::evalReact() {
    return Vomnibus_mmu___024root___eval_react(&(vlSymsp->vlInst.TOP));
}

void Vomnibus_mmu::evalPostponed() {
    Vomnibus_mmu___024root___eval_postponed(&(vlSymsp->vlInst.TOP));
}

void Vomnibus_mmu::evalFinal() {
    Vomnibus_mmu___024root___eval_final(&(vlSymsp->vlInst.TOP));
}

VL_ATTR_COLD void Vomnibus_mmu::dumpTriggersStl() {
    Vomnibus_mmu___024root___eval_dump_triggers__stl(&(vlSymsp->vlInst.TOP));
}

VL_ATTR_COLD void Vomnibus_mmu::dumpTriggersIco() {
    Vomnibus_mmu___024root___eval_dump_triggers__ico(&(vlSymsp->vlInst.TOP));
}

VL_ATTR_COLD void Vomnibus_mmu::dumpTriggersAct() {
    Vomnibus_mmu___024root___eval_dump_triggers__act(&(vlSymsp->vlInst.TOP));
}

VL_ATTR_COLD void Vomnibus_mmu::dumpTriggersNba() {
    Vomnibus_mmu___024root___eval_dump_triggers__nba(&(vlSymsp->vlInst.TOP));
}

VL_ATTR_COLD void Vomnibus_mmu::dumpTriggersObs() {
    Vomnibus_mmu___024root___eval_dump_triggers__obs(&(vlSymsp->vlInst.TOP));
}

VL_ATTR_COLD void Vomnibus_mmu::dumpTriggersReact() {
    Vomnibus_mmu___024root___eval_dump_triggers__react(&(vlSymsp->vlInst.TOP));
}

//============================================================
// Events and timing
bool Vomnibus_mmu::eventsPending() { return false; }

uint64_t Vomnibus_mmu::nextTimeSlot() {
    VL_FATAL_MT(__FILE__, __LINE__, "", "No delays in the design");
    return 0;
}

//============================================================
// Utilities

const char* Vomnibus_mmu::name() const {
    return vlSymsp->name();
}

//============================================================
// Invoke final blocks

VL_ATTR_COLD void Vomnibus_mmu::final() {
    contextp()->executingFinal(true);
    evalFinal();
    contextp()->executingFinal(false);
}

//============================================================
// Implementations of abstract methods from VerilatedModel

const char* Vomnibus_mmu::hierName() const { return vlSymsp->name(); }
const char* Vomnibus_mmu::modelName() const { return "Vomnibus_mmu"; }
unsigned Vomnibus_mmu::threads() const { return 1; }
void Vomnibus_mmu::prepareClone() const { contextp()->prepareClone(); }
void Vomnibus_mmu::atClone() const {
    contextp()->threadPoolpOnClone();
}
