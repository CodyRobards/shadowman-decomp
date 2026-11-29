/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_BITS_F32(expr) (m2c_bits = (u32)(expr), *(f32 *)&m2c_bits)
extern u32 m2c_bits;
#define M2C_PTR_FROM_F32(type, expr) ((type)(m2c_fbits = (expr), *(u32 *)&m2c_fbits))
extern f32 m2c_fbits;
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

extern s32 D_8002D420;
extern void *D_8004EC88;
extern void *D_8004EC8C;
extern M2C_UNK D_80075568;
extern f32 D_80075584;
extern M2C_UNK D_8007BDE8;
extern void *D_8007BDEC;

typedef struct { f32 x, y, z; } F32x3;
void func_802C49AC(void) {
    M2C_UNK *__base_D_80075568;
    f32 sp10[3];
    f32 sp20[3];
    void *sp30;
    void *sp34;
    M2C_UNK *var_v0_2;
    f32 temp_f0;
    f32 temp_f12;
    f32 temp_f14;
    f32 temp_f2;
    f32 temp_f4;
    f32 temp_f5;
    f32 temp_f8;
    f32 temp_f8_2;
    f32 temp_f9;
    f32 var_f0;
    

    if (!(D_8002D420 & 0x8000)) {
        if (M2C_FIELD(&D_8007BDE8, M2C_UNK **, 0) == NULL) {
            sp30 = NULL;
        } else if (M2C_FIELD(M2C_FIELD(M2C_FIELD(&D_8007BDE8, M2C_UNK **, 0), M2C_UNK **, 0x88), s32 *, 0x18) != 1) {
            sp30 = NULL;
        } else {
            sp30 = M2C_FIELD(&D_8007BDE8, M2C_UNK **, 0);
            D_8004EC88 = M2C_FIELD(&D_8007BDE8, M2C_UNK **, 0);
        }
        if (D_8007BDEC == NULL) {
            sp34 = NULL;
        } else if (M2C_FIELD(M2C_FIELD(D_8007BDEC, M2C_UNK **, 0x88), s32 *, 0x18) == 1) {
            D_8004EC8C = D_8007BDEC;
            sp34 = D_8007BDEC;
        } else {
            sp34 = NULL;
        }
        if (sp30 == NULL) {
            if (sp34 != NULL) {
                if (sp34 != NULL) {
void *var_v0;

                    var_v0 = D_8007BDEC;
                    goto block_24;
                }
                goto block_25;
            }
        } else {
            if (sp34 != NULL) {
void *var_v0;

                temp_f9 = M2C_FIELD(M2C_FIELD(&D_8007BDE8, M2C_UNK **, 0), f32 *, 0) - M2C_FIELD((__base_D_80075568 = &D_80075568), f32 *, 0x24);
                temp_f5 = M2C_FIELD(M2C_FIELD(&D_8007BDE8, M2C_UNK **, 0), f32 *, 4) - M2C_FIELD(__base_D_80075568, f32 *, 0x28);
                temp_f4 = M2C_FIELD(M2C_FIELD(&D_8007BDE8, M2C_UNK **, 0), f32 *, 8) - M2C_FIELD(__base_D_80075568, f32 *, 0x2C);
                var_v0 = M2C_FIELD(&D_8007BDE8, M2C_UNK **, 4);
                temp_f0 = M2C_FIELD(var_v0, f32 *, 0) - M2C_FIELD(__base_D_80075568, f32 *, 0x24);
                temp_f2 = M2C_FIELD(var_v0, f32 *, 4) - M2C_FIELD(__base_D_80075568, f32 *, 0x28);
                temp_f8 = M2C_FIELD(var_v0, f32 *, 8) - M2C_FIELD(__base_D_80075568, f32 *, 0x2C);
                if (((temp_f9 * temp_f9) + (temp_f5 * temp_f5) + (temp_f4 * temp_f4)) < ((temp_f0 * temp_f0) + (temp_f2 * temp_f2) + (temp_f8 * temp_f8))) {
                    sp10[0] = M2C_FIELD(M2C_FIELD(&D_8007BDE8, M2C_UNK **, 0), f32 *, 0);
                    sp10[1] = M2C_FIELD(M2C_FIELD(&D_8007BDE8, M2C_UNK **, 0), f32 *, 4);
                    sp10[2] = M2C_FIELD(M2C_FIELD(&D_8007BDE8, M2C_UNK **, 0), f32 *, 8);
                    var_v0_2 = (M2C_UNK *)0x80070000;
                } else {
                    goto block_24;
                }
            } else {
void *var_v0;

                var_v0 = M2C_FIELD(&D_8007BDE8, M2C_UNK **, 0);
block_24:
                *(F32x3 *)&sp10[0] = *(F32x3 *)((char *)(var_v0) + 0x0);
block_25:
                var_v0_2 = __base_D_80075568;
            }
            temp_f12 = sp10[0] - M2C_FIELD(var_v0_2, f32 *, 0x24);
            temp_f14 = sp10[2] - M2C_FIELD(var_v0_2, f32 *, 0x2C);
            sp20[0] = temp_f12;
            sp20[1] = sp10[1] - M2C_FIELD(var_v0_2, f32 *, 0x28);
            sp20[2] = temp_f14;
            if (temp_f14 != 0.0f) {
                var_f0 = sqrtf(temp_f12) * *(f32 *)0x218458;
            } else {
                var_f0 = (f32) (((f64) (temp_f12 * *(f32 *)0x21845C) / fabs((f64) temp_f12)) * *(f64 *)0x218460);
            }
            if (var_f0 < 0.0f) {
                do {
                    var_f0 += *(f32 *)0x218468;
                } while (var_f0 < 0.0f);
            }
            temp_f8_2 = *(f32 *)0x21846C;
            if (temp_f8_2 < var_f0) {
                do {
                    var_f0 -= temp_f8_2;
                } while (temp_f8_2 < var_f0);
            }
            D_80075584 = var_f0;
        }
    }
}
