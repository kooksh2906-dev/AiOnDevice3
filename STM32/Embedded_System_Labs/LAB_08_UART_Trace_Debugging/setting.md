# LAB 08 — UART Trace 및 디버깅 설정

## CubeMX와 터미널

- USART2 Asynchronous 모드, TX/RX 실제 연결 및 USART2 Global Interrupt를 설정합니다.
- `USART2_IRQHandler()`가 `HAL_UART_IRQHandler(&huart2)`에, TIM2 IRQ가 `HAL_TIM_IRQHandler(&htim2)`에 연결되는지 확인합니다.
- TIM2는 1ms Update Event를 사용합니다. TIM2 입력이 100MHz일 때 PSC 99·ARR 999는 1ms이나, 실제 클럭 경로 및 당시 `.ioc`는 확인되지 않았습니다.
- 터미널 Baud rate·데이터 길이·패리티·정지 비트를 실제 USART2 설정과 일치시키고 Enter 송신값을 CR로 설정합니다. Backspace는 원문 한 글자 처리 방식에 따라 BS를 사용합니다. DEL은 별도로 처리하지 않습니다.

## printf와 생성 파일

`setvbuf(stdout, NULL, _IONBF, 0)`는 표준 출력의 버퍼링을 끕니다. 프로젝트의 `_write()`가 `__io_putchar()`를 호출하는지, C 라이브러리·semihosting 및 중복 정의를 확인합니다. 문자 출력은 `HAL_UART_Transmit()` 폴링 방식입니다.

각 버전의 사용자 코드를 CubeMX가 생성한 `main.c`, `main.h`, `usart.c`, `usart.h`의 해당 USER CODE 영역에 반영하고, 생성된 `SystemClock_Config()`, `MX_*_Init()`, `huart2`, IRQ 코드와 핀 설정은 유지합니다. 보관된 파일은 생성 코드 전체가 아닙니다. LAB 08 최초 수신은 초기화 후 `main.c`에서 시작하도록 배치했습니다.

## 큐 디버깅

원문의 front·rear·queue를 Live Expressions 또는 변수 창에서 관찰하고, 수신 입력과 dequeue에 Breakpoint를 배치해 순서대로 확인합니다. 일부 구현의 내부 변수가 `static`이거나 최적화된 빌드에서는 디버거 표시가 제한될 수 있습니다. 추출을 중단해 Full을 재현했다면 다시 활성화해 Empty까지 확인합니다.

원본 CubeMX 프로젝트·USART 세부 설정값은 확인되지 않았고, 이번 정리에서 CubeIDE 빌드 및 보드 재시험은 수행하지 않았습니다.
