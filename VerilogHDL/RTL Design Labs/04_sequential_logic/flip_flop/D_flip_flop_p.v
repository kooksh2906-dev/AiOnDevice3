`timescale 1ns/1ps

module D_flip_flop_p(
    input d,
    input clk, reset_p, en,
    output reg q);

    // Asynchronous reset: assert independently of the clock.
    always @(posedge clk or posedge reset_p)begin
        if(reset_p)q <= 0;
        else if(en)q <= d;
    end

endmodule
