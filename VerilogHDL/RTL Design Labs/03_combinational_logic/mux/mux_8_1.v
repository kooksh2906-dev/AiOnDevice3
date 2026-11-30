`timescale 1ns/1ps

module mux_8_1(
    input [7:0] d,
    input [2:0] s,
    output f);

    assign f = d[s];

endmodule
