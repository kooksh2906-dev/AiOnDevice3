`timescale 1ns/1ps

module tb_sipo_shift;
    reg clk, arstn, ena, dout, d;
    wire [3:0] q;

    sipo_shft_reg_Nbit #(.N(4)) dut
        (.clk(clk), .arstn(arstn), .ena(ena), .dout(dout), .d(d), .q(q));

    initial begin
        clk = 1'b0;
        forever #5 clk = ~clk;
    end

    task check;
        input [3:0] expected;
        begin
            if (q !== expected) begin
                $display("FAIL SIPO at %0t: expected=%b q=%b", $time, expected, q);
                $finish;
            end
        end
    endtask

    task drive_and_check;
        input new_ena, new_d;
        input [3:0] expected;
        begin
            @(negedge clk);
            ena = new_ena;
            d = new_d;
            @(posedge clk);
            #1; // nonblocking 갱신 후 비교합니다.
            check(expected);
        end
    endtask

    initial begin
        arstn = 1'b1;
        ena = 1'b0;
        dout = 1'b1;
        d = 1'b0;
        #1 arstn = 1'b0;
        #1 check(4'b0000); // 첫 클럭 상승 에지보다 앞서 리셋 결과 확인
        #1 arstn = 1'b1;

        drive_and_check(1'b1, 1'b1, 4'b1000);
        drive_and_check(1'b1, 1'b0, 4'b0100);
        drive_and_check(1'b1, 1'b1, 4'b1010);
        drive_and_check(1'b0, 1'b0, 4'b1010);

        @(negedge clk);
        dout = 1'b0;
        #1 check(4'bzzzz);
        dout = 1'b1;
        #1 check(4'b1010);
        arstn = 1'b0;
        #1 check(4'b0000); // 값이 있는 상태에서 재차 비동기 리셋 확인

        $display("PASS tb_sipo_shift");
        $finish;
    end

    initial begin
        #200;
        $display("FAIL SIPO watchdog");
        $finish;
    end
endmodule
