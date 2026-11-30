#!/bin/sh
set -eu

cd "$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)"
work_dir=$(mktemp -d)
trap 'rmdir "$work_dir" 2>/dev/null || :' EXIT
trap 'exit 1' HUP INT TERM

run_case() {
    top=$1
    shift
    built="$work_dir/$top.vvp"
    if ! iverilog -g2001 -Wall -s "$top" -o "$built" "$@"; then
        if [ -f "$built" ]; then rm -- "$built"; fi
        return 1
    fi
    status=0
    output=$(vvp "$built") || status=$?
    rm -- "$built"
    printf '%s\n' "$output"
    [ "$status" -eq 0 ] && printf '%s\n' "$output" | grep -Fxq "PASS $top"
}

run_case tb_mux_2_1 ../03_combinational_logic/mux/mux_2_1.v examples/tb_mux_2_1.v
run_case tb_sipo_shift ../04_sequential_logic/shift_register/sipo_shft_reg_Nbit.v examples/tb_sipo_shift.v
run_case tb_sequential \
    ../04_sequential_logic/flip_flop/T_flip_flop_p.v \
    ../04_sequential_logic/edge_detector/edge_detector_p.v \
    ../05_clock_divider_and_fsm/fsm/moore_fsm.v \
    ../05_clock_divider_and_fsm/fsm/mealy_fsm.v \
    ../05_clock_divider_and_fsm/clock_divider/top_led_clock_enable.v examples/tb_sequential.v

for style in structural dataflow behavioral; do
    for gate in buffer inverter and nand or nor xor xnor; do
        case "$gate" in
            buffer)   name=buf_gate;  truth=1100; is_unary=yes ;;
            inverter) name=inv_gate;  truth=0011; is_unary=yes ;;
            and)      name=and_gate;  truth=1000; is_unary=no ;;
            nand)     name=nand_gate; truth=0111; is_unary=no ;;
            or)       name=or_gate;   truth=1110; is_unary=no ;;
            nor)      name=nor_gate;  truth=0001; is_unary=no ;;
            xor)      name=xor_gate;  truth=0110; is_unary=no ;;
            xnor)     name=xnor_gate; truth=1001; is_unary=no ;;
        esac
        set -- "-DDUT_NAME=$name" "-DTRUTH_TABLE=4'b$truth"
        if [ "$is_unary" = yes ]; then set -- "$@" -DUNARY; fi
        printf 'Check %s (%s): ' "$gate" "$style"
        run_case tb_gate "$@" "../02_basic_gates/$gate/$style.v" examples/tb_gate.v
    done
done
