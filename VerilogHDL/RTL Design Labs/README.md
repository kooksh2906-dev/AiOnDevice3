# RTL Design Labs

AI 온디바이스 설계 과정에서 실습한 Verilog RTL의 설계와 시뮬레이션 검증을 정리했습니다. 같은 논리 회로를 게이트 연결, 연속 할당, 절차적 블록으로 표현하는 방법을 비교한 뒤, 조합논리의 데이터 경로와 순차논리의 상태 갱신을 구분해 설계하는 흐름으로 구성했습니다. 마지막으로 분주기와 FSM을 다루고, 테스트벤치에서 입력 조건과 기대값을 정의해 동작을 확인합니다.

| 학습 항목 | 핵심 내용 |
| --- | --- |
| [01. RTL 설계 개요](01_rtl_overview/) | 레지스터와 조합논리 경로, Structural·Dataflow·Behavioral 모델링 |
| [02. 기본 게이트](02_basic_gates/) | Buffer, Inverter, AND, NAND, OR, NOR, XOR, XNOR의 진리표와 세 가지 모델링 |
| [03. 조합논리](03_combinational_logic/) | 가산·감산, 비교, 인코딩·디코딩, 경로 선택, 7세그먼트 패턴, 이진수의 BCD 변환 |
| [04. 순차논리](04_sequential_logic/) | 플립플롭, 동기·리플 카운터, 엣지 검출, 시프트 레지스터, 단일 포트 RAM |
| [05. 분주기·FSM](05_clock_divider_and_fsm/) | 주기 펄스와 분주 파형, 클럭 인에이블, Moore·Mealy 출력 및 상태 전이 |
| [06. 테스트벤치](06_testbench/) | 자극과 기대값 비교, 입력 전수 검사, 에지 동기화, 강제 상태 주입 |
