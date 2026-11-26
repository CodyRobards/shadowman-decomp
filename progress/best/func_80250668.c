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
M2C_UNK func_80254840(void *, M2C_UNK);             /* extern */
M2C_UNK func_8026E4CC(void *, M2C_UNK);             /* extern */
extern f32 D_80074BC0;

void func_80250668(void *arg0) {
    f32 temp_fv0;
    f32 temp_fv0f;
    f32 temp_fv1;
    s32 temp_v1;
    void *temp_s0;
    void *temp_s1;

    temp_s0 = M2C_FIELD(arg0, M2C_UNK **, 8);
    temp_s1 = M2C_FIELD(temp_s0, M2C_UNK **, 0x6C);
    if (M2C_FIELD(temp_s1, s32 *, 0) != 1) {
        func_80254840(temp_s0, 0x471C4000);
    }
    temp_v1 = M2C_FIELD(temp_s1, s32 *, 0);
    if (temp_v1 != 1) {
        if (temp_v1 != 0) {
            if (temp_v1 != 2) {
                if (temp_v1 != 3) {
                    return;
                }
                M2C_FIELD(temp_s0, s32 *, 0x24) = (s32) M2C_FIELD(temp_s1, s32 *, 4);
                M2C_FIELD(temp_s0, f32 *, 0x28) = (f32) M2C_FIELD(temp_s1, f32 *, 8);
                M2C_FIELD(temp_s0, s32 *, 0x2C) = (s32) M2C_FIELD(temp_s1, s32 *, 0xC);
            } else {
                temp_fv0f = M2C_FIELD(temp_s0, f32 *, 0x28) + ((f32) M2C_FIELD(temp_s1, s32 *, 0x1C) * D_80074BC0);
                M2C_FIELD(temp_s0, f32 *, 0x28) = temp_fv0f;
                temp_fv0 = M2C_FIELD(temp_s1, f32 *, 8);
                if (temp_fv0 <= temp_fv0f) {
                    M2C_FIELD(temp_s0, f32 *, 0x28) = temp_fv0;
                    M2C_FIELD(temp_s1, s32 *, 0) = 3;
                    func_80109318(0x1CE, temp_s0 + 0x24, 0);
                }
            }
        } else {
            M2C_FIELD(temp_s1, s32 *, 4) = (s32) M2C_FIELD(temp_s0, s32 *, 0x24);
            M2C_FIELD(temp_s1, f32 *, 8) = (f32) M2C_FIELD(temp_s0, f32 *, 0x28);
            M2C_FIELD(temp_s1, s32 *, 0xC) = (s32) M2C_FIELD(temp_s0, s32 *, 0x2C);
            M2C_FIELD(temp_s1, s32 *, 0x10) = (s32) M2C_FIELD(temp_s0, s32 *, 0x24);
            M2C_FIELD(temp_s1, f32 *, 0x14) = (f32) M2C_FIELD(temp_s0, f32 *, 0x28);
            M2C_FIELD(temp_s1, s32 *, 0x18) = (s32) M2C_FIELD(temp_s0, s32 *, 0x2C);
            temp_fv1 = M2C_FIELD(temp_s1, f32 *, 8) + (f32) (((u16) M2C_FIELD(M2C_FIELD(temp_s0, M2C_UNK **, 0x64), u16 *, 0x12) >> 1) * 3);
            M2C_FIELD(temp_s1, s32 *, 0) = 1;
            M2C_FIELD(temp_s1, f32 *, 8) = temp_fv1;
            M2C_FIELD(temp_s1, s32 *, 0x1C) = (s32) ((temp_fv1 - M2C_FIELD(temp_s1, f32 *, 0x14)) * *(f32 *)0x2031E4);
            if (M2C_FIELD(temp_s0, s16 *, 0x7A) == 0x7F) {
                M2C_FIELD(temp_s1, s32 *, 0) = 3;
            }
        }
    } else {
        M2C_FIELD(temp_s0, s32 *, 0x24) = (s32) M2C_FIELD(temp_s1, s32 *, 0x10);
        M2C_FIELD(temp_s0, f32 *, 0x28) = (f32) M2C_FIELD(temp_s1, f32 *, 0x14);
        M2C_FIELD(temp_s0, s32 *, 0x2C) = (s32) M2C_FIELD(temp_s1, s32 *, 0x18);
        if (M2C_FIELD(temp_s0, s16 *, 0x7A) == temp_v1) {
            func_8026E4CC(temp_s0, 0x7F);
            M2C_FIELD(temp_s1, s32 *, 0) = 2;
            func_80109318(-1, temp_s0 + 0x24, 0);
        }
    }
}
