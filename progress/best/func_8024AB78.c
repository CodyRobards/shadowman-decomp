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

M2C_UNK func_80109318(); /* extern */
s32 func_80109918(void *, M2C_UNK, M2C_UNK);        /* extern */
M2C_UNK func_8026E26C(M2C_UNK);                     /* extern */
s32 func_8026E2F4(M2C_UNK);                         /* extern */
extern s32 D_80074BB0;

void func_8024AB78(void *arg0) {
    M2C_UNK var_a2;
    s32 temp_a3;
    s32 temp_v1;
    u16 temp_a0;
    void *temp_s0;
    void *temp_s1;
    void *temp_s2;
    void *temp_s3;
    void *var_a0;

    temp_s1 = M2C_FIELD(arg0, M2C_UNK **, 8);
    temp_s2 = M2C_FIELD(temp_s1, M2C_UNK **, 0x6C);
    temp_v1 = M2C_FIELD(temp_s2, s32 *, 0);
    if ((temp_v1 == 0) || (temp_v1 == 2)) {
        temp_s3 = M2C_FIELD(arg0, M2C_UNK **, 0xC);
        if (temp_v1 == 0) {
            M2C_FIELD(temp_s2, s32 *, 0x18) = 0;
            M2C_FIELD(temp_s2, s32 *, 4) = (s32) M2C_FIELD(temp_s1, f32 *, 0x28);
            M2C_FIELD(temp_s2, s32 *, 8) = (s32) M2C_FIELD(temp_s1, f32 *, 0x2C);
            temp_a3 = M2C_FIELD(temp_s1, s32 *, 0x24);
            M2C_FIELD(temp_s2, s32 *, 0xC) = temp_a3;
            M2C_FIELD(temp_s2, f32 *, 0x10) = (f32) M2C_FIELD(temp_s1, f32 *, 0x28);
            M2C_FIELD(temp_s2, f32 *, 0x14) = (f32) M2C_FIELD(temp_s1, f32 *, 0x2C);
            if (M2C_FIELD(arg0, s16 *, 0x14) == 0x21F) {
                func_80109318(0x181, temp_s1 + 0x24, 0, temp_a3);
                if (func_8026E2F4(0x2A) == 0) {
                    func_8026E26C(0x2A);
                }
            }
            temp_a0 = (u16) M2C_FIELD(arg0, s16 *, 0x14);
            temp_s0 = temp_s1 + 0x24;
            if ((u32) (temp_a0 - 0x12D) < 2U) {
                func_80109318(0x19A, temp_s0, 0);
                var_a0 = temp_s0;
                var_a2 = 0x19B;
                goto block_10;
            }
            if ((s16) temp_a0 == 0x164) {
                var_a0 = temp_s1 + 0x24;
                var_a2 = 0xF4;
block_10:
                M2C_FIELD(temp_s2, s32 *, 0x1C) = func_80109918(var_a0, 0x7F, var_a2);
            } else if (D_80074BB0 == 0xE) {
                func_80109318(-1, temp_s1 + 0x24, 0);
            }
        }
        if (M2C_FIELD(temp_s3, u8 *, 0x28) == 1) {
            func_80109318(-1, temp_s1 + 0x24, 0);
        }
        M2C_FIELD(temp_s2, s32 *, 0) = 1;
    }
}
