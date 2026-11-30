`timescale 1ns/1ps

module encoder_4_2(
    input [3:0] signal,
    output reg [1:0] code
    );

    always @(signal)begin
        case(signal)
            4'b0001: begin code = 2'b00; end
            4'b0010: begin code = 2'b01; end
            4'b0100: begin code = 2'b10; end
            default: code = 2'b11;
        endcase
    end
endmodule
