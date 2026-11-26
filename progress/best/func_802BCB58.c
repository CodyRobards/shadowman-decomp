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
extern float D_80075594;
extern int D_80052774;
extern int D_8007555C;
f32 func_8011B7E0(f32, f32);                        /* extern */
s32 func_8011BA20();
extern s32 D_800458F0;
extern char D_80052770[];
extern char D_80075518[];
extern char D_80075568[];
extern void *D_8007BDF0;
extern void *D_8007BE2C;

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x30, 0x34, 0x40, 0x44], gap at: 0x38. */
void func_802BCB58(void) {
    s32 sp18;
    f32 sp10;
    f32 sp14;
    f32 sp20;
    f32 sp24;
    f32 sp28;
    f32 temp_f0;
    f32 temp_f12;
    f32 temp_f14;
    f32 temp_f21;
    f32 temp_f2;
    f32 temp_f4;
    f32 temp_f4_2;
    s32 temp_a0;
    s32 var_v1;
    void **var_v0;
    void *temp_v0;
    void *temp_v0_2;
    void *temp_v0_3;
    void *temp_v0_4;

    func_8011BA20(&sp10, 0, 0xC);
    if (D_8007BDF0 != NULL) {
        if (D_8007BDF0 == D_8007BE2C) {
            if (D_800458F0 != 0) {
                goto block_3;
            }
            temp_f2 = M2C_FIELD(D_8007BDF0, f32 *, 0) - D_8007558C;
            sp20 = temp_f2;
            temp_f12 = M2C_FIELD(D_8007BDF0, f32 *, 4) - D_80075590;
            sp24 = temp_f12;
            temp_f0 = M2C_FIELD(D_8007BDF0, f32 *, 8) - D_80075594;
            temp_f14 = sqrtf((temp_f2 * temp_f2) + (temp_f0 * temp_f0));
            sp28 = temp_f0;
            if (temp_f14 != 0.0f) {
                temp_f21 = *(f32 *)0x21808C;
                sp10 = func_8011B7E0(-temp_f12, temp_f14) * temp_f21;
                if (sp28 != 0.0f) {
                    sp14 = func_8011B7E0(sp20, sp28) * temp_f21;
                } else {
                    sp14 = (f32) (((f64) (sp20 * *(f32 *)0x218090) / fabs((f64) sp20)) * *(f64 *)0x218098);
                }
                if (sp14 < *(f32 *)0x2180A0) {
                    sp14 += *(f32 *)0x2180A4;
                }
                if (*(f32 *)0x2180A8 < sp14) {
                    sp14 -= *(f32 *)0x2180AC;
                }
                var_v1 = 0;
                if (D_80052774 > 0) {
                    do {
                        temp_v0 = (5 * 0x30) + D_8007555C;
                        temp_f4 = M2C_FIELD(temp_v0, f32 *, 0x2C);
                        var_v1 += 1;
                        M2C_FIELD(temp_v0, f32 *, 0x2C) = (f32) (temp_f4 + ((*(f32 *)0x2180B0 - temp_f4) * *(f32 *)0x2180B4));
                    } while (var_v1 < D_80052774);
                }
                temp_v0_2 = (5 * 0x30) + D_8007555C;
                M2C_FIELD(temp_v0_2, f32 *, 0x20) = sp10;
                M2C_FIELD(temp_v0_2, f32 *, 0x24) = sp14;
                M2C_FIELD(temp_v0_2, s32 *, 0x28) = sp18;
            }
        } else {
            goto block_4;
        }
    } else {
block_3:
block_4:
        temp_a0 = 5 * 0x30;
        temp_v0_3 = temp_a0 + D_8007555C;
        temp_f4_2 = M2C_FIELD(temp_v0_3, f32 *, 0x2C);
        if (temp_f4_2 == 0.0f) {
            var_v0 = &D_8007BE2C;
            if (D_8007BDF0 != NULL) {
                goto block_10;
            }
        } else {
            M2C_FIELD(temp_v0_3, f32 *, 0x2C) = (f32) (temp_f4_2 - (temp_f4_2 * *(f32 *)0x218084));
            temp_v0_4 = temp_a0 + D_8007555C;
            if (fabsf(M2C_FIELD(temp_v0_4, f32 *, 0x2C)) < *(f32 *)0x218088) {
                M2C_FIELD(temp_v0_4, f32 *, 0x2C) = 0.0f;
                M2C_FIELD((temp_a0 + D_8007555C), f32 *, 0x20) = 0.0f;
                M2C_FIELD((temp_a0 + D_8007555C), f32 *, 0x24) = 0.0f;
                M2C_FIELD((temp_a0 + D_8007555C), f32 *, 0x28) = 0.0f;
                var_v0 = (void **)0x80080000;
block_10:
                *var_v0 = D_8007BDF0;
            }
        }
    }
}
