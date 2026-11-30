`timescale 1ns/1ps

module T_flip_flop_n(
    input clk, reset_p,
    input en,
    input t,
    output reg q);

    always @(negedge clk, posedge reset_p)begin
        if(reset_p)q <= 0;
        else if(en & t) q <= ~q;
    end
endmodule
