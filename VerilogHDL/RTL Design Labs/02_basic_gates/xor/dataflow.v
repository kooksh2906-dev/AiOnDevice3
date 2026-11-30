`timescale 1ns / 1ps

module xor_gate(
    input   wire        a,b,
    output  wire        o
    );

    assign o = a^b;

endmodule
