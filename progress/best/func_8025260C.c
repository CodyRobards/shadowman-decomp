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

M2C_UNK func_80109318(M2C_UNK, M2C_UNK *, M2C_UNK, void *); /* extern */
s32 func_80109918(void *, M2C_UNK, M2C_UNK);        /* extern */
M2C_UNK func_80109A1C(s32, M2C_UNK, void *);        /* extern */
extern M2C_UNK D_8007558C;

void func_8025260C(void *arg0) {
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_v0;
    s32 temp_v1;
    s32 var_v1;
    void *temp_a3;
    void *temp_s0;

    temp_a3 = M2C_FIELD(arg0, M2C_UNK **, 8);
    temp_s0 = M2C_FIELD(temp_a3, M2C_UNK **, 0x6C);
    M2C_FIELD(temp_s0, f32 *, 0x10) = (f32) M2C_FIELD(temp_a3, f32 *, 0x24);
    M2C_FIELD(temp_s0, s32 *, 0x14) = (s32) M2C_FIELD(temp_a3, s32 *, 0x28);
    M2C_FIELD(temp_s0, s32 *, 0x18) = (s32) M2C_FIELD(temp_a3, s32 *, 0x2C);
    temp_v1 = M2C_FIELD(temp_s0, s32 *, 0);
    if (temp_v1 != 1) {
        if (temp_v1 >= 2) {
            if (temp_v1 != 2) {
                return;
            }
            if (M2C_FIELD(temp_s0, s32 *, 0x20) == 0) {
                temp_a0 = M2C_FIELD(temp_s0, s32 *, 0x1C) - 1;
                M2C_FIELD(temp_s0, s32 *, 0x1C) = temp_a0;
                M2C_FIELD(temp_a3, f32 *, 0x24) = (f32) (M2C_FIELD(temp_s0, f32 *, 4) + (f32) ((temp_a0 * 0x47B) / 400));
                if (M2C_FIELD(temp_s0, s32 *, 0x1C) != 0) {
                    return;
                }
                goto block_17;
            }
            temp_a0_2 = M2C_FIELD(temp_s0, s32 *, 0x1C) + 1;
            M2C_FIELD(temp_s0, s32 *, 0x1C) = temp_a0_2;
            M2C_FIELD(temp_a3, f32 *, 0x24) = (f32) (M2C_FIELD(temp_s0, f32 *, 4) + (f32) ((temp_a0_2 * 0x47B) / 400));
            if (M2C_FIELD(temp_s0, s32 *, 0x1C) == 0x190) {
block_17:
                temp_a0_3 = M2C_FIELD(temp_s0, s32 *, 0x24);
                M2C_FIELD(temp_s0, s32 *, 0) = 1;
                if (temp_a0_3 != 0) {
                    func_80109A1C(temp_a0_3, 1, temp_a3);
                    M2C_FIELD(temp_s0, s32 *, 0x24) = 0;
                }
            }
        } else {
            if (temp_v1 != 0) {
                return;
            }
            M2C_FIELD(temp_s0, f32 *, 4) = (f32) M2C_FIELD(temp_a3, f32 *, 0x24);
            M2C_FIELD(temp_s0, s32 *, 8) = (s32) M2C_FIELD(temp_a3, s32 *, 0x28);
            M2C_FIELD(temp_s0, s32 *, 0xC) = (s32) M2C_FIELD(temp_a3, s32 *, 0x2C);
            M2C_FIELD(temp_s0, s32 *, 0x20) = 0;
            M2C_FIELD(temp_s0, s32 *, 0) = 1;
        }
    } else {
        var_v1 = 0;
        if (M2C_FIELD(temp_a3, s16 *, 0x7A) == 1) {
            temp_v0 = M2C_FIELD(temp_s0, s32 *, 0x20) ^ 1;
            M2C_FIELD(temp_s0, s32 *, 0x20) = temp_v0;
            if (temp_v0 == 0) {
                var_v1 = 0x190;
            }
            M2C_FIELD(temp_s0, s32 *, 0x1C) = var_v1;
            M2C_FIELD(temp_s0, s32 *, 0) = 2;
            M2C_FIELD(temp_a3, s16 *, 0x7A) = 0;
            func_80109318(-1, &D_8007558C, 0, temp_a3);
            M2C_FIELD(temp_s0, s32 *, 0x24) = func_80109918(temp_a3 + 0x24, 0x7F, 0x1BD);
        }
    }
}
