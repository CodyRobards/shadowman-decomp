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

M2C_UNK func_80109318(M2C_UNK, void *, M2C_UNK, M2C_UNK); /* extern */
f32 func_802369D8(M2C_UNK *, f32 *);                /* extern */
M2C_UNK func_8023A0DC(f32, f32, s16, s16, f32, f32 *, void *); /* extern */
extern M2C_UNK D_80052770;
extern M2C_UNK D_8007558C;

void func_8024B4B0(void *arg0) {
    f32 sp18;
    f32 sp1C;
    f32 sp20;
    M2C_UNK var_a0;
    f32 temp_fv1;
    s16 temp_a0;
    s16 temp_a1;
    s32 *temp_s2;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v1;
    s32 temp_v1_2;
    void *temp_s0;
    void *temp_s1;
    void *temp_s3;
    void *temp_v0;
    void *var_a1;

    temp_s0 = M2C_FIELD(arg0, M2C_UNK **, 8);
    temp_s1 = M2C_FIELD(temp_s0, M2C_UNK **, 0x6C);
    temp_s2 = M2C_FIELD(temp_s0, s32 **, 0x68);
    temp_v0 = M2C_FIELD(temp_s0, M2C_UNK **, 0x64);
    temp_s3 = M2C_FIELD(temp_s2, M2C_UNK **, 0x10);
    temp_a0 = M2C_FIELD(temp_v0, s16 *, 0xC);
    temp_a1 = M2C_FIELD(temp_v0, s16 *, 0xE);
    func_8023A0DC((f32) temp_a0, (f32) temp_a1, temp_a0, temp_a1, (f32) M2C_FIELD(temp_v0, s16 *, 0x10), &sp18, temp_s0 + 0x34);
    sp18 += M2C_FIELD(temp_s0, f32 *, 0x58);
    sp1C += M2C_FIELD(temp_s0, f32 *, 0x5C);
    sp20 += M2C_FIELD(temp_s0, f32 *, 0x60);
    temp_v1 = M2C_FIELD(temp_s1, s32 *, 0);
    temp_fv1 = func_802369D8(&D_8007558C, &sp18);
    if (temp_v1 != 1) {
        if (temp_v1 != 0) {
            if (temp_v1 != 2) {
                if (temp_v1 != 3) {
                    return;
                }
                if (((f32) M2C_FIELD(M2C_FIELD(temp_s0, M2C_UNK **, 0x64), u16 *, 0x12) * *(f32 *)0x202E6C) < temp_fv1) {
                    temp_v0_2 = M2C_FIELD(temp_s1, s32 *, 4) - M2C_FIELD(&D_80052770, s32 *, 4);
                    M2C_FIELD(temp_s1, s32 *, 4) = temp_v0_2;
                    if (temp_v0_2 <= 0) {
                        M2C_FIELD(temp_s2, s32 *, 0) -= M2C_FIELD(&D_80052770, s32 *, 4);
                        M2C_FIELD(temp_s1, s32 *, 4) = (s32) M2C_FIELD(temp_s3, s32 *, 4);
                    }
                    if (M2C_FIELD(temp_s2, s32 *, 0) <= 0) {
                        M2C_FIELD(temp_s2, s32 *, 0) = 0;
                        M2C_FIELD(temp_s1, s32 *, 0) = 0;
                    }
                } else {
                    M2C_FIELD(temp_s1, s32 *, 0) = 1;
                    goto block_22;
                }
            } else {
                var_a0 = 0x137;
                if (((f32) M2C_FIELD(M2C_FIELD(temp_s0, M2C_UNK **, 0x64), u16 *, 0x12) * *(f32 *)0x202E68) < temp_fv1) {
                    var_a1 = temp_s0 + 0x24;
                    M2C_FIELD(temp_s1, s32 *, 0) = 3;
                    goto block_15;
                }
            }
        } else {
            var_a0 = 0x136;
            if (temp_fv1 < ((f32) M2C_FIELD(M2C_FIELD(temp_s0, M2C_UNK **, 0x64), u16 *, 0x12) * *(f32 *)0x202E60)) {
                var_a1 = temp_s0 + 0x24;
                M2C_FIELD(temp_s1, s32 *, 0) = 1;
block_15:
                M2C_FIELD(temp_s1, s32 *, 4) = 0;
                func_80109318(var_a0, var_a1, 0, 1);
            }
        }
    } else if (temp_fv1 < ((f32) M2C_FIELD(M2C_FIELD(temp_s0, M2C_UNK **, 0x64), u16 *, 0x12) * *(f32 *)0x202E64)) {
        temp_v0_3 = M2C_FIELD(temp_s1, s32 *, 4) - M2C_FIELD(&D_80052770, s32 *, 4);
        M2C_FIELD(temp_s1, s32 *, 4) = temp_v0_3;
        if (temp_v0_3 <= 0) {
            M2C_FIELD(temp_s2, s32 *, 0) += M2C_FIELD(&D_80052770, s32 *, 4);
            M2C_FIELD(temp_s1, s32 *, 4) = (s32) M2C_FIELD(temp_s3, s32 *, 4);
        }
        temp_v1_2 = M2C_FIELD(temp_s3, s32 *, 8) - 1;
        if (M2C_FIELD(temp_s2, s32 *, 0) >= temp_v1_2) {
            M2C_FIELD(temp_s2, s32 *, 0) = temp_v1_2;
            M2C_FIELD(temp_s1, s32 *, 0) = 2;
        }
    } else {
        M2C_FIELD(temp_s1, s32 *, 0) = 3;
block_22:
        M2C_FIELD(temp_s1, s32 *, 4) = 0;
    }
}
