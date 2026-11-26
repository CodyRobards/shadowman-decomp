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

extern float D_8007558C;
extern float D_80075590;
extern float D_80075594;
extern float D_80036B1C;
extern float D_80036B20;
extern float D_80036B24;
f32 func_8022EBE8(f32);                             /* extern */
f32 func_8022EC3C(f32);                             /* extern */
s32 func_8023F58C();
s32 func_8023F818();
s32 func_8023FA1C();
s32 func_8025D960();
s32 func_80299D50(s32, f32 *, s32 *, f32, f32, s32); /* extern */
s32 func_802A6448();
s32 func_802A6508();
s32 func_802A6808();
extern char D_80075568[];
extern char D_8007DB88[];

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x68, 0x6c, 0x70, 0x74, 0x78, 0x7c, 0x80, 0x90, 0x94, 0xa0, 0xa4], gap at: 0x84. */
void func_802B43A0(void *arg0) {
    f32 sp18;
    f32 sp1C;
    f32 sp20;
    f32 sp28;
    f32 sp2C;
    f32 sp30;
    f32 sp38;
    f32 sp3C;
    f32 sp40;
    f32 sp48;
    f32 sp4C;
    f32 sp50;
    s32 sp58;
    f32 *var_v0;
    f32 temp_fs0;
    f32 temp_fs0f;
    f32 temp_fs1f;
    f32 temp_fv0;
    f32 temp_fv0_2;
    f32 temp_fv1;
    f32 temp_fv1_2;
    s8 temp_s1;
    u32 var_s0;

    temp_s1 = M2C_FIELD(arg0, s8 *, 0x51);
    if (temp_s1 == 0) {
        func_802A6808();
        M2C_FIELD(arg0, f32 *, 0x84) += M2C_FIELD(arg0, f32 *, 0x90);
        M2C_FIELD(arg0, f32 *, 0x88) += M2C_FIELD(arg0, f32 *, 0x94);
        M2C_FIELD(arg0, f32 *, 0x8C) += M2C_FIELD(arg0, f32 *, 0x98);
        if (M2C_FIELD(arg0, u8 *, 0x50) & 2) {
            sp38 = D_8007558C - M2C_FIELD(arg0, f32 *, 0x54);
            sp3C = D_80075590 - M2C_FIELD(arg0, f32 *, 0x58);
            sp40 = D_80075594 - M2C_FIELD(arg0, f32 *, 0x5C);
            sp48 = M2C_FIELD(arg0, f32 *, 0x6C);
            sp4C = M2C_FIELD(arg0, f32 *, 0x70);
            sp50 = M2C_FIELD(arg0, f32 *, 0x74);
            func_8025D960(&sp48);
            func_8023FA1C(&sp48, &sp38, &sp58);
            func_8023F818(&sp58, 0x3F7FCB92);
            func_8023F58C(&sp58, &sp48, arg0 + 0x6C);
            temp_fv1 = M2C_FIELD(*(void **)0x217BD4, f32 *, 0x1C);
            M2C_FIELD(arg0, f32 *, 0x6C) = (f32) (M2C_FIELD(arg0, f32 *, 0x6C) * temp_fv1);
            M2C_FIELD(arg0, f32 *, 0x70) = (f32) (M2C_FIELD(arg0, f32 *, 0x70) * temp_fv1);
            M2C_FIELD(arg0, f32 *, 0x74) = (f32) (M2C_FIELD(arg0, f32 *, 0x74) * temp_fv1);
        }
        goto block_7;
    }
    var_v0 = D_8007DB88 + 4;
    if (temp_s1 == 1) {
        sp28 = M2C_FIELD(arg0, f32 *, 0x54);
        sp2C = M2C_FIELD(arg0, f32 *, 0x58);
        sp30 = M2C_FIELD(arg0, f32 *, 0x5C);
        var_s0 = 0;
        sp28 -= 2.0f * M2C_FIELD(arg0, f32 *, 0x6C);
        temp_fs0f = *(f32 *)0x216A6C;
        sp2C -= 2.0f * M2C_FIELD(arg0, f32 *, 0x70);
        temp_fs1f = *(f32 *)0x216A70;
        temp_fv1_2 = *(f32 *)0x216A74;
        sp30 -= 2.0f * M2C_FIELD(arg0, f32 *, 0x74);
        func_80299D50(0x46, &sp28, &D_80036B1C, 8.0f, func_8022EC3C(temp_fv1_2) + temp_fv1_2, (s32) temp_s1);
        do {
            sp18 = sp28;
            sp1C = sp2C;
            sp20 = sp30;
            sp18 += func_8022EBE8(temp_fs0f);
            sp1C += func_8022EBE8(temp_fs0f);
            var_s0 += 1;
            sp20 += func_8022EBE8(temp_fs0f);
            temp_fs0 = func_8022EC3C(*(f32 *)0x216A78) + temp_fs1f;
            func_80299D50(0x46, &sp18, &D_80036B1C, temp_fs0, func_8022EC3C(*(f32 *)0x216A7C) + temp_fv1_2, 1);
        } while (var_s0 < 3U);
        M2C_FIELD(arg0, s8 *, 0x51) = (s8) ((u8) M2C_FIELD(arg0, s8 *, 0x51) + 1);
block_7:
        var_v0 = D_8007DB88 + 4;
    }
    temp_fv0 = M2C_FIELD(arg0, f32 *, 0x30) - *var_v0;
    M2C_FIELD(arg0, f32 *, 0x30) = temp_fv0;
    if (temp_fv0 <= 0.0f) {
        M2C_FIELD(arg0, f32 *, 0x30) = 0.0f;
    }
    if (M2C_FIELD(arg0, f32 *, 0x30) <= 0.0f) {
        if (M2C_FIELD(arg0, s8 *, 0x51) == 0) {
            M2C_FIELD(arg0, f32 *, 0x84) = (f32) D_80036B1C;
            M2C_FIELD(arg0, f32 *, 0x88) = (f32) D_80036B20;
            M2C_FIELD(arg0, f32 *, 0x8C) = (f32) D_80036B24;
            temp_fv0_2 = *(f32 *)0x216A80;
            M2C_FIELD(arg0, s8 *, 0x51) = (s8) ((u8) M2C_FIELD(arg0, s8 *, 0x51) + 1);
            M2C_FIELD(arg0, f32 *, 0x2C) = temp_fv0_2;
            M2C_FIELD(arg0, f32 *, 0x30) = temp_fv0_2;
            func_802A6508(arg0, 0x2D);
            return;
        }
        func_802A6448(arg0);
    }
}
