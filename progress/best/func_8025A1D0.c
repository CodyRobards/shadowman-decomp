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

s32 func_8026E2F4(M2C_UNK);                         /* extern */
M2C_UNK func_802D2B40(M2C_UNK);                     /* extern */
extern M2C_UNK D_80052770;

void func_8025A1D0(void *arg0) {
    f32 temp_fs0;
    f32 temp_fv0;
    s32 temp_s0;
    s32 var_v1;
    void *temp_s1;
    void *temp_s2;

    temp_s2 = M2C_FIELD(arg0, M2C_UNK **, 8);
    temp_s1 = M2C_FIELD(temp_s2, M2C_UNK **, 0x6C);
    temp_s0 = M2C_FIELD(temp_s1, s32 *, 0);
    if (temp_s0 != 1) {
        if (temp_s0 >= 2) {
            if (temp_s0 != 2) {
                return;
            }
            var_v1 = 0;
            if (M2C_FIELD(&D_80052770, s32 *, 4) > 0) {
                do {
                    temp_fv0 = M2C_FIELD(temp_s1, f32 *, 8) - *(f32 *)0x20392C;
                    M2C_FIELD(temp_s1, f32 *, 8) = temp_fv0;
                    var_v1 += 1;
                    M2C_FIELD(temp_s2, f32 *, 0x28) = (f32) (M2C_FIELD(temp_s2, f32 *, 0x28) + temp_fv0);
                } while (var_v1 < M2C_FIELD(&D_80052770, s32 *, 4));
            }
            temp_fs0 = *(f32 *)0x203930;
            if (temp_fs0 < (M2C_FIELD(temp_s1, f32 *, 4) - M2C_FIELD(temp_s2, f32 *, 0x28))) {
                M2C_FIELD(temp_s1, s32 *, 0) = 3;
            }
            if (func_8026E2F4(0xA5) != 0) {
                M2C_FIELD(temp_s2, f32 *, 0x28) = (f32) (M2C_FIELD(temp_s2, f32 *, 0x28) - temp_fs0);
                M2C_FIELD(temp_s1, s32 *, 0) = 3;
            }
        } else {
            if (temp_s0 != 0) {
                return;
            }
            if (func_8026E2F4(0x83) != 0) {
                M2C_FIELD(temp_s2, f32 *, 0x28) = (f32) (M2C_FIELD(temp_s2, f32 *, 0x28) - *(f32 *)0x203928);
                M2C_FIELD(temp_s1, s32 *, 0) = 3;
            } else {
                M2C_FIELD(temp_s1, s32 *, 0) = 1;
                M2C_FIELD(temp_s1, f32 *, 4) = (f32) M2C_FIELD(temp_s2, f32 *, 0x28);
            }
            goto block_15;
        }
    } else {
        if (func_8026E2F4(0x83) != 0) {
            M2C_FIELD(temp_s1, f32 *, 8) = 0.0f;
            M2C_FIELD(temp_s1, s32 *, 0) = 2;
        }
        if (M2C_FIELD(temp_s2, s16 *, 0x7A) == temp_s0) {
            func_802D2B40(0xA);
block_15:
            M2C_FIELD(temp_s2, s16 *, 0x7A) = 0;
        }
    }
}
