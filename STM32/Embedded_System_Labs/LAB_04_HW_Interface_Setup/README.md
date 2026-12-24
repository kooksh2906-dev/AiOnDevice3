# LAB 04 — HW 인터페이스 기반 프로젝트 구성

## 실습 개요

하드웨어 인터페이스 명세와 핀맵을 바탕으로 STM32CubeMX에서 MCU를 선택하고 GPIO·TIM2·클럭을 직접 설정하는 과정을 학습합니다. 기존 프로젝트의 핀맵을 참고하여 Board Selector가 제공하는 보드 초기 설정과 MCU Selector 기반 설정을 비교하고, LED 제어 함수를 추가합니다.

## 실습 흐름

1. 기존 보드 기반 프로젝트에서 핀 배치 정보를 확인하고 핀맵 자료를 준비합니다.
2. MCU Selector에서 실습에 사용할 MCU를 선택합니다.
3. 핀맵과 보드 회로를 기준으로 GPIO와 필요한 주변장치 기능을 할당합니다.
4. Clock Configuration에서 클럭 경로를 구성하고 TIM2 주기와 NVIC 설정을 확인합니다.
5. 코드 생성 후 GPIO·TIM2 초기화, LED 함수 호출과 주기적 LED 제어 흐름을 구성합니다.

HW I/F Spec은 HW와 펌웨어가 공유하는 신호·핀 연결 조건을 이해하기 위한 기준입니다. 보드 Selector 사용 시 초기화되는 항목은 선택한 보드와 CubeMX 설정에 따라 달라질 수 있으며, MCU Selector에서도 시스템 기본 상태나 도구의 자동 설정이 있을 수 있으므로 모든 핀이 무조건 초기화되지 않는다고 일반화하지 않습니다.

## 코드 및 설정

- [main.c](Core/Src/main.c)
  - `LED_OnOff(uint16_t GPIO_Pin, int interval)`은 `LD2_Pin`이 전달된 경우 LD2 포트의 해당 핀을 High로 설정하고 지정 시간 대기한 후 Low로 설정합니다.
  - `USER CODE BEGIN 2`에서 `LED_OnOff(LD2_Pin, 1000)` 호출을 마친 뒤 `HAL_TIM_Base_Start_IT(&htim2)`를 시작합니다.
  - TIM2 콜백이 `timertick`을 증가시키고, 메인 루프의 `timertick_process()`가 1초 간격의 LED 토글 조건을 확인합니다.
- [setting.md](setting.md): MCU Selector, 핀맵·Clock Tree·TIM2·NVIC 설정과 코드 생성 시 확인 사항을 정리합니다.

LAB 04 기록에 제시된 LED 함수와 초기화 호출에 LAB 03의 틱 기반 제어 흐름을 연결한 구성입니다. LED의 High·Low와 물리적 켜짐 상태의 관계는 사용한 보드 회로와 핀 연결에 따라 확인합니다.

## 실행 순서와 고려사항

`LED_OnOff()`는 `HAL_Delay(interval)`이 끝날 때까지 호출한 흐름을 대기시킵니다. 최초 호출이 TIM2 시작보다 앞에 있으므로 이 대기 동안에는 **이 코드에서 시작하는 TIM2 인터럽트가 아직 동작하지 않습니다.** 이후 메인 루프의 틱 기반 처리는 블로킹 지연 없이 조건을 확인합니다.

함수는 `GPIO_Pin == LD2_Pin`인 경우에만 동작하며, 그 외의 값은 아무 작업 없이 반환합니다. 포트는 `LD2_GPIO_Port`로 고정되어 있으므로 다른 포트의 핀까지 범용 제어하는 함수는 아닙니다. `interval`은 `int`이므로 음수를 전달하지 않도록 주의합니다. 틱 방식은 메인 루프가 정확한 1000의 배수 틱을 놓치면 전환을 놓칠 수 있습니다.

## 핵심 학습 포인트

- HW I/F Spec과 Pin Map을 바탕으로 핀 기능을 설정하는 흐름
- MCU Selector와 Board Selector의 설정 출발점 비교
- GPIO·Clock Tree·Timer·NVIC 및 생성 코드의 연결
- 사용자 함수 원형·정의와 CubeIDE USER CODE 영역 배치
- Blocking 초기 동작과 Timer 기반 메인 루프 처리의 실행 순서

[LAB 02 — GPIO 출력](../LAB_02_Blocking_GPIO/) · [LAB 03 — Timer Interrupt](../LAB_03_Non_Blocking_Timer/)
