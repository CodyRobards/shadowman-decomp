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

M2C_UNK func_8026E26C(M2C_UNK);                     /* extern */
s32 func_8026E2F4(M2C_UNK);                         /* extern */
extern M2C_UNK D_80052770;

void func_80258000(void *arg0) {
    f32 temp_f0;
    f32 temp_f7;
    f32 temp_f7_2;
    s32 temp_v1;
    s32 var_v0;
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
            var_v0 = M2C_FIELD(&D_80052770, s32 *, 4);
            if (var_v0 != 0) {
                __repair_rows: {
                    temp_f7 = (*(f32 *)0x2037F4 - M2C_FIELD(temp_s0, f32 *, 8)) * *(f32 *)0x2037F8;
                    temp_f0 = M2C_FIELD(temp_s0, f32 *, 4);
                    if (!(temp_f0 < temp_f7)) {
                        M2C_FIELD(temp_s0, f32 *, 4) = temp_f7;
                    } else {
                        M2C_FIELD(temp_s0, f32 *, 4) = (f32) (temp_f0 + *(f32 *)0x2037FC);
                    }
                    var_v0 -= 1;
                    M2C_FIELD(temp_s0, f32 *, 8) = (f32) (M2C_FIELD(temp_s0, f32 *, 8) + M2C_FIELD(temp_s0, f32 *, 4));
                }
if (var_v0 != 0) goto __repair_rows;
            }
            temp_f7_2 = *(f32 *)0x203800;
            if (temp_f7_2 < M2C_FIELD(temp_s0, f32 *, 8)) {
                M2C_FIELD(temp_s0, f32 *, 8) = temp_f7_2;
                M2C_FIELD(temp_s0, s32 *, 0) = 4;
            }
            M2C_FIELD(temp_s1, f32 *, 0x2C) = (f32) (M2C_FIELD(temp_s0, f32 *, 0xC) - M2C_FIELD(temp_s0, f32 *, 8));
        } else {
            if (temp_v1 != 0) {
                return;
            }
            if (func_8026E2F4(0x62) != 0) {
                M2C_FIELD(temp_s1, f32 *, 0x2C) = (f32) (M2C_FIELD(temp_s1, f32 *, 0x2C) - *(f32 *)0x2037F0);
                M2C_FIELD(temp_s0, s32 *, 0) = 3;
                return;
            }
            M2C_FIELD(temp_s1, s16 *, 0x7A) = 0;
            M2C_FIELD(temp_s0, s32 *, 0) = 1;
            M2C_FIELD(temp_s0, f32 *, 0xC) = (f32) M2C_FIELD(temp_s1, f32 *, 0x2C);
        }
    } else if (M2C_FIELD(temp_s1, s16 *, 0x7A) == temp_v1) {
        func_8026E26C(0x62);
        M2C_FIELD(temp_s0, s32 *, 0) = 2;
        M2C_FIELD(temp_s0, f32 *, 8) = 0.0f;
        M2C_FIELD(temp_s0, f32 *, 4) = 0.0f;
    }
}
