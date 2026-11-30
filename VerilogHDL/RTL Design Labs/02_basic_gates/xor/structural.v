`timescale 1ns / 1ps

module xor_gate(
    input   wire        a,b,
    output  wire        o
    );

    xor U_XOR(o,a,b);

endmodule
