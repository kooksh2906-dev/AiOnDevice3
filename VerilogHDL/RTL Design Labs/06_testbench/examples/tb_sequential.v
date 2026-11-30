`timescale 1ns/1ps

module tb_sequential;
    reg clk, reset_p, en, t, cp, btn;
    wire arstn, q, qbar, rise, fall, moore_led, mealy_led, ce_led;

    assign arstn = ~reset_p;
    T_flip_flop_p tff (.clk(clk), .reset_p(reset_p), .en(en), .t(t), .q(q), .qbar(qbar));
    edge_detector_p edge_dut (.clk(clk), .reset_p(reset_p), .cp(cp), .p_edge(rise), .n_edge(fall));
    moore_fsm moore (.clk(clk), .arst(reset_p), .in(btn), .led(moore_led));
    mealy_fsm mealy (.clk(clk), .reset_p(reset_p), .btn(btn), .led(mealy_led));
    top_led_clock_enable #(.CYCLES_PER_TOGGLE(2)) divider (.clk(clk), .arstn(arstn), .led(ce_led));

    initial begin
        clk = 1'b0;
        forever #5 clk = ~clk;
    end

    task check;
        input [6:0] expected;
        begin
            if ({q, qbar, rise, fall, moore_led, mealy_led, ce_led} !== expected) begin
                $display("FAIL sequential at %0t: actual=%b expected=%b", $time,
                         {q, qbar, rise, fall, moore_led, mealy_led, ce_led}, expected);
                $finish;
            end
        end
    endtask

    task tick_and_check;
        input [6:0] expected;
        begin
            @(posedge clk);
            #1 check(expected);
        end
    endtask

    initial begin
        {reset_p, en, t, cp, btn} = 5'b00000;
        #1 reset_p = 1'b1;
        #1 check(7'b01_00_00_0);
        #1 reset_p = 1'b0;
        tick_and_check(7'b01_00_00_0); // divider edge 1

        @(negedge clk);
        {en, t, cp, btn} = 4'b1111;
        #1 check(7'b01_00_01_0); // 상태 전이 전에는 Mealy 출력만 변경
        tick_and_check(7'b10_10_11_1); // divider edge 2, rising CP

        @(negedge clk);
        en = 1'b0;
        btn = 1'b0;
        tick_and_check(7'b10_00_11_1); // 같은 CP를 다시 샘플하면 펄스 없음

        @(negedge clk);
        en = 1'b1;
        cp = 1'b0;
        tick_and_check(7'b01_01_11_0); // divider edge 4, falling CP

        @(negedge clk);
        reset_p = 1'b1;
        #1 check(7'b01_00_00_0);
        $display("PASS tb_sequential");
        $finish;
    end

    initial begin
        #200;
        $display("FAIL sequential watchdog");
        $finish;
    end
endmodule
