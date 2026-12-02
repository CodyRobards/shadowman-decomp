/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */

s32 func_802427E8();                            /* extern */
s32 func_802428D8();                            /* extern */
s32 func_80295904();                            /* extern */
s32 func_8029617C();                            /* extern */
s32 func_8029D5E0();                            /* extern */
s32 func_802A5A30();                            /* extern */
extern s32 D_8002D2B4;
extern s32 D_80036C00;
extern s32 D_80036C08;
extern s32 D_80036C10;
extern s32 D_80036C20;
extern s32 D_80036D40;
extern s32 D_80036D48;
extern s32 D_80036D50;
extern s32 D_80036D58;
extern s32 D_80074CF8;
extern s32 D_80075F50;
extern s32 D_8007BADC;
extern void *D_8007BAF4;
extern s32 D_8007DB78;

void func_80296D8C(void) {
    u8 dead_count = 0, dead_count_b = 0;
    s16 temp_a0;
    s32 *var_v1;
    s32 var_a1;
    void *temp_s1;
    void *temp_v1;
    void *temp_v1_2;
    void *var_s0;
    s32 temp;

    func_8029D5E0();
    func_802428D8();
    D_8007BADC = 0;
    if (D_80075F50 & 0x800) {
        func_802A5A30();
    }
    var_s0 = D_8007BAF4;
    if (var_s0 != NULL) {
        do {
            do { do { temp_v1 = (*(void **)((char *)(var_s0) + 0x48)); } while (0); } while (0);
            do { temp_s1 = (*(void **)((char *)(var_s0) + 0x3C)); } while (0);
            do { var_a1 = 1; } while (0);
            do { do { if (temp_v1 != NULL) {
                temp_a0 = (*(s16 *)((char *)(var_s0) + 0x70));
                if ((temp_a0 != -1) && (temp_a0 != D_8002D2B4)) {
                    do { var_a1 = 0; } while (0);
                    if (((temp_v1 == &D_80036C10) || (temp_v1 == &D_80036D40)) && (D_80074CF8 != -1)) {
                        var_v1 = &D_80074CF8;
                        for (;;) {
                            temp = *var_v1;
                            var_v1 += 1;
                            if (temp == temp_a0) {
                                 var_a1 = 1; 
                            } else {
                                if (*var_v1 != -1) {
                                    continue;
                                }
                            }
                            break;
                        }
                    }
                }
                if ((var_a1 == 1) && ((*(u8 *)((char *)(&D_8007DB78) + 0x23)) == 0)) {
                    if (((*(u8 *)((char *)(&D_8007DB78) + 0x20)) == var_a1) && (temp_v1_2 = (*(void **)((char *)(var_s0) + 0x48)), (temp_v1_2 != &D_80036C00)) && (temp_v1_2 != &D_80036C08) && (temp_v1_2 != &D_80036C20) && (temp_v1_2 != &D_80036C10) && (temp_v1_2 != &D_80036D50) && (temp_v1_2 != &D_80036D48) && (temp_v1_2 != &D_80036D58)) {
                        dead_count++;
                        dead_count_b++;
                    } else {
                        (*(s32 (**)(void *, s32))((char *)((*(void **)((char *)(var_s0) + 0x48))) + 0))(var_s0, var_a1);
                    }
                } else if ((*(f32 *)((char *)(var_s0) + 0x50)) != *(f32 *)0x2158F0) {
                    (*(s32 *)((char *)(var_s0) + 0x54)) = 0;
                }
                do { do { (*(s32 (**)(void *))((char *)((*(void **)((char *)(var_s0) + 0x48))) + 4))(var_s0); } while (0); } while (0);
            } } while (0); } while (0);
            var_s0 = temp_s1;
        } while (var_s0 != NULL);
    }
    func_80295904();
    func_8029617C();
    func_802427E8();
}
