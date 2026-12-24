# LAB 01 — 개발 환경 구축과 Timer 기반 UART 출력

## 실습 개요

STM32CubeMX에서 NUCLEO-F411RE 프로젝트를 구성하고 STM32CubeIDE에서 코드를 작성·빌드한 뒤, 바이너리를 보드에 기록하고 Tera Term으로 UART 출력을 확인하는 학습입니다. TIM2 주기 경과 콜백에서 메시지를 생성해 USART2로 송신합니다.

## 동작 흐름

1. CubeMX에서 필요한 주변장치를 설정하고 프로젝트 코드를 생성합니다.
2. 초기화 후 `HAL_TIM_Base_Start_IT(&htim2)`로 TIM2 주기 인터럽트를 시작합니다.
3. 타이머 이벤트를 처리하는 HAL 콜백에서 카운터를 증가시키고 `sprintf`로 문자열을 생성합니다.
4. `HAL_UART_Transmit`이 USART2로 문자열을 폴링 방식으로 보냅니다.
5. 빌드 산출물의 바이너리를 ST-LINK Utility로 기록하고 터미널에서 출력합니다.

`nbtime`의 초깃값은 1이며 전위 증가 `++nbtime`를 사용하므로 첫 번째 출력 숫자는 2입니다. 콜백 주기는 TIM2 클럭과 PSC·ARR 설정에 따라 결정되며 제공된 기록만으로는 알 수 없습니다.

## 코드 및 설정

- [main.c](Core/Src/main.c)
  - `aTxBuffer`에 UART 송신 문자열을 저장하고, `nbtime`으로 출력 횟수를 관리합니다.
  - `HAL_TIM_Base_Start_IT(&htim2)`로 TIM2 인터럽트를 시작합니다.
  - `HAL_TIM_PeriodElapsedCallback()`에서 `sprintf()`와 `strlen()`을 사용해 메시지를 생성하고, `huart2`와 `HAL_UART_Transmit()`으로 USART2 송신을 수행합니다.
  - `tim.h`, `usart.h`, `gpio.h`는 주변장치별 소스·헤더를 별도로 생성한 구성을 기준으로 참조합니다.
- [setting.md](setting.md): 사용한 도구와 주변장치, CubeMX·터미널 설정에서 확인할 항목과 실습 절차를 정리합니다.

## 핵심 학습 포인트

- 타이머 인터럽트 시작과 HAL 콜백 간 관계를 이해합니다.
- 문자 버퍼, `sprintf`, `strlen`과 UART 송신을 연결합니다.
- CubeMX 설정 → 코드 생성·빌드 → 바이너리 다운로드 → 터미널 확인의 개발 흐름을 이해합니다.
- 원문은 인터럽트 콜백 안에서 문자열 서식 처리와 블로킹 UART 송신을 수행합니다. 송신 시간이나 timeout이 ISR 체류 시간을 늘릴 수 있어, 다음 LAB에서 ISR과 메인 루프의 역할 분리 방식과 비교합니다. 실제 통신 속도나 문제 발생 여부는 확인되지 않았습니다.

## 관련 학습

[기존 Timer 학습](../../Lecture/04_TIMER/) · [기존 UART 학습](../../Lecture/02_UART/)
