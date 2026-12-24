# LAB 09 — UART Trace 설정과 점검

## CubeMX 및 터미널

- USART2 Asynchronous 모드와 TX/RX 경로를 확인하고 USART2 Global Interrupt를 활성화합니다.
- `USART2_IRQHandler()`가 `HAL_UART_IRQHandler(&huart2)`로, TIM2 IRQ가 `HAL_TIM_IRQHandler(&htim2)`로 연결되는지 확인합니다.
- TIM2는 1ms Update Event를 전제로 합니다. LAB 09의 `SystemClock_Config()` 기록 조각은 HSI 16MHz, PLLM 16, PLLN 336, PLLP 4, AHB /1, APB1 /2이므로 SYSCLK/HCLK는 84MHz, PCLK1은 42MHz입니다. TIMPRE 기본값 0이면 TIM2 입력은 84MHz입니다. 이 코드 조각이 당시 최종 설정인지는 원본 `.ioc`와 대조가 필요합니다.
- TIM2가 84MHz일 때 PSC 99·ARR 999는 840Hz, 약 1.190ms입니다. 1ms 예시 조합은 PSC 83·ARR 999이지만 당시 실제 타이머 설정으로 확인된 값은 아닙니다. 100MHz TIM2 입력에서 PSC 99·ARR 999는 1ms입니다.
- 터미널의 Baud rate, 데이터 길이, 패리티, 정지 비트를 실기 설정과 일치시킵니다. 명령 종료는 CR, 원문 Backspace는 BS입니다. VER4는 BS와 DEL을 처리합니다.
- LF 출력과 터미널 수신 표시 설정 및 `stdout` 버퍼링은 환경에 맞춰 확인합니다. 프롬프트·문자 Echo에는 `fflush(stdout)`를 사용합니다.

## 코드와 출력 연결

각 버전 중 하나만 선택하여 CubeMX가 생성한 `main.c`, `main.h`, `usart.c`, `usart.h`의 USER CODE 영역에 사용자 코드를 적용합니다. 생성된 시스템 클럭, `MX_*_Init()`, `huart2`, IRQ 코드 및 핀 설정은 유지합니다.

GCC 경로에서 `__io_putchar()`가 실제로 `_write()`에 연결되는지와 중복 정의·semihosting 설정을 확인합니다. 이 저장본은 전체 생성 프로젝트가 아닙니다.

## 안전한 시험

VER1–3에는 학습 기록의 포인터 대입 또는 문자열 경계 문제가 남아 있으므로 그대로 보드에 올려 장시간 동작시키지 않습니다. VER4도 4바이트 유효 큐, 폴링 `printf()`, 오류 복구 미구현이라는 제약이 있어 연속 입력의 무손실을 보장하지 않습니다.

버전·핀·Baud rate 등 당시 세부 설정은 제공되지 않았고, 이번 정리에서 CubeIDE 전체 빌드와 보드 시험은 수행하지 않았습니다.
