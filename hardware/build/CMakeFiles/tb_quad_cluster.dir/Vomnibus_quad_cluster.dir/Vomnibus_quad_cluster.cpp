// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Model implementation (design independent parts)

#include "Vomnibus_quad_cluster__pch.h"

//============================================================
// Constructors

Vomnibus_quad_cluster::Vomnibus_quad_cluster(VerilatedContext* _vcontextp__, const char* _vcname__)
    : Vomnibus_quad_cluster{_vcontextp__, _vcname__, true} {}

Vomnibus_quad_cluster::Vomnibus_quad_cluster(VerilatedContext* _vcontextp__, const char* _vcname__, bool _vcisRoot__)
    : VerilatedModel{*_vcontextp__}
    , vlSymsp{new Vomnibus_quad_cluster__Syms(contextp(), this, _vcname__, _vcisRoot__)}
    , m_evalLoop{*this, /*convergeLimit:*/ 10000}
    , clk{vlSymsp->vlInst.TOP.__VprimaryPorts.clk}
    , rst_n{vlSymsp->vlInst.TOP.__VprimaryPorts.rst_n}
    , core_guest_isa{vlSymsp->vlInst.TOP.__VprimaryPorts.core_guest_isa}
    , core_imem_rdata{vlSymsp->vlInst.TOP.__VprimaryPorts.core_imem_rdata}
    , core_imem_addr{vlSymsp->vlInst.TOP.__VprimaryPorts.core_imem_addr}
    , tlb_we{vlSymsp->vlInst.TOP.__VprimaryPorts.tlb_we}
    , tlb_slot{vlSymsp->vlInst.TOP.__VprimaryPorts.tlb_slot}
    , cfg_gva_vpn{vlSymsp->vlInst.TOP.__VprimaryPorts.cfg_gva_vpn}
    , cfg_hpa_ppn{vlSymsp->vlInst.TOP.__VprimaryPorts.cfg_hpa_ppn}
    , cfg_is_jit_code{vlSymsp->vlInst.TOP.__VprimaryPorts.cfg_is_jit_code}
    , cfg_valid{vlSymsp->vlInst.TOP.__VprimaryPorts.cfg_valid}
    , bus_master_id{vlSymsp->vlInst.TOP.__VprimaryPorts.bus_master_id}
    , dmem_req_valid{vlSymsp->vlInst.TOP.__VprimaryPorts.dmem_req_valid}
    , dmem_is_write{vlSymsp->vlInst.TOP.__VprimaryPorts.dmem_is_write}
    , dmem_guest_vaddr{vlSymsp->vlInst.TOP.__VprimaryPorts.dmem_guest_vaddr}
    , dmem_wdata{vlSymsp->vlInst.TOP.__VprimaryPorts.dmem_wdata}
    , core_wb_data{vlSymsp->vlInst.TOP.__VprimaryPorts.core_wb_data}
    , core_wb_addr{vlSymsp->vlInst.TOP.__VprimaryPorts.core_wb_addr}
    , core_wb_we{vlSymsp->vlInst.TOP.__VprimaryPorts.core_wb_we}
    , core_tso_en{vlSymsp->vlInst.TOP.__VprimaryPorts.core_tso_en}
    , cluster_smc_irq{vlSymsp->vlInst.TOP.__VprimaryPorts.cluster_smc_irq}
    , cluster_smc_gpa{vlSymsp->vlInst.TOP.__VprimaryPorts.cluster_smc_gpa}
    , snoop_invalidate_mask{vlSymsp->vlInst.TOP.__VprimaryPorts.snoop_invalidate_mask}
    , rootp{&(vlSymsp->vlInst.TOP)}
{
    // Register model with the context
    contextp()->addModel(this);
}

Vomnibus_quad_cluster::Vomnibus_quad_cluster(const char* _vcname__)
    : Vomnibus_quad_cluster(Verilated::threadContextp(), _vcname__)
{
}

//============================================================
// Destructor

Vomnibus_quad_cluster::~Vomnibus_quad_cluster() {
    delete vlSymsp;
}

//============================================================
// Evaluation function

#ifdef VL_DEBUG
void Vomnibus_quad_cluster___024root___eval_debug_assertions(Vomnibus_quad_cluster___024root* vlSelf);
#endif  // VL_DEBUG
VL_ATTR_COLD void Vomnibus_quad_cluster___024root___eval_static(Vomnibus_quad_cluster___024root* vlSelf);
VL_ATTR_COLD void Vomnibus_quad_cluster___024root___eval_initial(Vomnibus_quad_cluster___024root* vlSelf);
VL_ATTR_COLD bool Vomnibus_quad_cluster___024root___eval_stl(Vomnibus_quad_cluster___024root* vlSelf, ::CData/*0:0*/ firstIteration);
void Vomnibus_quad_cluster___024root___eval_sample(Vomnibus_quad_cluster___024root* vlSelf);
bool Vomnibus_quad_cluster___024root___eval_ico(Vomnibus_quad_cluster___024root* vlSelf, ::CData/*0:0*/ firstIteration);
bool Vomnibus_quad_cluster___024root___eval_act(Vomnibus_quad_cluster___024root* vlSelf);
bool Vomnibus_quad_cluster___024root___eval_inact(Vomnibus_quad_cluster___024root* vlSelf);
bool Vomnibus_quad_cluster___024root___eval_nba(Vomnibus_quad_cluster___024root* vlSelf);
bool Vomnibus_quad_cluster___024root___eval_obs(Vomnibus_quad_cluster___024root* vlSelf);
bool Vomnibus_quad_cluster___024root___eval_react(Vomnibus_quad_cluster___024root* vlSelf);
void Vomnibus_quad_cluster___024root___eval_postponed(Vomnibus_quad_cluster___024root* vlSelf);
VL_ATTR_COLD void Vomnibus_quad_cluster___024root___eval_final(Vomnibus_quad_cluster___024root* vlSelf);
VL_ATTR_COLD void Vomnibus_quad_cluster___024root___eval_dump_triggers__stl(Vomnibus_quad_cluster___024root* vlSelf);
VL_ATTR_COLD void Vomnibus_quad_cluster___024root___eval_dump_triggers__ico(Vomnibus_quad_cluster___024root* vlSelf);
VL_ATTR_COLD void Vomnibus_quad_cluster___024root___eval_dump_triggers__act(Vomnibus_quad_cluster___024root* vlSelf);
VL_ATTR_COLD void Vomnibus_quad_cluster___024root___eval_dump_triggers__nba(Vomnibus_quad_cluster___024root* vlSelf);
VL_ATTR_COLD void Vomnibus_quad_cluster___024root___eval_dump_triggers__obs(Vomnibus_quad_cluster___024root* vlSelf);
VL_ATTR_COLD void Vomnibus_quad_cluster___024root___eval_dump_triggers__react(Vomnibus_quad_cluster___024root* vlSelf);

void Vomnibus_quad_cluster::eval_step() {
    VL_DEBUG_IF(VL_DBG_MSGF("+++++TOP Evaluate Vomnibus_quad_cluster::eval_step\n"); );
    m_evalLoop.eval();
}

void Vomnibus_quad_cluster::evalBegin() {
#ifdef VL_DEBUG
    // Debug assertions
    Vomnibus_quad_cluster___024root___eval_debug_assertions(&(vlSymsp->vlInst.TOP));
#endif  // VL_DEBUG
    vlSymsp->__Vm_deleter.deleteAll();
}

void Vomnibus_quad_cluster::evalEnd() {
    // Evaluate cleanup
    Verilated::endOfEval(vlSymsp->__Vm_evalMsgQp);
}

void Vomnibus_quad_cluster::evalStatic() {
    Vomnibus_quad_cluster___024root___eval_static(&(vlSymsp->vlInst.TOP));
}

void Vomnibus_quad_cluster::evalInitial() {
    Vomnibus_quad_cluster___024root___eval_initial(&(vlSymsp->vlInst.TOP));
}

bool Vomnibus_quad_cluster::evalStl(bool firstIteration) {
    return Vomnibus_quad_cluster___024root___eval_stl(&(vlSymsp->vlInst.TOP), firstIteration);
}

void Vomnibus_quad_cluster::evalSample() {
    Vomnibus_quad_cluster___024root___eval_sample(&(vlSymsp->vlInst.TOP));
}

bool Vomnibus_quad_cluster::evalIco(bool firstIteration) {
    return Vomnibus_quad_cluster___024root___eval_ico(&(vlSymsp->vlInst.TOP), firstIteration);
}

bool Vomnibus_quad_cluster::evalAct() {
    return Vomnibus_quad_cluster___024root___eval_act(&(vlSymsp->vlInst.TOP));
}

bool Vomnibus_quad_cluster::evalInact() {
    return Vomnibus_quad_cluster___024root___eval_inact(&(vlSymsp->vlInst.TOP));
}

bool Vomnibus_quad_cluster::evalNba() {
    return Vomnibus_quad_cluster___024root___eval_nba(&(vlSymsp->vlInst.TOP));
}

bool Vomnibus_quad_cluster::evalObs() {
    return Vomnibus_quad_cluster___024root___eval_obs(&(vlSymsp->vlInst.TOP));
}

bool Vomnibus_quad_cluster::evalReact() {
    return Vomnibus_quad_cluster___024root___eval_react(&(vlSymsp->vlInst.TOP));
}

void Vomnibus_quad_cluster::evalPostponed() {
    Vomnibus_quad_cluster___024root___eval_postponed(&(vlSymsp->vlInst.TOP));
}

void Vomnibus_quad_cluster::evalFinal() {
    Vomnibus_quad_cluster___024root___eval_final(&(vlSymsp->vlInst.TOP));
}

VL_ATTR_COLD void Vomnibus_quad_cluster::dumpTriggersStl() {
    Vomnibus_quad_cluster___024root___eval_dump_triggers__stl(&(vlSymsp->vlInst.TOP));
}

VL_ATTR_COLD void Vomnibus_quad_cluster::dumpTriggersIco() {
    Vomnibus_quad_cluster___024root___eval_dump_triggers__ico(&(vlSymsp->vlInst.TOP));
}

VL_ATTR_COLD void Vomnibus_quad_cluster::dumpTriggersAct() {
    Vomnibus_quad_cluster___024root___eval_dump_triggers__act(&(vlSymsp->vlInst.TOP));
}

VL_ATTR_COLD void Vomnibus_quad_cluster::dumpTriggersNba() {
    Vomnibus_quad_cluster___024root___eval_dump_triggers__nba(&(vlSymsp->vlInst.TOP));
}

VL_ATTR_COLD void Vomnibus_quad_cluster::dumpTriggersObs() {
    Vomnibus_quad_cluster___024root___eval_dump_triggers__obs(&(vlSymsp->vlInst.TOP));
}

VL_ATTR_COLD void Vomnibus_quad_cluster::dumpTriggersReact() {
    Vomnibus_quad_cluster___024root___eval_dump_triggers__react(&(vlSymsp->vlInst.TOP));
}

//============================================================
// Events and timing
bool Vomnibus_quad_cluster::eventsPending() { return false; }

uint64_t Vomnibus_quad_cluster::nextTimeSlot() {
    VL_FATAL_MT(__FILE__, __LINE__, "", "No delays in the design");
    return 0;
}

//============================================================
// Utilities

const char* Vomnibus_quad_cluster::name() const {
    return vlSymsp->name();
}

//============================================================
// Invoke final blocks

VL_ATTR_COLD void Vomnibus_quad_cluster::final() {
    contextp()->executingFinal(true);
    evalFinal();
    contextp()->executingFinal(false);
}

//============================================================
// Implementations of abstract methods from VerilatedModel

const char* Vomnibus_quad_cluster::hierName() const { return vlSymsp->name(); }
const char* Vomnibus_quad_cluster::modelName() const { return "Vomnibus_quad_cluster"; }
unsigned Vomnibus_quad_cluster::threads() const { return 1; }
void Vomnibus_quad_cluster::prepareClone() const { contextp()->prepareClone(); }
void Vomnibus_quad_cluster::atClone() const {
    contextp()->threadPoolpOnClone();
}
