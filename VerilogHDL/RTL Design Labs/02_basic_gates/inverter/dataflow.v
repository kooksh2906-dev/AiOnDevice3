`timescale 1ns / 1ps

module inv_gate(
    input   wire        i,
    output  wire        o
    );

    assign o = ~i;

endmodule
