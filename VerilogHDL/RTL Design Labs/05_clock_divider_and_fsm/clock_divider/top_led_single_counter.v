`timescale 1ns/1ps

module top_led_single_counter(
    input   wire        clk, arstn,
    output  reg         led
    );

    reg     [26:0]  clk_cnt;
    reg             cnt_2hz;
    reg             clk_1hz;


    always@(posedge clk, negedge arstn) begin
        if(!arstn) begin
            clk_cnt <= 27'b0;
            cnt_2hz <= 1'b0;
            clk_1hz <= 1'b0;
        end
        else begin // 0.5sec(2Hz)를 샘
            clk_cnt <= (clk_cnt == 27'd49_999_999)? 27'b0: clk_cnt + 1'b1;
            cnt_2hz <= (clk_cnt == 27'd49_999_999)? 1'b1: 1'b0; // 0.5초마다 1클럭 폭 펄스
            clk_1hz <= (cnt_2hz)? ~clk_1hz: clk_1hz;
        end
    end

    always@(posedge clk_1hz, negedge arstn) begin
        if(!arstn)
            led <= 1'b0;
        else
            led <= ~led;
    end

endmodule
