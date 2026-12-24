# LAB 07 — UART Retargeting과 큐 설정

## CubeMX 및 연결 확인

| 항목 | 확인 내용 |
|---|---|
| USART2 | Asynchronous 모드, TX/RX 핀과 PC 연결 경로 |
| NVIC | USART2 Global Interrupt 활성화, IRQ Handler와 `HAL_UART_IRQHandler(&huart2)` 연결 |
| TIM2 | Internal Clock과 1ms Update Event, Global Interrupt 및 HAL IRQ 경로 |
| GPIO | LD2 출력 핀 |
| 터미널 | 실제 UART 설정과 Baud rate·데이터 길이·패리티·정지 비트 일치 |

TIM2 입력이 100MHz이고 PSC 99, ARR 999이면 Update Event가 1ms입니다. 실습 당시의 LAB 07 클럭·UART 세부 값은 제공된 자료에서 확인되지 않아 `.ioc`와 실제 Clock Tree로 확인합니다.

## printf 출력 경로

GCC 분기의 `__io_putchar()` 또는 다른 도구의 `fputc()`와 해당 프로젝트의 C 라이브러리 저수준 출력 연결을 확인합니다. 특히 `_write()`가 `__io_putchar()`를 실제로 호출하는지, 같은 함수의 중복 정의와 semihosting 설정이 있는지 살펴봅니다. 도구·라이브러리 설정에 따라 추가 연결이 필요할 수 있습니다.

## 코드 적용 시 확인

1. 주변장치별 코드 생성을 선택하고 `main.c`, `usart.c`, `usart.h`의 USER CODE 영역에 해당 버전의 사용자 코드를 반영합니다.
2. CubeMX 생성 `MX_USART2_UART_Init()`, `huart2`, `MX_TIM2_Init()`, 시스템 클럭과 IRQ Handler를 유지합니다. 이 저장소에 기록된 `usart.c`와 `usart.h`는 생성 초기화 전체가 아닙니다.
3. 선택한 버전 하나만 사용해 수신 시작·콜백·재등록을 확인하고 터미널 단일 입력 및 빠른 연속 입력을 확인합니다.
4. VER2는 실효 용량 4바이트이며 오버플로·재등록 실패·오류 카운터를 관찰합니다. 오류별 복구와 무손실 보장은 포함되지 않습니다.

전체 CubeMX 프로젝트와 당시 `.ioc`는 제공되지 않았으며, 이번 정리에서 CubeIDE 빌드나 보드 동작 재검증은 수행하지 않았습니다.
