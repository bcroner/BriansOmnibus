// BriansOmnibus Top-Level Multi-ISA System-on-Chip (SoC)
// Integrates 5-Stage Pipelined RV64 CPU, Two-Stage MMU + SMC Write-Trap,
// MMIO VirtIO/AppleSMC Fabric, and BriansBonerCores 3SAT/2SAT Accelerator (0x3000_2000)

module omnibus_soc (
    input  logic        clk,
    input  logic        rst_n,
    input  logic [1:0]  active_guest_isa,
    input  logic [31:0] imem_rdata,
    output logic [63:0] imem_addr,
    input  logic        tlb_we,
    input  logic [3:0]  tlb_slot,
    input  logic [51:0] cfg_gva_vpn,
    input  logic [51:0] cfg_hpa_ppn,
    input  logic        cfg_is_jit_code,
    input  logic        cfg_valid,
    input  logic        dmem_req_valid,
    input  logic        dmem_is_write,
    input  logic [63:0] dmem_guest_vaddr,
    input  logic [63:0] dmem_wdata,
    output logic        smc_irq_pending,
    output logic [63:0] smc_fault_gpa,
    output logic        mmio_virtio_sel,
    output logic        mmio_applesmc_sel,
    output logic        mmio_boner_sel,
    output logic [31:0] boner_mmio_rdata,
    output logic [63:0] translated_hpa,
    output logic        tso_memory_en,
    output logic [63:0] wb_rd_data,
    output logic [4:0]  wb_rd_addr,
    output logic        wb_we
);
    logic [63:0] shadow_flags_unused;
    logic        tlb_hit;

    omnibus_rv64_cpu u_cpu (
        .clk(clk), .rst_n(rst_n), .active_guest_isa(active_guest_isa),
        .imem_rdata(imem_rdata), .imem_addr(imem_addr),
        .wb_rd_data(wb_rd_data), .wb_rd_addr(wb_rd_addr), .wb_we(wb_we),
        .tso_memory_en(tso_memory_en), .shadow_flags_out(shadow_flags_unused)
    );

    omnibus_mmu u_mmu (
        .clk(clk), .rst_n(rst_n), .tlb_we(tlb_we), .tlb_slot(tlb_slot),
        .cfg_gva_vpn(cfg_gva_vpn), .cfg_hpa_ppn(cfg_hpa_ppn),
        .cfg_is_jit_code(cfg_is_jit_code), .cfg_valid(cfg_valid),
        .mem_req_valid(dmem_req_valid), .mem_is_write(dmem_is_write),
        .guest_vaddr(dmem_guest_vaddr), .tlb_hit(tlb_hit),
        .host_paddr(translated_hpa), .smc_trap_valid(smc_irq_pending),
        .smc_trap_gpa(smc_fault_gpa)
    );

    always_comb begin
        mmio_applesmc_sel = tlb_hit && dmem_req_valid && (translated_hpa[63:12] == 52'h0000_0000_3000_0);
        mmio_virtio_sel   = tlb_hit && dmem_req_valid && (translated_hpa[63:12] == 52'h0000_0000_3000_1);
        mmio_boner_sel    = tlb_hit && dmem_req_valid && (translated_hpa[63:12] == 52'h0000_0000_3000_2);
    end

    logic unused_awr, unused_wr, unused_bv, unused_arr, unused_rv;
    logic [1:0] unused_br, unused_rr;
    boner_omnibus_mmio u_boner_mmio (
        .aclk(clk), .aresetn(rst_n),
        .s_axi_awaddr(translated_hpa[7:0]), .s_axi_awvalid(mmio_boner_sel && dmem_is_write), .s_axi_awready(unused_awr),
        .s_axi_wdata(dmem_wdata[31:0]), .s_axi_wstrb(4'hF), .s_axi_wvalid(mmio_boner_sel && dmem_is_write), .s_axi_wready(unused_wr),
        .s_axi_bresp(unused_br), .s_axi_bvalid(unused_bv), .s_axi_bready(1'b1),
        .s_axi_araddr(translated_hpa[7:0]), .s_axi_arvalid(mmio_boner_sel && !dmem_is_write), .s_axi_arready(unused_arr),
        .s_axi_rdata(boner_mmio_rdata), .s_axi_rresp(unused_rr), .s_axi_rvalid(unused_rv), .s_axi_rready(1'b1)
    );
endmodule
