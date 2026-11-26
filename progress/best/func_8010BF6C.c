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

M2C_UNK func_80240418(s32 *, s32 *, M2C_UNK, M2C_UNK); /* extern */
extern M2C_UNK D_80052770;
extern void *D_8006A4FC;
extern s32 D_8006A588;
extern M2C_UNK D_80075568;
extern void *D_8007AFF8;

void func_8010BF6C(void *arg0) {
    s32 sp10;
    f32 sp14;
    s32 sp18;
    s32 sp20;
    f32 sp24;
    s32 sp28;
    f32 temp_fv0;
    f32 temp_fv0f;
    f32 temp_fv0f_2;
    f32 temp_fv1;
    u8 temp_v0;
    u8 var_v0;

    sp10 = M2C_FIELD(&D_80075568, s32 *, 0x24);
    sp14 = M2C_FIELD(&D_80075568, f32 *, 0x28);
    sp18 = M2C_FIELD(&D_80075568, s32 *, 0x2C);
    sp14 += *(f32 *)0x101F68;
    sp20 = M2C_FIELD(D_8006A4FC, s32 *, 0x24);
    sp24 = M2C_FIELD(D_8006A4FC, f32 *, 0x28);
    sp28 = M2C_FIELD(D_8006A4FC, s32 *, 0x2C);
    sp24 += *(f32 *)0x101F6C;
    func_80240418(&sp10, &sp20, 0x41200000, 3);
    var_v0 = 2;
    if (D_8006A588 == 1) {
        temp_v0 = M2C_FIELD(arg0, u8 *, 1);
        if (temp_v0 != 0) {
            if ((temp_v0 - M2C_FIELD(&D_80052770, s32 *, 4)) < 0) {
                M2C_FIELD(arg0, u8 *, 1) = 0U;
            } else {
                var_v0 = temp_v0 - M2C_FIELD((&D_80052770 + 4), u8 *, 3);
                goto block_5;
            }
        }
    } else {
block_5:
        M2C_FIELD(arg0, u8 *, 1) = var_v0;
    }
    temp_fv1 = *(f32 *)0x101F70;
    temp_fv0f = (M2C_FIELD(D_8006A4FC, f32 *, 0x1C) - M2C_FIELD(D_8007AFF8, f32 *, 0x84)) + temp_fv1;
    M2C_FIELD(arg0, f32 *, 0x1C) = temp_fv0f;
    if (temp_fv0f < 0.0f) {
        M2C_FIELD(arg0, f32 *, 0x1C) = (f32) (temp_fv0f + *(f32 *)0x101F74);
    }
    temp_fv0 = M2C_FIELD(arg0, f32 *, 0x1C);
    temp_fv0f_2 = *(f32 *)0x101F78;
    if (temp_fv0f_2 < temp_fv0) {
        M2C_FIELD(arg0, f32 *, 0x1C) = (f32) (temp_fv0 - temp_fv0f_2);
    }
    if (temp_fv1 < M2C_FIELD(arg0, f32 *, 0x1C)) {
        M2C_FIELD(arg0, f32 *, 0x1C) = (f32) (M2C_FIELD(arg0, f32 *, 0x1C) - temp_fv0f_2);
    }
    M2C_FIELD(arg0, f32 *, 0x1C) = (f32) -M2C_FIELD(arg0, f32 *, 0x1C);
}
