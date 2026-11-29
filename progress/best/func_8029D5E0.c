/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64 -fno-strength-reduce, tried by autopilot */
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

f32 func_8022EC3C(f32);                             /* extern */
s32 func_80239C38(s32 *, f32 *);      /* extern */
extern s32 *D_8007BB24;
extern u8 D_8007DB98;

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x40, 0x44, 0x48, 0x4c, 0x50, 0x54, 0x58, 0x68, 0x6c, 0x78, 0x7c, 0x80, 0x84], gap at: 0x5c. */
typedef struct {
    char pad0[0x1E00];
    f32 m1E00;
} Rec_func_8029D5E0_var_s2;
typedef struct {
    char pad0[0x2D0];
    f32 m2D0;
    f32 m2D4;
    f32 m2D8;
    f32 m2DC;
    f32 m2E0;
    f32 m2E4;
    f32 m2E8;
    f32 m2EC;
    f32 m2F0;
    f32 m2F4;
    f32 m2F8;
    f32 m2FC;
} Rec_func_8029D5E0_var_s0;
typedef struct {
    char pad0[0x4];
    f32 m4;
    f32 m8;
} Rec_func_8029D5E0_temp_v0_2;
typedef struct {
    char pad0[0x4];
    f32 m4;
    f32 m8;
} Rec_func_8029D5E0_temp_v1;
typedef struct {
    f32 m0;
    f32 m4;
    f32 m8;
} Rec_func_8029D5E0_temp_v0_3;
typedef struct {
    f32 m0;
    f32 m4;
    f32 m8;
    char padC[0x15C];
    f32 m168;
    f32 m16C;
    f32 m170;
} Rec_func_8029D5E0_var_v0;

void func_8029D5E0(s32 arg0, s32 arg1, f32 arg2, f32 arg3) {
    f32 sp10;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f11;
    f32 temp_f20;
    f32 temp_f21;
    f32 temp_f23;
    f32 temp_f24;
    f32 temp_f4;
    f32 temp_f5;
    f32 temp_f8;
    f32 var_a2;
    f32 var_a3;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f0_3;
    f32 var_f9;
    s32 *temp_v0_2;
    s32 *temp_v1;
    char *var_s0;
    s32 *var_s2;
    char *var_v0;
    s32 temp_v0;
    s32 var_a0;
    s32 var_s3;
    s32 var_v1;
    void *temp_v0_3;

    var_a2 = arg2;
    var_a3 = arg3;
    if (D_8007BB24 != NULL) {
        var_a0 = *D_8007BB24 - 1;
        *D_8007BB24 = var_a0;
        if (var_a0 == -1) {
            *D_8007BB24 = 0x1D;
        }
        if (D_8007DB98 == 1) {
            var_s2 = (s8 *) D_8007BB24 + 0x1E0C;
            (((Rec_func_8029D5E0_var_s2 *) var_s2)->m1E00) += *(f32 *)0x215CD4;
        } else {
            var_s2 = D_8007BB24 + 8;
        }
        var_s3 = 0;
        var_s0 = var_s2;
        temp_f23 = *(f32 *)0x215CDC;
        temp_f20 = *(f32 *)0x215CE0;
        temp_f24 = *(f32 *)0x215CD8;
        temp_f21 = *(f32 *)0x215CE4;
        do {
            (((Rec_func_8029D5E0_var_s0 *) var_s0)->m2DC) += (((Rec_func_8029D5E0_var_s0 *) var_s0)->m2D0);
            (((Rec_func_8029D5E0_var_s0 *) var_s0)->m2E0) += (((Rec_func_8029D5E0_var_s0 *) var_s0)->m2D4);
            (((Rec_func_8029D5E0_var_s0 *) var_s0)->m2E4) += (((Rec_func_8029D5E0_var_s0 *) var_s0)->m2D8);
            func_80239C38(var_s0 + 0x2DC, &sp10);
            if (temp_f23 < func_8022EC3C(temp_f24)) {
                (((Rec_func_8029D5E0_var_s0 *) var_s0)->m2D0) = (f32) -(((Rec_func_8029D5E0_var_s0 *) var_s0)->m2D0);
            }
            if (temp_f23 < func_8022EC3C(temp_f24)) {
                (((Rec_func_8029D5E0_var_s0 *) var_s0)->m2D4) = (f32) -(((Rec_func_8029D5E0_var_s0 *) var_s0)->m2D4);
            }
            if (temp_f23 < func_8022EC3C(temp_f24)) {
                (((Rec_func_8029D5E0_var_s0 *) var_s0)->m2D8) = (f32) -(((Rec_func_8029D5E0_var_s0 *) var_s0)->m2D8);
            }
            if (var_s2 == (D_8007BB24 + 0x1E0C)) {
                temp_f0 = (((Rec_func_8029D5E0_var_s0 *) var_s0)->m2D0);
                if (temp_f0 < 0.0f) {
                    var_f0 = temp_f0 - temp_f20;
                } else {
                    var_f0 = temp_f0 + temp_f20;
                }
                (((Rec_func_8029D5E0_var_s0 *) var_s0)->m2D0) = var_f0;
                temp_f0_2 = (((Rec_func_8029D5E0_var_s0 *) var_s0)->m2D4);
                if (!(temp_f0_2 < 0.0f)) {
                    var_f0_2 = temp_f0_2 + temp_f20;
                } else {
                    var_f0_2 = temp_f0_2 - temp_f20;
                }
                (((Rec_func_8029D5E0_var_s0 *) var_s0)->m2D4) = var_f0_2;
                temp_f0_3 = (((Rec_func_8029D5E0_var_s0 *) var_s0)->m2D8);
                if (!(temp_f0_3 < 0.0f)) {
                    var_f0_3 = temp_f0_3 + temp_f20;
                } else {
                    var_f0_3 = temp_f0_3 - temp_f20;
                }
                (((Rec_func_8029D5E0_var_s0 *) var_s0)->m2D8) = var_f0_3;
                var_f9 = ((((Rec_func_8029D5E0_var_s2 *) var_s2)->m1E00) * *(f32 *)0x215CE8) + *(f32 *)0x215CEC;
            } else {
                var_f9 = *(f32 *)0x215CF0;
            }
            temp_f11 = (((Rec_func_8029D5E0_var_s0 *) var_s0)->m2F4);
            temp_v0_2 = (void *) ((0x2F4) + (s32) var_s0);
            temp_f5 = (((Rec_func_8029D5E0_temp_v0_2 *) temp_v0_2)->m4);
            temp_f4 = (((Rec_func_8029D5E0_temp_v0_2 *) temp_v0_2)->m8);
            temp_f8 = (((Rec_func_8029D5E0_var_s0 *) var_s0)->m2E8);
            (((Rec_func_8029D5E0_var_s0 *) var_s0)->m2E8) = (f32) ((temp_f11 * sp10) + (temp_f5 * M2C_FIELD(&sp10, f32 *, 4)) + (temp_f4 * M2C_FIELD(&sp10, f32 *, 8)));
            temp_v1 = (void *) ((0x2E8) + (s32) var_s0);
            (((Rec_func_8029D5E0_temp_v1 *) temp_v1)->m4) = (f32) ((temp_f11 * M2C_FIELD(&sp10, f32 *, 0xC)) + (temp_f5 * M2C_FIELD(&sp10, f32 *, 0x10)) + (temp_f4 * M2C_FIELD(&sp10, f32 *, 0x14)));
            (((Rec_func_8029D5E0_temp_v1 *) temp_v1)->m8) = (f32) ((temp_f11 * M2C_FIELD(&sp10, f32 *, 0x18)) + (temp_f5 * M2C_FIELD(&sp10, f32 *, 0x1C)) + (temp_f4 * M2C_FIELD(&sp10, f32 *, 0x20)));
            temp_v0_3 = (void *) (((*D_8007BB24 * 0xC)) + (s32) var_s0);
            var_a2 = (((Rec_func_8029D5E0_var_s0 *) var_s0)->m2E8);
            var_a3 = (((Rec_func_8029D5E0_var_s0 *) var_s0)->m2EC);
            (((Rec_func_8029D5E0_temp_v0_3 *) temp_v0_3)->m0) = var_a2;
            (((Rec_func_8029D5E0_temp_v0_3 *) temp_v0_3)->m4) = var_a3;
            (((Rec_func_8029D5E0_temp_v0_3 *) temp_v0_3)->m8) = (f32) (((Rec_func_8029D5E0_var_s0 *) var_s0)->m2F0);
            M2C_FIELD((var_s0 + (*D_8007BB24 * 0xC)), f32 *, 0x168) = (f32) (((((Rec_func_8029D5E0_var_s0 *) var_s0)->m2E8) - temp_f8) * temp_f21);
            M2C_FIELD((var_s0 + (*D_8007BB24 * 0xC)), f32 *, 0x16C) = (f32) (((((Rec_func_8029D5E0_var_s0 *) var_s0)->m2EC) - (((Rec_func_8029D5E0_var_s0 *) var_s0)->m2EC)) * temp_f21);
            M2C_FIELD((var_s0 + (*D_8007BB24 * 0xC)), f32 *, 0x170) = (f32) (((((Rec_func_8029D5E0_var_s0 *) var_s0)->m2F0) - (((Rec_func_8029D5E0_var_s0 *) var_s0)->m2F0)) * temp_f21);
            var_v1 = 0x1E;
            var_a0 = *D_8007BB24;
            var_v0 = (void *) (((var_a0 * 0xC)) + (s32) var_s0);
do {
            var_a0 += 1;
            (((Rec_func_8029D5E0_var_v0 *) var_v0)->m0) += (((((Rec_func_8029D5E0_var_s0 *) var_s0)->m2E8) - (((Rec_func_8029D5E0_var_s0 *) var_s0)->m2F4)) * var_f9) + (((Rec_func_8029D5E0_var_v0 *) var_v0)->m168);
            (((Rec_func_8029D5E0_var_v0 *) var_v0)->m4) += ((((((Rec_func_8029D5E0_var_s0 *) var_s0)->m2EC) - (((Rec_func_8029D5E0_var_s0 *) var_s0)->m2F8)) * var_f9) + (((Rec_func_8029D5E0_var_v0 *) var_v0)->m16C));
            (((Rec_func_8029D5E0_var_v0 *) var_v0)->m8) += ((((((Rec_func_8029D5E0_var_s0 *) var_s0)->m2F0) - (((Rec_func_8029D5E0_var_s0 *) var_s0)->m2FC)) * var_f9) + (((Rec_func_8029D5E0_var_v0 *) var_v0)->m170));
            var_v0 += 0xC;
            if (var_a0 == 0x1E) {
                var_v0 = var_s0;
                var_a0 = 0;
            }
            var_v1 -= 1;
            } while (var_v1 != 0);
            var_s3 += 1;
            var_s0 += 0x300;
        } while (var_s3 < 0xA);
    }
}
