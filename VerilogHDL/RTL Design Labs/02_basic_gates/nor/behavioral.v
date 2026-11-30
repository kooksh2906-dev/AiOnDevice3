`timescale 1ns / 1ps

module nor_gate(
    input   wire        a,b,
    output  reg         o
    );

    always@(*) begin
        o = ~(a|b);
    end

endmodule
