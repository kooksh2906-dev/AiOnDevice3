`timescale 1ns / 1ps

module and_gate(
    input   wire        a,b,
    output  wire        o
    );

    and U_AND(o,a,b);

endmodule
