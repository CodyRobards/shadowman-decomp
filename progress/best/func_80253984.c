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

s32 func_80109318(M2C_UNK, void *, M2C_UNK);        /* extern */
M2C_UNK func_80109A78(s32);                         /* extern */
M2C_UNK func_8026E4CC(void *, M2C_UNK);             /* extern */
extern M2C_UNK D_80052770;

void func_80253984(void *arg0) {
    f32 temp_fv0;
    f32 temp_fv0_2;
    f32 temp_fv0_3;
    f32 temp_fv0f;
    s32 temp_v1;
    void *temp_s0;
    void *temp_s1;

    temp_s0 = M2C_FIELD(arg0, M2C_UNK **, 8);
    temp_s1 = M2C_FIELD(temp_s0, M2C_UNK **, 0x6C);
    temp_v1 = M2C_FIELD(temp_s1, s32 *, 0);
    if (temp_v1 != 1) {
        if (temp_v1 != 0) {
            if (temp_v1 != 2) {
                return;
            }
            temp_fv0 = M2C_FIELD(temp_s0, f32 *, 0x28) - (f32) (M2C_FIELD(&D_80052770, s32 *, 4) * 2);
            M2C_FIELD(temp_s0, f32 *, 0x28) = temp_fv0;
            temp_fv0f = M2C_FIELD(temp_s1, f32 *, 0x10);
            if (temp_fv0 < temp_fv0f) {
                M2C_FIELD(temp_s0, f32 *, 0x28) = temp_fv0f;
                M2C_FIELD(temp_s1, s32 *, 0) = 3;
                M2C_FIELD(temp_s0, s16 *, 0x7A) = 0;
                func_80109A78(M2C_FIELD(temp_s1, s32 *, 0x14));
                func_80109318(0x1D2, temp_s0 + 0x24, 0);
            }
        } else {
            M2C_FIELD(temp_s1, s32 *, 4) = (s32) M2C_FIELD(temp_s0, s32 *, 0x24);
            M2C_FIELD(temp_s1, f32 *, 8) = (f32) M2C_FIELD(temp_s0, f32 *, 0x28);
            M2C_FIELD(temp_s1, s32 *, 0xC) = (s32) M2C_FIELD(temp_s0, s32 *, 0x2C);
            M2C_FIELD(temp_s1, s32 *, 0) = 1;
            M2C_FIELD(temp_s1, f32 *, 0x10) = (f32) M2C_FIELD(temp_s0, f32 *, 0x28);
            if (M2C_FIELD(temp_s0, s16 *, 0x7A) == 0x7F) {
                temp_fv0_2 = M2C_FIELD(temp_s0, f32 *, 0x28) - *(f32 *)0x203398;
                M2C_FIELD(temp_s0, u16 *, 0x7E) = (u16) (M2C_FIELD(temp_s0, u16 *, 0x7E) & 0xFFFE);
                M2C_FIELD(temp_s1, f32 *, 0x10) = temp_fv0_2;
                M2C_FIELD(temp_s0, f32 *, 0x28) = temp_fv0_2;
                M2C_FIELD(temp_s1, s32 *, 0) = 3;
            }
        }
    } else if (M2C_FIELD(temp_s0, s16 *, 0x7A) == temp_v1) {
        temp_fv0_3 = M2C_FIELD(temp_s1, f32 *, 8) - *(f32 *)0x20339C;
        M2C_FIELD(temp_s1, f32 *, 0x10) = temp_fv0_3;
        if (M2C_FIELD(temp_s0, f32 *, 0x28) != temp_fv0_3) {
            M2C_FIELD(temp_s1, s32 *, 0) = 2;
            M2C_FIELD(temp_s1, s32 *, 0x14) = func_80109318(0x1C9, temp_s0 + 0x24, 1);
            M2C_FIELD(temp_s0, u16 *, 0x7E) = (u16) (M2C_FIELD(temp_s0, u16 *, 0x7E) & 0xFFFE);
            func_8026E4CC(temp_s0, 0x7F);
        }
    }
}
