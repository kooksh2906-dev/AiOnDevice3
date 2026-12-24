# STM32 Embedded System Labs

## 학습 개요

NUCLEO-F411RE와 STM32 HAL을 기반으로 주변장치를 하나의 임베디드 시스템 안에서 유기적으로 활용하는 과정을 정리합니다. 개발 환경 구축과 주기적인 작업 처리에서 출발하여, UART 송수신과 원형 큐를 이용한 데이터 처리, Trace 명령 기반 디버깅, Modbus를 활용한 HMI 연동으로 학습 범위를 확장합니다.

각 실습에서는 타이머 인터럽트와 메인 루프의 역할, 폴링과 인터럽트 방식의 차이, 데이터가 수신·저장·처리되는 흐름을 살펴봅니다. 이를 바탕으로 여러 기능이 함께 동작하는 펌웨어의 구조를 이해하고, 통신 상태를 관찰하며 문제를 분석하는 방법을 익힙니다.

## 학습 흐름

1. LAB 01–04: 개발 환경 및 임베디드 시스템 기반
2. LAB 05–07: UART 통신과 데이터 처리 구조
3. LAB 08–09: Trace 디버깅과 펌웨어 구조 개선
4. LAB 10–10(3): Modbus 통신과 HMI 응용

현재 정리된 항목: [LAB 01 — 개발 환경 구축과 Timer 기반 UART 출력](LAB_01_Project_Setup/) · [LAB 02 — GPIO Blocking 방식 LED 제어](LAB_02_Blocking_GPIO/) · [LAB 03 — Timer Interrupt 기반 LED 제어](LAB_03_Non_Blocking_Timer/) · [LAB 04 — HW 인터페이스 기반 프로젝트 구성](LAB_04_HW_Interface_Setup/) · [LAB 05 — UART Polling 송수신](LAB_05_UART_Polling/) · [LAB 06 — UART Interrupt 송수신](LAB_06_UART_Interrupt/) · [LAB 07 — UART Retargeting과 원형 큐](LAB_07_UART_FIFO_Retargeting/) · [LAB 08 — UART Trace 디버깅](LAB_08_UART_Trace_Debugging/) · [LAB 09 — 고급 Trace 명령과 큐 모듈화](LAB_09_Advanced_Trace_Debugging/). 이후 항목은 학습 순서에 따라 추가합니다.
