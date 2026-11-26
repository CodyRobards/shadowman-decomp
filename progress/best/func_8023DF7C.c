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

M2C_UNK func_8022F9D8(s32);                         /* extern */
M2C_UNK func_8023A0DC(f32, f32, f32, f32 *, s32);   /* extern */

void func_8023DF7C(void *arg0, void *arg1, s16 arg2, s32 arg3, s32 arg4, s32 arg5) {
    s32 sp1C;
    s32 sp20;
    f32 sp18;
    f32 sp28;
    f32 sp2C;
    f32 sp30;
    M2C_UNK (*temp_v0_2)(u16, s32);
    f32 temp_fa0;
    f32 temp_fa1;
    f32 temp_fv1;
    f32 temp_fv1_2;
    f32 temp_fv1f;
    s16 temp_v1_2;
    s16 temp_v1_3;
    s16 temp_v1_4;
    s32 temp_a1;
    s32 temp_a1_2;
    s32 temp_s3;
    s32 var_v0;
    s32 var_v0_2;
    u16 temp_a0;
    void *temp_a0_2;
    void *temp_a0_3;
    void *temp_v0;
    void *temp_v0_3;
    void *temp_v0_4;
    void *temp_v1;
    void *temp_v1_5;
    void *temp_v1_6;
    void *temp_v1_7;

    temp_v1 = arg1 + (arg5 * 2);
    temp_a0 = (u16) M2C_FIELD(temp_v1, s16 *, 0);
    if ((arg2 != M2C_FIELD(temp_v1, s16 *, 0)) || (M2C_FIELD(temp_v1, s16 *, 0x2A) != 0)) {
        temp_s3 = M2C_FIELD(arg1, s32 *, 0x30);
        M2C_FIELD(temp_v1, u16 *, 0x1E) = temp_a0;
        M2C_FIELD(temp_v1, s16 *, 0) = arg2;
        M2C_FIELD(temp_v1, u16 *, 0x24) = (u16) M2C_FIELD(temp_v1, u16 *, 0x12);
        if (arg3 >= 0) {
            M2C_FIELD(temp_v1, u16 *, 0x12) = (u16) arg3;
        }
        M2C_FIELD(temp_v1, s16 *, 6) = (s16) arg4;
        M2C_FIELD(temp_v1, s16 *, 0xC) = (s16) arg4;
        temp_v1_2 = (s16) M2C_FIELD(temp_v1, u16 *, 0x1E);
        if (temp_v1_2 != -1) {
            temp_v0 = M2C_FIELD(((temp_v1_2 * 0x38) + temp_s3), M2C_UNK **, 8);
            if (temp_v0 != NULL) {
                temp_v0_2 = M2C_FIELD(temp_v0, M2C_UNK (**)(u16, s32), 4);
                if (temp_v0_2 != NULL) {
                    temp_v0_2(temp_a0, arg4);
                }
            }
        }
        if (arg2 > 0) {
            temp_v0_3 = (arg2 * 0x38) + temp_s3;
            temp_fa0 = M2C_FIELD(temp_v0_3, f32 *, 0x18);
            temp_fa1 = M2C_FIELD(temp_v0_3, f32 *, 0x1C);
            temp_fv1 = M2C_FIELD(temp_v0_3, f32 *, 0x20);
            var_v0 = arg5 * 2;
            if ((temp_fa0 + temp_fa1 + temp_fv1) != 0.0f) {
                func_8023A0DC(temp_fa0, temp_fa1, temp_fv1, &sp18, arg0 + 0x34);
                M2C_FIELD(arg0, f32 *, 0xC) = (f32) (M2C_FIELD(arg0, f32 *, 0xC) + sp18);
                M2C_FIELD(arg0, f32 *, 0x10) = (f32) (M2C_FIELD(arg0, f32 *, 0x10) + sp1C);
                M2C_FIELD(arg0, f32 *, 0x14) = (f32) (M2C_FIELD(arg0, f32 *, 0x14) + sp20);
                goto block_11;
            }
        } else {
block_11:
            var_v0 = arg5 * 2;
        }
        temp_a0_2 = arg1 + var_v0;
        temp_v1_3 = M2C_FIELD(temp_a0_2, s16 *, 0);
        M2C_FIELD(temp_a0_2, s16 *, 0x2A) = 0;
        if (temp_v1_3 != -1) {
            M2C_FIELD(temp_a0_2, u16 *, 0x18) = (u16) M2C_FIELD(((temp_v1_3 * 0x38) + M2C_FIELD(arg1, s32 *, 0x30)), u16 *, 0x30);
            func_8022F9D8(M2C_FIELD(arg1, s32 *, 0x34) + (M2C_FIELD(((M2C_FIELD(temp_a0_2, s16 *, 0) * 0x38) + M2C_FIELD(arg1, s32 *, 0x30)), s16 *, 0x2C) * 0xC));
            var_v0_2 = arg5 * 2;
            if (arg5 == 2) {
                temp_v1_4 = M2C_FIELD(arg1, s16 *, 0x22);
                if (temp_v1_4 != -1) {
                    func_8022F9D8(M2C_FIELD(arg1, s32 *, 0x34) + (M2C_FIELD(((temp_v1_4 * 0x38) + M2C_FIELD(arg1, s32 *, 0x30)), s16 *, 0x2C) * 0xC));
                    temp_a1 = M2C_FIELD(arg1, s32 *, 0x30);
                    temp_a1_2 = M2C_FIELD(arg1, s32 *, 0x34);
                    temp_a0_3 = M2C_FIELD(((M2C_FIELD(((M2C_FIELD(arg1, s16 *, 4) * 0x38) + temp_a1), s16 *, 0x2C) * 0xC) + temp_a1_2), M2C_UNK **, 8);
                    temp_v0_4 = M2C_FIELD(((M2C_FIELD(((M2C_FIELD(arg1, s16 *, 0x22) * 0x38) + temp_a1), s16 *, 0x2C) * 0xC) + temp_a1_2), M2C_UNK **, 8);
                    if ((temp_a0_3 != NULL) && (temp_v0_4 != NULL)) {
                        temp_fv1f = *(f32 *)0x202624;
                        temp_fv1_2 = (M2C_FIELD(temp_v0_4, f32 *, 0x18) - M2C_FIELD(temp_a0_3, f32 *, 0x18)) * temp_fv1f;
                        sp28 = temp_fv1_2;
                        sp2C = (M2C_FIELD(temp_v0_4, f32 *, 0x1C) - M2C_FIELD(temp_a0_3, f32 *, 0x1C)) * temp_fv1f;
                        sp30 = (M2C_FIELD(temp_v0_4, f32 *, 0x20) - M2C_FIELD(temp_a0_3, f32 *, 0x20)) * temp_fv1f;
                        temp_v1_5 = M2C_FIELD(arg1, M2C_UNK **, 0x40);
                        M2C_FIELD(temp_v1_5, s16 *, 0x38) = (s16) (s32) ((f32) M2C_FIELD(temp_v1_5, s16 *, 0x38) + temp_fv1_2);
                        temp_v1_6 = M2C_FIELD(arg1, M2C_UNK **, 0x40);
                        M2C_FIELD(temp_v1_6, s16 *, 0x3A) = (s16) (s32) ((f32) M2C_FIELD(temp_v1_6, s16 *, 0x3A) + sp2C);
                        temp_v1_7 = M2C_FIELD(arg1, M2C_UNK **, 0x40);
                        M2C_FIELD(temp_v1_7, s16 *, 0x3C) = (s16) (s32) ((f32) M2C_FIELD(temp_v1_7, s16 *, 0x3C) + sp30);
                    }
                }
                goto block_19;
            }
        } else {
            M2C_FIELD(temp_a0_2, u16 *, 0x18) = 0U;
block_19:
            var_v0_2 = arg5 * 2;
        }
        M2C_FIELD((arg1 + var_v0_2), s16 *, 0x38) = 0;
    }
}
