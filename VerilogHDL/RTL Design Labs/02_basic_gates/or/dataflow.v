`timescale 1ns / 1ps

module or_gate(
    input   wire        a,b,
    output  wire        o
    );

    assign o = a|b;

endmodule
