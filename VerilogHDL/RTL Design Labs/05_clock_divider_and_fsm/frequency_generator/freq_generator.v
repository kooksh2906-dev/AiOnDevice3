`timescale 1ns/1ps

module freq_generator #(parameter
    FREQ = 1_000_000,
    SYS_FREQ = 100_000_000,
    HALF_PREIOD = SYS_FREQ / FREQ / 2-1 // 반주기에 필요한 클럭 수 - 1
    )(
    input   wire        clk, arst,
    output  reg         trans_cp
    );

    integer cnt;

    always@(posedge clk, posedge arst) begin
        if(arst) begin
            cnt <= 0;
            trans_cp <= 1'b0;
        end
        else begin
            if(cnt >= HALF_PREIOD) begin
                cnt <= 0;
                trans_cp <= ~trans_cp;
            end
            else
                cnt <= cnt + 1;
        end
    end

endmodule
