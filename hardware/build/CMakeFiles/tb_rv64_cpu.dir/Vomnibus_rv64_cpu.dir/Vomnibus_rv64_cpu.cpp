// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Model implementation (design independent parts)

#include "Vomnibus_rv64_cpu__pch.h"

//============================================================
// Constructors

Vomnibus_rv64_cpu::Vomnibus_rv64_cpu(VerilatedContext* _vcontextp__, const char* _vcname__)
    : Vomnibus_rv64_cpu{_vcontextp__, _vcname__, true} {}

Vomnibus_rv64_cpu::Vomnibus_rv64_cpu(VerilatedContext* _vcontextp__, const char* _vcname__, bool _vcisRoot__)
    : VerilatedModel{*_vcontextp__}
    , vlSymsp{new Vomnibus_rv64_cpu__Syms(contextp(), this, _vcname__, _vcisRoot__)}
    , m_evalLoop{*this, /*convergeLimit:*/ 10000}
    , clk{vlSymsp->vlInst.TOP.__VprimaryPorts.clk}
    , rst_n{vlSymsp->vlInst.TOP.__VprimaryPorts.rst_n}
    , active_guest_isa{vlSymsp->vlInst.TOP.__VprimaryPorts.active_guest_isa}
    , imem_rdata{vlSymsp->vlInst.TOP.__VprimaryPorts.imem_rdata}
    , imem_addr{vlSymsp->vlInst.TOP.__VprimaryPorts.imem_addr}
    , wb_rd_data{vlSymsp->vlInst.TOP.__VprimaryPorts.wb_rd_data}
    , wb_rd_addr{vlSymsp->vlInst.TOP.__VprimaryPorts.wb_rd_addr}
    , wb_we{vlSymsp->vlInst.TOP.__VprimaryPorts.wb_we}
    , tso_memory_en{vlSymsp->vlInst.TOP.__VprimaryPorts.tso_memory_en}
    , shadow_flags_out{vlSymsp->vlInst.TOP.__VprimaryPorts.shadow_flags_out}
    , rootp{&(vlSymsp->vlInst.TOP)}
{
    // Register model with the context
    contextp()->addModel(this);
}

Vomnibus_rv64_cpu::Vomnibus_rv64_cpu(const char* _vcname__)
    : Vomnibus_rv64_cpu(Verilated::threadContextp(), _vcname__)
{
}

//============================================================
// Destructor

Vomnibus_rv64_cpu::~Vomnibus_rv64_cpu() {
    delete vlSymsp;
}

//============================================================
// Evaluation function

#ifdef VL_DEBUG
void Vomnibus_rv64_cpu___024root___eval_debug_assertions(Vomnibus_rv64_cpu___024root* vlSelf);
#endif  // VL_DEBUG
VL_ATTR_COLD void Vomnibus_rv64_cpu___024root___eval_static(Vomnibus_rv64_cpu___024root* vlSelf);
VL_ATTR_COLD void Vomnibus_rv64_cpu___024root___eval_initial(Vomnibus_rv64_cpu___024root* vlSelf);
VL_ATTR_COLD bool Vomnibus_rv64_cpu___024root___eval_stl(Vomnibus_rv64_cpu___024root* vlSelf, ::CData/*0:0*/ firstIteration);
void Vomnibus_rv64_cpu___024root___eval_sample(Vomnibus_rv64_cpu___024root* vlSelf);
bool Vomnibus_rv64_cpu___024root___eval_ico(Vomnibus_rv64_cpu___024root* vlSelf, ::CData/*0:0*/ firstIteration);
bool Vomnibus_rv64_cpu___024root___eval_act(Vomnibus_rv64_cpu___024root* vlSelf);
bool Vomnibus_rv64_cpu___024root___eval_inact(Vomnibus_rv64_cpu___024root* vlSelf);
bool Vomnibus_rv64_cpu___024root___eval_nba(Vomnibus_rv64_cpu___024root* vlSelf);
bool Vomnibus_rv64_cpu___024root___eval_obs(Vomnibus_rv64_cpu___024root* vlSelf);
bool Vomnibus_rv64_cpu___024root___eval_react(Vomnibus_rv64_cpu___024root* vlSelf);
void Vomnibus_rv64_cpu___024root___eval_postponed(Vomnibus_rv64_cpu___024root* vlSelf);
VL_ATTR_COLD void Vomnibus_rv64_cpu___024root___eval_final(Vomnibus_rv64_cpu___024root* vlSelf);
VL_ATTR_COLD void Vomnibus_rv64_cpu___024root___eval_dump_triggers__stl(Vomnibus_rv64_cpu___024root* vlSelf);
VL_ATTR_COLD void Vomnibus_rv64_cpu___024root___eval_dump_triggers__ico(Vomnibus_rv64_cpu___024root* vlSelf);
VL_ATTR_COLD void Vomnibus_rv64_cpu___024root___eval_dump_triggers__act(Vomnibus_rv64_cpu___024root* vlSelf);
VL_ATTR_COLD void Vomnibus_rv64_cpu___024root___eval_dump_triggers__nba(Vomnibus_rv64_cpu___024root* vlSelf);
VL_ATTR_COLD void Vomnibus_rv64_cpu___024root___eval_dump_triggers__obs(Vomnibus_rv64_cpu___024root* vlSelf);
VL_ATTR_COLD void Vomnibus_rv64_cpu___024root___eval_dump_triggers__react(Vomnibus_rv64_cpu___024root* vlSelf);

void Vomnibus_rv64_cpu::eval_step() {
    VL_DEBUG_IF(VL_DBG_MSGF("+++++TOP Evaluate Vomnibus_rv64_cpu::eval_step\n"); );
    m_evalLoop.eval();
}

void Vomnibus_rv64_cpu::evalBegin() {
#ifdef VL_DEBUG
    // Debug assertions
    Vomnibus_rv64_cpu___024root___eval_debug_assertions(&(vlSymsp->vlInst.TOP));
#endif  // VL_DEBUG
    vlSymsp->__Vm_deleter.deleteAll();
}

void Vomnibus_rv64_cpu::evalEnd() {
    // Evaluate cleanup
    Verilated::endOfEval(vlSymsp->__Vm_evalMsgQp);
}

void Vomnibus_rv64_cpu::evalStatic() {
    Vomnibus_rv64_cpu___024root___eval_static(&(vlSymsp->vlInst.TOP));
}

void Vomnibus_rv64_cpu::evalInitial() {
    Vomnibus_rv64_cpu___024root___eval_initial(&(vlSymsp->vlInst.TOP));
}

bool Vomnibus_rv64_cpu::evalStl(bool firstIteration) {
    return Vomnibus_rv64_cpu___024root___eval_stl(&(vlSymsp->vlInst.TOP), firstIteration);
}

void Vomnibus_rv64_cpu::evalSample() {
    Vomnibus_rv64_cpu___024root___eval_sample(&(vlSymsp->vlInst.TOP));
}

bool Vomnibus_rv64_cpu::evalIco(bool firstIteration) {
    return Vomnibus_rv64_cpu___024root___eval_ico(&(vlSymsp->vlInst.TOP), firstIteration);
}

bool Vomnibus_rv64_cpu::evalAct() {
    return Vomnibus_rv64_cpu___024root___eval_act(&(vlSymsp->vlInst.TOP));
}

bool Vomnibus_rv64_cpu::evalInact() {
    return Vomnibus_rv64_cpu___024root___eval_inact(&(vlSymsp->vlInst.TOP));
}

bool Vomnibus_rv64_cpu::evalNba() {
    return Vomnibus_rv64_cpu___024root___eval_nba(&(vlSymsp->vlInst.TOP));
}

bool Vomnibus_rv64_cpu::evalObs() {
    return Vomnibus_rv64_cpu___024root___eval_obs(&(vlSymsp->vlInst.TOP));
}

bool Vomnibus_rv64_cpu::evalReact() {
    return Vomnibus_rv64_cpu___024root___eval_react(&(vlSymsp->vlInst.TOP));
}

void Vomnibus_rv64_cpu::evalPostponed() {
    Vomnibus_rv64_cpu___024root___eval_postponed(&(vlSymsp->vlInst.TOP));
}

void Vomnibus_rv64_cpu::evalFinal() {
    Vomnibus_rv64_cpu___024root___eval_final(&(vlSymsp->vlInst.TOP));
}

VL_ATTR_COLD void Vomnibus_rv64_cpu::dumpTriggersStl() {
    Vomnibus_rv64_cpu___024root___eval_dump_triggers__stl(&(vlSymsp->vlInst.TOP));
}

VL_ATTR_COLD void Vomnibus_rv64_cpu::dumpTriggersIco() {
    Vomnibus_rv64_cpu___024root___eval_dump_triggers__ico(&(vlSymsp->vlInst.TOP));
}

VL_ATTR_COLD void Vomnibus_rv64_cpu::dumpTriggersAct() {
    Vomnibus_rv64_cpu___024root___eval_dump_triggers__act(&(vlSymsp->vlInst.TOP));
}

VL_ATTR_COLD void Vomnibus_rv64_cpu::dumpTriggersNba() {
    Vomnibus_rv64_cpu___024root___eval_dump_triggers__nba(&(vlSymsp->vlInst.TOP));
}

VL_ATTR_COLD void Vomnibus_rv64_cpu::dumpTriggersObs() {
    Vomnibus_rv64_cpu___024root___eval_dump_triggers__obs(&(vlSymsp->vlInst.TOP));
}

VL_ATTR_COLD void Vomnibus_rv64_cpu::dumpTriggersReact() {
    Vomnibus_rv64_cpu___024root___eval_dump_triggers__react(&(vlSymsp->vlInst.TOP));
}

//============================================================
// Events and timing
bool Vomnibus_rv64_cpu::eventsPending() { return false; }

uint64_t Vomnibus_rv64_cpu::nextTimeSlot() {
    VL_FATAL_MT(__FILE__, __LINE__, "", "No delays in the design");
    return 0;
}

//============================================================
// Utilities

const char* Vomnibus_rv64_cpu::name() const {
    return vlSymsp->name();
}

//============================================================
// Invoke final blocks

VL_ATTR_COLD void Vomnibus_rv64_cpu::final() {
    contextp()->executingFinal(true);
    evalFinal();
    contextp()->executingFinal(false);
}

//============================================================
// Implementations of abstract methods from VerilatedModel

const char* Vomnibus_rv64_cpu::hierName() const { return vlSymsp->name(); }
const char* Vomnibus_rv64_cpu::modelName() const { return "Vomnibus_rv64_cpu"; }
unsigned Vomnibus_rv64_cpu::threads() const { return 1; }
void Vomnibus_rv64_cpu::prepareClone() const { contextp()->prepareClone(); }
void Vomnibus_rv64_cpu::atClone() const {
    contextp()->threadPoolpOnClone();
}
