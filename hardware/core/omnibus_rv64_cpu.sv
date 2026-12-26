// BriansOmnibus 5-Stage Pipelined Multi-ISA RISC-V Processor (IF -> ID -> EX -> MEM -> WB)
module omnibus_rv64_cpu (
    input  logic        clk,
    input  logic        rst_n,
    input  logic [1:0]  active_guest_isa,
    input  logic [31:0] imem_rdata,
    output logic [63:0] imem_addr,
    output logic [63:0] wb_rd_data,
    output logic [4:0]  wb_rd_addr,
    output logic        wb_we,
    output logic        tso_memory_en,
    output logic [63:0] shadow_flags_out
);
    logic [63:0] pc_reg;
    assign imem_addr = pc_reg;

    // IF/ID Pipeline Register
    logic [31:0] if_id_inst;

    // ID Stage Signals
    logic [4:0]  id_rs1, id_rs2, id_rd;
    logic [11:0] id_csr_addr;
    logic        id_csr_we, id_sub_mode, id_flag_en, id_custom;
    logic [2:0]  id_custom_f3;

    omnibus_decoder u_dec (
        .inst              (if_id_inst),
        .rs1               (id_rs1),
        .rs2               (id_rs2),
        .rd                (id_rd),
        .csr_addr          (id_csr_addr),
        .csr_we            (id_csr_we),
        .alu_sub_mode      (id_sub_mode),
        .flag_update_en    (id_flag_en),
        .is_omnibus_custom (id_custom),
        .custom_funct3     (id_custom_f3)
    );

    // 32 x 64-bit Integer Register File
    logic [63:0] gpr [0:31];
    logic [63:0] id_rs1_val, id_rs2_val;
    assign id_rs1_val = (id_rs1 == 5'd0) ? 64'd0 : gpr[id_rs1];
    assign id_rs2_val = (id_rs2 == 5'd0) ? 64'd0 : gpr[id_rs2];

    // ID/EX Pipeline Register
    logic [4:0]  ex_rs1, ex_rs2, ex_rd;
    logic [63:0] ex_op_a_raw, ex_op_b_raw;
    logic [11:0] ex_csr_addr;
    logic        ex_csr_we, ex_sub_mode, ex_flag_en, ex_reg_we;

    // MEM/WB Pipeline Register
    logic [4:0]  mem_rd;
    logic [63:0] mem_alu_res;
    logic        mem_reg_we;

    // EX Stage Data Forwarding (MEM -> EX and WB -> EX)
    logic [63:0] fwd_a, fwd_b;
    always_comb begin
        if (mem_reg_we && mem_rd != 5'd0 && mem_rd == ex_rs1)      fwd_a = mem_alu_res;
        else if (wb_we && wb_rd_addr != 5'd0 && wb_rd_addr == ex_rs1) fwd_a = wb_rd_data;
        else                                                       fwd_a = ex_op_a_raw;

        if (mem_reg_we && mem_rd != 5'd0 && mem_rd == ex_rs2)      fwd_b = mem_alu_res;
        else if (wb_we && wb_rd_addr != 5'd0 && wb_rd_addr == ex_rs2) fwd_b = wb_rd_data;
        else                                                       fwd_b = ex_op_b_raw;
    end

    logic [63:0] ex_alu_res, ex_csr_rdata;
    logic [255:0] unused_vec_rdata;

    omnibus_rv64_core u_core (
        .clk              (clk),
        .rst_n            (rst_n),
        .active_guest_isa (active_guest_isa),
        .csr_we           (ex_csr_we),
        .csr_addr         (ex_csr_we ? ex_csr_addr : 12'h7C1),
        .csr_wdata        (fwd_a),
        .csr_rdata        (ex_csr_rdata),
        .alu_op_a         (fwd_a),
        .alu_op_b         (fwd_b),
        .alu_sub_mode     (ex_sub_mode),
        .flag_update_en   (ex_flag_en),
        .alu_result       (ex_alu_res),
        .tso_memory_en    (tso_memory_en),
        .guest_vreg_idx   (5'd0),
        .vreg_we          (1'b0),
        .guest_vreg_wdata (256'd0),
        .guest_vreg_rdata (unused_vec_rdata)
    );

    assign shadow_flags_out = ex_csr_rdata;

    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            pc_reg      <= 64'd0;
            if_id_inst  <= 32'h00000013; // NOP
            ex_rd       <= 5'd0;
            ex_reg_we   <= 1'b0;
            ex_csr_we   <= 1'b0;
            ex_flag_en  <= 1'b0;
            mem_rd      <= 5'd0;
            mem_reg_we  <= 1'b0;
            wb_rd_addr  <= 5'd0;
            wb_we       <= 1'b0;
            for (int i = 0; i < 32; i++) gpr[i] <= 64'd0;
            gpr[1] <= 64'd25;
            gpr[2] <= 64'd17;
        end else begin
            // IF -> ID
            pc_reg     <= pc_reg + 64'd4;
            if_id_inst <= imem_rdata;

            // ID -> EX
            ex_rs1      <= id_rs1;
            ex_rs2      <= id_rs2;
            ex_rd       <= id_rd;
            ex_op_a_raw <= id_rs1_val;
            ex_op_b_raw <= id_rs2_val;
            ex_csr_addr <= id_csr_addr;
            ex_csr_we   <= id_csr_we;
            ex_sub_mode <= id_sub_mode;
            ex_flag_en  <= id_flag_en;
            ex_reg_we   <= (id_rd != 5'd0) && !id_csr_we;

            // EX -> MEM
            mem_rd      <= ex_rd;
            mem_alu_res <= ex_alu_res;
            mem_reg_we  <= ex_reg_we;

            // MEM -> WB
            wb_rd_addr  <= mem_rd;
            wb_rd_data  <= mem_alu_res;
            wb_we       <= mem_reg_we;
            if (mem_reg_we && mem_rd != 5'd0) begin
                gpr[mem_rd] <= mem_alu_res;
            end
        end
    end
endmodule
