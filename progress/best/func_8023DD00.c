/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */

extern int D_80052774;
s32 func_8022F9D8();
s32 func_80239AEC();
s32 func_8023B094();
s32 func_8023DF7C();
s32 func_80246720();
extern char D_80052770[];
extern s32 D_8006A4FC;
extern s32 D_8006A504;
extern char D_80075568[];

void func_8023DD00(s32 arg0_in, void *arg1) {
    s32 (*temp_v0)();
    s32 padding;
    s16 *temp_s2;
    s32 temp_a0;
    s16 temp_a2;
    s16 temp_a2_2;
    s16 temp_v0_2;
    s16 temp_v1;
    s16 temp_v1_2;
    s16 temp_v1_3;
    s32 var_s5;
    u16 temp_a3;
    void *temp_s1;
    void *temp_s3;
    void *var_s0;

    D_8006A4FC = arg0_in;
    func_80239AEC(arg0_in + 0x18, arg0_in + 0x34);
    /*__repair_loop_weight*/__repair_rows: {do {do { var_s5 = 0; } while (0);} while (0);}
if (0) goto __repair_rows;
    if (arg0_in == D_80075568) {
        do { func_8023B094(arg0_in); } while (0);
        var_s5 = 0;
    }
    var_s5 = 0;
    var_s0 = arg1;
    do {
        temp_v1 = (*(s16 *)((char *)(var_s0) + 0));
        if (temp_v1 != -1) {
            temp_s3 = (temp_v1 * 0x38) + (*(s32 *)((char *)(arg1) + 0x30));
            temp_v0 = (*(s32 (**)())((char *)(temp_s3) + 0x28));
            if (temp_v0 != NULL) {
                temp_v0();
            }
            do { do { func_8022F9D8((*(s32 *)((char *)(arg1) + 0x34)) + ((*(s16 *)((char *)((((*(s16 *)((char *)(var_s0) + 0)) * 0x38) + (*(s32 *)((char *)(arg1) + 0x30)))) + 0x2C)) * 0xC)); } while (0); } while (0);
            (*(u16 *)((char *)(var_s0) + 0x18)) &= 0xFFFD;
             temp_a0 = (*(s16 *)((char *)(var_s0) + 0)); 
            (*(u16 *)((char *)(var_s0) + 0x2A)) += (*(u16 *)((char *)((D_80052770 + 4)) + 2));
            if (temp_a0 >= 0) {
                if ((*(s16 *)((char *)(var_s0) + 6)) == 0) {
                    temp_v1_2 = (*(s16 *)((char *)(((temp_a0 * 0x38) + (*(s32 *)((char *)(arg1) + 0x30)))) + 0x2C));
                    if ((temp_v1_2 >= 0) && (temp_s1 = (*(void **)((char *)(temp_s3) + 8)), temp_s2 = (*(s16 **)((char *)(((temp_v1_2 * 0xC) + (*(s32 *)((char *)(arg1) + 0x34)))) + 8)), temp_a2 = (*(u16 *)((char *)(var_s0) + 0x12)) + (D_80052774 * (D_8006A504 + 5)), (*(u16 *)((char *)(var_s0) + 0x12)) = (u16) temp_a2, temp_a3 = (u16) *temp_s2, ((*temp_s2 < temp_a2) != 0))) {
                        temp_v1_3 = (*(s16 *)((char *)(temp_s3) + 0x2E));
                        if (temp_v1_3 != 0) {
                            if (temp_v1_3 == 1) {
                                (*(u16 *)((char *)(var_s0) + 0x12)) = (u16) ((temp_a2 - temp_a3) + 0xA);
                                func_80246720(arg1, arg0_in);
                                (*(s16 *)((char *)(var_s0) + 0x38)) = 0;
                            }
                            goto block_18;
                        }
                        func_80246720(arg1, arg0_in);
                        (*(u16 *)((char *)(var_s0) + 0x18)) |= 2;
                        (*(u16 *)((char *)(var_s0) + 0x12)) = (u16) *temp_s2;
                        if ((temp_s1 != NULL) && (temp_a2_2 = (*(s16 *)((char *)(temp_s1) + 0)), (0 <= temp_a2_2))) {
                            do { func_8023DF7C(arg0_in, arg1, temp_a2_2, 0xA, (s32) (*(s16 *)((char *)(temp_s1) + 2)), var_s5); } while (0);
                            var_s0 += 2;
                        } else {
                            goto block_18;
                        }
                    } else {
                        goto block_18;
                    }
                } else {
                    temp_v0_2 = (u16) (*(s16 *)((char *)(var_s0) + 6)) - (D_80052774 * (D_8006A504 + 5));
                    (*(s16 *)((char *)(var_s0) + 6)) = temp_v0_2;
                    if (temp_v0_2 & 0x8000) {
                        (*(s16 *)((char *)(var_s0) + 6)) = 0;
                    }
                    goto block_18;
                }
            } else {
                goto block_18;
            }
        } else {
block_18:
            var_s0 += 2;
        }
        var_s5 += 1;
    } while (var_s5 < 3);
}
