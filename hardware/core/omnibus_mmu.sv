// BriansOmnibus Two-Stage Hypervisor MMU & Hardware SMC Write-Trap Unit
// Translates GVA -> GPA -> HPA and traps writes to JIT-cached executable guest pages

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
    typedef struct packed {
        logic        valid;
        logic        is_jit_code;
        logic [51:0] gva_vpn;
        logic [51:0] hpa_ppn;
    } tlb_entry_t;

    tlb_entry_t tlb [0:15];

    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            for (int i = 0; i < 16; i++) tlb[i] <= '0;
        end else if (tlb_we) begin
            tlb[tlb_slot].valid       <= cfg_valid;
            tlb[tlb_slot].is_jit_code <= cfg_is_jit_code;
            tlb[tlb_slot].gva_vpn     <= cfg_gva_vpn;
            tlb[tlb_slot].hpa_ppn     <= cfg_hpa_ppn;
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
            for (int i = 0; i < 16; i++) begin
                if (tlb[i].valid && tlb[i].gva_vpn == req_vpn) begin
                    tlb_hit    = 1'b1;
                    host_paddr = {tlb[i].hpa_ppn, page_offset};
                    if (mem_is_write && tlb[i].is_jit_code) begin
                        smc_trap_valid = 1'b1;
                        smc_trap_gpa   = {tlb[i].gva_vpn, page_offset};
                    end
                end
            end
        end
    end
endmodule
