`timescale 1ns/1ps

module clock_div_1k (
    input   wire        clk, arstn,
    output  wire        clk_div_1k
    );

    reg     [9:0]   clk_cnt;
    reg             pulse;

    assign clk_div_1k = pulse;

    always@(posedge clk, negedge arstn) begin
        if(!arstn) begin
            clk_cnt <= 10'b0;
            pulse   <= 1'b0;
        end
        else begin
            clk_cnt <= (clk_cnt >= 10'd999)? 10'b0 : clk_cnt + 1'b1;
            pulse   <= (clk_cnt >= 10'd999)? 1'b1  : 1'b0;
        end
    end

endmodule
