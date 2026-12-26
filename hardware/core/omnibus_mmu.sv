// BriansOmnibus Two-Stage Hypervisor MMU & Hardware SMC Write-Trap Unit
// Synthesizable flat-register RTL compatible with both Verilator and Yosys 0.52+

module omnibus_mmu (
    input  logic        clk,
    input  logic        rst_n,

    // TLB & Code-Page Watch Configuration Interface
    input  logic        tlb_we,
    input  logic [3:0]  tlb_slot,
    input  logic [51:0] cfg_gva_vpn,       // 4KB Guest Virtual Page Number
    input  logic [51:0] cfg_hpa_ppn,       // 4KB Host Physical Page Number
    input  logic        cfg_is_jit_code,   // 1 = Page holds active JIT-translated guest code
    input  logic        cfg_valid,

    // Memory Access Lookup Interface
    input  logic        mem_req_valid,
    input  logic        mem_is_write,
    input  logic [63:0] guest_vaddr,
    output logic        tlb_hit,
    output logic [63:0] host_paddr,
    output logic        smc_trap_valid,    // Asserted when guest writes to a JIT code page
    output logic [63:0] smc_trap_gpa
);
    logic        tlb_valid       [0:15];
    logic        tlb_is_jit_code [0:15];
    logic [51:0] tlb_gva_vpn     [0:15];
    logic [51:0] tlb_hpa_ppn     [0:15];

    integer i;

    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            for (i = 0; i < 16; i = i + 1) begin
                tlb_valid[i]       <= 1'b0;
                tlb_is_jit_code[i] <= 1'b0;
                tlb_gva_vpn[i]     <= 52'd0;
                tlb_hpa_ppn[i]     <= 52'd0;
            end
        end else if (tlb_we) begin
            tlb_valid[tlb_slot]       <= cfg_valid;
            tlb_is_jit_code[tlb_slot] <= cfg_is_jit_code;
            tlb_gva_vpn[tlb_slot]     <= cfg_gva_vpn;
            tlb_hpa_ppn[tlb_slot]     <= cfg_hpa_ppn;
        end
    end

    logic [51:0] req_vpn;
    logic [11:0] page_offset;
    assign req_vpn     = guest_vaddr[63:12];
    assign page_offset = guest_vaddr[11:0];

    always_comb begin
        tlb_hit        = 1'b0;
        host_paddr     = 64'd0;
        smc_trap_valid = 1'b0;
        smc_trap_gpa   = 64'd0;

        if (mem_req_valid) begin
            for (i = 0; i < 16; i = i + 1) begin
                if (tlb_valid[i] && (tlb_gva_vpn[i] == req_vpn)) begin
                    tlb_hit    = 1'b1;
                    host_paddr = {tlb_hpa_ppn[i], page_offset};
                    if (mem_is_write && tlb_is_jit_code[i]) begin
                        smc_trap_valid = 1'b1;
                        smc_trap_gpa   = {tlb_gva_vpn[i], page_offset};
                    end
                end
            end
        end
    end
endmodule
