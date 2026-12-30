// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Model implementation (design independent parts)

#include "Vomnibus_vector_bridge__pch.h"

//============================================================
// Constructors

Vomnibus_vector_bridge::Vomnibus_vector_bridge(VerilatedContext* _vcontextp__, const char* _vcname__)
    : Vomnibus_vector_bridge{_vcontextp__, _vcname__, true} {}

Vomnibus_vector_bridge::Vomnibus_vector_bridge(VerilatedContext* _vcontextp__, const char* _vcname__, bool _vcisRoot__)
    : VerilatedModel{*_vcontextp__}
    , vlSymsp{new Vomnibus_vector_bridge__Syms(contextp(), this, _vcname__, _vcisRoot__)}
    , m_evalLoop{*this, /*convergeLimit:*/ 10000}
    , clk{vlSymsp->vlInst.TOP.__VprimaryPorts.clk}
    , rst_n{vlSymsp->vlInst.TOP.__VprimaryPorts.rst_n}
    , vreg_we{vlSymsp->vlInst.TOP.__VprimaryPorts.vreg_we}
    , guest_isa_mode{vlSymsp->vlInst.TOP.__VprimaryPorts.guest_isa_mode}
    , guest_vreg_idx{vlSymsp->vlInst.TOP.__VprimaryPorts.guest_vreg_idx}
    , guest_vreg_wdata{vlSymsp->vlInst.TOP.__VprimaryPorts.guest_vreg_wdata}
    , guest_vreg_rdata{vlSymsp->vlInst.TOP.__VprimaryPorts.guest_vreg_rdata}
    , rvv_vreg_addr{vlSymsp->vlInst.TOP.__VprimaryPorts.rvv_vreg_addr}
    , rvv_vreg_we{vlSymsp->vlInst.TOP.__VprimaryPorts.rvv_vreg_we}
    , rvv_vreg_wdata{vlSymsp->vlInst.TOP.__VprimaryPorts.rvv_vreg_wdata}
    , rvv_byte_mask{vlSymsp->vlInst.TOP.__VprimaryPorts.rvv_byte_mask}
    , rvv_vreg_rdata{vlSymsp->vlInst.TOP.__VprimaryPorts.rvv_vreg_rdata}
    , rootp{&(vlSymsp->vlInst.TOP)}
{
    // Register model with the context
    contextp()->addModel(this);
}

Vomnibus_vector_bridge::Vomnibus_vector_bridge(const char* _vcname__)
    : Vomnibus_vector_bridge(Verilated::threadContextp(), _vcname__)
{
}

//============================================================
// Destructor

Vomnibus_vector_bridge::~Vomnibus_vector_bridge() {
    delete vlSymsp;
}

//============================================================
// Evaluation function

#ifdef VL_DEBUG
void Vomnibus_vector_bridge___024root___eval_debug_assertions(Vomnibus_vector_bridge___024root* vlSelf);
#endif  // VL_DEBUG
VL_ATTR_COLD void Vomnibus_vector_bridge___024root___eval_static(Vomnibus_vector_bridge___024root* vlSelf);
VL_ATTR_COLD void Vomnibus_vector_bridge___024root___eval_initial(Vomnibus_vector_bridge___024root* vlSelf);
VL_ATTR_COLD bool Vomnibus_vector_bridge___024root___eval_stl(Vomnibus_vector_bridge___024root* vlSelf, ::CData/*0:0*/ firstIteration);
void Vomnibus_vector_bridge___024root___eval_sample(Vomnibus_vector_bridge___024root* vlSelf);
bool Vomnibus_vector_bridge___024root___eval_ico(Vomnibus_vector_bridge___024root* vlSelf, ::CData/*0:0*/ firstIteration);
bool Vomnibus_vector_bridge___024root___eval_act(Vomnibus_vector_bridge___024root* vlSelf);
bool Vomnibus_vector_bridge___024root___eval_inact(Vomnibus_vector_bridge___024root* vlSelf);
bool Vomnibus_vector_bridge___024root___eval_nba(Vomnibus_vector_bridge___024root* vlSelf);
bool Vomnibus_vector_bridge___024root___eval_obs(Vomnibus_vector_bridge___024root* vlSelf);
bool Vomnibus_vector_bridge___024root___eval_react(Vomnibus_vector_bridge___024root* vlSelf);
void Vomnibus_vector_bridge___024root___eval_postponed(Vomnibus_vector_bridge___024root* vlSelf);
VL_ATTR_COLD void Vomnibus_vector_bridge___024root___eval_final(Vomnibus_vector_bridge___024root* vlSelf);
VL_ATTR_COLD void Vomnibus_vector_bridge___024root___eval_dump_triggers__stl(Vomnibus_vector_bridge___024root* vlSelf);
VL_ATTR_COLD void Vomnibus_vector_bridge___024root___eval_dump_triggers__ico(Vomnibus_vector_bridge___024root* vlSelf);
VL_ATTR_COLD void Vomnibus_vector_bridge___024root___eval_dump_triggers__act(Vomnibus_vector_bridge___024root* vlSelf);
VL_ATTR_COLD void Vomnibus_vector_bridge___024root___eval_dump_triggers__nba(Vomnibus_vector_bridge___024root* vlSelf);
VL_ATTR_COLD void Vomnibus_vector_bridge___024root___eval_dump_triggers__obs(Vomnibus_vector_bridge___024root* vlSelf);
VL_ATTR_COLD void Vomnibus_vector_bridge___024root___eval_dump_triggers__react(Vomnibus_vector_bridge___024root* vlSelf);

void Vomnibus_vector_bridge::eval_step() {
    VL_DEBUG_IF(VL_DBG_MSGF("+++++TOP Evaluate Vomnibus_vector_bridge::eval_step\n"); );
    m_evalLoop.eval();
}

void Vomnibus_vector_bridge::evalBegin() {
#ifdef VL_DEBUG
    // Debug assertions
    Vomnibus_vector_bridge___024root___eval_debug_assertions(&(vlSymsp->vlInst.TOP));
#endif  // VL_DEBUG
    vlSymsp->__Vm_deleter.deleteAll();
}

void Vomnibus_vector_bridge::evalEnd() {
    // Evaluate cleanup
    Verilated::endOfEval(vlSymsp->__Vm_evalMsgQp);
}

void Vomnibus_vector_bridge::evalStatic() {
    Vomnibus_vector_bridge___024root___eval_static(&(vlSymsp->vlInst.TOP));
}

void Vomnibus_vector_bridge::evalInitial() {
    Vomnibus_vector_bridge___024root___eval_initial(&(vlSymsp->vlInst.TOP));
}

bool Vomnibus_vector_bridge::evalStl(bool firstIteration) {
    return Vomnibus_vector_bridge___024root___eval_stl(&(vlSymsp->vlInst.TOP), firstIteration);
}

void Vomnibus_vector_bridge::evalSample() {
    Vomnibus_vector_bridge___024root___eval_sample(&(vlSymsp->vlInst.TOP));
}

bool Vomnibus_vector_bridge::evalIco(bool firstIteration) {
    return Vomnibus_vector_bridge___024root___eval_ico(&(vlSymsp->vlInst.TOP), firstIteration);
}

bool Vomnibus_vector_bridge::evalAct() {
    return Vomnibus_vector_bridge___024root___eval_act(&(vlSymsp->vlInst.TOP));
}

bool Vomnibus_vector_bridge::evalInact() {
    return Vomnibus_vector_bridge___024root___eval_inact(&(vlSymsp->vlInst.TOP));
}

bool Vomnibus_vector_bridge::evalNba() {
    return Vomnibus_vector_bridge___024root___eval_nba(&(vlSymsp->vlInst.TOP));
}

bool Vomnibus_vector_bridge::evalObs() {
    return Vomnibus_vector_bridge___024root___eval_obs(&(vlSymsp->vlInst.TOP));
}

bool Vomnibus_vector_bridge::evalReact() {
    return Vomnibus_vector_bridge___024root___eval_react(&(vlSymsp->vlInst.TOP));
}

void Vomnibus_vector_bridge::evalPostponed() {
    Vomnibus_vector_bridge___024root___eval_postponed(&(vlSymsp->vlInst.TOP));
}

void Vomnibus_vector_bridge::evalFinal() {
    Vomnibus_vector_bridge___024root___eval_final(&(vlSymsp->vlInst.TOP));
}

VL_ATTR_COLD void Vomnibus_vector_bridge::dumpTriggersStl() {
    Vomnibus_vector_bridge___024root___eval_dump_triggers__stl(&(vlSymsp->vlInst.TOP));
}

VL_ATTR_COLD void Vomnibus_vector_bridge::dumpTriggersIco() {
    Vomnibus_vector_bridge___024root___eval_dump_triggers__ico(&(vlSymsp->vlInst.TOP));
}

VL_ATTR_COLD void Vomnibus_vector_bridge::dumpTriggersAct() {
    Vomnibus_vector_bridge___024root___eval_dump_triggers__act(&(vlSymsp->vlInst.TOP));
}

VL_ATTR_COLD void Vomnibus_vector_bridge::dumpTriggersNba() {
    Vomnibus_vector_bridge___024root___eval_dump_triggers__nba(&(vlSymsp->vlInst.TOP));
}

VL_ATTR_COLD void Vomnibus_vector_bridge::dumpTriggersObs() {
    Vomnibus_vector_bridge___024root___eval_dump_triggers__obs(&(vlSymsp->vlInst.TOP));
}

VL_ATTR_COLD void Vomnibus_vector_bridge::dumpTriggersReact() {
    Vomnibus_vector_bridge___024root___eval_dump_triggers__react(&(vlSymsp->vlInst.TOP));
}

//============================================================
// Events and timing
bool Vomnibus_vector_bridge::eventsPending() { return false; }

uint64_t Vomnibus_vector_bridge::nextTimeSlot() {
    VL_FATAL_MT(__FILE__, __LINE__, "", "No delays in the design");
    return 0;
}

//============================================================
// Utilities

const char* Vomnibus_vector_bridge::name() const {
    return vlSymsp->name();
}

//============================================================
// Invoke final blocks

VL_ATTR_COLD void Vomnibus_vector_bridge::final() {
    contextp()->executingFinal(true);
    evalFinal();
    contextp()->executingFinal(false);
}

//============================================================
// Implementations of abstract methods from VerilatedModel

const char* Vomnibus_vector_bridge::hierName() const { return vlSymsp->name(); }
const char* Vomnibus_vector_bridge::modelName() const { return "Vomnibus_vector_bridge"; }
unsigned Vomnibus_vector_bridge::threads() const { return 1; }
void Vomnibus_vector_bridge::prepareClone() const { contextp()->prepareClone(); }
void Vomnibus_vector_bridge::atClone() const {
    contextp()->threadPoolpOnClone();
}
