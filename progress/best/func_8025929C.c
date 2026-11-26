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

M2C_UNK func_80109318(M2C_UNK, void *, M2C_UNK);    /* extern */
M2C_UNK func_80109918(void *, M2C_UNK, M2C_UNK, f32); /* extern */
extern f32 D_80074BC0;

void func_8025929C(void *arg0) {
    f32 temp_a3;
    f32 temp_fs0;
    f32 temp_fv0;
    f32 temp_fv0_2;
    s32 temp_v1;
    void *temp_s0;
    void *temp_s1;

    temp_s1 = M2C_FIELD(arg0, M2C_UNK **, 8);
    temp_s0 = M2C_FIELD(temp_s1, M2C_UNK **, 0x6C);
    temp_v1 = M2C_FIELD(temp_s0, s32 *, 0);
    if (temp_v1 != 1) {
        if (temp_v1 >= 2) {
            if (temp_v1 != 2) {
                return;
            }
            temp_fv0 = M2C_FIELD(temp_s0, f32 *, 0x10) - (D_80074BC0 * *(f32 *)0x203898);
            M2C_FIELD(temp_s0, f32 *, 0x10) = temp_fv0;
            if (temp_fv0 < 0.0f) {
                func_80109318(0x1D2, temp_s1 + 0x24, 0);
                M2C_FIELD(temp_s0, f32 *, 0x10) = 0.0f;
                M2C_FIELD(temp_s0, s32 *, 0) = 1;
            }
            goto block_16;
        }
        if (temp_v1 != 0) {
            return;
        }
        temp_a3 = M2C_FIELD(temp_s1, f32 *, 0x24);
        M2C_FIELD(temp_s0, f32 *, 4) = temp_a3;
        M2C_FIELD(temp_s0, s32 *, 8) = (s32) M2C_FIELD(temp_s1, s32 *, 0x28);
        M2C_FIELD(temp_s0, s32 *, 0xC) = (s32) M2C_FIELD(temp_s1, s32 *, 0x2C);
        if (M2C_FIELD(temp_s1, s16 *, 0x7A) == 0) {
            M2C_FIELD(temp_s0, s32 *, 0) = 1;
        } else {
            M2C_FIELD(temp_s0, s32 *, 0) = 2;
            M2C_FIELD(temp_s0, f32 *, 4) = (f32) (M2C_FIELD(temp_s0, f32 *, 4) - *(f32 *)0x20388C);
        }
        M2C_FIELD(temp_s0, f32 *, 0x10) = 0.0f;
        M2C_FIELD(temp_s1, s16 *, 0x7A) = 0;
        func_80109918(temp_s1 + 0x24, 0x7F, -1, temp_a3);
        return;
    }
    temp_fv0_2 = M2C_FIELD(temp_s0, f32 *, 0x10) + (D_80074BC0 * *(f32 *)0x203890);
    temp_fs0 = *(f32 *)0x203894;
    M2C_FIELD(temp_s0, f32 *, 0x10) = temp_fv0_2;
    if (temp_fs0 < temp_fv0_2) {
        func_80109318(0x1D2, temp_s1 + 0x24, 0);
        M2C_FIELD(temp_s0, f32 *, 0x10) = temp_fs0;
        M2C_FIELD(temp_s0, s32 *, 0) = 2;
    }
block_16:
    M2C_FIELD(temp_s1, f32 *, 0x24) = (f32) (M2C_FIELD(temp_s0, f32 *, 4) + M2C_FIELD(temp_s0, f32 *, 0x10));
}
