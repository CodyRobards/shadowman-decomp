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
f32 func_80236880(M2C_UNK *, void *);               /* extern */
s32 func_8026E2F4(M2C_UNK);                         /* extern */
extern s32 D_8005EA0C;
extern s32 D_80074BB0;
extern M2C_UNK D_8007558C;
extern u8 D_8007AFE0;

void func_8024F344(void *arg0) {
    M2C_UNK var_a0;
    f32 temp_fv0;
    f32 var_fv0f;
    f32 var_fv0f_2;
    void *temp_a1;
    void *temp_s0;
    void *temp_s1;
    void *var_a1;

    temp_s1 = M2C_FIELD(arg0, M2C_UNK **, 8);
    temp_a1 = M2C_FIELD(arg0, M2C_UNK **, 0xC);
    temp_s0 = M2C_FIELD(temp_s1, M2C_UNK **, 0x6C);
    M2C_FIELD(temp_s0, s32 *, 0xC) = (s32) M2C_FIELD(temp_a1, f32 *, 0x14);
    if ((M2C_FIELD(temp_s0, s32 *, 0) == 0) && (((D_80074BB0 != 0x13) && (D_80074BB0 != 3)) || (D_8005EA0C != 0x10) || (D_8007AFE0 == 0))) {
        M2C_FIELD(temp_s0, s32 *, 0) = 2;
        M2C_FIELD(temp_s0, f32 *, 4) = (f32) M2C_FIELD(temp_s1, f32 *, 0x1C);
        if (M2C_FIELD(arg0, s16 *, 0x14) != 0x170) {
            if (M2C_FIELD(temp_a1, u8 *, 0x28) == 3) {
                var_a0 = 0x14C;
                goto block_16;
            }
            if (D_80074BB0 != 3) {
                if (D_80074BB0 < 4) {
                    var_a0 = 0x155;
                    if (D_80074BB0 != 1) {
                        var_a1 = temp_s1 + 0x24;
                    } else {
                        goto block_14;
                    }
                } else {
                    if ((D_80074BB0 == 0x11) || (var_a0 = 0x155, (D_80074BB0 == 0x13))) {
                        goto block_14;
                    }
                    goto block_16;
                }
            } else {
block_14:
                var_a0 = 0x1C4;
                if (M2C_FIELD(temp_a1, u8 *, 0x28) != 2) {
                    var_a0 = 0x168;
                }
block_16:
                var_a1 = temp_s1 + 0x24;
            }
            func_80109318(var_a0, var_a1, 0);
        }
        var_fv0f = func_80236880(&D_8007558C, temp_s1 + 0x24) - M2C_FIELD(temp_s0, f32 *, 4);
        if (var_fv0f < 0.0f) {
            var_fv0f += *(f32 *)0x2030F4;
        }
        temp_fv0 = *(f32 *)0x2030F8;
        if (temp_fv0 < var_fv0f) {
            var_fv0f -= temp_fv0;
        }
        var_fv0f_2 = var_fv0f - *(f32 *)0x2030FC;
        if (M2C_FIELD(arg0, s16 *, 0x14) == 0x32) {
            var_fv0f_2 += *(f32 *)0x203100;
        }
        M2C_FIELD(temp_s0, s32 *, 0) = 2;
        M2C_FIELD(temp_s0, s32 *, 8) = 0;
        if (var_fv0f_2 < 0.0f) {
            M2C_FIELD(temp_s0, s32 *, 8) = 1;
        }
        if ((D_80074BB0 == 1) || (D_80074BB0 == 0x11)) {
            if (M2C_FIELD(temp_s0, s32 *, 8) == 0) {
                M2C_FIELD(temp_s0, s32 *, 8) = 1;
            } else {
                M2C_FIELD(temp_s0, s32 *, 8) = 0;
            }
        }
        if (M2C_FIELD(arg0, s16 *, 0x14) == 0x170) {
            if (func_8026E2F4(0xA0) == 0) {
                M2C_FIELD(temp_s0, s32 *, 0) = 0;
                return;
            }
            func_80109318(0x168, temp_s1 + 0x24, 0);
        }
    }
}
