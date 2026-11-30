`timescale 1ns/1ps

module T_flip_flop_p(
    input clk, reset_p, en, t,
    output reg q, qbar);

    always @(posedge clk, posedge reset_p)begin
        if(reset_p)begin
            q <= 0;
            qbar <= 1;
        end
        else if(en & t) begin
            q <= ~q;
            // Both right-hand sides read the pre-edge q with nonblocking updates.
            qbar <= q;
        end
    end
endmodule
