`timescale 1ns/1ps

module up_counter_p(
    input clk, reset_p,
    output reg [3:0] count);

    always @(posedge clk, posedge reset_p)begin
        if(reset_p)count <= 0;
        else count <= count + 1;
    end

endmodule
