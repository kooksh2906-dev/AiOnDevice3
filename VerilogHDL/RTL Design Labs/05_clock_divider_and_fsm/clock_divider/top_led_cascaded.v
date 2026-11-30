`timescale 1ns/1ps

module top_led_cascaded(
    input   wire        clk,
    input   wire        arstn,
    output  reg         led
);

    wire clk_1hz;

    // 1. 설계하신 클럭 분주기 Top 모듈 인스턴스화
    clock_div_1hz_top U_CLK_DIV_TOP (
        .clk(clk),
        .arstn(arstn),
        .clk_1hz(clk_1hz)
    );

    // 2. 최종 출력된 clk_1hz를 이용하여 LED 토글
    always @(posedge clk_1hz or negedge arstn) begin
        if(!arstn)
            led <= 1'b0;
        else
            led <= ~led;
    end

endmodule
