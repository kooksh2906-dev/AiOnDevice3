`timescale 1ns/1ps

module mux_4_1(
    input [3:0] d,
    input [1:0] s,
    output f);

    assign f = d[s];

endmodule
