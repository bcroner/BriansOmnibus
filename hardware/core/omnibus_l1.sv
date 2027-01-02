// One L1 cache: 8 KB, two ways of 128 lines, 32-byte lines. Used for both the instruction and the
// (write-through) data side. The lines are in two 128 x 256 memories; tags, valid bits and the
// least-recently-used bit are flip-flops.
//
// The set is picked by address bits 11:5, which translation does not change, so the memories can be
// read before the physical page is known: `nset` is the set wanted in the NEXT cycle. In that cycle
// the caller gives the set again with the physical page, and gets
//   hit   the line is in the cache (from the tags, always current)
//   ok    `line` is that line: the set read was this one, and no write got in the way
// A caller with hit and not ok waits; the memories are read again every cycle.
//
// Way 0 is read through the memories' read port, way 1 through their read/write port. A fill or an
// update takes that port for a cycle, so way 1 cannot be read in it, nor way 0 where it is written.
module omnibus_l1 (
    input  logic         clk,
    input  logic         rst_n,

    input  logic [11:5]  nset,
    input  logic [31:5]  raddr,
    output logic         hit,
    output logic         ok,
    output logic [255:0] line,

    // the bus side has one port: a fill, a write by this hart, or a write by another
    input  logic [31:5]  maddr,
    input  logic         fill,
    input  logic         update,           // if the line is here, write these bytes into it
    input  logic         invalidate,       // if the line is here, drop it
    input  logic [255:0] wdata,
    input  logic [31:0]  wstrb             // for update
);
    logic [19:0]  tag0 [0:127], tag1 [0:127];          // RAM ends at 4 GB
    logic [127:0] valid0, valid1, lru;                 // lru: the way to replace next
    logic [6:0]   rs, ms, rset, wset;
    logic         hit0, hit1, mhit0, mhit1, mway, wr, wrote, wrote_w0;
    logic [255:0] q0, q1;
    assign rs    = raddr[11:5];
    assign ms    = maddr[11:5];
    assign hit0  = valid0[rs] && (tag0[rs] == raddr[31:12]);
    assign hit1  = valid1[rs] && (tag1[rs] == raddr[31:12]);
    assign hit   = hit0 || hit1;
    assign mhit0 = valid0[ms] && (tag0[ms] == maddr[31:12]);
    assign mhit1 = valid1[ms] && (tag1[ms] == maddr[31:12]);
    // a fill goes where the line already is, else to an empty way, else to the older one
    assign mway  = mhit0 ? 1'b0 : mhit1 ? 1'b1 : !valid0[ms] ? 1'b0 : !valid1[ms] ? 1'b1 : lru[ms];
    assign wr    = fill || (update && (mhit0 || mhit1));
    assign ok    = (rset == rs) && (hit0 ? !(wrote && wrote_w0 && wset == rs) : !wrote);
    assign line  = hit0 ? q0 : q1;

    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            valid0 <= 128'd0; valid1 <= 128'd0; lru <= 128'd0; rset <= 7'd0; wset <= 7'd0; wrote <= 1'b1; wrote_w0 <= 1'b1;
        end else begin
            rset <= nset; wset <= ms; wrote <= wr; wrote_w0 <= !mway;
            if (hit && ok) lru[rs] <= hit0;
            if (fill) begin
                if (mway) valid1[ms] <= 1'b1; else valid0[ms] <= 1'b1;
                lru[ms] <= !mway;
            end else if (invalidate) begin
                if (mhit0) valid0[ms] <= 1'b0;
                if (mhit1) valid1[ms] <= 1'b0;
            end
        end
    end
    always_ff @(posedge clk) begin
        if (fill && !mway) tag0[ms] <= maddr[31:12];
        if (fill &&  mway) tag1[ms] <= maddr[31:12];
    end

    logic [31:0] wm;
    assign wm = fill ? 32'hFFFF_FFFF : wstrb;
    for (genvar h = 0; h < 2; h = h + 1) begin : g_half
        omnibus_sram u_ram (
            .clk(clk), .en0(1'b1), .we0(wr), .wmask0(wm[h*16 +: 16]), .addr0(wr ? {mway, ms} : {1'b1, nset}),
            .din0(wdata[h*128 +: 128]), .dout0(q1[h*128 +: 128]),
            .en1(1'b1), .addr1({1'b0, nset}), .dout1(q0[h*128 +: 128])
        );
    end
endmodule
