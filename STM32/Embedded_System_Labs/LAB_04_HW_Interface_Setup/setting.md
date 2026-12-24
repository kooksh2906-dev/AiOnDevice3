# LAB 04 — HW 인터페이스 및 CubeMX 설정

## HW I/F와 Pin Map

기존 보드 기반 프로젝트의 핀 배치 정보를 참고하여 MCU 핀, 보드 신호명, 방향과 연결 대상이 일치하는지 검토합니다. 실제 제품에서는 HW 회로도와 HW I/F 명세를 함께 확인해야 하며, CubeMX 핀맵만으로 전압·전류나 외부 회로의 동작을 모두 확인할 수 없습니다.

## CubeMX 설정 순서

1. **MCU 선택**: MCU Selector에서 사용한 MCU를 선택합니다. 이 실습의 대상은 NUCLEO-F411RE의 STM32F411RE입니다. 정확한 주문 코드·패키지는 보드와 장치를 확인합니다.
2. **핀 할당**: 보드 핀맵과 회로를 대조해 LD2 관련 핀을 GPIO Output으로 설정하고, 사용자 라벨이 코드의 `LD2_Pin`·`LD2_GPIO_Port`와 일치하는지 확인합니다. 디버그와 클럭 등 필요한 기능의 핀도 충돌 없이 설정합니다.
3. **Clock Configuration**: 실제 사용한 클럭 소스와 PLL, AHB·APB 분주를 보드 회로 및 MCU 제약에 맞게 설정합니다. TIM2의 실제 클럭은 APB1 분주와 TIMPRE에 따라 확인합니다.
4. **TIM2**: Internal Clock, Prescaler와 Counter Period를 설정하고 TIM2 Global Interrupt를 활성화합니다. 1ms Update Event를 사용하는 LAB 03의 틱 기반 예제를 참고합니다.
5. **Project Manager**: 프로젝트 이름·경로·STM32CubeIDE 툴체인과 주변장치별 소스·헤더 생성 옵션을 확인한 뒤 코드를 생성합니다.
6. **IDE 확인**: 생성된 `main.h`, `gpio.h/.c`, `tim.h/.c`, IRQ Handler 및 시스템 클럭 설정을 확인하고 USER CODE 영역에 사용자 코드를 배치합니다.

설정한 Pinout과 Clock Tree에 경고나 핀 충돌이 없는지 확인하고, `.ioc`와 프로젝트 설정 보고서를 보관하면 설정을 다시 검토하기에 유용합니다.

## Timer 계산

TIM2 입력 클럭이 실제 100MHz이고 PSC = 99, ARR = 999이면 Update 주기는 1ms입니다.

```text
100,000,000 / (99 + 1) / (999 + 1) = 1,000 Hz = 1 ms
```

이는 앞선 LAB 03 설정에 대한 학습자의 기억을 바탕으로 한 계산입니다. LAB 04의 원본 `.ioc` 및 생성 코드가 없으므로 당시 사용한 클럭 경로와 PSC·ARR을 독립적으로 확정할 수 없습니다.

## 참고 자료

- STMicroelectronics, STM32CubeMX User Manual UM1718 Rev 50, Tutorial 1: MCU 선택, Pinout·Clock Configuration, 프로젝트 옵션 및 코드 생성 과정.
- 첨부된 Tutorial 1의 대상은 **STM32F4DISCOVERY의 STM32F407 계열**입니다. 예제의 MCU·핀·클럭·TIM3 값을 NUCLEO-F411RE의 실제 설정값으로 그대로 적용하지 않습니다.
- [LAB 03 Timer 설정](../LAB_03_Non_Blocking_Timer/setting.md)

전체 CubeMX 생성 프로젝트와 LAB 04 핀맵 파일은 현재 확인되지 않았으며, 이번 정리에서 실물 보드 재시험과 CubeIDE 재빌드를 수행하지 않았습니다.
