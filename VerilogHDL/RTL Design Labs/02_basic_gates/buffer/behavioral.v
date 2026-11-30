`timescale 1ns / 1ps

module buf_gate(
    input   wire        i,
    output  reg         o
    );

    always@(*) begin
        o = i;
    end

endmodule
