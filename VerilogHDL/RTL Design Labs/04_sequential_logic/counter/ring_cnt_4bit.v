`timescale 1ns/1ps

module ring_cnt_4bit(
    input   wire            clk, arstn, ena, data,
    input   wire    [3:0]   d,
    output  reg     [3:0]   q
);

    always@(posedge clk, negedge arstn) begin
        if(!arstn)
            q <= 4'b0;
        else if(data)
            q <= d;
        else if(ena)
            q <= {q[2:0],q[3]};
        else
            q <= q;
    end
endmodule
