`timescale 1ns/1ps

module comp_1bit(
    input   wire        a,b,
    output  wire        equal, greator, less
);

    assign equal = (a == b)? 1'b1: 1'b0;
    assign greator = (a > b)? 1'b1: 1'b0;
    assign less = (a < b)? 1'b1: 1'b0;

endmodule
