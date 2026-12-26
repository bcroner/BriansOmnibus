module omnibus_rv64_core (
    input  logic         clk,
    input  logic         rst_n,
    input  logic [1:0]   active_guest_isa,
    input  logic         csr_we,
    input  logic [11:0]  csr_addr,
    input  logic [63:0]  csr_wdata,
    output logic [63:0]  csr_rdata,
    input  logic [63:0]  alu_op_a,
    input  logic [63:0]  alu_op_b,
    input  logic         alu_sub_mode,
    input  logic         flag_update_en,
    output logic [63:0]  alu_result,
    output logic         tso_memory_en,
    input  logic [4:0]   guest_vreg_idx,
    input  logic         vreg_we,
    input  logic [255:0] guest_vreg_wdata,
    output logic [255:0] guest_vreg_rdata
);
    logic [64:0] alu_wide;
    logic        alu_zero, alu_sign, alu_carry, alu_overflow;

    always_comb begin
        if (alu_sub_mode) begin
            alu_wide     = {1'b0, alu_op_a} - {1'b0, alu_op_b};
            alu_overflow = (alu_op_a[63] != alu_op_b[63]) && (alu_wide[63] != alu_op_a[63]);
        end else begin
            alu_wide     = {1'b0, alu_op_a} + {1'b0, alu_op_b};
            alu_overflow = (alu_op_a[63] == alu_op_b[63]) && (alu_wide[63] != alu_op_a[63]);
        end
        alu_result = alu_wide[63:0];
        alu_carry  = alu_wide[64];
        alu_zero   = (alu_result == 64'd0);
        alu_sign   = alu_result[63];
    end

    omnibus_isa_ext u_isa_ext (
        .clk             (clk),
        .rst_n           (rst_n),
        .csr_we          (csr_we),
        .csr_addr        (csr_addr),
        .csr_wdata       (csr_wdata),
        .csr_rdata       (csr_rdata),
        .flag_update_en  (flag_update_en),
        .alu_zero        (alu_zero),
        .alu_sign        (alu_sign),
        .alu_carry       (alu_carry),
        .alu_overflow    (alu_overflow),
        .tso_mode_active (tso_memory_en)
    );

    logic [511:0] rvv_vrf [0:31];
    logic [4:0]   rvv_vreg_addr;
    logic         rvv_vreg_we;
    logic [511:0] rvv_vreg_wdata;
    logic [63:0]  rvv_byte_mask;
    logic [511:0] rvv_vreg_rdata;

    assign rvv_vreg_rdata = rvv_vrf[rvv_vreg_addr];

    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            for (int i = 0; i < 32; i++) rvv_vrf[i] <= 512'd0;
        end else if (rvv_vreg_we) begin
            for (int b = 0; b < 64; b++) begin
                if (rvv_byte_mask[b]) begin
                    rvv_vrf[rvv_vreg_addr][b*8 +: 8] <= rvv_vreg_wdata[b*8 +: 8];
                end
            end
        end
    end

    omnibus_vector_bridge u_vec_bridge (
        .clk              (clk),
        .rst_n            (rst_n),
        .guest_isa_mode   (active_guest_isa),
        .guest_vreg_idx   (guest_vreg_idx),
        .vreg_we          (vreg_we),
        .guest_vreg_wdata (guest_vreg_wdata),
        .guest_vreg_rdata (guest_vreg_rdata),
        .rvv_vreg_addr    (rvv_vreg_addr),
        .rvv_vreg_we      (rvv_vreg_we),
        .rvv_vreg_wdata   (rvv_vreg_wdata),
        .rvv_byte_mask    (rvv_byte_mask),
        .rvv_vreg_rdata   (rvv_vreg_rdata)
    );
endmodule
