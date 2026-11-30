`timescale 1ns / 1ps

module full_adder_structural(
    input A, B, carry_in,
    output wire sum, carry
    );

    wire sum_0, carry_0, carry_1;
    half_adder_structural ha0(.A(A), .B(B), .sum(sum_0), .carry(carry_0));
    half_adder_structural ha1(.A(sum_0), .B(carry_in), .sum(sum), .carry(carry_1));

    or U_OR(carry, carry_0, carry_1);

endmodule
