// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Model implementation (design independent parts)

#include "Vomnibus_decoder__pch.h"

//============================================================
// Constructors

Vomnibus_decoder::Vomnibus_decoder(VerilatedContext* _vcontextp__, const char* _vcname__)
    : Vomnibus_decoder{_vcontextp__, _vcname__, true} {}

Vomnibus_decoder::Vomnibus_decoder(VerilatedContext* _vcontextp__, const char* _vcname__, bool _vcisRoot__)
    : VerilatedModel{*_vcontextp__}
    , vlSymsp{new Vomnibus_decoder__Syms(contextp(), this, _vcname__, _vcisRoot__)}
    , m_evalLoop{*this, /*convergeLimit:*/ 10000}
    , inst{vlSymsp->vlInst.TOP.__VprimaryPorts.inst}
    , rs1{vlSymsp->vlInst.TOP.__VprimaryPorts.rs1}
    , rs2{vlSymsp->vlInst.TOP.__VprimaryPorts.rs2}
    , rd{vlSymsp->vlInst.TOP.__VprimaryPorts.rd}
    , csr_addr{vlSymsp->vlInst.TOP.__VprimaryPorts.csr_addr}
    , csr_we{vlSymsp->vlInst.TOP.__VprimaryPorts.csr_we}
    , alu_sub_mode{vlSymsp->vlInst.TOP.__VprimaryPorts.alu_sub_mode}
    , flag_update_en{vlSymsp->vlInst.TOP.__VprimaryPorts.flag_update_en}
    , is_omnibus_custom{vlSymsp->vlInst.TOP.__VprimaryPorts.is_omnibus_custom}
    , custom_funct3{vlSymsp->vlInst.TOP.__VprimaryPorts.custom_funct3}
    , rootp{&(vlSymsp->vlInst.TOP)}
{
    // Register model with the context
    contextp()->addModel(this);
}

Vomnibus_decoder::Vomnibus_decoder(const char* _vcname__)
    : Vomnibus_decoder(Verilated::threadContextp(), _vcname__)
{
}

//============================================================
// Destructor

Vomnibus_decoder::~Vomnibus_decoder() {
    delete vlSymsp;
}

//============================================================
// Evaluation function

#ifdef VL_DEBUG
void Vomnibus_decoder___024root___eval_debug_assertions(Vomnibus_decoder___024root* vlSelf);
#endif  // VL_DEBUG
VL_ATTR_COLD void Vomnibus_decoder___024root___eval_static(Vomnibus_decoder___024root* vlSelf);
VL_ATTR_COLD void Vomnibus_decoder___024root___eval_initial(Vomnibus_decoder___024root* vlSelf);
VL_ATTR_COLD bool Vomnibus_decoder___024root___eval_stl(Vomnibus_decoder___024root* vlSelf, ::CData/*0:0*/ firstIteration);
void Vomnibus_decoder___024root___eval_sample(Vomnibus_decoder___024root* vlSelf);
bool Vomnibus_decoder___024root___eval_ico(Vomnibus_decoder___024root* vlSelf, ::CData/*0:0*/ firstIteration);
bool Vomnibus_decoder___024root___eval_act(Vomnibus_decoder___024root* vlSelf);
bool Vomnibus_decoder___024root___eval_inact(Vomnibus_decoder___024root* vlSelf);
bool Vomnibus_decoder___024root___eval_nba(Vomnibus_decoder___024root* vlSelf);
bool Vomnibus_decoder___024root___eval_obs(Vomnibus_decoder___024root* vlSelf);
bool Vomnibus_decoder___024root___eval_react(Vomnibus_decoder___024root* vlSelf);
void Vomnibus_decoder___024root___eval_postponed(Vomnibus_decoder___024root* vlSelf);
VL_ATTR_COLD void Vomnibus_decoder___024root___eval_final(Vomnibus_decoder___024root* vlSelf);
VL_ATTR_COLD void Vomnibus_decoder___024root___eval_dump_triggers__stl(Vomnibus_decoder___024root* vlSelf);
VL_ATTR_COLD void Vomnibus_decoder___024root___eval_dump_triggers__ico(Vomnibus_decoder___024root* vlSelf);
VL_ATTR_COLD void Vomnibus_decoder___024root___eval_dump_triggers__act(Vomnibus_decoder___024root* vlSelf);
VL_ATTR_COLD void Vomnibus_decoder___024root___eval_dump_triggers__nba(Vomnibus_decoder___024root* vlSelf);
VL_ATTR_COLD void Vomnibus_decoder___024root___eval_dump_triggers__obs(Vomnibus_decoder___024root* vlSelf);
VL_ATTR_COLD void Vomnibus_decoder___024root___eval_dump_triggers__react(Vomnibus_decoder___024root* vlSelf);

void Vomnibus_decoder::eval_step() {
    VL_DEBUG_IF(VL_DBG_MSGF("+++++TOP Evaluate Vomnibus_decoder::eval_step\n"); );
    m_evalLoop.eval();
}

void Vomnibus_decoder::evalBegin() {
#ifdef VL_DEBUG
    // Debug assertions
    Vomnibus_decoder___024root___eval_debug_assertions(&(vlSymsp->vlInst.TOP));
#endif  // VL_DEBUG
    vlSymsp->__Vm_deleter.deleteAll();
}

void Vomnibus_decoder::evalEnd() {
    // Evaluate cleanup
    Verilated::endOfEval(vlSymsp->__Vm_evalMsgQp);
}

void Vomnibus_decoder::evalStatic() {
    Vomnibus_decoder___024root___eval_static(&(vlSymsp->vlInst.TOP));
}

void Vomnibus_decoder::evalInitial() {
    Vomnibus_decoder___024root___eval_initial(&(vlSymsp->vlInst.TOP));
}

bool Vomnibus_decoder::evalStl(bool firstIteration) {
    return Vomnibus_decoder___024root___eval_stl(&(vlSymsp->vlInst.TOP), firstIteration);
}

void Vomnibus_decoder::evalSample() {
    Vomnibus_decoder___024root___eval_sample(&(vlSymsp->vlInst.TOP));
}

bool Vomnibus_decoder::evalIco(bool firstIteration) {
    return Vomnibus_decoder___024root___eval_ico(&(vlSymsp->vlInst.TOP), firstIteration);
}

bool Vomnibus_decoder::evalAct() {
    return Vomnibus_decoder___024root___eval_act(&(vlSymsp->vlInst.TOP));
}

bool Vomnibus_decoder::evalInact() {
    return Vomnibus_decoder___024root___eval_inact(&(vlSymsp->vlInst.TOP));
}

bool Vomnibus_decoder::evalNba() {
    return Vomnibus_decoder___024root___eval_nba(&(vlSymsp->vlInst.TOP));
}

bool Vomnibus_decoder::evalObs() {
    return Vomnibus_decoder___024root___eval_obs(&(vlSymsp->vlInst.TOP));
}

bool Vomnibus_decoder::evalReact() {
    return Vomnibus_decoder___024root___eval_react(&(vlSymsp->vlInst.TOP));
}

void Vomnibus_decoder::evalPostponed() {
    Vomnibus_decoder___024root___eval_postponed(&(vlSymsp->vlInst.TOP));
}

void Vomnibus_decoder::evalFinal() {
    Vomnibus_decoder___024root___eval_final(&(vlSymsp->vlInst.TOP));
}

VL_ATTR_COLD void Vomnibus_decoder::dumpTriggersStl() {
    Vomnibus_decoder___024root___eval_dump_triggers__stl(&(vlSymsp->vlInst.TOP));
}

VL_ATTR_COLD void Vomnibus_decoder::dumpTriggersIco() {
    Vomnibus_decoder___024root___eval_dump_triggers__ico(&(vlSymsp->vlInst.TOP));
}

VL_ATTR_COLD void Vomnibus_decoder::dumpTriggersAct() {
    Vomnibus_decoder___024root___eval_dump_triggers__act(&(vlSymsp->vlInst.TOP));
}

VL_ATTR_COLD void Vomnibus_decoder::dumpTriggersNba() {
    Vomnibus_decoder___024root___eval_dump_triggers__nba(&(vlSymsp->vlInst.TOP));
}

VL_ATTR_COLD void Vomnibus_decoder::dumpTriggersObs() {
    Vomnibus_decoder___024root___eval_dump_triggers__obs(&(vlSymsp->vlInst.TOP));
}

VL_ATTR_COLD void Vomnibus_decoder::dumpTriggersReact() {
    Vomnibus_decoder___024root___eval_dump_triggers__react(&(vlSymsp->vlInst.TOP));
}

//============================================================
// Events and timing
bool Vomnibus_decoder::eventsPending() { return false; }

uint64_t Vomnibus_decoder::nextTimeSlot() {
    VL_FATAL_MT(__FILE__, __LINE__, "", "No delays in the design");
    return 0;
}

//============================================================
// Utilities

const char* Vomnibus_decoder::name() const {
    return vlSymsp->name();
}

//============================================================
// Invoke final blocks

VL_ATTR_COLD void Vomnibus_decoder::final() {
    contextp()->executingFinal(true);
    evalFinal();
    contextp()->executingFinal(false);
}

//============================================================
// Implementations of abstract methods from VerilatedModel

const char* Vomnibus_decoder::hierName() const { return vlSymsp->name(); }
const char* Vomnibus_decoder::modelName() const { return "Vomnibus_decoder"; }
unsigned Vomnibus_decoder::threads() const { return 1; }
void Vomnibus_decoder::prepareClone() const { contextp()->prepareClone(); }
void Vomnibus_decoder::atClone() const {
    contextp()->threadPoolpOnClone();
}
