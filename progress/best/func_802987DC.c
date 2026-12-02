s32 func_8021E990(f32, f32, u8, u8, f32, f32, f32, f32, s32, s32, s32, s32, s32);
s32 func_80296698(s32);
s32 func_80296738(s32);
extern s32 D_8002C1B0;
extern u8 D_80061A04[];
extern f32 D_8007DB78[];

void func_802987DC(f32 *arg0)
{
    f32 *s1 = D_8007DB78;
    f32 temp_fv0;
    f32 temp_fv0f;
    s32 temp_v0;
    f32 t;

    arg0[0x2C / 4] = arg0[0x2C / 4] + s1[5] * *(f32 *)0x2159CC;
    arg0[0x4C / 4] = arg0[0x4C / 4] * *(f32 *)0x2159D0;
    arg0[0] = arg0[0] + arg0[0x18 / 4] * s1[5];
    arg0[1] = arg0[1] + arg0[0x1C / 4] * s1[5];
    arg0[2] = arg0[2] + arg0[0x20 / 4] * s1[5];
    temp_fv0 = arg0[0x54 / 4] - s1[5];
    arg0[0x54 / 4] = temp_fv0;
    if (temp_fv0 <= 0.0f) {
        arg0[0x54 / 4] = 0.0f;
    }
    temp_fv0f = arg0[0x58 / 4] + arg0[0x5C / 4] * s1[5];
    temp_v0 = func_80296698(2) - 1;
    arg0[0x58 / 4] = temp_fv0f;
    if ((temp_v0 != 0) && ((f32)temp_v0 < temp_fv0f)) {
        arg0[0x58 / 4] = (f32)((s32)temp_fv0f % temp_v0);
    }
    temp_v0 = func_80296738(2);
    D_8002C1B0 = temp_v0;
    if (temp_v0 != 0) {
        t = arg0[0x4C / 4] * *(f32 *)0x2159D8;
        func_8021E990(arg0[0], arg0[1], D_80061A04[1], D_80061A04[2], arg0[2], t, t, *(f32 *)0x2159D4,
                      D_80061A04[0], D_80061A04[1], D_80061A04[2], D_80061A04[3],
                      temp_v0 + (s32)arg0[0x58 / 4] * 0x10);
    }
}
