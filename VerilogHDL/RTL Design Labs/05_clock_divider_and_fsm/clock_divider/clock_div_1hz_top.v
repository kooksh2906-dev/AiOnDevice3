`timescale 1ns/1ps

module clock_div_1hz_top(
    input   wire        clk, arstn,
    output  wire        clk_1hz
    );

    // Outputs at each stage are pulses, not 50%-duty clock waveforms.
    wire    clk_1mhz;
    wire    clk_1khz;

    clock_div_100 U0(
        .clk(clk),
        .arstn(arstn),
        .clk_div_100(clk_1mhz),
        .cp_div_100()
    );

    clock_div_1k U1(
        .clk(clk_1mhz),
        .arstn(arstn),
        .clk_div_1k(clk_1khz)
    );

    clock_div_1k U2(
        .clk(clk_1khz),
        .arstn(arstn),
        .clk_div_1k(clk_1hz)
    );

endmodule
