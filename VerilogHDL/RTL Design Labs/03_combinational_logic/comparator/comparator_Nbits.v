`timescale 1ns/1ps

module comparator_Nbits #(parameter N=4)(
    input   wire    [N-1:0] a,b,
    output  wire            equal, greator, less
);

    assign equal = (a == b)? 1'b1: 1'b0;
    assign greator = (a > b)? 1'b1: 1'b0;
    assign less = (a < b)? 1'b1: 1'b0;

endmodule
