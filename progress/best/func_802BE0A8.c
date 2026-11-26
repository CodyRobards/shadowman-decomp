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

extern float D_8007558C;
extern float D_80075590;
extern int D_80075594;
s32 func_80231D44(f32, f32, s32, void *);           /* extern */
s32 func_802BDF08(f32, f32, s32, s32, f32);         /* extern */
extern void *D_8002E0A4;
extern f32 D_8005E6E8;
extern s32 D_8005E9D8;
extern void *D_8005E9F0;
extern s32 D_8005E9F4;
extern char D_80075568[];

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x18, 0x1c, 0x20, 0x24, 0x28, 0x2c, 0x30, 0x34, 0x38, 0x3c, 0x48, 0x4c], gap at: 0x40. */
void func_802BE0A8(void) {
    char *var_s0;
    f32 temp_fs0;
    f32 temp_fs0_2;
    f32 temp_fs0f;
    f32 temp_fv0f;
    f32 temp_fv0f_2;
    char *var_s2;
    s16 temp_s7;
    s16 temp_v1;
    s32 var_s1;
    s32 var_s3;
    void *temp_s0;
    void *var_s1_2;

    D_8005E9F4 = 0;
    D_8005E9D8 = 0;
    temp_s7 = M2C_FIELD(D_8005E9F0, s16 *, 0x22);
    var_s2 = M2C_FIELD(D_8005E9F0, s16 **, 0xC);
    var_s3 = 0;
    if (temp_s7 > 0) {
        var_s0 = var_s2 + 0x10;
        var_s1 = var_s2 + 4;
        temp_fs0f = *(f32 *)0x218168;
        temp_fs0 = *(f32 *)0x21816C;
        do {
            temp_v1 = *(s16 *)var_s2;
            if (temp_v1 != 2) {
                if (temp_v1 != 6) {
                    var_s0 += 0x1C;
                } else {
                    if (func_802BDF08(D_8007558C, D_80075590 - temp_fs0f, D_80075594, var_s1, temp_fs0) != 0) {
                        if (D_8005E9F4 == 0) {
                            D_8005E9F4 = 1;
                            D_8005E6E8 = *(f32 *)var_s0;
                        } else {
                            temp_fv0f = *(f32 *)var_s0;
                            if (D_8005E6E8 < temp_fv0f) {
                                D_8005E6E8 = temp_fv0f;
                            }
                        }
                        D_8005E9D8 = 1;
                    }
                    goto block_18;
                }
            } else if (func_802BDF08(D_8007558C, D_80075590 - temp_fs0f, D_80075594, var_s1, temp_fs0) != 0) {
                if (D_8005E9F4 == 0) {
                    D_8005E9F4 = 1;
                    D_8005E6E8 = *(f32 *)var_s0;
                    goto block_18;
                }
                temp_fv0f_2 = *(f32 *)var_s0;
                if (D_8005E6E8 < temp_fv0f_2) {
                    D_8005E6E8 = temp_fv0f_2;
                    goto block_18;
                }
                var_s0 += 0x1C;
            } else {
block_18:
                var_s0 += 0x1C;
            }
            var_s1 += 0x1C;
            var_s3 += 1;
            var_s2 += 0x1C;
        } while (var_s3 < temp_s7);
    }
    var_s1_2 = D_8002E0A4;
    if (var_s1_2 != NULL) {
        temp_fs0_2 = *(f32 *)0x218170;
        do {
            temp_s0 = M2C_FIELD(var_s1_2, s32 **, 8);
            if ((temp_s0 != NULL) && (func_80231D44(D_8007558C, D_80075590 - temp_fs0_2, D_80075594, temp_s0) != 0)) {
                D_8005E9F4 = 1;
                D_8005E9D8 = 1;
                D_8005E6E8 = M2C_FIELD(temp_s0, f32 *, 0xC);
            }
            var_s1_2 = M2C_FIELD(var_s1_2, s32 **, 0);
        } while (var_s1_2 != NULL);
    }
}
