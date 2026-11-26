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

s32 func_80109318(M2C_UNK, void *, s32);            /* extern */
M2C_UNK func_80109A78(s32);                         /* extern */
extern s32 D_8002D4B4;
extern s32 D_8002DDA8;
extern f32 D_80074BC0;

void func_802543C4(void *arg0) {
    f32 temp_fv0;
    f32 temp_fv0_2;
    f32 temp_fv0f;
    f32 temp_fv0f_2;
    f32 temp_fv0f_3;
    f32 temp_fv1;
    s32 temp_v1;
    s32 var_v0;
    void *temp_s0;
    void *temp_s1;
    void *var_a1;

    temp_s0 = M2C_FIELD(arg0, M2C_UNK **, 8);
    temp_s1 = M2C_FIELD(temp_s0, M2C_UNK **, 0x6C);
    temp_v1 = M2C_FIELD(temp_s1, s32 *, 0);
    if (temp_v1 != 1) {
        if (temp_v1 != 0) {
            if (temp_v1 != 2) {
                return;
            }
            temp_fv0f = M2C_FIELD(temp_s0, f32 *, 0x28);
            if (temp_fv0f < M2C_FIELD(temp_s1, f32 *, 8)) {
                temp_fv0 = temp_fv0f + D_80074BC0;
                M2C_FIELD(temp_s0, f32 *, 0x28) = temp_fv0;
                temp_fv0f_2 = M2C_FIELD(temp_s1, f32 *, 8);
                if (temp_fv0f_2 < temp_fv0) {
                    M2C_FIELD(temp_s0, f32 *, 0x28) = temp_fv0f_2;
                }
            } else if (D_8002DDA8 != -1) {
                func_80109A78(D_8002DDA8);
                D_8002DDA8 = -1;
                func_80109318(0x1BB, temp_s0 + 0x24, 0);
            }
            if (M2C_FIELD(temp_s0, s16 *, 0x7A) == 3) {
                M2C_FIELD(temp_s0, s16 *, 0x7A) = 0;
                if (D_8002D4B4 == 0) {
                    var_a1 = temp_s0 + 0x24;
                    var_v0 = 1;
                    goto block_25;
                }
            }
        } else {
            M2C_FIELD(temp_s1, f32 *, 4) = (f32) M2C_FIELD(temp_s0, f32 *, 0x28);
            D_8002DDA8 = -1;
            M2C_FIELD(temp_s1, s32 *, 0) = 1;
            M2C_FIELD(temp_s1, f32 *, 8) = (f32) (M2C_FIELD(temp_s0, f32 *, 0x28) + *(f32 *)0x203408);
        }
    } else {
        temp_fv1 = M2C_FIELD(temp_s0, f32 *, 0x28);
        if (M2C_FIELD(temp_s1, f32 *, 4) < temp_fv1) {
            temp_fv0_2 = temp_fv1 - (D_80074BC0 * *(f32 *)0x20340C);
            M2C_FIELD(temp_s0, f32 *, 0x28) = temp_fv0_2;
            temp_fv0f_3 = M2C_FIELD(temp_s1, f32 *, 4);
            if (temp_fv0_2 < temp_fv0f_3) {
                M2C_FIELD(temp_s0, f32 *, 0x28) = temp_fv0f_3;
            }
        } else if (D_8002DDA8 != -1) {
            func_80109A78(D_8002DDA8);
            D_8002DDA8 = -1;
            func_80109318(0x1BB, temp_s0 + 0x24, 0);
        }
        if (M2C_FIELD(temp_s0, s16 *, 0x7A) == 3) {
            M2C_FIELD(temp_s0, s16 *, 0x7A) = 0;
            if (D_8002D4B4 == 1) {
                var_a1 = temp_s0 + 0x24;
                var_v0 = 2;
block_25:
                M2C_FIELD(temp_s1, s32 *, 0) = var_v0;
                D_8002DDA8 = func_80109318(0x1BA, var_a1, 1);
            }
        }
    }
}
