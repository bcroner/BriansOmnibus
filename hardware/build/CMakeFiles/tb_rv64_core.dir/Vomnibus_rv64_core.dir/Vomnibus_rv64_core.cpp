// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Model implementation (design independent parts)

#include "Vomnibus_rv64_core__pch.h"

//============================================================
// Constructors

Vomnibus_rv64_core::Vomnibus_rv64_core(VerilatedContext* _vcontextp__, const char* _vcname__)
    : Vomnibus_rv64_core{_vcontextp__, _vcname__, true} {}

Vomnibus_rv64_core::Vomnibus_rv64_core(VerilatedContext* _vcontextp__, const char* _vcname__, bool _vcisRoot__)
    : VerilatedModel{*_vcontextp__}
    , vlSymsp{new Vomnibus_rv64_core__Syms(contextp(), this, _vcname__, _vcisRoot__)}
    , m_evalLoop{*this, /*convergeLimit:*/ 10000}
    , clk{vlSymsp->vlInst.TOP.__VprimaryPorts.clk}
    , rst_n{vlSymsp->vlInst.TOP.__VprimaryPorts.rst_n}
    , active_guest_isa{vlSymsp->vlInst.TOP.__VprimaryPorts.active_guest_isa}
    , csr_we{vlSymsp->vlInst.TOP.__VprimaryPorts.csr_we}
    , csr_addr{vlSymsp->vlInst.TOP.__VprimaryPorts.csr_addr}
    , csr_wdata{vlSymsp->vlInst.TOP.__VprimaryPorts.csr_wdata}
    , csr_rdata{vlSymsp->vlInst.TOP.__VprimaryPorts.csr_rdata}
    , alu_op_a{vlSymsp->vlInst.TOP.__VprimaryPorts.alu_op_a}
    , alu_op_b{vlSymsp->vlInst.TOP.__VprimaryPorts.alu_op_b}
    , alu_sub_mode{vlSymsp->vlInst.TOP.__VprimaryPorts.alu_sub_mode}
    , flag_update_en{vlSymsp->vlInst.TOP.__VprimaryPorts.flag_update_en}
    , alu_result{vlSymsp->vlInst.TOP.__VprimaryPorts.alu_result}
    , tso_memory_en{vlSymsp->vlInst.TOP.__VprimaryPorts.tso_memory_en}
    , guest_vreg_idx{vlSymsp->vlInst.TOP.__VprimaryPorts.guest_vreg_idx}
    , vreg_we{vlSymsp->vlInst.TOP.__VprimaryPorts.vreg_we}
    , guest_vreg_wdata{vlSymsp->vlInst.TOP.__VprimaryPorts.guest_vreg_wdata}
    , guest_vreg_rdata{vlSymsp->vlInst.TOP.__VprimaryPorts.guest_vreg_rdata}
    , rootp{&(vlSymsp->vlInst.TOP)}
{
    // Register model with the context
    contextp()->addModel(this);
}

Vomnibus_rv64_core::Vomnibus_rv64_core(const char* _vcname__)
    : Vomnibus_rv64_core(Verilated::threadContextp(), _vcname__)
{
}

//============================================================
// Destructor

Vomnibus_rv64_core::~Vomnibus_rv64_core() {
    delete vlSymsp;
}

//============================================================
// Evaluation function

#ifdef VL_DEBUG
void Vomnibus_rv64_core___024root___eval_debug_assertions(Vomnibus_rv64_core___024root* vlSelf);
#endif  // VL_DEBUG
VL_ATTR_COLD void Vomnibus_rv64_core___024root___eval_static(Vomnibus_rv64_core___024root* vlSelf);
VL_ATTR_COLD void Vomnibus_rv64_core___024root___eval_initial(Vomnibus_rv64_core___024root* vlSelf);
VL_ATTR_COLD bool Vomnibus_rv64_core___024root___eval_stl(Vomnibus_rv64_core___024root* vlSelf, ::CData/*0:0*/ firstIteration);
void Vomnibus_rv64_core___024root___eval_sample(Vomnibus_rv64_core___024root* vlSelf);
bool Vomnibus_rv64_core___024root___eval_ico(Vomnibus_rv64_core___024root* vlSelf, ::CData/*0:0*/ firstIteration);
bool Vomnibus_rv64_core___024root___eval_act(Vomnibus_rv64_core___024root* vlSelf);
bool Vomnibus_rv64_core___024root___eval_inact(Vomnibus_rv64_core___024root* vlSelf);
bool Vomnibus_rv64_core___024root___eval_nba(Vomnibus_rv64_core___024root* vlSelf);
bool Vomnibus_rv64_core___024root___eval_obs(Vomnibus_rv64_core___024root* vlSelf);
bool Vomnibus_rv64_core___024root___eval_react(Vomnibus_rv64_core___024root* vlSelf);
void Vomnibus_rv64_core___024root___eval_postponed(Vomnibus_rv64_core___024root* vlSelf);
VL_ATTR_COLD void Vomnibus_rv64_core___024root___eval_final(Vomnibus_rv64_core___024root* vlSelf);
VL_ATTR_COLD void Vomnibus_rv64_core___024root___eval_dump_triggers__stl(Vomnibus_rv64_core___024root* vlSelf);
VL_ATTR_COLD void Vomnibus_rv64_core___024root___eval_dump_triggers__ico(Vomnibus_rv64_core___024root* vlSelf);
VL_ATTR_COLD void Vomnibus_rv64_core___024root___eval_dump_triggers__act(Vomnibus_rv64_core___024root* vlSelf);
VL_ATTR_COLD void Vomnibus_rv64_core___024root___eval_dump_triggers__nba(Vomnibus_rv64_core___024root* vlSelf);
VL_ATTR_COLD void Vomnibus_rv64_core___024root___eval_dump_triggers__obs(Vomnibus_rv64_core___024root* vlSelf);
VL_ATTR_COLD void Vomnibus_rv64_core___024root___eval_dump_triggers__react(Vomnibus_rv64_core___024root* vlSelf);

void Vomnibus_rv64_core::eval_step() {
    VL_DEBUG_IF(VL_DBG_MSGF("+++++TOP Evaluate Vomnibus_rv64_core::eval_step\n"); );
    m_evalLoop.eval();
}

void Vomnibus_rv64_core::evalBegin() {
#ifdef VL_DEBUG
    // Debug assertions
    Vomnibus_rv64_core___024root___eval_debug_assertions(&(vlSymsp->vlInst.TOP));
#endif  // VL_DEBUG
    vlSymsp->__Vm_deleter.deleteAll();
}

void Vomnibus_rv64_core::evalEnd() {
    // Evaluate cleanup
    Verilated::endOfEval(vlSymsp->__Vm_evalMsgQp);
}

void Vomnibus_rv64_core::evalStatic() {
    Vomnibus_rv64_core___024root___eval_static(&(vlSymsp->vlInst.TOP));
}

void Vomnibus_rv64_core::evalInitial() {
    Vomnibus_rv64_core___024root___eval_initial(&(vlSymsp->vlInst.TOP));
}

bool Vomnibus_rv64_core::evalStl(bool firstIteration) {
    return Vomnibus_rv64_core___024root___eval_stl(&(vlSymsp->vlInst.TOP), firstIteration);
}

void Vomnibus_rv64_core::evalSample() {
    Vomnibus_rv64_core___024root___eval_sample(&(vlSymsp->vlInst.TOP));
}

bool Vomnibus_rv64_core::evalIco(bool firstIteration) {
    return Vomnibus_rv64_core___024root___eval_ico(&(vlSymsp->vlInst.TOP), firstIteration);
}

bool Vomnibus_rv64_core::evalAct() {
    return Vomnibus_rv64_core___024root___eval_act(&(vlSymsp->vlInst.TOP));
}

bool Vomnibus_rv64_core::evalInact() {
    return Vomnibus_rv64_core___024root___eval_inact(&(vlSymsp->vlInst.TOP));
}

bool Vomnibus_rv64_core::evalNba() {
    return Vomnibus_rv64_core___024root___eval_nba(&(vlSymsp->vlInst.TOP));
}

bool Vomnibus_rv64_core::evalObs() {
    return Vomnibus_rv64_core___024root___eval_obs(&(vlSymsp->vlInst.TOP));
}

bool Vomnibus_rv64_core::evalReact() {
    return Vomnibus_rv64_core___024root___eval_react(&(vlSymsp->vlInst.TOP));
}

void Vomnibus_rv64_core::evalPostponed() {
    Vomnibus_rv64_core___024root___eval_postponed(&(vlSymsp->vlInst.TOP));
}

void Vomnibus_rv64_core::evalFinal() {
    Vomnibus_rv64_core___024root___eval_final(&(vlSymsp->vlInst.TOP));
}

VL_ATTR_COLD void Vomnibus_rv64_core::dumpTriggersStl() {
    Vomnibus_rv64_core___024root___eval_dump_triggers__stl(&(vlSymsp->vlInst.TOP));
}

VL_ATTR_COLD void Vomnibus_rv64_core::dumpTriggersIco() {
    Vomnibus_rv64_core___024root___eval_dump_triggers__ico(&(vlSymsp->vlInst.TOP));
}

VL_ATTR_COLD void Vomnibus_rv64_core::dumpTriggersAct() {
    Vomnibus_rv64_core___024root___eval_dump_triggers__act(&(vlSymsp->vlInst.TOP));
}

VL_ATTR_COLD void Vomnibus_rv64_core::dumpTriggersNba() {
    Vomnibus_rv64_core___024root___eval_dump_triggers__nba(&(vlSymsp->vlInst.TOP));
}

VL_ATTR_COLD void Vomnibus_rv64_core::dumpTriggersObs() {
    Vomnibus_rv64_core___024root___eval_dump_triggers__obs(&(vlSymsp->vlInst.TOP));
}

VL_ATTR_COLD void Vomnibus_rv64_core::dumpTriggersReact() {
    Vomnibus_rv64_core___024root___eval_dump_triggers__react(&(vlSymsp->vlInst.TOP));
}

//============================================================
// Events and timing
bool Vomnibus_rv64_core::eventsPending() { return false; }

uint64_t Vomnibus_rv64_core::nextTimeSlot() {
    VL_FATAL_MT(__FILE__, __LINE__, "", "No delays in the design");
    return 0;
}

//============================================================
// Utilities

const char* Vomnibus_rv64_core::name() const {
    return vlSymsp->name();
}

//============================================================
// Invoke final blocks

VL_ATTR_COLD void Vomnibus_rv64_core::final() {
    contextp()->executingFinal(true);
    evalFinal();
    contextp()->executingFinal(false);
}

//============================================================
// Implementations of abstract methods from VerilatedModel

const char* Vomnibus_rv64_core::hierName() const { return vlSymsp->name(); }
const char* Vomnibus_rv64_core::modelName() const { return "Vomnibus_rv64_core"; }
unsigned Vomnibus_rv64_core::threads() const { return 1; }
void Vomnibus_rv64_core::prepareClone() const { contextp()->prepareClone(); }
void Vomnibus_rv64_core::atClone() const {
    contextp()->threadPoolpOnClone();
}
