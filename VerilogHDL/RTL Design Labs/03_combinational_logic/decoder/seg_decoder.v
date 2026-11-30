`timescale 1ns/1ps

module seg_decoder(
    input [3:0] hex_value,
    output reg [7:0] seg);
    always @(*)begin
        case(hex_value)
            //             pgfe_dcba
            4'd0: seg = 8'b1100_0000;   // 0
            4'd1: seg = 8'b1111_1001;   // 1
            4'd2: seg = 8'b1010_0100;   // 2
            4'd3: seg = 8'b1011_0000;   // 3
            4'd4: seg = 8'b1001_1001;   // 4
            4'd5: seg = 8'b1001_0010;   // 5
            4'd6: seg = 8'b1000_0010;   // 6
            4'd7: seg = 8'b1111_1000;   // 7
            4'd8: seg = 8'b1000_0000;   // 8
            4'd9: seg = 8'b1001_0000;   // 9
            4'd10: seg = 8'b1000_1000;   // A
            4'd11: seg = 8'b1000_0011;   // b
            4'd12: seg = 8'b1100_0110;   // C
            4'd13: seg = 8'b1010_0001;   // d
            4'd14: seg = 8'b1000_0110;   // E
            4'd15: seg = 8'b1000_1110;   // F
            default: seg = 8'b1111_1111;
        endcase
    end
endmodule
