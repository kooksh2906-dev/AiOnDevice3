`timescale 1ns/1ps

module ringcnt_myled(
    input   wire            clk, arst, ena, data,
    input   wire    [7:0]   d,
    output  reg     [7:0]  led
    );

    reg     [26:0]  clk_cnt;
    reg             clk_div;

    // count 0.5s
    always@(posedge clk, posedge arst) begin
        if(arst) begin
            clk_cnt <= 27'b0;
            clk_div <= 1'b0;
        end
        else begin
            clk_cnt <= (clk_cnt == 27'd49_999_999)? 27'b0: clk_cnt + 1'b1;
            clk_div <= (clk_cnt == 27'd49_999_999)? ~clk_div: clk_div;
        end
    end

    always@(posedge clk_div, posedge arst) begin
        if(arst)
            led <= 8'b0;
        else if(ena)
            led <= data? d: {led[6:0],led[7]};
        else
            led <= led;
    end

endmodule
