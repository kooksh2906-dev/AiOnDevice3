`timescale 1ns / 1ps

module buf_gate(
    input   wire        i,
    output  wire        o
    );

    buf U_BUF(o,i);

endmodule
