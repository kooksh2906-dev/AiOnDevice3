`timescale 1ns / 1ps

module full_adder_dataflow(
    input A, B, carry_in,
    output sum, carry
    );

    assign {carry,sum} = A + B + carry_in;

endmodule
