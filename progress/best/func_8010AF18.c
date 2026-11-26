/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
s32 func_80105B78();
u32 func_8010B054();
s32 func_80113D60();
s32 func_80116D80();
s32 func_80116FE0();
extern s32 D_8001FE00;
extern char D_8004E078[];
extern char D_8004EAF8[];

void func_8010AF18(void) {
    s32 sp10;
    u32 sp20;
    s32 temp_a2;
    u32 var_s2;
    u32 var_s3;

    var_s2 = 0;
    var_s3 = 0;
    func_80116FE0(6, D_8004EAF8, 4);
    func_80105B78(&sp10, D_8004EAF8, 3);
loop_2:
    func_80116D80(D_8004EAF8, &sp20, 1, D_8004EAF8);
    if (sp20 != 3) {
        if (sp20 < 4U) {
            if (sp20 != 2) {

            } else {
                var_s3 += 1;
                if (var_s3 >= 0x15U) {
                    var_s3 = 0;
                    goto block_10;
                }
            }
        } else if (sp20 != 4) {

        } else {
block_10:
loop_11:
            if (!(func_80113D60() & 0x80000000)) {
                temp_a2 = D_8001FE00 % 3;
                var_s2 = func_8010B054((temp_a2 * 0x1C) + D_8004E078, var_s2, temp_a2, MULTU_HI(D_8001FE00, 0xAAAAAAAB));
                if (var_s2 == 0) {

                } else {
                    goto loop_11;
                }
            }
        }
        goto loop_2;
    }
loop_14:
    goto loop_14;
}
