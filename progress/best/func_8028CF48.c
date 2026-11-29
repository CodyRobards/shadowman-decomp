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

s32 func_8023A0DC(s32, f32, void *, f32, f32 *, void *); /* extern */
s32 func_8023B094(void);                      /* extern */
extern s32 D_80052770;
extern void *D_8006A4FC;
extern void *D_8007AFF8;

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x28, 0x2c, 0x38, 0x3c, 0x40, 0x44, 0x48, 0x4c], gap at: 0x30. */
void func_8028CF48(void) {
    f32 sp18[3];
    f32 temp_f21;
    f32 temp_f22;
    f32 temp_f25;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f3;
    f32 temp_f5;
    f32 var_f0;
    f32 var_f14;
    f32 var_f20;
    f32 var_f21;
    f32 var_f22;
    f32 var_f25;
    f32 var_f3;
    f32 var_f4;

    temp_f21 = (*(f32 *)((s8 *)D_8006A4FC + 0xC));
    temp_f22 = (*(f32 *)((s8 *)D_8006A4FC + 0x10));
    temp_f25 = (*(f32 *)((s8 *)D_8006A4FC + 0x14));
    func_8023B094();
    temp_f2 = (*(f32 *)((s8 *)D_8007AFF8 + 0x74));
    var_f14 = 0.0f;
    var_f4 = (*(f32 *)((s8 *)D_8007AFF8 + 0xB0));
    if (!(fabs((f64) ((temp_f3 = (*(f32 *)((s8 *)D_8006A4FC + 0x28))) - temp_f2)) < *(f64 *)0x2153F0)) {
        var_f14 = (*(f32 *)((s8 *)D_8007AFF8 + 0xB4));
        if (temp_f2 < temp_f3) {
            var_f14 = -var_f14;
        }
    }
    if ((*(s16 *)((s8 *)D_8007AFF8 + 0x9E)) == 4) {
        var_f4 = (*(f32 *)((s8 *)D_8007AFF8 + 0xB0)) * *(f32 *)0x2153F8;
    }
    var_f20 = 0.0f;
    func_8023A0DC(0, var_f14, D_8007AFF8, var_f4, sp18, D_8006A4FC + 0x34);
    var_f14 = 0.0f;
    var_f3 = 0.0f;
    var_f0 = 0.0f;
    var_f21 = temp_f21 + sp18[0];
    temp_f5 = (f32) (*(s32 *)((s8 *)&D_80052770 + 4));
    var_f22 = temp_f22 + sp18[1];
    temp_f2_2 = *(f32 *)0x2153FC;
    var_f25 = temp_f25 + sp18[2];
    if (temp_f5 > 0.0f) {
        do {
            var_f21 = (var_f21 + sp18[0]) * temp_f2_2;
            var_f25 = (var_f25 + sp18[2]) * temp_f2_2;
            var_f22 = (var_f22 + sp18[1]) * temp_f2_2;
            var_f0 += *(f32 *)0x215400;
            var_f14 += var_f21;
            var_f20 += var_f22;
            var_f3 += var_f25;
        } while (var_f0 < temp_f5);
    }
    (*(f32 *)((s8 *)D_8006A4FC + 0xC)) = var_f21;
    (*(f32 *)((s8 *)D_8006A4FC + 0x10)) = var_f22;
    (*(f32 *)((s8 *)D_8006A4FC + 0x14)) = var_f25;
    (*(f32 *)((s8 *)D_8006A4FC + 0x24)) = (f32) ((*(f32 *)((s8 *)D_8006A4FC + 0x24)) + var_f14);
    (*(f32 *)((s8 *)D_8006A4FC + 0x28)) = (f32) ((*(f32 *)((s8 *)D_8006A4FC + 0x28)) + var_f20);
    (*(f32 *)((s8 *)D_8006A4FC + 0x2C)) = (f32) ((*(f32 *)((s8 *)D_8006A4FC + 0x2C)) + var_f3);
}
