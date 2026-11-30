`timescale 1ns / 1ps

module nand_gate(
    input   wire        a,b,
    output  wire        o
    );

    wire    i_o;
    and     U_AND(i_o,a,b);
    not     U_INV(o,i_o);

endmodule
