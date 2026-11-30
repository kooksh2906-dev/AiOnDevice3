`timescale 1ns/1ps

module comp_1bit(
    input   wire        a,b,
    output  wire        equal, greator, less
);

    and(less,~a,b);
    and(greator,a,~b);
    nor(equal, greator, less);

endmodule
