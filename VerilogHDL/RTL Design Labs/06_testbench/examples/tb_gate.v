`timescale 1ns/1ps

module tb_gate;
    reg a, b;
    wire o;
    integer i;
    localparam [3:0] TRUTH = `TRUTH_TABLE;

`ifdef UNARY
    `DUT_NAME dut (.i(a), .o(o));
`else
    `DUT_NAME dut (.a(a), .b(b), .o(o));
`endif

    initial begin
        for (i = 0; i < 4; i = i + 1) begin
            {a, b} = i[1:0];
            #1;
            if (o !== TRUTH[i]) begin
                $display("FAIL gate: a=%b b=%b expected=%b o=%b", a, b, TRUTH[i], o);
                $finish;
            end
        end
        $display("PASS tb_gate");
        $finish;
    end
endmodule
