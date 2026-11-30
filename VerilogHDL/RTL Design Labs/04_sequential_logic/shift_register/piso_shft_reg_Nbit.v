`timescale 1ns/1ps

module piso_shft_reg_Nbit #(parameter N=4)(
    input   wire    [N-1:0]     d,
    input   wire                clk, arstn, data, ena,
    output  wire                q
);

    reg     [N-1:0]     q_reg;

    assign q = q_reg[0];

    always@(posedge clk, negedge arstn) begin
        if(!arstn)
            q_reg <= {N{1'b0}};
        else if(ena)
            q_reg <= data? d: (q_reg >> 1);
        else
            q_reg <= q_reg;
    end

endmodule
