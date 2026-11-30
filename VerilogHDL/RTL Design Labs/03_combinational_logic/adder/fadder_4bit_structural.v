`timescale 1ns / 1ps

module fadder_4bit_structural(
    input wire [3:0] A, B,
    output [3:0] sum,
    output carry);

    wire [2:0] carry_w;

    full_adder_structural fa0(.A(A[0]), .B(B[0]), .carry_in(1'b0), .sum(sum[0]), .carry(carry_w[0]));
    full_adder_structural fa1(.A(A[1]), .B(B[1]), .carry_in(carry_w[0]), .sum(sum[1]), .carry(carry_w[1]));
    full_adder_structural fa2(.A(A[2]), .B(B[2]), .carry_in(carry_w[1]), .sum(sum[2]), .carry(carry_w[2]));
    full_adder_structural fa3(.A(A[3]), .B(B[3]), .carry_in(carry_w[2]), .sum(sum[3]), .carry(carry));

endmodule
