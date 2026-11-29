/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_BITS_F32(expr) (m2c_bits = (u32)(expr), *(f32 *)&m2c_bits)
extern u32 m2c_bits;
#define M2C_PTR_FROM_F32(type, expr) ((type)(m2c_fbits = (expr), *(u32 *)&m2c_fbits))
extern f32 m2c_fbits;
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

M2C_UNK func_8023DF7C(M2C_UNK *, M2C_UNK *, M2C_UNK, M2C_UNK, s32, s32); /* extern */
M2C_UNK func_80265348();                            /* extern */
M2C_UNK func_802BAAF8(f32 *, f32 *, f32);           /* extern */
M2C_UNK func_802C3934(f32);                         /* extern */
M2C_UNK func_802CC680();                            /* extern */
extern s32 D_8002D420;
extern s32 D_8002D424;
extern M2C_UNK D_8002DBD0;
extern s32 D_8002DBD8;
extern s32 D_80030E40;
extern f32 D_8003ACE8;
extern f32 D_80044E90;
extern s16 D_80044EC6;
extern s32 D_8002D424;
extern f32 D_80044E90;
extern s32 D_800458B0;
extern f32 D_8005E6E8;
extern void *D_80061A10;
extern M2C_UNK D_8006A510;
extern M2C_UNK D_80075518;
extern M2C_UNK D_80075568;
extern M2C_UNK D_80075598;

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x38, 0x3c, 0x40, 0x44, 0x48, 0x58, 0x5c], gap at: 0x4c. */
void func_802CCD90(void) {
    M2C_UNK *hoist_D_8006A510;
    f32 sp18[3];
    f32 sp28[3];
    M2C_UNK *temp_s1;
    f32 *var_v0;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f20;
    f32 temp_f21;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f4;
    f32 temp_f5;
    f32 temp_f7;
    f32 temp_f9;
    f32 var_f0;
    s32 temp_s0;
    void *temp_v0;

    M2C_FIELD(&D_80075568, s32 *, 0x18) = 0;
    if (D_80044EC6 == 0) {
        func_80265348();
    }
    func_802CC680();
    if (!(D_8002D420 & 1)) {
        func_8023DF7C(&D_80075568, &D_80075518, 0x23, 0xA, 0x8C, 2);
    }
    if (M2C_FIELD(&D_8002DBD0, s32 *, 8) != 0) {
        if (M2C_FIELD(&D_8002DBD0, s32 *, 0x18) != 0) {
            func_802C3934(*(f32 *)0x218774);
            var_f0 = *(f32 *)0x218778;
            var_v0 = (f32 *)0x80040000;
        } else {
            goto block_8;
        }
    } else if (M2C_FIELD(&D_8002DBD0, s32 *, 0x18) != 0) {
block_8:
        temp_s0 = D_8002D420;
        if (D_8002DBD8 != 0) {
            if (!(temp_s0 & 4)) {
                if (!(temp_s0 & 8)) {
                    D_8002D420 = temp_s0 | 4;
                }
                func_802C3934(*(f32 *)0x21877C);
                var_f0 = *(f32 *)0x218780;
                var_v0 = (f32 *)0x80040000;
                D_8002D420 = temp_s0;
            } else {
                func_802C3934(*(f32 *)0x218784);
                var_f0 = *(f32 *)0x218788;
                var_v0 = (f32 *)0x80040000;
            }
        } else if (!(temp_s0 & 8)) {
            if (!(temp_s0 & 4)) {
                D_8002D420 = temp_s0 | 8;
            }
            func_802C3934(*(f32 *)0x21878C);
            var_f0 = *(f32 *)0x218790;
            var_v0 = (f32 *)0x80040000;
            D_8002D420 = temp_s0;
        } else {
            func_802C3934(*(f32 *)0x218794);
            var_f0 = *(f32 *)0x218798;
            var_v0 = (f32 *)0x80040000;
        }
    } else {
        func_802C3934(*(f32 *)0x21879C);
        var_f0 = *(f32 *)0x2187A0;
        var_v0 = &D_8003ACE8;
    }
    *var_v0 = var_f0;
    temp_v0 = &D_80075598 + 4;
    sp18[0] = 0.0f;
    sp18[1] = 0.0f;
    sp18[2] = *(f32 *)0x2187A4;
    temp_f1 = M2C_FIELD(sp18, f32 *, 4);
    temp_f5 = M2C_FIELD(sp18, f32 *, 8);
    temp_s1 = temp_v0 - 0x34;
    temp_f21 = *(f32 *)0x2187A8;
    temp_f20 = sp18[0];
    temp_f7 = M2C_FIELD(temp_s1, f32 *, 0x2C);
    temp_f9 = (temp_f1 * M2C_FIELD(temp_v0, f32 *, 4)) + (temp_f5 * M2C_FIELD(temp_v0, f32 *, 8));
    temp_f4 = M2C_FIELD(temp_s1, f32 *, 0x24);
    temp_f2 = D_8005E6E8 + *(f32 *)0x2187AC;
    sp18[2] = temp_f7;
    temp_f1_2 = (temp_f1 * M2C_FIELD(temp_v0, f32 *, 0x1C)) + (temp_f5 * M2C_FIELD(temp_v0, f32 *, 0x20));
    sp18[0] = temp_f4;
    sp28[0] = temp_f9;
    sp28[1] = (temp_f1 * M2C_FIELD(temp_v0, f32 *, 0x10)) + (temp_f5 * M2C_FIELD(temp_v0, f32 *, 0x14));
    sp28[2] = temp_f1_2;
    sp18[1] = temp_f2;
    sp28[1] = temp_f2;
    sp28[0] = temp_f9 + temp_f4;
    sp28[2] = temp_f1_2 + temp_f7;
    func_802BAAF8(sp18, sp28, temp_f21);
    hoist_D_8006A510 = &D_8006A510;
    if ((M2C_FIELD(hoist_D_8006A510, s32 *, 0x78) != 0) && (D_80061A10 = M2C_FIELD(hoist_D_8006A510, M2C_UNK **, 0x8C), (fabsf(M2C_FIELD((M2C_FIELD(M2C_FIELD(hoist_D_8006A510, M2C_UNK **, 0x8C), s32 *, 0x1C) + (M2C_FIELD(M2C_FIELD(hoist_D_8006A510, M2C_UNK **, 0x90), u16 *, 8) * 0x10)), f32 *, 4)) < *(f32 *)0x2187B0))) {
        temp_f2_2 = *(f32 *)0x2187B4;
        sp28[1] += temp_f2_2;
        sp18[1] += temp_f2_2;
        func_802BAAF8(sp18, sp28, temp_f21);
        if (M2C_FIELD(hoist_D_8006A510, s32 *, 0x78) == 0) {
            D_80030E40 = 0;
            M2C_FIELD(temp_s1, f32 *, 0xC) = temp_f20;
            M2C_FIELD(temp_s1, f32 *, 0x10) = temp_f20;
            M2C_FIELD(temp_s1, f32 *, 0x14) = temp_f20;
            M2C_FIELD(M2C_FIELD(&D_80075518, M2C_UNK **, 0x30), f32 *, 0x410) = temp_f20;
            M2C_FIELD(M2C_FIELD(&D_80075518, M2C_UNK **, 0x30), f32 *, 0x3D8) = *(f32 *)(f32 *)0x2187B8;
            func_8023DF7C(temp_s1, &D_80075518, 0x11, 0xA, 0, 2);
            D_800458B0 = 0;
            D_80044E90 = 0;
            M2C_FIELD(temp_s1, f32 *, 0x10) = (f32) (M2C_FIELD(temp_s1, f32 *, 0x10) * *(f32 *)0x2187BC);
        }
    }
    if (D_8002D424 & 0x80) {
        func_8023DF7C(&D_80075568, &D_80075518, 0x28, 0xA, 0, 2);
    }
}
