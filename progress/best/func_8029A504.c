f32 func_8022EC3C(f32);
s32 func_80296738(s32);
s32 func_802968C0(s32, s32);
void func_8025DD7C(void *, s32, s32, s32);
extern s32 D_8007DB78[];

#define FIELD(p, t, o) (*(t *)((s8 *)(p) + (o)))

void func_8029A504(void *arg0) {
    u8 sp[0x90];
    f32 temp_fv0;
    f32 temp_fv0_2;
    f32 temp_fv0f;
    f32 temp_fv0f_2;
    f32 temp_fv1;
    s32 temp_v0;
    f32 dt;

    FIELD(arg0, f32, 4) = FIELD(arg0, f32, 4) + FIELD(arg0, f32, 0x1C);
    temp_fv0f = FIELD(arg0, f32, 0x1C) + ((func_8022EC3C(*(f32 *)0x215AAC) + *(f32 *)0x215AB0) * FIELD(&D_8007DB78, f32, 0x14));
    FIELD(arg0, f32, 0x28) = FIELD(arg0, f32, 0x28) + FIELD(arg0, f32, 0x34);
    FIELD(arg0, f32, 0x1C) = temp_fv0f;
    temp_fv1 = FIELD(arg0, f32, 0x4C);
    FIELD(arg0, f32, 0x34) = FIELD(arg0, f32, 0x34) + (dt * *(f32 *)0x215AB4);
    if (temp_fv1 > 0.0f) {
        FIELD(arg0, f32, 0x4C) = temp_fv1 - (dt * *(f32 *)0x215AB8);
    }
    temp_fv0 = FIELD(arg0, f32, 0x54) - dt;
    FIELD(arg0, f32, 0x54) = temp_fv0;
    if (temp_fv0 <= 0.0f) {
        FIELD(arg0, f32, 0x54) = 0.0f;
    }
    temp_v0 = func_802968C0(3, 0);
    if (temp_v0 != 0) {
        FIELD(sp, s32, 0x34) = FIELD(arg0, s32, 0);
        FIELD(sp, f32, 0x38) = FIELD(arg0, f32, 4);
        FIELD(sp, s32, 0x3C) = FIELD(arg0, s32, 8);
        FIELD(sp, s32, 0x74) = temp_v0;
        FIELD(sp, s32, 0x28) = FIELD(arg0, s32, 0x24);
        FIELD(sp, f32, 0x2C) = FIELD(arg0, f32, 0x28);
        do { do { FIELD(sp, s32, 0x30) = FIELD(arg0, s32, 0x2C); } while (0); } while (0);
        FIELD(sp, s32, 0x7C) = 0;
        FIELD(sp, s32, 0x78) = 0;
        do { do { FIELD(sp, f32, 0x40) = FIELD(arg0, f32, 0x4C); } while (0); } while (0);
        temp_fv0_2 = (f32)FIELD(arg0, f64, 0x50) * *(f32 *)0x215ABC;
        temp_fv0f_2 = *(f32 *)0x215AC0;
        if (temp_fv0f_2 <= temp_fv0_2) {
            do { do { do { FIELD(sp, s32, 0xA0) = (s32)(temp_fv0_2 - temp_fv0f_2) | 0x80000000; } while (0); } while (0); } while (0);
        } else {
            do { FIELD(sp, s32, 0xA0) = (s32)temp_fv0_2; } while (0);
        }
        FIELD(sp, u8, 0x80) = FIELD(sp, u8, 0xA3);
        FIELD(sp, s32, 0x90) = func_80296738(8) + 0x10;
        func_8025DD7C(sp + 0x10, 0, 6, 0);
    }
}
