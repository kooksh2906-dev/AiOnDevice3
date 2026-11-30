`timescale 1ns / 1ps

module full_adder_behavioral(
    input A, B, carry_in,
    output reg sum, carry
    );

    always @(A, B, carry_in)begin
        case({A, B, carry_in})
            3'b000: {carry, sum} = 2'b00;
            3'b001: {carry, sum} = 2'b01;
            3'b010: {carry, sum} = 2'b01;
            3'b011: {carry, sum} = 2'b10;
            3'b100: {carry, sum} = 2'b01;
            3'b101: {carry, sum} = 2'b10;
            3'b110: {carry, sum} = 2'b10;
            3'b111: {carry, sum} = 2'b11;
            default: {carry, sum} = 2'bxx;
        endcase
    end

endmodule
