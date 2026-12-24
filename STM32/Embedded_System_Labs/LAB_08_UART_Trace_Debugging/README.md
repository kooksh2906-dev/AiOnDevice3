# LAB 08 — UART Trace Debugging과 원형 큐

## 실습 개요

USART2 인터럽트 수신과 원형 큐, `printf()` 리타겟팅을 이용하여 부팅 정보와 프롬프트를 표시하고 입력 문자를 확인합니다. CubeIDE의 Breakpoint, Step Over, Live Expressions를 사용해 큐의 Full·Empty와 front/rear 변화를 관찰합니다.

## 버전별 코드

| 버전 | 내용 |
|---|---|
| [VER1 — EnQueue 내부 Full 검사](VER1_Enqueue_Full_Check/) | 삽입 함수에서 Full 여부를 확인하고, 수신 콜백에서 삽입 후 수신을 재등록합니다. |
| [VER2 — Callback 내부 Full 검사](VER2_Callback_Full_Check/) | 수신 콜백에서 Full을 먼저 검사하고 삽입합니다. Full이면 원문처럼 바로 반환하므로 수신 재등록이 실행되지 않습니다. |
| [VER3 — Trace 명령 학습 예제](VER3_Trace_Command_Example/) | ISR에서는 큐에 넣고 재등록하며 메인 루프에서 문자를 읽어 한 글자 명령을 처리하는 별도 예제입니다. |

각 버전의 `Core/Src/main.c`는 프롬프트, `trace_process()`, 타이머 콜백과 UART 출력 함수를 포함합니다. `Core/Src/usart.c`는 큐 상태·함수·수신 콜백을, `Core/Inc/usart.h`는 함수 원형과 외부 참조를 담습니다. `Core/Inc/main.h`는 출력할 버전 문자열을 정의합니다. [setting.md](setting.md)에 주변장치 및 터미널 확인 항목을 정리합니다.

원문에서는 최초 수신을 CubeMX 생성 `MX_USART2_UART_Init()`의 USER CODE 영역에 두는 구성도 제시됩니다. 이 저장본에서는 생성 초기화 후 `main.c`에서 수신을 시작하고 이후 콜백에서 재등록합니다. 원문에서 사용한 `__VERSION__`은 GCC의 사전 정의 매크로와 충돌할 수 있어 버전 문자열은 `APP_VERSION`으로 구분합니다.

## 큐와 디버깅

배열 크기가 5인 원형 큐에서 `(rear + 1) % 5 == front`면 Full, `rear == front`면 Empty입니다. 한 칸은 Full과 Empty를 구분하는 데 사용하므로 실제 저장 용량은 4바이트입니다. 어느 한 인덱스가 영구적으로 예약된 것은 아니며, 빈 칸 위치는 인덱스와 함께 순환합니다.

1. 큐가 가득 차는 과정을 관찰할 때는 추출을 일시 중단한 디버그 설정에서 문자를 입력하고 `usart2_queue`, `usart2_front`, `usart2_rear`를 확인합니다.
2. 추출을 다시 허용한 뒤 Breakpoint와 Step Over를 이용해 수신 데이터와 front/rear 변화를 살펴봅니다.
3. Full 상태에서 VER1은 삽입 함수가 돌아온 뒤 콜백의 재등록까지 진행하지만, VER2의 Full 분기는 재등록 전에 반환합니다.
4. VER1·VER2의 Full 오류 `printf()`는 ISR에서 폴링 송신을 수행합니다. 다음 수신 등록이 지연되며, HAL tick이 ISR을 선점하지 못하는 조건에서 timeout이 진행되지 않을 수도 있습니다.

VER1·VER2는 원문처럼 Empty 검사와 dequeue가 분리되고 인덱스를 갱신한 뒤 데이터를 읽습니다. 공유 인덱스의 `volatile`과 ISR·메인 간 읽기 순서 등도 검토가 필요합니다. VER3은 단일 코어에서 ISR 단일 생산자·메인 단일 소비자를 전제로 데이터를 읽은 뒤 front를 갱신합니다. Full에서 드롭 횟수를 기록하고, 수신 재등록 실패와 UART 오류는 기록만 하며 복구하지 않습니다. 폴링 출력이 느리면 큐가 차므로 무손실을 보장하지 않습니다.

## Trace 명령 예제

원문에 기재된 프롬프트·문자 Echo는 VER1·VER2에 반영했습니다. `?`, `q`, `t`, `u`와 Backspace는 LAB 08 원문에 학습 목표가 제시되어 VER3에서 한 글자 학습 예제로 구성했습니다. 이후 [LAB 09](../LAB_09_Advanced_Trace_Debugging/) 원문에는 해당 명령의 단계별 코드가 기록되어 있으며, 한 글자 `t`·`u`는 빈 분기입니다.

| 입력 | VER3 동작 |
|---|---|
| `?` | 명령 목록 |
| `q` | 큐 Empty/Full 상태 |
| `t` | TIM2 틱 값 |
| `u` | 드롭·재등록 실패·UART 오류 횟수 |
| Backspace 또는 DEL | 입력한 한 글자 삭제 |
| CR (Enter) | 명령 실행 및 프롬프트 표시 |

VER3은 CR을 명령 종료로 사용하고 한 글자만 받습니다. 연속 입력, 출력 지연, 드롭과 시리얼 설정을 고려해 터미널을 구성합니다. `q` 결과는 관찰 당시 상태로, 인터럽트에 의해 곧 바뀔 수 있습니다.

## 핵심 학습 포인트

- 원형 큐 front·rear, Full/Empty 조건 및 유효 용량
- ISR과 메인 루프의 처리 분리, 수신 재등록 경로
- UART 기반 프롬프트와 `setvbuf()`, `printf()` 리타겟팅
- Breakpoint·Step Over·Live Expressions를 활용한 큐 상태 관찰
- 이벤트 플래그 유실 및 폴링 출력의 영향

[LAB 07 — UART Retargeting과 원형 큐](../LAB_07_UART_FIFO_Retargeting/)
