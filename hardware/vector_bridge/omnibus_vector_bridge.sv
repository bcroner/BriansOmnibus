module omnibus_vector_bridge (
    input  logic clk, rst_n, vreg_we,
    input  logic [1:0] guest_isa_mode,
    input  logic [4:0] guest_vreg_idx,
    input  logic [255:0] guest_vreg_wdata,
    output logic [255:0] guest_vreg_rdata,
    output logic [4:0] rvv_vreg_addr,
    output logic rvv_vreg_we,
    output logic [511:0] rvv_vreg_wdata,
    output logic [63:0] rvv_byte_mask,
    input  logic [511:0] rvv_vreg_rdata
);
    always_comb begin
        rvv_vreg_we = vreg_we;
        case (guest_isa_mode)
            2'b01: begin
                rvv_vreg_addr = {1'b0, guest_vreg_idx[3:0]};
                rvv_vreg_wdata = {256'd0, guest_vreg_wdata};
                rvv_byte_mask = 64'hFFFF_FFFF_FFFF_FFFF;
                guest_vreg_rdata = rvv_vreg_rdata[255:0];
            end
            2'b10: begin
                rvv_vreg_addr = guest_vreg_idx;
                rvv_vreg_wdata = {384'd0, guest_vreg_wdata[127:0]};
                rvv_byte_mask = 64'h0000_0000_0000_FFFF;
                guest_vreg_rdata = {128'd0, rvv_vreg_rdata[127:0]};
            end
            default: begin
                rvv_vreg_addr = guest_vreg_idx;
                rvv_vreg_wdata = {256'd0, guest_vreg_wdata};
                rvv_byte_mask = 64'h0000_0000_FFFF_FFFF;
                guest_vreg_rdata = rvv_vreg_rdata[255:0];
            end
        endcase
    end
endmodule
