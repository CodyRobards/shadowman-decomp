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
extern f32 D_80074BC0;

void func_802541E4(void *arg0) {
    f32 temp_fv0;
    f32 temp_fv0_2;
    f32 temp_fv0f;
    f32 temp_fv0f_2;
    f32 temp_fv0f_3;
    f32 temp_fv0f_4;
    s16 temp_v1;
    s32 temp_a0;
    s32 temp_a0_2;
    void *temp_s0;
    void *temp_s1;

    temp_s1 = M2C_FIELD(arg0, M2C_UNK **, 8);
    temp_v1 = M2C_FIELD(temp_s1, s16 *, 0x7A);
    temp_s0 = M2C_FIELD(temp_s1, M2C_UNK **, 0x6C);
    if (temp_v1 != 1) {
        if (temp_v1 >= 2) {
            if (temp_v1 != 2) {
                return;
            }
            temp_fv0f = M2C_FIELD(temp_s1, f32 *, 0x28);
            if (M2C_FIELD(temp_s0, f32 *, 0x10) < temp_fv0f) {
                temp_fv0 = temp_fv0f - D_80074BC0;
                M2C_FIELD(temp_s1, f32 *, 0x28) = temp_fv0;
                temp_fv0f_2 = M2C_FIELD(temp_s0, f32 *, 0x10);
                if (temp_fv0 < temp_fv0f_2) {
                    M2C_FIELD(temp_s1, f32 *, 0x28) = temp_fv0f_2;
                    temp_a0 = M2C_FIELD(temp_s0, s32 *, 0x18);
                    if (temp_a0 != -1) {
                        func_80109A78(temp_a0);
                        M2C_FIELD(temp_s0, s32 *, 0x18) = -1;
                    }
                } else if (M2C_FIELD(temp_s0, s32 *, 0x18) == -1) {
                    M2C_FIELD(temp_s0, s32 *, 0x18) = func_80109318(0x1C9, temp_s1 + 0x24, 1);
                }
            }
            M2C_FIELD(temp_s1, s16 *, 0x7A) = 1;
        } else {
            if (temp_v1 != 0) {
                return;
            }
            M2C_FIELD(temp_s0, s32 *, 0) = (s32) M2C_FIELD(temp_s1, s32 *, 0x24);
            M2C_FIELD(temp_s0, f32 *, 4) = (f32) M2C_FIELD(temp_s1, f32 *, 0x28);
            M2C_FIELD(temp_s0, s32 *, 8) = (s32) M2C_FIELD(temp_s1, s32 *, 0x2C);
            M2C_FIELD(temp_s0, s32 *, 0xC) = (s32) M2C_FIELD(temp_s1, s32 *, 0x24);
            M2C_FIELD(temp_s0, f32 *, 0x10) = (f32) M2C_FIELD(temp_s1, f32 *, 0x28);
            M2C_FIELD(temp_s0, s32 *, 0x14) = (s32) M2C_FIELD(temp_s1, s32 *, 0x2C);
            M2C_FIELD(temp_s0, s32 *, 0x18) = -1;
            M2C_FIELD(temp_s0, f32 *, 0x10) = (f32) (M2C_FIELD(temp_s0, f32 *, 0x10) - *(f32 *)0x203404);
            M2C_FIELD(temp_s1, s16 *, 0x7A) = 1;
        }
    } else {
        temp_fv0f_3 = M2C_FIELD(temp_s1, f32 *, 0x28);
        if (temp_fv0f_3 < M2C_FIELD(temp_s0, f32 *, 4)) {
            temp_fv0_2 = temp_fv0f_3 + D_80074BC0;
            M2C_FIELD(temp_s1, f32 *, 0x28) = temp_fv0_2;
            temp_fv0f_4 = M2C_FIELD(temp_s0, f32 *, 4);
            if (temp_fv0f_4 < temp_fv0_2) {
                M2C_FIELD(temp_s1, f32 *, 0x28) = temp_fv0f_4;
                temp_a0_2 = M2C_FIELD(temp_s0, s32 *, 0x18);
                if (temp_a0_2 != -1) {
                    func_80109A78(temp_a0_2);
                    M2C_FIELD(temp_s0, s32 *, 0x18) = -1;
                }
            } else if (M2C_FIELD(temp_s0, s32 *, 0x18) == -1) {
                M2C_FIELD(temp_s0, s32 *, 0x18) = func_80109318(0x1C9, temp_s1 + 0x24, 1);
            }
        }
    }
}
