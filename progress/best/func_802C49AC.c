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

f32 func_8011B7E0(f32, f32, void *, f32, f32, f32); /* extern */
extern s32 D_8002D420;
extern void *D_8004EC88;
extern void *D_8004EC8C;
extern M2C_UNK D_80075568;
extern f32 D_80075584;
extern M2C_UNK D_8007BDE8;
extern void *D_8007BDEC;

void func_802C49AC(f32 arg1, f32 arg2, f32 arg3) {
    f32 sp10;
    f32 sp14;
    f32 sp18;
    f32 sp20;
    f32 sp24;
    f32 sp28;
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
    f32 var_a1;
    f32 var_a2;
    f32 var_a3;
    f32 var_f0;
    void *var_a0;
    void *var_v0;

    var_a1 = arg1;
    var_a2 = arg2;
    var_a3 = arg3;
    if (!(D_8002D420 & 0x8000)) {
        if (M2C_FIELD(&D_8007BDE8, M2C_UNK **, 0) == NULL) {
            sp30 = NULL;
        } else if (M2C_FIELD(M2C_FIELD(M2C_FIELD(&D_8007BDE8, M2C_UNK **, 0), M2C_UNK **, 0x88), s32 *, 0x18) != 1) {
            sp30 = NULL;
        } else {
            sp30 = M2C_FIELD(&D_8007BDE8, M2C_UNK **, 0);
            D_8004EC88 = M2C_FIELD(&D_8007BDE8, M2C_UNK **, 0);
        }
        var_a0 = D_8007BDEC;
        if (var_a0 == NULL) {
            sp34 = NULL;
        } else if (M2C_FIELD(M2C_FIELD(var_a0, M2C_UNK **, 0x88), s32 *, 0x18) != 1) {
            sp34 = NULL;
        } else {
            sp34 = var_a0;
            D_8004EC8C = var_a0;
        }
        if (sp30 == NULL) {
            if (sp34 != NULL) {
                if (sp34 != NULL) {
                    var_v0 = D_8007BDEC;
                    goto block_24;
                }
                goto block_25;
            }
        } else {
            if (sp34 != NULL) {
                var_a0 = M2C_FIELD(&D_8007BDE8, M2C_UNK **, 0);
                temp_f9 = M2C_FIELD(var_a0, f32 *, 0) - M2C_FIELD(&D_80075568, f32 *, 0x24);
                temp_f5 = M2C_FIELD(var_a0, f32 *, 4) - M2C_FIELD(&D_80075568, f32 *, 0x28);
                temp_f4 = M2C_FIELD(var_a0, f32 *, 8) - M2C_FIELD(&D_80075568, f32 *, 0x2C);
                var_v0 = M2C_FIELD(&D_8007BDE8, M2C_UNK **, 4);
                temp_f0 = M2C_FIELD(var_v0, f32 *, 0) - M2C_FIELD(&D_80075568, f32 *, 0x24);
                temp_f2 = M2C_FIELD(var_v0, f32 *, 4) - M2C_FIELD(&D_80075568, f32 *, 0x28);
                temp_f8 = M2C_FIELD(var_v0, f32 *, 8) - M2C_FIELD(&D_80075568, f32 *, 0x2C);
                if (((temp_f9 * temp_f9) + (temp_f5 * temp_f5) + (temp_f4 * temp_f4)) < ((temp_f0 * temp_f0) + (temp_f2 * temp_f2) + (temp_f8 * temp_f8))) {
                    var_a1 = M2C_FIELD(var_a0, f32 *, 0);
                    var_a2 = M2C_FIELD(var_a0, f32 *, 4);
                    var_a3 = M2C_FIELD(var_a0, f32 *, 8);
                    sp10 = var_a1;
                    sp14 = var_a2;
                    sp18 = var_a3;
                    var_v0_2 = (M2C_UNK *)0x80070000;
                } else {
                    goto block_24;
                }
            } else {
                var_v0 = M2C_FIELD(&D_8007BDE8, M2C_UNK **, 0);
block_24:
                var_a1 = M2C_FIELD(var_v0, f32 *, 0);
                var_a2 = M2C_FIELD(var_v0, f32 *, 4);
                var_a3 = M2C_FIELD(var_v0, f32 *, 8);
                sp10 = var_a1;
                sp14 = var_a2;
                sp18 = var_a3;
block_25:
                var_v0_2 = &D_80075568;
            }
            temp_f12 = sp10 - M2C_FIELD(var_v0_2, f32 *, 0x24);
            temp_f14 = sp18 - M2C_FIELD(var_v0_2, f32 *, 0x2C);
            sp20 = temp_f12;
            sp24 = sp14 - M2C_FIELD(var_v0_2, f32 *, 0x28);
            sp28 = temp_f14;
            if (temp_f14 != 0.0f) {
                var_f0 = func_8011B7E0(temp_f12, temp_f14, var_a0, var_a1, var_a2, var_a3) * *(f32 *)0x218458;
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
