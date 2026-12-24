# LAB 03 — TIM2 및 GPIO 설정

## 실습 구성

| 항목 | 설정 및 확인 사항 |
|---|---|
| GPIO | LD2에 연결된 핀을 출력으로 설정하고 `LD2_GPIO_Port`, `LD2_Pin` 참조 |
| TIM2 | Internal Clock을 사용하는 Time Base 및 Prescaler·Counter Period 설정 |
| NVIC | TIM2 Global Interrupt 활성화 |
| 시작 | 초기화 후 `HAL_TIM_Base_Start_IT(&htim2)` 호출 |
| VER1 | Update Event가 약 1초마다 발생하도록 설정 |
| VER2–4 | Update Event가 약 1ms마다 발생하도록 설정 |

## Timer 주기 계산

일반적인 Up-counting Update 주기는 다음과 같습니다.

```text
T_UPDATE = (PSC + 1) × (ARR + 1) / f_TIM2
```

`f_TIM2`는 RCC의 Clock Tree, APB1 분주기 및 타이머 클럭 규칙을 확인해 결정합니다. 따라서 SYSCLK나 PCLK1을 무조건 TIM2 입력 클럭으로 가정하지 않습니다. 계산할 때 PSC·ARR은 실제 레지스터에 쓰이는 값을 기준으로 합니다. 원하는 주기가 되는 여러 조합 중 TIM2에서 허용되는 값과 설정을 선택합니다.

실습 기록에는 구체적인 클럭, PSC·ARR, NVIC 우선순위 및 당시 CubeMX 생성 설정이 없어 특정 숫자로 단정할 수 없습니다. `.ioc` 또는 당시 생성 코드를 확보하면 해당 값과 계산 결과를 대조합니다.

## 실행 경로 확인

1. GPIO와 TIM2의 초기화 코드, 시스템 클럭 설정 및 `htim2`가 프로젝트에 포함되었는지 확인합니다.
2. `TIM2_IRQHandler()`에서 `HAL_TIM_IRQHandler(&htim2)`로 연결되는지 확인합니다.
3. 선택한 버전 하나의 `main.c`를 사용하고 해당 버전에 맞는 TIM2 Update 주기를 설정합니다. 콜백 정의가 중복되지 않도록 버전들을 함께 빌드하지 않습니다.
4. 각 설정대로 LED가 약 1초 간격으로 상태를 전환하는지 확인합니다.

제공된 자료는 전체 CubeIDE 프로젝트가 아니며, 이번 정리에서는 실물 보드 및 CubeIDE 재검증을 수행하지 않았습니다.
