# 테스트벤치 실행 예제

Icarus Verilog의 `iverilog`와 `vvp`가 준비된 환경에서 상위 `06_testbench` 폴더에서 다음을 실행합니다.

```sh
sh examples/run_examples.sh
```

| 실행 예제 | 검증 내용 |
| --- | --- |
| [`tb_mux_2_1.v`](tb_mux_2_1.v) | 선택 신호와 입력의 8개 조합을 전수 검사합니다. |
| [`tb_sipo_shift.v`](tb_sipo_shift.v) | 비동기 리셋, 에지별 비트 이동, enable 유지, 출력 비활성화 시 high-Z를 검사합니다. |
| [`tb_gate.v`](tb_gate.v) | 기본 게이트별 각 모델링 버전에 같은 진리표 검사를 적용합니다. |
| [`tb_sequential.v`](tb_sequential.v) | T 플립플롭의 상보 출력, 두 샘플 기반 엣지 검출, Moore/Mealy 출력 타이밍, LED clock enable을 비교합니다. |
