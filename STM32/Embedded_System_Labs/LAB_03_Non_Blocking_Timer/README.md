# LAB 03 — Timer Interrupt 기반 LED 제어

## 실습 개요

TIM2의 주기 경과 인터럽트와 HAL Callback을 사용해 LD2를 제어합니다. LAB 02의 `HAL_Delay()` 방식과 비교하고, 콜백에서 직접 LED를 토글하는 방식과 인터럽트에서 만든 시간 정보를 메인 루프에서 처리하는 방식을 학습합니다.

## 동작 흐름

1. CubeMX에서 TIM2의 내부 클럭과 Prescaler·Counter Period를 설정하고 NVIC의 TIM2 Global Interrupt를 활성화합니다.
2. `HAL_TIM_Base_Start_IT(&htim2)`로 타이머의 주기 경과 인터럽트를 시작합니다.
3. TIM2 Update Event가 발생하면 IRQ Handler와 HAL 처리 경로를 거쳐 `HAL_TIM_PeriodElapsedCallback()`이 호출됩니다.
4. 버전에 따라 콜백에서 LED를 바로 토글하거나, 콜백이 만든 틱·플래그를 `timertick_process()`가 메인 루프에서 확인해 LED를 토글합니다.

직접 콜백 제어는 타이머 Update Event를 약 1초 주기로, 틱·플래그 방식은 약 1ms 주기로 설정하는 실습입니다. 타이머 주기와 LED 상태 전환 간격은 다르며, 약 1초마다 한 번 토글하면 전체 점멸 주기는 약 2초입니다.

## 버전별 코드

| 버전 | 주요 방식 | 코드 |
|---|---|---|
| VER1 | 약 1초 주기 TIM2 콜백에서 LD2 토글 | [main.c](VER1_Timer_Callback/Core/Src/main.c) |
| VER2 | 약 1ms 주기의 `timertick`을 메인 루프에서 확인 | [main.c](VER2_Tick_Polling/Core/Src/main.c) |
| VER3 | enum으로 정의한 1초 플래그를 콜백에서 설정하고 메인 루프에서 처리 | [main.c](VER3_One_Second_Flag/Core/Src/main.c) |
| VER4 | 틱 스냅샷과 경과 시간 차이를 활용한 별도 개선 예제 | [main.c](VER4_Elapsed_Tick/Core/Src/main.c) |

각 `main.c`는 `tim.h`의 `htim2`, `MX_TIM2_Init()`과 `gpio.h`의 `MX_GPIO_Init()`을 참조하는 주변장치별 파일 구성입니다. VER2–4의 `timertick`은 인터럽트와 메인 루프가 공유하며, `timertick_process()`는 메인 루프에서 LED 처리 조건을 확인합니다. [setting.md](setting.md)에서 타이머 주기 계산과 CubeMX 설정을 정리합니다.

## 처리 방식과 고려사항

- VER1: 원문과 같이 콜백에서 핸들 인스턴스를 구분하지 않습니다. 다른 타이머의 동일 콜백이 호출되는 구성에서는 해당 콜백도 LED를 토글하므로 구분이 필요합니다.
- VER2: `last_tick`으로 동일 틱의 반복 처리를 방지합니다. 메인 루프가 정확히 1000의 배수에 해당하는 틱을 놓치면 해당 전환도 놓칠 수 있습니다. 원문의 `timertick > 0` 조건은 카운터가 다시 0이 되는 순간의 처리를 막습니다.
- VER3: 플래그는 이벤트 발생 여부를 나타내지만 발생 횟수까지 세지 않습니다. 처리가 늦어 여러 이벤트가 겹치면 하나로 합쳐질 수 있고, 메인에서 읽고 지우는 사이 ISR이 새 플래그를 설정하면 지워질 수 있습니다.
- VER4: 공유 틱을 한 번 읽고 부호 없는 뺄셈으로 경과 시간을 판단합니다. 메인 루프가 정확한 배수 시점을 놓쳐도 다음 검사에서 처리할 수 있으며 카운터가 한 번 순환하는 경우에도 차이를 계산할 수 있습니다. 다만 지연 중 여러 주기가 지나면 LED를 한 번만 토글하고 현재 시점을 기준으로 다시 시작하므로 밀린 이벤트를 모두 복원하지 않습니다. 두 검사 사이 경과 시간이 틱 카운터 범위보다 작아야 합니다.

`volatile`은 인터럽트와 공유하는 변수를 컴파일러가 매번 접근하도록 하는 데 필요하지만, 복합 연산을 원자적으로 만들거나 이벤트 유실을 막지는 않습니다. ISR은 일반적으로 짧게 유지하고 처리 기한·이벤트 손실 허용 여부에 따라 설계를 선택합니다.

## 핵심 학습 포인트

- TIM2 클럭과 PSC·ARR, Update Event 및 NVIC 설정의 관계
- `HAL_TIM_Base_Start_IT()`와 주기 경과 콜백의 연결
- ISR과 메인 루프의 역할 분리 및 `volatile` 공유 변수
- 동일 틱 재처리, 경과 시간 계산과 플래그 이벤트 유실
- Blocking 지연 없이 메인 루프에서 다른 작업을 진행하는 구조

[LAB 02 — Blocking 방식](../LAB_02_Blocking_GPIO/) · [기존 Timer 학습](../../Lecture/04_TIMER/)
