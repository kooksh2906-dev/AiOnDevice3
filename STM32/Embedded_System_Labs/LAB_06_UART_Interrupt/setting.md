# LAB 06 — USART2 Interrupt 및 TIM2 설정

## CubeMX 설정 확인

| 항목 | 확인 내용 |
|---|---|
| USART2 | Asynchronous 모드와 TX/RX 핀 및 실제 PC 연결 경로 |
| USART2 NVIC | USART2 Global Interrupt 활성화 |
| TIM2 | Internal Clock과 PSC·ARR을 설정하고 TIM2 Global Interrupt 활성화 |
| LD2 GPIO | 보드 회로와 핀맵에 맞게 GPIO 출력 설정 |
| 시리얼 터미널 | Baud rate·데이터 길이·패리티·정지 비트를 보드 설정과 일치 |

IRQ Handler에서 `HAL_UART_IRQHandler(&huart2)`, `HAL_TIM_IRQHandler(&htim2)`로 각각 연결되는지 확인합니다. 타이머 틱 예제는 TIM2 Update Event를 1ms로 설정하는 것을 전제로 합니다.

TIM2 입력이 실제로 100MHz일 때 PSC = 99, ARR = 999이면 `100,000,000 / (99 + 1) / (999 + 1) = 1,000Hz`, 즉 1ms입니다. 이는 앞선 실습 설정에 대한 기억을 바탕으로 한 계산이며, SYSCLK와 TIM2 입력 클럭의 관계는 APB1 분주와 TIMPRE를 포함해 확인합니다.

당시 LAB 06의 Baud rate·프레임 형식·클럭 경로·NVIC 우선순위 및 원본 `.ioc`는 제공된 기록에서 확인되지 않습니다. 핀과 설정을 임의로 확정하지 않고 실제 프로젝트·보드 회로와 대조합니다.

## 사용 및 확인

1. 선택한 버전 하나와 CubeMX에서 생성한 초기화·IRQ 코드를 결합합니다.
2. 터미널에서 단일 문자를 입력해 Echo와 LED 동작을 확인합니다.
3. VER1의 RX·TX 요청 상태와 콜백 흐름을 확인하고, VER2의 `echo_tx_dropped`, `rx_rearm_errors`, `uart_errors`를 관찰합니다.
4. 연속 입력, UART 오류와 재등록 실패에 대한 동작을 추가로 검토합니다. VER2에는 큐와 오류별 복구가 없습니다.

제공된 기록은 완전한 CubeIDE 프로젝트가 아니며, 이번 정리에서는 CubeIDE 재빌드 및 보드 재시험을 수행하지 않았습니다.
