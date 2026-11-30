`timescale 1ns/1ps

module mealy_fsm(
    input clk,
    input reset_p,
    input btn,          // 입력 버튼 (1: 눌림)
    output reg led      // 출력 LED (1: 켜짐, 0: 꺼짐)
);

    // 상태 코드 정의
    parameter IDLE   = 2'b00;   // 대기 상태
    parameter LED_ON = 2'b01;   // LED 켜진 상태

    reg [1:0] current_state, next_state;  // 현재 상태와 다음 상태 저장용 레지스터

    // 1) 상태 레지스터 (상승 에지, 비동기 리셋)
    always @(posedge clk or posedge reset_p) begin
        if (reset_p)
            current_state <= IDLE;    // 리셋 시 IDLE 상태로 초기화
        else
            current_state <= next_state;  // 클럭 상승 에지에서 다음 상태로 전이
    end

    // 2) 다음 상태 결정 (조합 논리)
    always @(*) begin
        case (current_state)
            IDLE: begin
                if (btn)                // 버튼 눌림 감지 시
                    next_state = LED_ON; // LED_ON 상태로 전이
                else
                    next_state = IDLE;   // 대기 상태 유지
            end
            LED_ON: begin
                if (btn)                // 버튼 눌림 감지 시
                    next_state = IDLE;   // 대기 상태로 전이 (LED 끔)
                else
                    next_state = LED_ON; // LED_ON 상태 유지
            end
            default: next_state = IDLE;  // 예외 상태에 대비
        endcase
    end

    // 3) 출력 결정 (Mealy 모델: 상태와 입력에 동시에 의존)
    always @(*) begin
        case (current_state)
            IDLE:    led = (btn) ? 1 : 0;  // IDLE 상태에서 버튼 눌림 즉시 LED 켬
            LED_ON:  led = 1;               // LED_ON 상태에서는 LED 항상 켜짐
            default: led = 0;               // 안전하게 기본값은 LED 꺼짐
        endcase
    end

endmodule
