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

f32 func_8022EBE8();                     /* extern */
f32 func_8022EC3C(f32);                             /* extern */
M2C_UNK func_80299D50(M2C_UNK, f32 *, M2C_UNK *, f32, f32, s32); /* extern */
M2C_UNK func_8029CFA0(f32 *, M2C_UNK *, f32, f32);  /* extern */
M2C_UNK func_802A64B0(void *, M2C_UNK);             /* extern */
M2C_UNK func_802A6588(void *, void *);              /* extern */
M2C_UNK func_802B6E54(void *);                      /* extern */
s32 func_802BA1A0(u8);                              /* extern */
M2C_UNK func_802BA1E4(void *, void *, void *);      /* extern */
extern M2C_UNK D_80036B1C;
extern M2C_UNK D_80036DE4;
extern M2C_UNK D_8006A510;
extern M2C_UNK D_8007BD50;

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x38, 0x3c, 0x40, 0x44, 0x50, 0x54, 0x60, 0x64, 0x68, 0x6c], gap at: 0x48. */
void func_802B0B20(void *arg0, s32 arg1, void *arg2) {
    f32 sp18;
    f32 sp1C;
    f32 sp20;
    f32 sp28;
    f32 sp2C;
    f32 sp30;
    f32 temp_fs0;
    f32 temp_fs0_10;
    f32 temp_fs0_2;
    f32 temp_fs0_3;
    f32 temp_fs0_4;
    f32 temp_fs0_5;
    f32 temp_fs0_6;
    f32 temp_fs0_7;
    f32 temp_fs0_8;
    f32 temp_fs0_9;
    f32 temp_fs0f;
    f32 temp_fs0f_2;
    f32 temp_fs0f_3;
    f32 temp_fs1;
    f32 temp_fs1_2;
    f32 temp_fs1f;
    f32 temp_fs1f_2;
    f32 temp_fs2;
    f32 temp_fs2_2;
    void *temp_a1;
    void *temp_s0;

    if (arg1 == 1) {
        temp_a1 = M2C_FIELD(arg2, M2C_UNK **, 8);
        temp_s0 = M2C_FIELD(temp_a1, M2C_UNK **, 0x6C);
        func_802BA1E4(temp_s0, temp_a1, arg0);
        sp28 = M2C_FIELD(&D_8007BD50, f32 *, 0);
        sp2C = M2C_FIELD(&D_8007BD50, f32 *, 4);
        sp30 = M2C_FIELD(&D_8007BD50, f32 *, 8);
        if (func_802BA1A0(M2C_FIELD(temp_s0, u8 *, 0x40)) != 2) {
            temp_fs0 = *(f32 *)0x2168BC;
            sp28 += func_8022EBE8(temp_fs0);
            sp2C += func_8022EBE8(temp_fs0);
            sp30 += func_8022EBE8(temp_fs0);
            temp_fs0_2 = *(f32 *)0x2168C8;
            temp_fs0f = func_8022EC3C(*(f32 *)0x2168C0) + *(f32 *)0x2168C4;
            func_8029CFA0(&sp28, &D_80036B1C, temp_fs0f, func_8022EC3C(temp_fs0_2) + temp_fs0_2);
        } else {
            temp_fs0_3 = *(f32 *)0x2168CC;
            sp28 += func_8022EBE8(temp_fs0_3);
            sp2C += func_8022EBE8(temp_fs0_3);
            sp30 += func_8022EBE8(temp_fs0_3);
            temp_fs0_4 = func_8022EC3C(*(f32 *)0x2168D0) + *(f32 *)0x2168D4;
            func_80299D50(0x2D, &sp28, &D_80036B1C, temp_fs0_4, func_8022EC3C(*(f32 *)0x2168D8) + *(f32 *)0x2168DC, 1);
        }
        func_802A64B0(arg0, 5);
        M2C_FIELD(arg0, s32 *, 0x30) = 0;
        return;
    }
    if (arg1 == 2) {
        temp_fs0_5 = *(f32 *)0x2168E0;
        func_802A6588(arg0, arg2);
        sp18 = M2C_FIELD(&D_8006A510, f32 *, 0x80) + func_8022EBE8(temp_fs0_5);
        sp1C = M2C_FIELD(&D_8006A510, f32 *, 0x84) + func_8022EBE8(temp_fs0_5);
        temp_fs2 = *(f32 *)0x2168E4;
        sp20 = M2C_FIELD(&D_8006A510, f32 *, 0x88) + func_8022EBE8(temp_fs0_5);
        temp_fs1 = *(f32 *)0x2168E8;
        temp_fs1f = *(f32 *)0x2168EC;
        temp_fs0_6 = func_8022EC3C(temp_fs2) + temp_fs1f;
        temp_fs0f_2 = *(f32 *)0x2168F0;
        func_80299D50(3, &sp18, &D_80036DE4, temp_fs0_6, func_8022EC3C(temp_fs1) + temp_fs0f_2, 1);
        temp_fs0_7 = func_8022EC3C(temp_fs2) + temp_fs1f;
        func_80299D50(0x34, &sp18, &D_80036DE4, temp_fs0_7, func_8022EC3C(temp_fs1) + temp_fs0f_2, 3);
        M2C_FIELD(arg0, s32 *, 0x30) = 0;
        return;
    }
    if (arg1 == 0) {
        temp_fs0_8 = *(f32 *)0x2168F4;
        sp18 = M2C_FIELD(&D_8006A510, f32 *, 0x80) + func_8022EBE8(temp_fs0_8, arg0);
        sp1C = M2C_FIELD(&D_8006A510, f32 *, 0x84) + func_8022EBE8(temp_fs0_8);
        temp_fs2_2 = *(f32 *)0x2168F8;
        sp20 = M2C_FIELD(&D_8006A510, f32 *, 0x88) + func_8022EBE8(temp_fs0_8);
        temp_fs1_2 = *(f32 *)0x2168FC;
        temp_fs1f_2 = *(f32 *)0x216900;
        temp_fs0_9 = func_8022EC3C(temp_fs2_2) + temp_fs1f_2;
        temp_fs0f_3 = *(f32 *)0x216904;
        func_80299D50(3, &sp18, &D_80036DE4, temp_fs0_9, func_8022EC3C(temp_fs1_2) + temp_fs0f_3, 1);
        temp_fs0_10 = func_8022EC3C(temp_fs2_2) + temp_fs1f_2;
        func_80299D50(0x34, &sp18, &D_80036DE4, temp_fs0_10, func_8022EC3C(temp_fs1_2) + temp_fs0f_3, 3);
        if (!(M2C_FIELD(arg0, u8 *, 0x50) & 4)) {
            func_802B6E54(arg0);
            M2C_FIELD(arg0, u8 *, 0x50) = (u8) (M2C_FIELD(arg0, u8 *, 0x50) | 4);
        }
        M2C_FIELD(arg0, s32 *, 0x30) = 0;
    }
}
