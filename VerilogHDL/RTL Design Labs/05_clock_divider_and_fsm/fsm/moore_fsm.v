`timescale 1ns/1ps

module moore_fsm(
    input   wire    clk, arst, in,
    output  reg     led
    );

    localparam  IDLE = 1'd0,
                RUN  = 1'd1;

    reg     state, next_state;

// state register logic: sequential logic
    always@(posedge clk, posedge arst) begin
        if(arst)
            state <= IDLE;
        else
            state <= next_state;
    end

// next state logic: combinational logic
    always@(*) begin
        case({state,in})
            {IDLE,1'b0} :   next_state = IDLE;
            {IDLE,1'b1} :   next_state = RUN;
            {RUN,1'b0}  :   next_state = RUN;
            {RUN,1'b1}  :   next_state = IDLE;
            default     :   next_state = state;
        endcase
    end

// ouput logic: combinational logic
    always@(*) begin
        case(state)
            IDLE    :   led = 1'b0;
            RUN     :   led = 1'b1;
            default :   led = 1'b0;
        endcase
    end

endmodule
