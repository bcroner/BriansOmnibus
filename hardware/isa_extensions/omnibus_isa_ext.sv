module omnibus_isa_ext (
    input  logic clk, rst_n, csr_we, flag_update_en,
    input  logic [11:0] csr_addr,
    input  logic [63:0] csr_wdata,
    output logic [63:0] csr_rdata,
    input  logic alu_zero, alu_sign, alu_carry, alu_overflow,
    output logic tso_mode_active
);
    logic [63:0] mem_mode_reg, shadow_flags_reg;
    assign tso_mode_active = mem_mode_reg[0];
    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            mem_mode_reg <= 64'd0;
            shadow_flags_reg <= 64'd0;
        end else begin
            if (csr_we && csr_addr == 12'h7C0) mem_mode_reg <= {63'd0, csr_wdata[0]};
            if (csr_we && csr_addr == 12'h7C1) shadow_flags_reg <= csr_wdata;
            else if (flag_update_en) shadow_flags_reg[3:0] <= {alu_overflow, alu_carry, alu_zero, alu_sign};
        end
    end
    always_comb begin
        case (csr_addr)
            12'h7C0: csr_rdata = mem_mode_reg;
            12'h7C1: csr_rdata = shadow_flags_reg;
            default: csr_rdata = 64'd0;
        endcase
    end
endmodule
