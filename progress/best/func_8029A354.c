/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

f32 func_8022EC3C(f32);                             /* extern */
M2C_UNK func_8025DD7C(M2C_UNK *, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
s32 func_80296738(M2C_UNK);                         /* extern */
s32 func_802968C0(M2C_UNK, M2C_UNK);                /* extern */
extern M2C_UNK D_8007DB78;

void func_8029A354(void *arg0) {
    s32 unkspA3;
    M2C_UNK sp10;
    s32 sp28;
    f32 sp2C;
    s32 sp30;
    s32 sp34;
    f32 sp38;
    s32 sp3C;
    f32 sp40;
    s32 sp74;
    s32 sp78;
    s32 sp7C;
    u8 sp80;
    s32 sp90;
    s32 spA0;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f2;
    f32 temp_f7;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 var_v1;

    M2C_FIELD(arg0, f32 *, 4) = (f32) (M2C_FIELD(arg0, f32 *, 4) + M2C_FIELD(arg0, f32 *, 0x1C));
    M2C_FIELD(arg0, f32 *, 0x1C) = (f32) (M2C_FIELD(arg0, f32 *, 0x1C) + ((func_8022EC3C(*(f32 *)0x215A94) + *(f32 *)0x215A98) * M2C_FIELD(&D_8007DB78, f32 *, 0x14)));
    temp_f2 = M2C_FIELD(arg0, f32 *, 0x4C);
    M2C_FIELD(arg0, f32 *, 0x28) = (f32) (M2C_FIELD(arg0, f32 *, 0x28) + (M2C_FIELD(&D_8007DB78, f32 *, 0x14) * *(f32 *)0x215A9C));
    if (temp_f2 > 0.0f) {
        M2C_FIELD(arg0, f32 *, 0x4C) = (f32) (temp_f2 - (M2C_FIELD(&D_8007DB78, f32 *, 0x14) * *(f32 *)0x215AA0));
    }
    temp_f0 = M2C_FIELD(arg0, f32 *, 0x54) - M2C_FIELD(&D_8007DB78, f32 *, 0x14);
    M2C_FIELD(arg0, f32 *, 0x54) = temp_f0;
    if (temp_f0 <= 0.0f) {
        M2C_FIELD(arg0, f32 *, 0x54) = 0.0f;
    }
    temp_v0 = func_802968C0(3, 0);
    if (temp_v0 != 0) {
        temp_v0_2 = func_80296738(8);
        sp90 = temp_v0_2;
        if (temp_v0_2 != 0) {
            sp34 = M2C_FIELD(arg0, s32 *, 0);
            sp38 = M2C_FIELD(arg0, f32 *, 4);
            sp3C = M2C_FIELD(arg0, s32 *, 8);
            sp74 = temp_v0;
            sp28 = M2C_FIELD(arg0, s32 *, 0x24);
            sp2C = M2C_FIELD(arg0, f32 *, 0x28);
            sp30 = M2C_FIELD(arg0, s32 *, 0x2C);
            sp7C = 0;
            sp78 = 0;
            sp40 = M2C_FIELD(arg0, f32 *, 0x4C);
            temp_f0_2 = (M2C_FIELD(arg0, f32 *, 0x54) / M2C_FIELD(arg0, f32 *, 0x50)) * *(f32 *)0x215AA4;
            temp_f7 = *(f32 *)0x215AA8;
            if (temp_f7 <= temp_f0_2) {
                var_v1 = (s32) (temp_f0_2 - temp_f7) | 0x80000000;
            } else {
                var_v1 = (s32) temp_f0_2;
            }
            spA0 = var_v1;
            sp80 = unkspA3;
            func_8025DD7C(&sp10, 0, 6, -1);
        }
    }
}
