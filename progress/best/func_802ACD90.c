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

M2C_UNK func_8025DAB8(s32 *, M2C_UNK *);            /* extern */
M2C_UNK func_8025DCDC(u8, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_8025DD7C(M2C_UNK *, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
s32 func_80296738(s32);                             /* extern */
s32 func_802968C0(M2C_UNK, M2C_UNK);                /* extern */
f32 func_802A65D0(void *, M2C_UNK, M2C_UNK);        /* extern */
extern s32 D_8002C644;

void func_802ACD90(void *arg0) {
    M2C_UNK sp10;
    s32 sp28;
    s32 sp2C;
    s32 sp30;
    s32 sp34;
    s32 sp38;
    s32 sp3C;
    f32 sp40;
    M2C_UNK sp44;
    f32 sp68;
    f32 sp6C;
    f32 sp70;
    s32 sp74;
    s32 sp78;
    s32 sp7C;
    u8 sp80;
    s32 sp90;
    f32 temp_f0;
    f32 temp_f5;
    s32 temp_v0;
    u8 var_v1;

    sp34 = M2C_FIELD(arg0, s32 *, 0x54);
    sp38 = M2C_FIELD(arg0, s32 *, 0x58);
    sp3C = M2C_FIELD(arg0, s32 *, 0x5C);
    sp28 = M2C_FIELD(arg0, s32 *, 0x84);
    sp2C = M2C_FIELD(arg0, s32 *, 0x88);
    sp30 = M2C_FIELD(arg0, s32 *, 0x8C);
    sp74 = func_802968C0(0, 0);
    sp7C = 0;
    sp78 = 0;
    if (M2C_FIELD(arg0, s8 *, 0x51) == 0) {
        sp80 = 0xFF;
        goto block_8;
    }
    temp_f0 = (M2C_FIELD(arg0, f32 *, 0x30) / M2C_FIELD(arg0, f32 *, 0x2C)) * *(f32 *)0x216638;
    temp_f5 = *(f32 *)0x21663C;
    if (temp_f5 <= temp_f0) {
        var_v1 = (s32) (temp_f0 - temp_f5) | 0x80000000;
        sp80 = var_v1;
    } else {
        var_v1 = (u8) (s32) temp_f0;
        sp80 = var_v1;
    }
    if (var_v1 & 0xFF) {
block_8:
        temp_v0 = func_80296738(D_8002C644);
        sp90 = temp_v0;
        if (temp_v0 != 0) {
            if (M2C_FIELD(arg0, s8 *, 0x51) == 0) {
                sp40 = func_802A65D0(arg0, 0x3EB33333, 0x3F666666);
            } else {
                sp40 = *(f32 *)0x216640;
            }
            func_8025DAB8(&sp28, &sp44);
            sp70 = 0.0f;
            sp6C = 0.0f;
            sp68 = 0.0f;
            func_8025DCDC(sp80, 0xFF, 0xFF, 0xFF);
            func_8025DD7C(&sp10, 6, 6, -1);
        }
    }
}
