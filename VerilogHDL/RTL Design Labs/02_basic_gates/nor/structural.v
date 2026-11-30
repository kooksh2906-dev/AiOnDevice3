`timescale 1ns / 1ps

module nor_gate(
    input   wire        a,b,
    output  wire        o
    );

    wire    i_o;
    or      U_OR(i_o,a,b);
    not     U_INV(o,i_o);

endmodule
