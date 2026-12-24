# LAB 06 — UART Interrupt 송수신과 Callback

## 실습 개요

USART2의 인터럽트 기반 1바이트 수신과 송신을 사용해 PC 터미널의 입력을 Echo하고, TIM2 틱으로 LD2를 제어합니다. LAB 05의 폴링 수신과 비교하여, HAL의 비동기 요청과 완료 콜백을 통한 처리 흐름을 학습합니다.

## 동작 흐름

1. GPIO·TIM2·USART2를 초기화하고 초기 LED 동작 및 시작 문자열 출력을 수행합니다. 시작 문자열 송신은 폴링 방식입니다.
2. TIM2 주기 경과 콜백에서 틱을 증가시키고 메인 루프의 `timertick_process()`에서 LED 토글 조건을 확인합니다.
3. `HAL_UART_Receive_IT()`가 1바이트 수신을 등록합니다.
4. HAL이 수신을 완료하면 `HAL_UART_RxCpltCallback()`에서 `HAL_UART_Transmit_IT()`로 Echo 송신을 요청합니다.
5. 송신 완료 시 `HAL_UART_TxCpltCallback()`이 호출됩니다. 콜백의 실제 처리는 코드 버전에 따라 다릅니다.

인터럽트 방식 요청은 성공적으로 시작되면 완료를 기다리지 않고 반환합니다. `HAL_OK`는 전송 자체가 끝났다는 뜻이 아니며, `HAL_BUSY` 등 실패 반환도 확인해야 합니다. UART IRQ가 HAL 처리 경로로 연결되어야 콜백이 호출됩니다.

## 버전별 코드

| 버전 | 내용 |
|---|---|
| [VER1 — 인터럽트 송수신](VER1_Interrupt_Callback/Core/Src/main.c) | 메인 루프에서 수신을 반복 요청하고, 수신 완료 시 인터럽트 송신을 시작합니다. 송신 완료 콜백은 메시지를 폴링으로 출력합니다. |
| [VER2 — 수신 재등록과 버퍼 분리](VER2_Rearm_Separate_Buffer/Core/Src/main.c) | 최초 수신을 초기화 시 시작하고 수신 완료 후 다시 등록합니다. RX와 TX 데이터를 분리하고 TX busy, 실패 및 오류 횟수를 기록합니다. |

각 `main.c`는 `tim.h`, `usart.h`, `gpio.h`의 생성 초기화 함수와 `htim2`, `huart2`를 사용합니다. [setting.md](setting.md)에 USART2·TIM2·NVIC와 터미널 설정 확인 항목을 정리했습니다.

## 처리 방식과 고려사항

- VER1의 `HAL_UART_Receive_IT()`는 메인 루프에서 반복 호출됩니다. 수신이 이미 진행 중이면 `HAL_BUSY`가 반환될 수 있지만 원문은 반환값을 검사하지 않습니다. 재등록까지의 수신 공백도 생길 수 있습니다.
- VER1은 RX와 TX에 같은 버퍼를 사용합니다. 송신이 해당 메모리를 읽는 동안 새 수신이 이를 바꾸면 Echo 데이터가 달라질 수 있으므로 버퍼 수명과 동시 접근을 고려해야 합니다.
- VER1은 TX 완료 콜백에서 `HAL_UART_Transmit()`을 폴링 방식으로 호출합니다. ISR에서 오래 대기할 수 있으며, HAL tick 인터럽트가 현재 ISR을 선점하지 못하면 timeout이 진행되지 않아 더 오래 멈출 위험도 있습니다.
- VER2는 별도 1바이트 TX 버퍼를 TX 완료까지 유지하고 수신 완료 콜백에서 다음 수신을 등록합니다. 단, 큐가 없어서 TX 중 도착한 바이트는 `echo_tx_dropped`에 기록하고 버립니다. 연속 입력 무손실을 보장하지 않습니다.
- VER2는 수신 재등록 실패와 UART 오류 횟수를 기록할 뿐, 오류 종류별 수신 복구나 재시작을 구현하지 않습니다. 실제 장치에서는 오류·overrun 복구와 큐, 반환값·부하를 별도로 검토해야 합니다.
- 두 버전의 시작 메시지와 초기 `LED_OnOff()`에는 폴링/Blocking 동작이 남아 있습니다. VER1의 틱 배수 확인은 해당 틱을 놓치면 LED 전환도 놓칠 수 있으며, VER2는 지연된 여러 주기를 한 번만 처리합니다.

## 핵심 학습 포인트

- UART 인터럽트 요청, IRQ Handler와 완료 콜백의 관계
- 송수신 중 HAL 상태, 반환값과 재등록
- 비동기 송신 버퍼의 수명과 RX·TX 데이터 분리
- ISR 내부 Blocking 호출의 영향과 이벤트 유실 조건
- UART 통신과 TIM2 기반 주기 처리의 병행

[LAB 05 — UART Polling](../LAB_05_UART_Polling/) · [기존 UART 학습](../../Lecture/02_UART/)
