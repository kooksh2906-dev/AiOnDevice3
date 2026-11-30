`timescale 1ns / 1ps

module half_adder_behavioral(
    input A, B,
    output reg sum, carry)
    ;

    always @(A, B)begin
        case({A, B})
            2'b00   :   {carry, sum} = 2'b00;
            2'b01   :   {carry, sum} = 2'b01;
            2'b10   :   {carry, sum} = 2'b01;
            2'b11   :   {carry, sum} = 2'b10;
            default: {carry, sum} = 2'bxx;
        endcase
    end

endmodule
