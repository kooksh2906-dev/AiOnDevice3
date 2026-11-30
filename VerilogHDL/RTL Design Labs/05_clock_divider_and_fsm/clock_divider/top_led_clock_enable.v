`timescale 1ns/1ps

// 단일 시스템 클럭에서 카운터 만료 조건을 clock enable로 사용합니다.
// 100 MHz에서 50,000,000클럭마다 LED가 토글되므로 점멸 한 주기는 1초입니다.
module top_led_clock_enable #(parameter integer CYCLES_PER_TOGGLE = 50_000_000)(
    input  wire clk, arstn,
    output reg  led
);
    // Verilog-2001: 카운터 폭은 이 예제의 매개변수와 같은 32비트입니다.
    reg [31:0] count;

    always @(posedge clk or negedge arstn) begin
        if (!arstn) begin
            count <= 32'd0;
            led   <= 1'b0;
        end else if (count == CYCLES_PER_TOGGLE - 1) begin
            count <= 32'd0;
            led   <= ~led;
        end else begin
            count <= count + 1'b1;
        end
    end
endmodule
