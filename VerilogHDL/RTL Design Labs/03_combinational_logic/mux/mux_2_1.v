`timescale 1ns/1ps

module mux_2_1(
    input [1:0] d,
    input s,
    output f);

    assign f = s ? d[1] : d[0];

endmodule
