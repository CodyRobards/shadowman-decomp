/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64 -ffast-math, tried by autopilot */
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

s8 * func_8011BA20(s8 *, s8, s32); /* matched callee */
extern s32 D_800458F0;
extern s32 D_8007555C;
extern void *D_8007BDF0;
extern void *D_8007BE2C;

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x30, 0x34, 0x40, 0x44], gap at: 0x38. */
typedef struct {
    f32 m0;
    f32 m4;
    f32 m8;
} Rec_func_802BCB58_D_8007BDF0;
typedef struct {
    char pad0[0x24];
    f32 m24;
    f32 m28;
    f32 m2C;
} Rec_func_802BCB58_D_80075568;
extern Rec_func_802BCB58_D_80075568 D_80075568;
typedef struct {
    char pad0[0x4];
    s32 m4;
} Rec_func_802BCB58_D_80052770;
extern Rec_func_802BCB58_D_80052770 D_80052770;
typedef struct {
    char pad0[0x44];
    s32 m44;
} Rec_func_802BCB58_D_80075518;
extern Rec_func_802BCB58_D_80075518 D_80075518;
typedef struct {
    char pad0[0x2C];
    f32 m2C;
} Rec_func_802BCB58_temp_v0;
typedef struct {
    char pad0[0x20];
    s32 m20;
    f32 m24;
    s32 m28;
} Rec_func_802BCB58_temp_v0_2;
typedef struct {
    char pad0[0x2C];
    f32 m2C;
} Rec_func_802BCB58_temp_v0_3;
typedef struct {
    char pad0[0x2C];
    f32 m2C;
} Rec_func_802BCB58_temp_v0_4;

void func_802BCB58(void) {
    s32 sp18;
    s8 sp10;
    f32 sp14;
    f32 sp20;
    f32 sp24;
    f32 sp28;
    f32 temp_f0;
    f32 temp_f12;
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
            temp_f2 = (((Rec_func_802BCB58_D_8007BDF0 *) D_8007BDF0)->m0) - D_80075568.m24;
            sp20 = temp_f2;
            temp_f12 = (((Rec_func_802BCB58_D_8007BDF0 *) D_8007BDF0)->m4) - D_80075568.m28;
            sp24 = temp_f12;
            temp_f0 = (((Rec_func_802BCB58_D_8007BDF0 *) D_8007BDF0)->m8) - D_80075568.m2C;
            sp28 = temp_f0;
            if (sqrtf((temp_f2 * temp_f2) + (temp_f0 * temp_f0)) != 0.0f) {
                temp_f21 = *(f32 *)0x21808C;
                sp10 = sqrtf(-temp_f12) * temp_f21;
                if (sp28 != 0.0f) {
                    sp14 = sqrtf(sp20) * temp_f21;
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
                if (D_80052770.m4 > 0) {
                    do {
                        temp_v0 = (5 * 0x30) + D_80075518.m44;
                        temp_f4 = (((Rec_func_802BCB58_temp_v0 *) temp_v0)->m2C);
                        var_v1 += 1;
                        (((Rec_func_802BCB58_temp_v0 *) temp_v0)->m2C) = (f32) (temp_f4 + ((*(f32 *)0x2180B0 - temp_f4) * *(f32 *)0x2180B4));
                    } while (var_v1 < D_80052770.m4);
                }
                temp_v0_2 = (5 * 0x30) + D_8007555C;
                (((Rec_func_802BCB58_temp_v0_2 *) temp_v0_2)->m20) = (s32) sp10;
                (((Rec_func_802BCB58_temp_v0_2 *) temp_v0_2)->m24) = sp14;
                (((Rec_func_802BCB58_temp_v0_2 *) temp_v0_2)->m28) = sp18;
            }
        } else {
            goto block_4;
        }
    } else {
block_3:
block_4:
        temp_a0 = 5 * 0x30;
        temp_v0_3 = temp_a0 + D_80075518.m44;
        temp_f4_2 = (((Rec_func_802BCB58_temp_v0_3 *) temp_v0_3)->m2C);
        if (temp_f4_2 == 0.0f) {
            var_v0 = &D_8007BE2C;
            if (D_8007BDF0 != NULL) {
                goto block_10;
            }
        } else {
            (((Rec_func_802BCB58_temp_v0_3 *) temp_v0_3)->m2C) = (f32) (temp_f4_2 - (temp_f4_2 * *(f32 *)0x218084));
            temp_v0_4 = temp_a0 + D_80075518.m44;
            if (fabsf((((Rec_func_802BCB58_temp_v0_4 *) temp_v0_4)->m2C)) < *(f32 *)0x218088) {
                (((Rec_func_802BCB58_temp_v0_4 *) temp_v0_4)->m2C) = 0.0f;
                M2C_FIELD((temp_a0 + D_80075518.m44), f32 *, 0x20) = 0.0f;
                M2C_FIELD((temp_a0 + D_80075518.m44), f32 *, 0x24) = 0.0f;
                M2C_FIELD((temp_a0 + D_80075518.m44), f32 *, 0x28) = 0.0f;
                var_v0 = (void **)0x80080000;
block_10:
                *var_v0 = D_8007BDF0;
            }
        }
    }
}
