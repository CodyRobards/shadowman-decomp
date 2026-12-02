extern f32 D_8007DB78[];
extern s32 D_8002C1B0;
extern u8 D_80036B28[];
s32 func_80296738(s32);
void func_8021E990(f32, f32, s32, f32, f32, f32, s32, s32, s32, s32, s32);

void func_80299DE0(f32 *arg0) {
    volatile f32 *g = D_8007DB78;
    f32 dt;
    s32 idx;
    s32 sp30;
    s32 a3;
    s32 temp_v0;
    f32 temp_fv0f;
    f32 temp_fv0;
    u8 pad[8];
    f32 temp;
    f32 temp2;

    temp2 = arg0[6];
    dt = g[5];
    { { { temp = arg0[0]; } } }
    arg0[0] = temp + temp2 * dt;
    { __typeof__(arg0[1]) t0 = arg0[1], t1 = arg0[7]; arg0[1] = t0 + t1 * (g[5]); }
    arg0[2] = arg0[2] + arg0[8] * (g[5]);
    if (!(*(u8 *)((u8 *)arg0 + 0x72) & 1)) {
        f32 temp3;
        temp3 = arg0[7];
        arg0[7] = temp3 - (g[5]) * *(f32 *)0x215A7C;
    }
    temp_fv0f = arg0[0x58 / 4] + arg0[0x5C / 4] * (g[5]);
    temp_fv0 = (f32)((s32)arg0[0x50 / 4] - 1);
    arg0[0x58 / 4] = temp_fv0f;
    if (temp_fv0 < temp_fv0f) {
        arg0[0x58 / 4] = temp_fv0;
        *(s32 *)((u8 *)arg0 + 0x54) = 0;
    }
    temp_v0 = func_80296738(*(s32 *)((u8 *)arg0 + 0x6C));
    (D_8002C1B0) = temp_v0;
    if (temp_v0 == 0) {
        return;
    }
    if (*(u8 *)((u8 *)arg0 + 0x72) & 2) {
        sp30 = (s32)((arg0[0x54 / 4] / arg0[0x50 / 4]) * *(f32 *)0x215A80);
    } else {
        sp30 = 0xFF;
    }
    idx = (s32)arg0[0x58 / 4];
    if (*(s32 *)((u8 *)arg0 + 0x6C) == 0x2C || *(s32 *)((u8 *)arg0 + 0x6C) == 0x3A) {
        a3 = 8;
    } else {
        a3 = 16;
    }
    do { do { do { func_8021E990(arg0[0], arg0[1], (s32)arg0[2], (f32)a3, *(f32 *)0x215A84,
                  arg0[0x4C / 4], D_80036B28[0], D_80036B28[1], D_80036B28[2],
                  sp30, (D_8002C1B0) + (idx << 4)); } while (0); } while (0); } while (0);
}
