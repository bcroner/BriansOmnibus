// BriansOmnibus RV64GC + Custom Multi-ISA Extension Instruction Decoder
// Decodes standard RV64 arithmetic, CSR 0x7C0/0x7C1 read/write, and custom-0 X-Omnibus flag/SIMD ops

module omnibus_decoder (
    input  logic [31:0] inst,
    output logic [4:0]  rs1,
    output logic [4:0]  rs2,
    output logic [4:0]  rd,
    output logic [11:0] csr_addr,
    output logic        csr_we,
    output logic        alu_sub_mode,
    output logic        flag_update_en,
    output logic        is_omnibus_custom,
    output logic [2:0]  custom_funct3
);
    logic [6:0] opcode;
    logic [2:0] funct3;
    logic [6:0] funct7;

    assign opcode   = inst[6:0];
    assign rd       = inst[11:7];
    assign funct3   = inst[14:12];
    assign rs1      = inst[19:15];
    assign rs2      = inst[24:20];
    assign funct7   = inst[31:25];
    assign csr_addr = inst[31:20];

    localparam logic [6:0] OPC_OP_REG    = 7'b0110011; // ADD / SUB
    localparam logic [6:0] OPC_SYSTEM    = 7'b1110011; // CSRRW / CSRRS / CSRRC
    localparam logic [6:0] OPC_CUSTOM_0  = 7'b0001011; // X-Omnibus Custom ISA Extension

    always_comb begin
        csr_we            = 1'b0;
        alu_sub_mode      = 1'b0;
        flag_update_en    = 1'b0;
        is_omnibus_custom = 1'b0;
        custom_funct3     = funct3;

        case (opcode)
            OPC_OP_REG: begin
                alu_sub_mode = (funct3 == 3'b000) && (funct7 == 7'b0100000);
            end

            OPC_SYSTEM: begin
                if (funct3 == 3'b001 || funct3 == 3'b010 || funct3 == 3'b011) begin
                    csr_we = 1'b1;
                end
            end

            OPC_CUSTOM_0: begin
                // Custom-0 opcode executes ALU op while capturing x86 EFLAGS / ARM NZCV into CSR 0x7C1
                is_omnibus_custom = 1'b1;
                flag_update_en    = 1'b1;
                alu_sub_mode      = funct3[0];
            end

            default: ;
        endcase
    end
endmodule
