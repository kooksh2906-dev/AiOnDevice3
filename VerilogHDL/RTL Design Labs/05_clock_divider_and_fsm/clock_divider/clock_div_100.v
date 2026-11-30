`timescale 1ns/1ps

module clock_div_100 (
    input   wire        clk, arstn,
    output  wire        clk_div_100,
    output  wire        cp_div_100
    );

    reg     [6:0]   cnt_systick;

    assign cp_div_100 = (cnt_systick < 50)? 1'b0: 1'b1;

    always@(posedge clk, negedge arstn) begin
        if(!arstn)
            cnt_systick <= 7'b0;
        else
            cnt_systick <= (cnt_systick >= 7'd99)? 7'b0: cnt_systick + 1'b1;
    end

    // Convert the falling edge of the divided waveform into a one-cycle pulse.
    edge_detector_p U_ED(
        .clk(clk),
        .reset_p(~arstn),
        .cp(cp_div_100),
        .p_edge(),
        .n_edge(clk_div_100)
    );

endmodule
