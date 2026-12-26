// BriansOmnibus Top-Level Multi-ISA System-on-Chip (SoC)
// Integrates 5-Stage Pipelined RV64 CPU, Two-Stage MMU + SMC Write-Trap, and MMIO VirtIO/AppleSMC Fabric

module omnibus_soc (
    input  logic        clk,
    input  logic        rst_n,
    input  logic [1:0]  active_guest_isa,

    // Instruction Fetch Bus
    input  logic [31:0] imem_rdata,
    output logic [63:0] imem_addr,

    // Hypervisor TLB Management Port
    input  logic        tlb_we,
    input  logic [3:0]  tlb_slot,
    input  logic [51:0] cfg_gva_vpn,
    input  logic [51:0] cfg_hpa_ppn,
    input  logic        cfg_is_jit_code,
    input  logic        cfg_valid,

    // Guest Data Memory / MMIO Request Port
    input  logic        dmem_req_valid,
    input  logic        dmem_is_write,
    input  logic [63:0] dmem_guest_vaddr,
    input  logic [63:0] dmem_wdata,

    // SoC Status & Interrupt Outputs
    output logic        smc_irq_pending,
    output logic [63:0] smc_fault_gpa,
    output logic        mmio_virtio_sel,
    output logic        mmio_applesmc_sel,
    output logic [63:0] translated_hpa,
    output logic        tso_memory_en,
    output logic [63:0] wb_rd_data,
    output logic [4:0]  wb_rd_addr,
    output logic        wb_we
);
    logic [63:0] shadow_flags_unused;
    logic        tlb_hit;

    // 1. 5-Stage Pipelined Multi-ISA RISC-V Processor
    omnibus_rv64_cpu u_cpu (
        .clk              (clk),
        .rst_n            (rst_n),
        .active_guest_isa (active_guest_isa),
        .imem_rdata       (imem_rdata),
        .imem_addr        (imem_addr),
        .wb_rd_data       (wb_rd_data),
        .wb_rd_addr       (wb_rd_addr),
        .wb_we            (wb_we),
        .tso_memory_en    (tso_memory_en),
        .shadow_flags_out (shadow_flags_unused)
    );

    // 2. Two-Stage Hypervisor MMU & Hardware SMC Write-Trap Unit
    omnibus_mmu u_mmu (
        .clk             (clk),
        .rst_n           (rst_n),
        .tlb_we          (tlb_we),
        .tlb_slot        (tlb_slot),
        .cfg_gva_vpn     (cfg_gva_vpn),
        .cfg_hpa_ppn     (cfg_hpa_ppn),
        .cfg_is_jit_code (cfg_is_jit_code),
        .cfg_valid       (cfg_valid),
        .mem_req_valid   (dmem_req_valid),
        .mem_is_write    (dmem_is_write),
        .guest_vaddr     (dmem_guest_vaddr),
        .tlb_hit         (tlb_hit),
        .host_paddr      (translated_hpa),
        .smc_trap_valid  (smc_irq_pending),
        .smc_trap_gpa    (smc_fault_gpa)
    );

    // 3. System Bus MMIO Address Decoder (0x3000_0000 = AppleSMC, 0x3000_1000 = VirtIO GPU/Blk/Net)
    always_comb begin
        mmio_applesmc_sel = tlb_hit && dmem_req_valid && (translated_hpa[63:12] == 52'h0000_0000_3000_0);
        mmio_virtio_sel   = tlb_hit && dmem_req_valid && (translated_hpa[63:12] == 52'h0000_0000_3000_1);
    end
endmodule
