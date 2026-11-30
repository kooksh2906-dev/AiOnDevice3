`timescale 1ns/1ps

module encoder_4_2(
    input [3:0] signal,
    output wire [1:0] code
    );

    assign code = (signal == 4'b0001) ? 2'b00 :
                  (signal == 4'b0010) ? 2'b01 :
                  (signal == 4'b0100) ? 2'b10 : 2'b11;

endmodule
