`timescale 1ns/1ps

module decoder_2_4(
    input [1:0] code,
    output [3:0] signal
    );

    assign signal = (code == 2'b00) ? 4'b0001 :
                    (code == 2'b01) ? 4'b0010 :
                    (code == 2'b10) ? 4'b0100 : 4'b1000;

endmodule
