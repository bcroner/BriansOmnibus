// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Model implementation (design independent parts)

#include "Vomnibus_isa_ext__pch.h"

//============================================================
// Constructors

Vomnibus_isa_ext::Vomnibus_isa_ext(VerilatedContext* _vcontextp__, const char* _vcname__)
    : Vomnibus_isa_ext{_vcontextp__, _vcname__, true} {}

Vomnibus_isa_ext::Vomnibus_isa_ext(VerilatedContext* _vcontextp__, const char* _vcname__, bool _vcisRoot__)
    : VerilatedModel{*_vcontextp__}
    , vlSymsp{new Vomnibus_isa_ext__Syms(contextp(), this, _vcname__, _vcisRoot__)}
    , m_evalLoop{*this, /*convergeLimit:*/ 10000}
    , clk{vlSymsp->vlInst.TOP.__VprimaryPorts.clk}
    , rst_n{vlSymsp->vlInst.TOP.__VprimaryPorts.rst_n}
    , csr_we{vlSymsp->vlInst.TOP.__VprimaryPorts.csr_we}
    , flag_update_en{vlSymsp->vlInst.TOP.__VprimaryPorts.flag_update_en}
    , csr_addr{vlSymsp->vlInst.TOP.__VprimaryPorts.csr_addr}
    , csr_wdata{vlSymsp->vlInst.TOP.__VprimaryPorts.csr_wdata}
    , csr_rdata{vlSymsp->vlInst.TOP.__VprimaryPorts.csr_rdata}
    , alu_zero{vlSymsp->vlInst.TOP.__VprimaryPorts.alu_zero}
    , alu_sign{vlSymsp->vlInst.TOP.__VprimaryPorts.alu_sign}
    , alu_carry{vlSymsp->vlInst.TOP.__VprimaryPorts.alu_carry}
    , alu_overflow{vlSymsp->vlInst.TOP.__VprimaryPorts.alu_overflow}
    , tso_mode_active{vlSymsp->vlInst.TOP.__VprimaryPorts.tso_mode_active}
    , rootp{&(vlSymsp->vlInst.TOP)}
{
    // Register model with the context
    contextp()->addModel(this);
}

Vomnibus_isa_ext::Vomnibus_isa_ext(const char* _vcname__)
    : Vomnibus_isa_ext(Verilated::threadContextp(), _vcname__)
{
}

//============================================================
// Destructor

Vomnibus_isa_ext::~Vomnibus_isa_ext() {
    delete vlSymsp;
}

//============================================================
// Evaluation function

#ifdef VL_DEBUG
void Vomnibus_isa_ext___024root___eval_debug_assertions(Vomnibus_isa_ext___024root* vlSelf);
#endif  // VL_DEBUG
VL_ATTR_COLD void Vomnibus_isa_ext___024root___eval_static(Vomnibus_isa_ext___024root* vlSelf);
VL_ATTR_COLD void Vomnibus_isa_ext___024root___eval_initial(Vomnibus_isa_ext___024root* vlSelf);
VL_ATTR_COLD bool Vomnibus_isa_ext___024root___eval_stl(Vomnibus_isa_ext___024root* vlSelf, ::CData/*0:0*/ firstIteration);
void Vomnibus_isa_ext___024root___eval_sample(Vomnibus_isa_ext___024root* vlSelf);
bool Vomnibus_isa_ext___024root___eval_ico(Vomnibus_isa_ext___024root* vlSelf, ::CData/*0:0*/ firstIteration);
bool Vomnibus_isa_ext___024root___eval_act(Vomnibus_isa_ext___024root* vlSelf);
bool Vomnibus_isa_ext___024root___eval_inact(Vomnibus_isa_ext___024root* vlSelf);
bool Vomnibus_isa_ext___024root___eval_nba(Vomnibus_isa_ext___024root* vlSelf);
bool Vomnibus_isa_ext___024root___eval_obs(Vomnibus_isa_ext___024root* vlSelf);
bool Vomnibus_isa_ext___024root___eval_react(Vomnibus_isa_ext___024root* vlSelf);
void Vomnibus_isa_ext___024root___eval_postponed(Vomnibus_isa_ext___024root* vlSelf);
VL_ATTR_COLD void Vomnibus_isa_ext___024root___eval_final(Vomnibus_isa_ext___024root* vlSelf);
VL_ATTR_COLD void Vomnibus_isa_ext___024root___eval_dump_triggers__stl(Vomnibus_isa_ext___024root* vlSelf);
VL_ATTR_COLD void Vomnibus_isa_ext___024root___eval_dump_triggers__ico(Vomnibus_isa_ext___024root* vlSelf);
VL_ATTR_COLD void Vomnibus_isa_ext___024root___eval_dump_triggers__act(Vomnibus_isa_ext___024root* vlSelf);
VL_ATTR_COLD void Vomnibus_isa_ext___024root___eval_dump_triggers__nba(Vomnibus_isa_ext___024root* vlSelf);
VL_ATTR_COLD void Vomnibus_isa_ext___024root___eval_dump_triggers__obs(Vomnibus_isa_ext___024root* vlSelf);
VL_ATTR_COLD void Vomnibus_isa_ext___024root___eval_dump_triggers__react(Vomnibus_isa_ext___024root* vlSelf);

void Vomnibus_isa_ext::eval_step() {
    VL_DEBUG_IF(VL_DBG_MSGF("+++++TOP Evaluate Vomnibus_isa_ext::eval_step\n"); );
    m_evalLoop.eval();
}

void Vomnibus_isa_ext::evalBegin() {
#ifdef VL_DEBUG
    // Debug assertions
    Vomnibus_isa_ext___024root___eval_debug_assertions(&(vlSymsp->vlInst.TOP));
#endif  // VL_DEBUG
    vlSymsp->__Vm_deleter.deleteAll();
}

void Vomnibus_isa_ext::evalEnd() {
    // Evaluate cleanup
    Verilated::endOfEval(vlSymsp->__Vm_evalMsgQp);
}

void Vomnibus_isa_ext::evalStatic() {
    Vomnibus_isa_ext___024root___eval_static(&(vlSymsp->vlInst.TOP));
}

void Vomnibus_isa_ext::evalInitial() {
    Vomnibus_isa_ext___024root___eval_initial(&(vlSymsp->vlInst.TOP));
}

bool Vomnibus_isa_ext::evalStl(bool firstIteration) {
    return Vomnibus_isa_ext___024root___eval_stl(&(vlSymsp->vlInst.TOP), firstIteration);
}

void Vomnibus_isa_ext::evalSample() {
    Vomnibus_isa_ext___024root___eval_sample(&(vlSymsp->vlInst.TOP));
}

bool Vomnibus_isa_ext::evalIco(bool firstIteration) {
    return Vomnibus_isa_ext___024root___eval_ico(&(vlSymsp->vlInst.TOP), firstIteration);
}

bool Vomnibus_isa_ext::evalAct() {
    return Vomnibus_isa_ext___024root___eval_act(&(vlSymsp->vlInst.TOP));
}

bool Vomnibus_isa_ext::evalInact() {
    return Vomnibus_isa_ext___024root___eval_inact(&(vlSymsp->vlInst.TOP));
}

bool Vomnibus_isa_ext::evalNba() {
    return Vomnibus_isa_ext___024root___eval_nba(&(vlSymsp->vlInst.TOP));
}

bool Vomnibus_isa_ext::evalObs() {
    return Vomnibus_isa_ext___024root___eval_obs(&(vlSymsp->vlInst.TOP));
}

bool Vomnibus_isa_ext::evalReact() {
    return Vomnibus_isa_ext___024root___eval_react(&(vlSymsp->vlInst.TOP));
}

void Vomnibus_isa_ext::evalPostponed() {
    Vomnibus_isa_ext___024root___eval_postponed(&(vlSymsp->vlInst.TOP));
}

void Vomnibus_isa_ext::evalFinal() {
    Vomnibus_isa_ext___024root___eval_final(&(vlSymsp->vlInst.TOP));
}

VL_ATTR_COLD void Vomnibus_isa_ext::dumpTriggersStl() {
    Vomnibus_isa_ext___024root___eval_dump_triggers__stl(&(vlSymsp->vlInst.TOP));
}

VL_ATTR_COLD void Vomnibus_isa_ext::dumpTriggersIco() {
    Vomnibus_isa_ext___024root___eval_dump_triggers__ico(&(vlSymsp->vlInst.TOP));
}

VL_ATTR_COLD void Vomnibus_isa_ext::dumpTriggersAct() {
    Vomnibus_isa_ext___024root___eval_dump_triggers__act(&(vlSymsp->vlInst.TOP));
}

VL_ATTR_COLD void Vomnibus_isa_ext::dumpTriggersNba() {
    Vomnibus_isa_ext___024root___eval_dump_triggers__nba(&(vlSymsp->vlInst.TOP));
}

VL_ATTR_COLD void Vomnibus_isa_ext::dumpTriggersObs() {
    Vomnibus_isa_ext___024root___eval_dump_triggers__obs(&(vlSymsp->vlInst.TOP));
}

VL_ATTR_COLD void Vomnibus_isa_ext::dumpTriggersReact() {
    Vomnibus_isa_ext___024root___eval_dump_triggers__react(&(vlSymsp->vlInst.TOP));
}

//============================================================
// Events and timing
bool Vomnibus_isa_ext::eventsPending() { return false; }

uint64_t Vomnibus_isa_ext::nextTimeSlot() {
    VL_FATAL_MT(__FILE__, __LINE__, "", "No delays in the design");
    return 0;
}

//============================================================
// Utilities

const char* Vomnibus_isa_ext::name() const {
    return vlSymsp->name();
}

//============================================================
// Invoke final blocks

VL_ATTR_COLD void Vomnibus_isa_ext::final() {
    contextp()->executingFinal(true);
    evalFinal();
    contextp()->executingFinal(false);
}

//============================================================
// Implementations of abstract methods from VerilatedModel

const char* Vomnibus_isa_ext::hierName() const { return vlSymsp->name(); }
const char* Vomnibus_isa_ext::modelName() const { return "Vomnibus_isa_ext"; }
unsigned Vomnibus_isa_ext::threads() const { return 1; }
void Vomnibus_isa_ext::prepareClone() const { contextp()->prepareClone(); }
void Vomnibus_isa_ext::atClone() const {
    contextp()->threadPoolpOnClone();
}
