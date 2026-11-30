`timescale 1ns / 1ps

module xnor_gate(
    input   wire        a,b,
    output  wire        o
    );

    wire    i_o;
    xor     U_XOR(i_o,a,b);
    not     U_INV(o,i_o);

endmodule
