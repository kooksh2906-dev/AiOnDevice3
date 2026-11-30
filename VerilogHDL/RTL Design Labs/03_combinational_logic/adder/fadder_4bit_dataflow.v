`timescale 1ns / 1ps

module fadder_4bit_dataflow(
    input [3:0] A, B,
    input carry_in,
    output [3:0] sum,
    output carry
    );

    assign {carry, sum} = A + B + carry_in;

endmodule
