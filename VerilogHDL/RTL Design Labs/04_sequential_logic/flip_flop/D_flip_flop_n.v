`timescale 1ns/1ps

module D_flip_flop_n(
    input d,
    input clk, reset_p, en,
    output reg q);

    always @(negedge clk, posedge reset_p)begin
        if(reset_p)q <= 0;
        else if(en)q <= d;

    end

endmodule
