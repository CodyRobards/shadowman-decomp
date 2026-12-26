/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
s32 func_80231D44(f32, f32, f32, void *); /* matched callee */
void func_802D2B40(s32); /* matched callee */
extern s32 D_800458F0;
extern s32 D_8005E9CC;
extern u16 D_80075534;
extern s8 D_8007C328;
extern u8 D_8007DB9B;

typedef struct {
    char pad0[0x8];
    void *m8;
} Rec_func_802D2A48_arg0;
typedef struct {
    s32 m0;
    s32 m4;
} Rec_func_802D2A48_temp_s0;
typedef struct {
    char pad0[0x24];
    f32 m24;
    f32 m28;
    f32 m2C;
} Rec_func_802D2A48_D_80075568;
extern Rec_func_802D2A48_D_80075568 D_80075568;
typedef struct {
    char pad0[0x4];
    s32 m4;
} Rec_func_802D2A48_temp_s0_2;

void func_802D2A48(void *arg0) {
    s32 unksp10;
    s32 saved_reg_s3;
    s32 temp_s1;
    void *temp_s0;

    unksp10 = saved_reg_s3 + 0x5F42;
    if ((D_8007DB9B == 0) && (D_8005E9CC == -1) && !(D_80075534 & 4)) {
        if (D_800458F0 == 0) {
            temp_s0 = (((Rec_func_802D2A48_arg0 *) arg0)->m8);
            if (((((Rec_func_802D2A48_temp_s0 *) temp_s0)->m4) == 0) && (func_80231D44(D_80075568.m24, D_80075568.m28 - *(f32 *)0x219B44, D_80075568.m2C, temp_s0 + 8) != 0)) {
                func_802D2B40((((Rec_func_802D2A48_temp_s0 *) temp_s0)->m0));
            }
        } else {
            temp_s0 = (((Rec_func_802D2A48_arg0 *) arg0)->m8);
            temp_s1 = (((Rec_func_802D2A48_temp_s0_2 *) temp_s0)->m4);
            if ((temp_s1 == 1) && (func_80231D44(D_80075568.m24, D_80075568.m28 - *(f32 *)0x219B48, D_80075568.m2C, temp_s0 + 8) != 0)) {
                D_8007C328 = (s8) temp_s1;
            }
        }
    }
}
