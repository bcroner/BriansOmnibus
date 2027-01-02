// 128 bits x 256 words with byte writes, two ports: port 0 reads or writes, port 1 reads.
// Addresses are taken at the clock edge and data is out in the following cycle, as in a real memory.
// With OMNIBUS_SKY130_SRAM this is the OpenRAM macro sky130_sram_1rw1r_128x256_8; otherwise a model
// that returns rubbish wherever the macro's output is not defined, so that nothing can lean on it.
module omnibus_sram (
    input  logic         clk,
    input  logic         en0,
    input  logic         we0,
    input  logic [15:0]  wmask0,
    input  logic [7:0]   addr0,
    input  logic [127:0] din0,
    output logic [127:0] dout0,
    input  logic         en1,
    input  logic [7:0]   addr1,
    output logic [127:0] dout1
);
`ifdef OMNIBUS_SKY130_SRAM
    sky130_sram_1rw1r_128x256_8 u_ram (
        .clk0(clk), .csb0(!en0), .web0(!we0), .wmask0(wmask0), .addr0(addr0), .din0(din0), .dout0(dout0),
        .clk1(clk), .csb1(!en1), .addr1(addr1), .dout1(dout1)
    );
`else
    localparam logic [127:0] RUBBISH = {4{32'hDEAD_BEEF}};
    logic [127:0] mem [0:255];
    always_ff @(posedge clk) begin
        if (en0 && we0) begin
            for (int b = 0; b < 16; b = b + 1)
                if (wmask0[b]) mem[addr0][b*8 +: 8] <= din0[b*8 +: 8];
            dout0 <= RUBBISH;
        end else if (en0) dout0 <= mem[addr0];
        else              dout0 <= RUBBISH;
        if (en1 && !(en0 && we0 && addr0 == addr1)) dout1 <= mem[addr1];
        else                                        dout1 <= RUBBISH;
    end
`endif
endmodule
