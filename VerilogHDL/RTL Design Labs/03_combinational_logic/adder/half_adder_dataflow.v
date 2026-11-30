`timescale 1ns / 1ps

module half_adder_dataflow(
    input A, B,
    output sum, carry
    );

    assign {carry,sum} = A + B;

endmodule
