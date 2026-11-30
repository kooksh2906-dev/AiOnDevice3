`timescale 1ns / 1ps

module inv_gate(
    input   wire        i,
    output  reg         o
    );

    always@(*) begin
        o = ~i;
    end

endmodule
