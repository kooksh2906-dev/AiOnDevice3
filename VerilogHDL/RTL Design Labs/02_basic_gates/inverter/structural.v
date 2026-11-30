`timescale 1ns / 1ps

module inv_gate(
    input   wire        i,
    output  wire        o
    );

    not U_BUF(o,i);

endmodule
