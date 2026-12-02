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
s32 func_8026E698(void *);                 /* extern */
M2C_UNK func_8026E9C4(void *, s32);                 /* extern */
extern s32 D_8002D4B4;
extern M2C_UNK D_80052770;

void func_80252424(void *arg0, M2C_UNK arg3) {
  u32 guard_value;
    M2C_UNK var_a0;
    M2C_UNK var_a3;
    s16 temp_v1_3;
    s32 *temp_s2;
    s32 temp_v0;
    s32 temp_v1;
    s32 temp_v1_2;
    void *temp_s0;
    void *temp_s1;
    void *var_a1;

    var_a3 = arg3;
    do { temp_s0 = M2C_FIELD(arg0, void **, 8); } while (0);
    temp_s1 = M2C_FIELD(temp_s0, void **, 0x6C);
    temp_v1 = M2C_FIELD(temp_s1, s32 *, 0);
    temp_s2 = M2C_FIELD(temp_s0, s32 **, 0x68);
    if (temp_v1 != 1) {
        var_a3 = 2;
        switch (temp_v1) {                          /* irregular */
        case 0:
            temp_v0 = func_8026E698(temp_s0 + 0x24);
            if (temp_v0 != -1) {
                M2C_FIELD(temp_s1, s32 *, 0) = temp_v0;
                if (temp_v0 == 1) {
                    *temp_s2 = 2;
                } else {
                    *temp_s2 = 0;
                }
            } else {
                if (M2C_FIELD(temp_s0, s16 *, 0x7A) != 0) {
                    M2C_FIELD(temp_s1, s32 *, 0) = 2;
                    *temp_s2 = 0;
                } else {
                    M2C_FIELD(temp_s1, s32 *, 0) = 1;
                    *temp_s2 = 2;
                }
                func_8026E9C4(temp_s0, M2C_FIELD(temp_s1, s32 *, 0));
            }
            M2C_FIELD(temp_s0, s16 *, 0x7A) = 0;
            return;
        case 3:
            temp_v1_2 = M2C_FIELD(temp_s1, s32 *, 4) - M2C_FIELD(&D_80052770, s32 *, 4);
            M2C_FIELD(temp_s1, s32 *, 4) = temp_v1_2;
            guard_value = (temp_v1_2 < 0);
            var_a0 = -1;
            if (guard_value) {
                goto block_25;
            }
            break;
        case 2:
            if (M2C_FIELD(temp_s0, s16 *, 0x7A) == 1) {
                var_a0 = -1;
block_25:
                var_a1 = temp_s0 + 0x24;
                M2C_FIELD(temp_s1, s32 *, 0) = 1;
                M2C_FIELD(temp_s0, s16 *, 0x7A) = 0;
                *temp_s2 = 2;
                goto block_26;
            }
            break;
        }
    } else {
        temp_v1_3 = M2C_FIELD(temp_s0, s16 *, 0x7A);
        if (temp_v1_3 == 1) {
            var_a0 = 0x1BC;
            var_a1 = temp_s0 + 0x24;
            M2C_FIELD(temp_s1, s32 *, 0) = 2;
            M2C_FIELD(temp_s0, s16 *, 0x7A) = 0;
            *temp_s2 = 0;
            goto block_26;
        }
        if (temp_v1_3 == 3) {
            var_a1 = temp_s0 + 0x24;
            if ((u32) (D_8002D4B4 - 1) < 2U) {
                var_a0 = 0x1BC;
                M2C_FIELD(temp_s1, s32 *, 0) = (s32) temp_v1_3;
                M2C_FIELD(temp_s1, s32 *, 4) = 0x28;
                *temp_s2 = 0;
                M2C_FIELD(temp_s0, s16 *, 0x7A) = 0;
block_26:
                func_80109318(var_a0, var_a1, 0, var_a3);
                func_8026E9C4(temp_s0, M2C_FIELD(temp_s1, s32 *, 0));
            }
        }
    }
}
