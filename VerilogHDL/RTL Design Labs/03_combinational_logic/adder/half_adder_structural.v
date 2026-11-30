`timescale 1ns / 1ps

module half_adder_structural(
    input A, B,
    output sum, carry);

    xor (sum, A, B);
    and (carry , A, B);

endmodule
