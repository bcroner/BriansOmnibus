// BriansOmnibus 4-Core SMP Cache-Coherent Cluster
// Hart 0: Linux RV64 Host | Hart 1: Windows 11 Pro | Hart 2: macOS XNU | Hart 3: Dynamic JIT / IGDC Worker

module omnibus_quad_cluster (
    input  logic        clk,
    input  logic        rst_n,

    // Per-Core Active Guest ISA Mode (2'b00=RV64, 2'b01=x86_64, 2'b10=ARM64)
    input  logic [1:0]  core_guest_isa [0:3],

    // Per-Core Instruction Fetch Bus
    input  logic [31:0] core_imem_rdata [0:3],
    output logic [63:0] core_imem_addr  [0:3],

    // Shared TLB & JIT Page Watch Configuration
    input  logic        tlb_we,
    input  logic [3:0]  tlb_slot,
    input  logic [51:0] cfg_gva_vpn,
    input  logic [51:0] cfg_hpa_ppn,
    input  logic        cfg_is_jit_code,
    input  logic        cfg_valid,

    // Coherent Crossbar Memory / MMIO Request Port (from active core)
    input  logic [1:0]  bus_master_id,
    input  logic        dmem_req_valid,
    input  logic        dmem_is_write,
    input  logic [63:0] dmem_guest_vaddr,
    input  logic [63:0] dmem_wdata,

    // Cluster Outputs: Per-Core Writeback, TSO Status, & Cross-Core SMC Snoop IRQ
    output logic [63:0] core_wb_data   [0:3],
    output logic [4:0]  core_wb_addr   [0:3],
    output logic [3:0]  core_wb_we,
    output logic [3:0]  core_tso_en,
    output logic        cluster_smc_irq,
    output logic [63:0] cluster_smc_gpa,
    output logic [3:0]  snoop_invalidate_mask
);
    logic [63:0] core_flags_unused [0:3];

    // Instantiate 4 Heterogeneous Multi-ISA RISC-V Cores
    genvar c;
    generate
        for (c = 0; c < 4; c++) begin : gen_cores
            omnibus_rv64_cpu u_core (
                .clk              (clk),
                .rst_n            (rst_n),
                .active_guest_isa (core_guest_isa[c]),
                .imem_rdata       (core_imem_rdata[c]),
                .imem_addr        (core_imem_addr[c]),
                .wb_rd_data       (core_wb_data[c]),
                .wb_rd_addr       (core_wb_addr[c]),
                .wb_we            (core_wb_we[c]),
                .tso_memory_en    (core_tso_en[c]),
                .shadow_flags_out (core_flags_unused[c])
            );
        end
    endgenerate

    // Shared Two-Stage Hypervisor MMU & Cross-Core SMC Snoop Unit
    logic        tlb_hit;
    logic [63:0] translated_hpa;

    omnibus_mmu u_cluster_mmu (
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
        .smc_trap_valid  (cluster_smc_irq),
        .smc_trap_gpa    (cluster_smc_gpa)
    );

    // MOESI Snoop Broadcast: Invalidate peer L1 I-Caches on write or SMC trap
    always_comb begin
        snoop_invalidate_mask = 4'b0000;
        if (tlb_hit && dmem_req_valid && dmem_is_write) begin
            snoop_invalidate_mask = ~(4'b0001 << bus_master_id);
        end
    end
endmodule
