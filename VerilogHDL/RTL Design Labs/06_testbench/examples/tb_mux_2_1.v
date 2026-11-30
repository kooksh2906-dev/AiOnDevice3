`timescale 1ns/1ps

module tb_mux_2_1;
    reg [1:0] d;
    reg s;
    wire f;
    integer i;

    mux_2_1 dut (.d(d), .s(s), .f(f));

    initial begin
        {s, d} = 3'b000;
        for (i = 0; i < 8; i = i + 1) begin
            #1;
            if (f !== d[s]) begin
                $display("FAIL mux: s=%b d=%b f=%b", s, d, f);
                $finish;
            end
            // 현재 조합을 검사한 뒤 다음 조합으로 이동합니다.
            {s, d} = {s, d} + 3'b001;
        end
        $display("PASS tb_mux_2_1");
        $finish;
    end
endmodule
