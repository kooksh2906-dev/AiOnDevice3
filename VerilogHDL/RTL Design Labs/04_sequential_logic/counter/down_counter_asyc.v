`timescale 1ns/1ps

module down_counter_asyc(
    input clk, reset_p,
    output [3:0] count);

    T_flip_flop_p cnt0(.clk(clk), .reset_p(reset_p), .en(1'b1), .t(1'b1), .q(count[0]));
    T_flip_flop_p cnt1(.clk(count[0]), .reset_p(reset_p), .en(1'b1), .t(1'b1), .q(count[1]));
    T_flip_flop_p cnt2(.clk(count[1]), .reset_p(reset_p), .en(1'b1), .t(1'b1), .q(count[2]));
    T_flip_flop_p cnt3(.clk(count[2]), .reset_p(reset_p), .en(1'b1), .t(1'b1), .q(count[3]));

endmodule
