# LAB 05 — USART2 Polling 및 TIM2 설정

## CubeMX 확인 사항

| 항목 | 확인 내용 |
|---|---|
| GPIO | 보드 회로와 핀맵에 맞게 LD2 핀 출력 설정 |
| USART2 | Asynchronous 모드, TX/RX 핀과 보드 연결 경로 확인 |
| 직렬 통신 | Baud rate, 데이터 길이, 패리티, 정지 비트와 터미널 설정 일치 |
| TIM2 | Internal Clock, PSC·ARR 및 NVIC의 TIM2 Global Interrupt 설정 |
| 실습 흐름 | TIM2를 1ms 주기로 사용하며 메인 루프에서 1000ms 경과 조건을 확인 |

당시 Baud rate, 데이터 길이, 패리티, 정지 비트, TX/RX 배선, Clock Tree와 도구 버전은 제공된 LAB 05 기록에서 확인되지 않습니다. 사용한 `.ioc` 또는 생성 코드와 실제 연결을 기준으로 확인합니다. 초기화 함수가 이미 USART2를 초기화하는지 확인한 뒤 애플리케이션의 추가 `HAL_UART_Init()` 호출을 검토합니다.

## TIM2 주기

앞선 LAB의 기억을 기준으로 TIM2 입력이 실제 100MHz이고 PSC = 99, ARR = 999인 경우 `100,000,000 / (99 + 1) / (999 + 1) = 1,000Hz`, 즉 Update 주기는 1ms입니다. 실제 TIM2 입력 클럭은 APB1 분주와 TIMPRE를 포함한 Clock Tree에서 확인해야 합니다. 이 값이 LAB 05 원본 `.ioc`에서 확인된 것은 아닙니다.

## 점검 순서

1. 생성된 GPIO·TIM2·USART2 초기화 코드, `htim2`와 `huart2` 및 TIM2 IRQ Handler를 확인합니다.
2. 보드의 USART2 신호가 PC 터미널에 도달하는 경로를 확인하고 동일한 시리얼 설정을 적용합니다.
3. 빌드·다운로드 후 시작 메시지, 단일 바이트 Echo와 LED 상태 전환을 확인합니다.
4. 각 버전은 하나씩 선택해 사용하고, 송수신 timeout·반환 상태와 연속 입력 시 처리 한계를 확인합니다.

전체 CubeMX 프로젝트 및 설정 파일은 제공되지 않았고, 이번 정리에서 CubeIDE 재빌드나 실물 동작 재검증은 수행하지 않았습니다.
