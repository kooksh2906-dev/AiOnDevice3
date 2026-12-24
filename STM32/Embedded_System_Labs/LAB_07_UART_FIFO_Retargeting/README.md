# LAB 07 — UART Retargeting과 원형 큐

## 실습 개요

USART2를 통해 `printf()` 출력이 PC 터미널로 전달되도록 저수준 문자 출력 경로를 연결하고, 수신한 바이트를 소프트웨어 원형 큐로 다룹니다. 헤더의 매크로·자료형·외부 변수 선언 및 함수 원형과 소스의 변수·함수 정의를 분리하는 과정을 함께 학습합니다.

## 주요 동작

1. GPIO·TIM2·USART2 초기화 후 `printf()`로 시작 메시지를 출력하고 1바이트 인터럽트 수신을 등록합니다.
2. HAL 수신 완료 콜백에서 받은 바이트를 큐에 삽입하고 다음 수신을 등록합니다.
3. 큐의 항목을 꺼내 `printf()`로 출력합니다. 출력 위치는 버전에 따라 다릅니다.
4. 메인 루프에서는 `timertick_process()`로 LED의 주기 조건을 확인합니다.

`printf()`의 실제 저수준 출력 연결 방식은 사용 중인 C 라이브러리와 프로젝트의 `syscalls.c` 구현에 따라 달라집니다. GCC 경로의 `__io_putchar()`가 실제 `_write()`에서 호출되는지, 중복 정의나 semihosting 설정은 없는지 확인합니다. `HAL_UART_Transmit()`에 연결한 문자 출리는 폴링 방식이므로 `printf()` 자체가 비차단이 되는 것은 아닙니다.

## 버전 구성

| 버전 | 코드와 역할 |
|---|---|
| VER1 — 학습 코드 | [main.c](VER1_Queue_Practice/Core/Src/main.c) · [usart.c](VER1_Queue_Practice/Core/Src/usart.c) · [usart.h](VER1_Queue_Practice/Core/Inc/usart.h): 큐 삽입·즉시 추출과 `printf()`를 수신 완료 콜백에서 수행합니다. |
| VER2 — 큐 검사와 처리 분리 | [main.c](VER2_Queue_Main_Processing/Core/Src/main.c) · [usart.c](VER2_Queue_Main_Processing/Core/Src/usart.c) · [usart.h](VER2_Queue_Main_Processing/Core/Inc/usart.h): 큐 Full/Empty를 검사하고, ISR은 수신·삽입·재등록, 메인 루프는 추출·출력을 수행합니다. |

각 `main.c`는 `huart2`, `htim2`와 CubeMX 생성 초기화·IRQ 경로를 참조합니다. `usart.h`는 큐 인터페이스와 외부 변수를 선언하고 `usart.c`는 큐 상태와 함수를 정의합니다. [setting.md](setting.md)는 USART2, TIM2와 printf 출력 경로의 설정을 정리합니다.

## 큐와 처리 시 고려사항

- VER1의 `uart2_full()`과 `uart2_empty()`는 항상 `true`를 반환하며, Full 상황에서도 enqueue가 계속 쓰기를 수행합니다. Empty를 나타내는 값 1은 실제 데이터와 구별되지 않습니다. 학습 당시 함수 구조를 이해하기 위한 방식으로, 일반적인 Full/Empty 처리로 보장되지 않습니다.
- VER1은 콜백에서 큐를 넣고 곧바로 꺼낸 뒤 폴링 출력합니다. 콜백이 길어지고 다음 수신 등록이 늦어질 수 있으며 ISR에서의 폴링 송신은 HAL tick 우선순위에 따라 timeout 진행이 멈출 위험도 있습니다.
- VER2의 크기 5 원형 큐는 Empty와 Full을 구별하기 위해 한 칸을 비우므로 최대 4바이트를 보관합니다. Full일 때 새 바이트를 버리고 `uart2_queue_dropped`를 증가시킵니다. IRQ가 생산자, 메인 루프가 소비자인 단일 코어·단일 생산자/소비자 구성을 전제로 합니다.
- 소프트웨어 큐는 ISR이 이미 수신한 바이트를 임시 보관합니다. 큐만 추가해 UART 하드웨어의 인터럽트 횟수가 자동으로 줄거나, 어느 상황에서나 데이터 유실이 없어지는 것은 아닙니다. 메인 루프가 `printf()`로 오래 대기하거나 입력이 빠르면 큐가 찰 수 있습니다.
- VER2는 재등록 실패와 UART 오류를 기록하지만 오류별 수신 복구·재시작은 구현하지 않습니다. 연속 입력·오류 조건에서 무손실을 보장하지 않습니다.
- 원문에는 수신 시작을 `MX_USART2_UART_Init()` 사용자 영역으로 옮기는 연습도 있습니다. 프로젝트의 생성 순서와 반환값 처리를 확인해야 하므로, 이 예제는 최초 수신을 `main.c`에서 시작하고 이후 콜백에서 재등록합니다.

## 핵심 학습 포인트

- `printf()`와 UART 저수준 출력 함수의 연결
- 원형 큐의 front·rear 이동, Full·Empty 조건과 저장 용량
- ISR과 메인 루프의 역할 분리 및 공유 데이터의 소유권
- `extern` 선언과 한 소스파일에서의 변수 정의
- 파일 분리와 HAL 인터럽트 수신 재등록

[LAB 06 — UART Interrupt](../LAB_06_UART_Interrupt/) · [기존 UART 학습](../../Lecture/02_UART/)
