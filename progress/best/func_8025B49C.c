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
M2C_UNK func_8023A0DC(M2C_UNK, M2C_UNK, f32, f32 *, void *); /* extern */
M2C_UNK func_80254840(void *, M2C_UNK);             /* extern */
M2C_UNK func_8026E4CC(void *, M2C_UNK);             /* extern */
extern M2C_UNK D_80052770;

void func_8025B49C(void *arg0) {
    s32 sp1C;
    s32 sp20;
    f32 sp18;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 var_a2;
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
                return;
            }
            var_a2 = M2C_FIELD(&D_80052770, s32 *, 4) * 2;
            temp_v1_2 = M2C_FIELD(temp_s1, s32 *, 4) - var_a2;
            M2C_FIELD(temp_s1, s32 *, 4) = temp_v1_2;
            if (temp_v1_2 < 0) {
                var_a2 += temp_v1_2;
                M2C_FIELD(temp_s0, s16 *, 0x7A) = 1;
                M2C_FIELD(temp_s1, s32 *, 0) = 3;
            }
            func_8023A0DC(0, 0, (f32) var_a2, &sp18, temp_s0 + 0x34);
            M2C_FIELD(temp_s0, f32 *, 0x24) = (f32) (M2C_FIELD(temp_s0, f32 *, 0x24) + sp18);
            M2C_FIELD(temp_s0, f32 *, 0x28) = (f32) (M2C_FIELD(temp_s0, f32 *, 0x28) + sp1C);
            M2C_FIELD(temp_s0, f32 *, 0x2C) = (f32) (M2C_FIELD(temp_s0, f32 *, 0x2C) + sp20);
        } else {
            M2C_FIELD(temp_s1, s32 *, 0) = 1;
            if (M2C_FIELD(temp_s0, s16 *, 0x7A) == 0x7F) {
                M2C_FIELD(temp_s0, s16 *, 0x7A) = 1;
                func_8023A0DC(0, 0, (f32) M2C_FIELD(temp_s0, s16 *, 0x7C), &sp18, temp_s0 + 0x34);
                M2C_FIELD(temp_s0, f32 *, 0x24) = (f32) (M2C_FIELD(temp_s0, f32 *, 0x24) + sp18);
                M2C_FIELD(temp_s0, f32 *, 0x28) = (f32) (M2C_FIELD(temp_s0, f32 *, 0x28) + sp1C);
                M2C_FIELD(temp_s0, f32 *, 0x2C) = (f32) (M2C_FIELD(temp_s0, f32 *, 0x2C) + sp20);
                M2C_FIELD(temp_s1, s32 *, 0) = 3;
            }
        }
    } else if (M2C_FIELD(temp_s0, s16 *, 0x7A) == 1) {
        M2C_FIELD(temp_s1, s32 *, 0) = 2;
        M2C_FIELD(temp_s1, s32 *, 4) = (s32) M2C_FIELD(temp_s0, s16 *, 0x7C);
        func_80109318(0x170, temp_s0 + 0x24, 0);
        func_8026E4CC(temp_s0, 0x7F);
    }
}
