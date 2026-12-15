`timescale 1ns / 1ps

module tb_test_seletor_fsm();

    // 1. Input and Output Declarations
    reg             clk;
    reg             arst;
    reg             ent;
    reg     [4:0]   drink_sel;
    reg     [4:0]   sugar_sel;
    reg     [4:0]   ice_sel;

    wire    [4:0]   drink_out;
    wire    [4:0]   led_sugar;
    wire    [4:0]   led_ice;
    wire    [14:0]  led;
    wire            flag_INSERT;
    wire            flag_DRINK_SEL;
    wire            flag_SUGAR_SEL;
    wire            flag_ICE_SEL;
    wire            flag_ACCOUNT;

    // 2. Unit Under Test (UUT) Instantiation
    test_seletor_fsm UUT (
        .clk(clk),
        .arst(arst),
        .ent(ent),
        .drink_sel(drink_sel),
        .sugar_sel(sugar_sel),
        .ice_sel(ice_sel),
        .drink_out(drink_out),
        .led_sugar(led_sugar),
        .led_ice(led_ice),
        .led(led),
        .flag_INSERT(flag_INSERT),
        .flag_DRINK_SEL(flag_DRINK_SEL),
        .flag_SUGAR_SEL(flag_SUGAR_SEL),
        .flag_ICE_SEL(flag_ICE_SEL),
        .flag_ACCOUNT(flag_ACCOUNT)
    );

    // 3. Clock Generation (10ns period)
    initial begin 
        clk = 1'b0; 
        forever #5 clk = ~clk; 
    end

    // 4. Test Scenarios
    initial begin
        // 초기화 단계
        arst = 1'b1; 
        ent = 1'b0;
        drink_sel = 5'b0; 
        sugar_sel = 5'b0; 
        ice_sel = 5'b0;
        
        // 클럭 하강 에지에 맞추기 위한 대기 시간
        #15; 
        arst = 1'b0; 
        #10;

        $display("===== Simulation Start =====");

        // =========================================================
        // [CASE 1] 정상 동작 흐름 검증
        // =========================================================
        $display("[CASE 1] Happy Path: INSERT -> ACCOUNT");
        ent = 1'b1; #10; ent = 1'b0; #10; // INSERT -> DRINK_SEL

        drink_sel = 5'b10000; #10; // APPLE 선택
        ent = 1'b1; #10; ent = 1'b0; #10; // DRINK_SEL -> SUGAR_SEL

        sugar_sel = 5'b00001; #10; // SUGAR_20 선택
        ent = 1'b1; #10; ent = 1'b0; #10; // SUGAR_SEL -> ICE_SEL

        ice_sel = 5'b00001; #10;   // ICE_1 선택
        ent = 1'b1; #10; ent = 1'b0; #10; // ICE_SEL -> ACCOUNT

        // ACCOUNT 상태 도달 후 arst를 통해서만 INSERT로 복귀
        $display("Resetting via arst...");
        arst = 1'b1; #10; 
        arst = 1'b0; #10; 
        drink_sel = 5'b0; sugar_sel = 5'b0; ice_sel = 5'b0; #10;


        // =========================================================
        // [CASE 2] 미선택 시 상태 유지 방어 검증
        // =========================================================
        $display("[CASE 2] No Selection Defense");
        ent = 1'b1; #10; ent = 1'b0; #10; // INSERT -> DRINK_SEL

        drink_sel = 5'b00000; #10; // 아무것도 선택하지 않음
        ent = 1'b1; #10; ent = 1'b0; #10; // DRINK_SEL 상태 유지 확인


        // =========================================================
        // [CASE 3] 다중 스위치 입력 시 상태 유지 방어 검증
        // =========================================================
        $display("[CASE 3] Multi-Hot Selection Defense");
        drink_sel = 5'b01010; #10; // ORANGE와 GRAPE 동시 선택
        ent = 1'b1; #10; ent = 1'b0; #10; // DRINK_SEL 상태 유지 확인

        // 올바른 단일 스위치 입력으로 정상 진행
        drink_sel = 5'b01000; #10; // ORANGE 1개만 선택
        ent = 1'b1; #10; ent = 1'b0; #10; // DRINK_SEL -> SUGAR_SEL


        // =========================================================
        // [CASE 4] 인터록(이전 스위치 해제) 방어 검증
        // =========================================================
        $display("[CASE 4] Interlock Defense (Deselecting previous switch)");
        sugar_sel = 5'b00100; #10; // SUGAR_60 선택
        ent = 1'b1; #10; ent = 1'b0; #10; // SUGAR_SEL -> ICE_SEL

        ice_sel = 5'b10000; #10;   // ICE_5 선택
        
        // 이전 단계의 음료 스위치를 실수로 해제하는 상황 가정
        drink_sel = 5'b00000; #10; 
        ent = 1'b1; #10; ent = 1'b0; #10; // ACCOUNT로 진입 실패, ICE_SEL 유지 확인

        // 음료 스위치를 정상 상태로 복구
        drink_sel = 5'b01000; #10;
        ent = 1'b1; #10; ent = 1'b0; #10; // ICE_SEL -> ACCOUNT 정상 진입


        // =========================================================
        // [CASE 5] 비동기 리셋 동작 검증
        // =========================================================
        $display("[CASE 5] Asynchronous Reset Test");
        // 먼저 ACCOUNT 상태에 있으므로 리셋으로 INSERT 복귀
        arst = 1'b1; #10; 
        arst = 1'b0; #10; 
        drink_sel = 5'b0; sugar_sel = 5'b0; ice_sel = 5'b0; #10;

        ent = 1'b1; #10; ent = 1'b0; #10; // INSERT -> DRINK_SEL
        drink_sel = 5'b00100; #10;
        ent = 1'b1; #10; ent = 1'b0; #10; // DRINK_SEL -> SUGAR_SEL
        
        // 동작 중간에 시스템 리셋 인가
        arst = 1'b1; #15; 
        arst = 1'b0; #10; // 모든 레지스터가 초기화되고 INSERT 상태로 복귀하는지 확인

        #50;
        $display("===== Simulation Complete =====");
        $finish;
    end

    // 5. Console Monitoring
    initial begin
        $monitor("Time=%4t | State=%d | Ent=%b | Drink_sw=%b Sugar_sw=%b Ice_sw=%b | Out_Drink=%b Out_Sugar=%b Out_Ice=%b", 
                  $time, UUT.state, ent, drink_sel, sugar_sel, ice_sel, drink_out, led_sugar, led_ice);
    end

endmodule