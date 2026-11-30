`timescale 1ns/1ps

module addsub_Nbit #(parameter N = 4)(
    input   wire    [N-1:0] a,b,
    input   wire            s, // 0: adder, 1: substracter
    output  wire    [N-1:0] sum,
    output  wire            cout
    );

    assign {cout,sum} = !s? a + b: a + (b ^ {N{1'b1}}) + 1'b1;

endmodule
