// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vomnibus_soc.h for the primary calling header

#include "Vomnibus_soc__pch.h"

void Vomnibus_soc___024root___nba_sequent__TOP__2(Vomnibus_soc___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_soc___024root___nba_sequent__TOP__2\n"); );
    Vomnibus_soc__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if (vlSelfRef.__VprimaryPorts.rst_n) {
        vlSelfRef.omnibus_soc__DOT__u_boner_mmio__DOT____Vcellinp__u_dma_2sat__rst_n 
            = vlSelfRef.omnibus_soc__DOT__u_boner_mmio__DOT__soft_rst_n;
        vlSelfRef.omnibus_soc__DOT__u_boner_mmio__DOT__host_l1_we_pulse = 0U;
        vlSelfRef.omnibus_soc__DOT__u_boner_mmio__DOT__dma_start_pulse = 0U;
        if (vlSelfRef.omnibus_soc__DOT__u_boner_mmio__DOT__aw_fire) {
            if ((1U & (~ (::IData)((vlSelfRef.__VprimaryPorts.translated_hpa 
                                    >> 7U))))) {
                if ((1U & (~ (::IData)((vlSelfRef.__VprimaryPorts.translated_hpa 
                                        >> 6U))))) {
                    if ((1U & (::IData)((vlSelfRef.__VprimaryPorts.translated_hpa 
                                         >> 5U)))) {
                        if ((1U & (::IData)((vlSelfRef.__VprimaryPorts.translated_hpa 
                                             >> 4U)))) {
                            if ((1U & (::IData)((vlSelfRef.__VprimaryPorts.translated_hpa 
                                                 >> 3U)))) {
                                if ((1U & (~ (::IData)(
                                                       (vlSelfRef.__VprimaryPorts.translated_hpa 
                                                        >> 2U))))) {
                                    if ((1U & (~ (::IData)(
                                                           (vlSelfRef.__VprimaryPorts.translated_hpa 
                                                            >> 1U))))) {
                                        if ((1U & (~ (::IData)(vlSelfRef.__VprimaryPorts.translated_hpa)))) {
                                            vlSelfRef.omnibus_soc__DOT__u_boner_mmio__DOT__host_l1_wdata_hi 
                                                = (::IData)(vlSelfRef.__VprimaryPorts.dmem_wdata);
                                        }
                                    }
                                }
                                if ((1U & (::IData)(
                                                    (vlSelfRef.__VprimaryPorts.translated_hpa 
                                                     >> 2U)))) {
                                    if ((1U & (~ (::IData)(
                                                           (vlSelfRef.__VprimaryPorts.translated_hpa 
                                                            >> 1U))))) {
                                        if ((1U & (~ (::IData)(vlSelfRef.__VprimaryPorts.translated_hpa)))) {
                                            vlSelfRef.omnibus_soc__DOT__u_boner_mmio__DOT__host_l1_we_pulse 
                                                = (1U 
                                                   & (::IData)(vlSelfRef.__VprimaryPorts.dmem_wdata));
                                        }
                                    }
                                }
                            }
                            if ((1U & (~ (::IData)(
                                                   (vlSelfRef.__VprimaryPorts.translated_hpa 
                                                    >> 3U))))) {
                                if ((1U & (::IData)(
                                                    (vlSelfRef.__VprimaryPorts.translated_hpa 
                                                     >> 2U)))) {
                                    if ((1U & (~ (::IData)(
                                                           (vlSelfRef.__VprimaryPorts.translated_hpa 
                                                            >> 1U))))) {
                                        if ((1U & (~ (::IData)(vlSelfRef.__VprimaryPorts.translated_hpa)))) {
                                            vlSelfRef.omnibus_soc__DOT__u_boner_mmio__DOT__host_l1_wdata_lo 
                                                = (::IData)(vlSelfRef.__VprimaryPorts.dmem_wdata);
                                        }
                                    }
                                }
                            }
                        }
                    }
                    if ((1U & (~ (::IData)((vlSelfRef.__VprimaryPorts.translated_hpa 
                                            >> 5U))))) {
                        if ((1U & (~ (::IData)((vlSelfRef.__VprimaryPorts.translated_hpa 
                                                >> 4U))))) {
                            if ((1U & (~ (::IData)(
                                                   (vlSelfRef.__VprimaryPorts.translated_hpa 
                                                    >> 3U))))) {
                                if ((1U & (~ (::IData)(
                                                       (vlSelfRef.__VprimaryPorts.translated_hpa 
                                                        >> 2U))))) {
                                    if ((1U & (~ (::IData)(
                                                           (vlSelfRef.__VprimaryPorts.translated_hpa 
                                                            >> 1U))))) {
                                        if ((1U & (~ (::IData)(vlSelfRef.__VprimaryPorts.translated_hpa)))) {
                                            vlSelfRef.omnibus_soc__DOT__u_boner_mmio__DOT__irq_reg 
                                                = (0x0000000fU 
                                                   & (::IData)(
                                                               (vlSelfRef.__VprimaryPorts.dmem_wdata 
                                                                >> 8U)));
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
                if ((1U & (::IData)((vlSelfRef.__VprimaryPorts.translated_hpa 
                                     >> 6U)))) {
                    if ((1U & (~ (::IData)((vlSelfRef.__VprimaryPorts.translated_hpa 
                                            >> 5U))))) {
                        if ((1U & (::IData)((vlSelfRef.__VprimaryPorts.translated_hpa 
                                             >> 4U)))) {
                            if ((1U & (~ (::IData)(
                                                   (vlSelfRef.__VprimaryPorts.translated_hpa 
                                                    >> 3U))))) {
                                if ((1U & (~ (::IData)(
                                                       (vlSelfRef.__VprimaryPorts.translated_hpa 
                                                        >> 2U))))) {
                                    if ((1U & (~ (::IData)(
                                                           (vlSelfRef.__VprimaryPorts.translated_hpa 
                                                            >> 1U))))) {
                                        if ((1U & (~ (::IData)(vlSelfRef.__VprimaryPorts.translated_hpa)))) {
                                            vlSelfRef.omnibus_soc__DOT__u_boner_mmio__DOT__dma_base_addr 
                                                = (0x0000ffffU 
                                                   & (::IData)(vlSelfRef.__VprimaryPorts.dmem_wdata));
                                        }
                                    }
                                }
                                if ((1U & (::IData)(
                                                    (vlSelfRef.__VprimaryPorts.translated_hpa 
                                                     >> 2U)))) {
                                    if ((1U & (~ (::IData)(
                                                           (vlSelfRef.__VprimaryPorts.translated_hpa 
                                                            >> 1U))))) {
                                        if ((1U & (~ (::IData)(vlSelfRef.__VprimaryPorts.translated_hpa)))) {
                                            vlSelfRef.omnibus_soc__DOT__u_boner_mmio__DOT__dma_dst_vreg_base 
                                                = (0x0000001fU 
                                                   & (::IData)(
                                                               (vlSelfRef.__VprimaryPorts.dmem_wdata 
                                                                >> 0x00000010U)));
                                            vlSelfRef.omnibus_soc__DOT__u_boner_mmio__DOT__dma_core_mask 
                                                = (
                                                   (0U 
                                                    == 
                                                    (0x0000000fU 
                                                     & (::IData)(
                                                                 (vlSelfRef.__VprimaryPorts.dmem_wdata 
                                                                  >> 0x00000018U))))
                                                    ? 1U
                                                    : 
                                                   (0x0000000fU 
                                                    & (::IData)(
                                                                (vlSelfRef.__VprimaryPorts.dmem_wdata 
                                                                 >> 0x00000018U))));
                                            vlSelfRef.omnibus_soc__DOT__u_boner_mmio__DOT__dma_edge_count 
                                                = (0x0000ffffU 
                                                   & (::IData)(vlSelfRef.__VprimaryPorts.dmem_wdata));
                                        }
                                    }
                                }
                            }
                            if ((1U & (::IData)((vlSelfRef.__VprimaryPorts.translated_hpa 
                                                 >> 3U)))) {
                                if ((1U & (~ (::IData)(
                                                       (vlSelfRef.__VprimaryPorts.translated_hpa 
                                                        >> 2U))))) {
                                    if ((1U & (~ (::IData)(
                                                           (vlSelfRef.__VprimaryPorts.translated_hpa 
                                                            >> 1U))))) {
                                        if ((1U & (~ (::IData)(vlSelfRef.__VprimaryPorts.translated_hpa)))) {
                                            vlSelfRef.omnibus_soc__DOT__u_boner_mmio__DOT__dma_start_pulse 
                                                = (1U 
                                                   & (::IData)(vlSelfRef.__VprimaryPorts.dmem_wdata));
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    } else {
        vlSelfRef.omnibus_soc__DOT__u_boner_mmio__DOT____Vcellinp__u_dma_2sat__rst_n = 0U;
        vlSelfRef.omnibus_soc__DOT__u_boner_mmio__DOT__host_l1_wdata_hi = 0U;
        vlSelfRef.omnibus_soc__DOT__u_boner_mmio__DOT__host_l1_wdata_lo = 0U;
        vlSelfRef.omnibus_soc__DOT__u_boner_mmio__DOT__dma_base_addr = 0U;
        vlSelfRef.omnibus_soc__DOT__u_boner_mmio__DOT__dma_dst_vreg_base = 1U;
        vlSelfRef.omnibus_soc__DOT__u_boner_mmio__DOT__dma_core_mask = 1U;
        vlSelfRef.omnibus_soc__DOT__u_boner_mmio__DOT__host_l1_we_pulse = 0U;
        vlSelfRef.omnibus_soc__DOT__u_boner_mmio__DOT__dma_start_pulse = 0U;
        vlSelfRef.omnibus_soc__DOT__u_boner_mmio__DOT__dma_edge_count = 0U;
        vlSelfRef.omnibus_soc__DOT__u_boner_mmio__DOT__irq_reg = 0U;
    }
    vlSelfRef.__VprimaryPorts.translated_hpa = ((0U 
                                                 != (::IData)(vlSelfRef.__Vdfg_Regularize_777))
                                                 ? 
                                                ((((1U 
                                                    & (::IData)(vlSelfRef.__Vdfg_Regularize_769))
                                                    ? vlSelfRef.omnibus_soc__DOT__u_mmu__DOT__tlb_hpa_ppn[0U]
                                                    : 
                                                   ((2U 
                                                     & (::IData)(vlSelfRef.__Vdfg_Regularize_769))
                                                     ? vlSelfRef.omnibus_soc__DOT__u_mmu__DOT__tlb_hpa_ppn[1U]
                                                     : 
                                                    ((1U 
                                                      & (::IData)(vlSelfRef.__Vdfg_Regularize_768))
                                                      ? vlSelfRef.omnibus_soc__DOT__u_mmu__DOT__tlb_hpa_ppn[2U]
                                                      : 
                                                     ((2U 
                                                       & (::IData)(vlSelfRef.__Vdfg_Regularize_768))
                                                       ? vlSelfRef.omnibus_soc__DOT__u_mmu__DOT__tlb_hpa_ppn[3U]
                                                       : 
                                                      ((1U 
                                                        & (::IData)(vlSelfRef.__Vdfg_Regularize_764))
                                                        ? vlSelfRef.omnibus_soc__DOT__u_mmu__DOT__tlb_hpa_ppn[4U]
                                                        : 
                                                       ((2U 
                                                         & (::IData)(vlSelfRef.__Vdfg_Regularize_764))
                                                         ? vlSelfRef.omnibus_soc__DOT__u_mmu__DOT__tlb_hpa_ppn[5U]
                                                         : 
                                                        ((4U 
                                                          & (::IData)(vlSelfRef.__Vdfg_Regularize_764))
                                                          ? vlSelfRef.omnibus_soc__DOT__u_mmu__DOT__tlb_hpa_ppn[6U]
                                                          : vlSelfRef.omnibus_soc__DOT__u_mmu__DOT__tlb_hpa_ppn[7U]))))))) 
                                                  << 0x0000000cU) 
                                                 | (::QData)((::IData)(
                                                                       (0x00000fffU 
                                                                        & (::IData)(vlSelfRef.__VprimaryPorts.dmem_guest_vaddr)))))
                                                 : 
                                                ((- (::QData)((::IData)(
                                                                        (0U 
                                                                         != 
                                                                         (0x000000ffU 
                                                                          & ((::IData)(vlSelfRef.omnibus_soc__DOT__u_mmu__DOT__slot_match) 
                                                                             >> 8U)))))) 
                                                 & ((((1U 
                                                       & (::IData)(vlSelfRef.__Vdfg_Regularize_767))
                                                       ? vlSelfRef.omnibus_soc__DOT__u_mmu__DOT__tlb_hpa_ppn[8U]
                                                       : 
                                                      ((2U 
                                                        & (::IData)(vlSelfRef.__Vdfg_Regularize_767))
                                                        ? vlSelfRef.omnibus_soc__DOT__u_mmu__DOT__tlb_hpa_ppn[9U]
                                                        : 
                                                       ((1U 
                                                         & (::IData)(vlSelfRef.__Vdfg_Regularize_766))
                                                         ? vlSelfRef.omnibus_soc__DOT__u_mmu__DOT__tlb_hpa_ppn[10U]
                                                         : 
                                                        ((2U 
                                                          & (::IData)(vlSelfRef.__Vdfg_Regularize_766))
                                                          ? vlSelfRef.omnibus_soc__DOT__u_mmu__DOT__tlb_hpa_ppn[11U]
                                                          : 
                                                         ((1U 
                                                           & (::IData)(vlSelfRef.__Vdfg_Regularize_765))
                                                           ? vlSelfRef.omnibus_soc__DOT__u_mmu__DOT__tlb_hpa_ppn[12U]
                                                           : 
                                                          ((2U 
                                                            & (::IData)(vlSelfRef.__Vdfg_Regularize_765))
                                                            ? vlSelfRef.omnibus_soc__DOT__u_mmu__DOT__tlb_hpa_ppn[13U]
                                                            : 
                                                           ((1U 
                                                             & (::IData)(vlSelfRef.__Vdfg_Regularize_776))
                                                             ? vlSelfRef.omnibus_soc__DOT__u_mmu__DOT__tlb_hpa_ppn[14U]
                                                             : vlSelfRef.omnibus_soc__DOT__u_mmu__DOT__tlb_hpa_ppn[15U]))))))) 
                                                     << 0x0000000cU) 
                                                    | (::QData)((::IData)(
                                                                          (0x00000fffU 
                                                                           & (::IData)(vlSelfRef.__VprimaryPorts.dmem_guest_vaddr)))))));
    vlSelfRef.__VprimaryPorts.mmio_applesmc_sel = (
                                                   (0x0000000000030000ULL 
                                                    == 
                                                    (vlSelfRef.__VprimaryPorts.translated_hpa 
                                                     >> 0x0000000cU)) 
                                                   & (::IData)(vlSelfRef.__Vdfg_Regularize_770));
    vlSelfRef.__VprimaryPorts.mmio_virtio_sel = ((0x0000000000030001ULL 
                                                  == 
                                                  (vlSelfRef.__VprimaryPorts.translated_hpa 
                                                   >> 0x0000000cU)) 
                                                 & (::IData)(vlSelfRef.__Vdfg_Regularize_770));
    vlSelfRef.__VprimaryPorts.mmio_boner_sel = ((0x0000000000030002ULL 
                                                 == 
                                                 (vlSelfRef.__VprimaryPorts.translated_hpa 
                                                  >> 0x0000000cU)) 
                                                & (::IData)(vlSelfRef.__Vdfg_Regularize_770));
    vlSelfRef.omnibus_soc__DOT__u_boner_mmio__DOT__aw_fire 
        = ((::IData)(vlSelfRef.__VprimaryPorts.dmem_is_write) 
           & ((~ (::IData)(vlSelfRef.omnibus_soc__DOT__u_boner_mmio__DOT__s_axi_bvalid)) 
              & (::IData)(vlSelfRef.__VprimaryPorts.mmio_boner_sel)));
    vlSelfRef.omnibus_soc__DOT__u_boner_mmio__DOT__ar_fire 
        = ((~ (::IData)(vlSelfRef.omnibus_soc__DOT__u_boner_mmio__DOT__s_axi_rvalid)) 
           & ((~ (::IData)(vlSelfRef.__VprimaryPorts.dmem_is_write)) 
              & (::IData)(vlSelfRef.__VprimaryPorts.mmio_boner_sel)));
}

void Vomnibus_soc___024root___nba_sequent__TOP__0(Vomnibus_soc___024root* vlSelf);
void Vomnibus_soc___024root___nba_sequent__TOP__1(Vomnibus_soc___024root* vlSelf);

void Vomnibus_soc___024root___eval_body__nba(Vomnibus_soc___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_soc___024root___eval_body__nba\n"); );
    Vomnibus_soc__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((((3ULL & vlSelfRef.__VnbaTriggered[0U])) != 0ULL)) {
        Vomnibus_soc___024root___nba_sequent__TOP__0(vlSelf);
    }
    if ((((5ULL & vlSelfRef.__VnbaTriggered[0U])) != 0ULL)) {
        Vomnibus_soc___024root___nba_sequent__TOP__1(vlSelf);
    }
    if ((((3ULL & vlSelfRef.__VnbaTriggered[0U])) != 0ULL)) {
        Vomnibus_soc___024root___nba_sequent__TOP__2(vlSelf);
    }
    if ((((1ULL & vlSelfRef.__VnbaTriggered[0U])) != 0ULL)) {
        {
            // Inlined CFunc: _nba_sequent__TOP__3
            if ((1U == (::IData)(vlSelfRef.omnibus_soc__DOT__u_boner_mmio__DOT__u_dma_2sat__DOT__state))) {
                vlSelfRef.omnibus_soc__DOT__u_boner_mmio__DOT__mem_rd_data 
                    = vlSelfRef.omnibus_soc__DOT__u_boner_mmio__DOT__dma_sram
                    [(0x000000ffU & ((::IData)(vlSelfRef.omnibus_soc__DOT__u_boner_mmio__DOT__u_dma_2sat__DOT__cur_addr) 
                                     >> 2U))];
            }
        }
    }
    if ((((7ULL & vlSelfRef.__VnbaTriggered[0U])) != 0ULL)) {
        {
            // Inlined CFunc: _nba_comb__TOP__0
            ::CData/*1:0*/ __Vinline_0__nba_comb__TOP__0_omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__unnamedblk1__DOT__unnamedblk2__DOT__idx;
            __Vinline_0__nba_comb__TOP__0_omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__unnamedblk1__DOT__unnamedblk2__DOT__idx = 0;
            ::VlWide<8>/*255:0*/ __Vinline_0__nba_comb__TOP__0___Vtemp_1;
            vlSelfRef.omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__any_req = 0U;
            vlSelfRef.omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__grant_idx 
                = vlSelfRef.omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__rr_ptr;
            __Vinline_0__nba_comb__TOP__0_omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__unnamedblk1__DOT__unnamedblk2__DOT__idx 
                = vlSelfRef.omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__rr_ptr;
            if ((1U & ((::IData)(vlSelfRef.omnibus_soc__DOT__u_boner_mmio__DOT__host_l1_we_pulse) 
                       >> (::IData)(__Vinline_0__nba_comb__TOP__0_omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__unnamedblk1__DOT__unnamedblk2__DOT__idx)))) {
                vlSelfRef.omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__any_req = 1U;
                vlSelfRef.omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__grant_idx 
                    = __Vinline_0__nba_comb__TOP__0_omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__unnamedblk1__DOT__unnamedblk2__DOT__idx;
            }
            __Vinline_0__nba_comb__TOP__0_omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__unnamedblk1__DOT__unnamedblk2__DOT__idx 
                = (3U & ((::IData)(1U) + (::IData)(vlSelfRef.omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__rr_ptr)));
            if ((1U & ((~ (::IData)(vlSelfRef.omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__any_req)) 
                       & ((::IData)(vlSelfRef.omnibus_soc__DOT__u_boner_mmio__DOT__host_l1_we_pulse) 
                          >> (::IData)(__Vinline_0__nba_comb__TOP__0_omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__unnamedblk1__DOT__unnamedblk2__DOT__idx))))) {
                vlSelfRef.omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__any_req = 1U;
                vlSelfRef.omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__grant_idx 
                    = __Vinline_0__nba_comb__TOP__0_omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__unnamedblk1__DOT__unnamedblk2__DOT__idx;
            }
            __Vinline_0__nba_comb__TOP__0_omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__unnamedblk1__DOT__unnamedblk2__DOT__idx 
                = (3U & ((::IData)(2U) + (::IData)(vlSelfRef.omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__rr_ptr)));
            if ((1U & ((~ (::IData)(vlSelfRef.omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__any_req)) 
                       & ((::IData)(vlSelfRef.omnibus_soc__DOT__u_boner_mmio__DOT__host_l1_we_pulse) 
                          >> (::IData)(__Vinline_0__nba_comb__TOP__0_omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__unnamedblk1__DOT__unnamedblk2__DOT__idx))))) {
                vlSelfRef.omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__any_req = 1U;
                vlSelfRef.omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__grant_idx 
                    = __Vinline_0__nba_comb__TOP__0_omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__unnamedblk1__DOT__unnamedblk2__DOT__idx;
            }
            __Vinline_0__nba_comb__TOP__0_omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__unnamedblk1__DOT__unnamedblk2__DOT__idx 
                = (3U & ((::IData)(3U) + (::IData)(vlSelfRef.omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__rr_ptr)));
            if ((1U & ((~ (::IData)(vlSelfRef.omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__any_req)) 
                       & ((::IData)(vlSelfRef.omnibus_soc__DOT__u_boner_mmio__DOT__host_l1_we_pulse) 
                          >> (::IData)(__Vinline_0__nba_comb__TOP__0_omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__unnamedblk1__DOT__unnamedblk2__DOT__idx))))) {
                vlSelfRef.omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__any_req = 1U;
                vlSelfRef.omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__grant_idx 
                    = __Vinline_0__nba_comb__TOP__0_omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__unnamedblk1__DOT__unnamedblk2__DOT__idx;
            }
            vlSelfRef.omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__l1_req_grant 
                = ((::IData)(vlSelfRef.omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__any_req)
                    ? (0x0000000fU & ((::IData)(1U) 
                                      << (::IData)(vlSelfRef.omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__grant_idx)))
                    : 0U);
            __Vinline_0__nba_comb__TOP__0___Vtemp_1[0U] 
                = vlSelfRef.omnibus_soc__DOT__u_boner_mmio__DOT__host_l1_addr_lo;
            __Vinline_0__nba_comb__TOP__0___Vtemp_1[1U] = 0U;
            __Vinline_0__nba_comb__TOP__0___Vtemp_1[2U] = 0U;
            __Vinline_0__nba_comb__TOP__0___Vtemp_1[3U] = 0U;
            __Vinline_0__nba_comb__TOP__0___Vtemp_1[4U] = 0U;
            __Vinline_0__nba_comb__TOP__0___Vtemp_1[5U] = 0U;
            __Vinline_0__nba_comb__TOP__0___Vtemp_1[6U] = 0U;
            __Vinline_0__nba_comb__TOP__0___Vtemp_1[7U] = 0U;
            vlSelfRef.omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__sel_addr 
                = (((::QData)((::IData)(__Vinline_0__nba_comb__TOP__0___Vtemp_1
                                        [(((::IData)(0x0000003fU) 
                                           + ((::IData)(vlSelfRef.omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__grant_idx) 
                                              << 6U)) 
                                          >> 5U)])) 
                    << 0x00000020U) | (::QData)((::IData)(__Vinline_0__nba_comb__TOP__0___Vtemp_1
                                                          [
                                                          (0x07fffffeU 
                                                           & ((::IData)(vlSelfRef.omnibus_soc__DOT__u_boner_mmio__DOT__u_cluster__DOT__grant_idx) 
                                                              << 1U))])));
        }
    }
    if ((((5ULL & vlSelfRef.__VnbaTriggered[0U])) != 0ULL)) {
        {
            // Inlined CFunc: _nba_sequent__TOP__4
            vlSelfRef.omnibus_soc__DOT__u_boner_mmio__DOT__u_dma_2sat__DOT__cur_addr 
                = vlSelfRef.__Vdly__omnibus_soc__DOT__u_boner_mmio__DOT__u_dma_2sat__DOT__cur_addr_74;
            vlSelfRef.omnibus_soc__DOT__u_boner_mmio__DOT__u_dma_2sat__DOT__state 
                = vlSelfRef.__Vdly__omnibus_soc__DOT__u_boner_mmio__DOT__u_dma_2sat__DOT__state_67;
        }
    }
    if ((((3ULL & vlSelfRef.__VnbaTriggered[0U])) != 0ULL)) {
        {
            // Inlined CFunc: _nba_sequent__TOP__5
            if (vlSelfRef.__Vdly_Set__omnibus_soc__DOT__u_boner_mmio__DOT__dma_sram_78) {
                vlSelfRef.omnibus_soc__DOT__u_boner_mmio__DOT__dma_sram[vlSelfRef.__Vdly_Dim0__omnibus_soc__DOT__u_boner_mmio__DOT__dma_sram_77] 
                    = vlSelfRef.__Vdly_Val__omnibus_soc__DOT__u_boner_mmio__DOT__dma_sram_76;
            }
        }
    }
}

void Vomnibus_soc___024root___trigger_orInto__act_vec_vec(::VlUnpacked<::QData/*63:0*/, 1> &out, const ::VlUnpacked<::QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_soc___024root___trigger_orInto__act_vec_vec\n"); );
    // Locals
    ::IData/*31:0*/ n;
    // Body
    n = 0U;
    do {
        out[n] = (out[n] | in[n]);
        n = ((::IData)(1U) + n);
    } while ((0U >= n));
}

void Vomnibus_soc___024root___trigger_clear__act(::VlUnpacked<::QData/*63:0*/, 1> &out) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_soc___024root___trigger_clear__act\n"); );
    // Locals
    ::IData/*31:0*/ n;
    // Body
    n = 0U;
    do {
        out[n] = 0ULL;
        n = ((::IData)(1U) + n);
    } while ((1U > n));
}

#ifdef VL_DEBUG
void Vomnibus_soc___024root___eval_debug_assertions(Vomnibus_soc___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vomnibus_soc___024root___eval_debug_assertions\n"); );
    Vomnibus_soc__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if (VL_UNLIKELY(((vlSelfRef.__VprimaryPorts.clk 
                      & 0xfeU)))) {
        Verilated::overWidthError("clk");
    }
    if (VL_UNLIKELY(((vlSelfRef.__VprimaryPorts.rst_n 
                      & 0xfeU)))) {
        Verilated::overWidthError("rst_n");
    }
    if (VL_UNLIKELY(((vlSelfRef.__VprimaryPorts.active_guest_isa 
                      & 0xfcU)))) {
        Verilated::overWidthError("active_guest_isa");
    }
    if (VL_UNLIKELY(((vlSelfRef.__VprimaryPorts.tlb_we 
                      & 0xfeU)))) {
        Verilated::overWidthError("tlb_we");
    }
    if (VL_UNLIKELY(((vlSelfRef.__VprimaryPorts.tlb_slot 
                      & 0xf0U)))) {
        Verilated::overWidthError("tlb_slot");
    }
    if (VL_UNLIKELY(((vlSelfRef.__VprimaryPorts.cfg_gva_vpn 
                      & 0ULL)))) {
        Verilated::overWidthError("cfg_gva_vpn");
    }
    if (VL_UNLIKELY(((vlSelfRef.__VprimaryPorts.cfg_hpa_ppn 
                      & 0ULL)))) {
        Verilated::overWidthError("cfg_hpa_ppn");
    }
    if (VL_UNLIKELY(((vlSelfRef.__VprimaryPorts.cfg_is_jit_code 
                      & 0xfeU)))) {
        Verilated::overWidthError("cfg_is_jit_code");
    }
    if (VL_UNLIKELY(((vlSelfRef.__VprimaryPorts.cfg_valid 
                      & 0xfeU)))) {
        Verilated::overWidthError("cfg_valid");
    }
    if (VL_UNLIKELY(((vlSelfRef.__VprimaryPorts.dmem_req_valid 
                      & 0xfeU)))) {
        Verilated::overWidthError("dmem_req_valid");
    }
    if (VL_UNLIKELY(((vlSelfRef.__VprimaryPorts.dmem_is_write 
                      & 0xfeU)))) {
        Verilated::overWidthError("dmem_is_write");
    }
}
#endif  // VL_DEBUG
