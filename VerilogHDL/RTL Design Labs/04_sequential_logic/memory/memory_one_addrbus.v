`timescale 1ns/1ps

module memory_one_addrbus(
    input   wire            clk,
    input   wire    [7:0]   i_data,
    input   wire            wr_en,  // 1 : write, 0 ; read
    input   wire    [9:0]   addr,   // 공통주소
    //
    output  reg     [7:0]   o_data
    );

    reg     [7:0]   ram[0:1023];

    always@(posedge clk) begin
        if(wr_en)
            ram[addr] <= i_data;
        else
            o_data <= ram[addr];
    end

endmodule
