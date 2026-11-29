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

M2C_UNK func_8023A0DC(f32 arg0, f32 arg1, f32 arg2, void *arg3, void *arg4); /* extern */
M2C_UNK func_80273C5C(void);                      /* extern */
M2C_UNK func_80276EC0(f32, f32, void *, f32, s16);  /* extern */
extern M2C_UNK D_80052770;
extern void *D_8006A4FC;
extern void *D_8007AFDC;
extern void *D_8007AFF8;

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x28, 0x2c, 0x30, 0x34, 0x38, 0x3c, 0x48, 0x4c, 0x58, 0x5c, 0x60, 0x64], gap at: 0x40. */
void func_80273E28(void) {
    void *p8006A4FC;
    f32 sp18[3];
    f32 temp_f23;
    f32 var_f20;
    f32 var_f22;
    f32 var_f24;
    f32 var_f25;
    f32 var_f26;
    f32 var_f29;
    s32 temp_a0;
    
    void *temp_a1;
    void *temp_v0;

    if (!(M2C_FIELD(D_8007AFF8, s32 *, 0x44) & 0x10000000)) {
        var_f24 = 0.0f;
        temp_a1 = M2C_FIELD(D_8007AFF8, M2C_UNK **, 0x10C);
        var_f26 = 0.0f;
        p8006A4FC = D_8006A4FC;
        var_f22 = M2C_FIELD(p8006A4FC, f32 *, 0xC);
        do {
            p8006A4FC = D_8006A4FC;
            var_f29 = M2C_FIELD(p8006A4FC, f32 *, 0x10);
        } while (0);
        p8006A4FC = D_8006A4FC;
        var_f20 = M2C_FIELD(p8006A4FC, f32 *, 0x14);
        temp_a0 = M2C_FIELD(temp_a1, s32 *, 0x30);
        temp_v0 = (M2C_FIELD(temp_a1, s16 *, 4) * 0x38) + temp_a0;
        temp_f23 = M2C_FIELD(temp_v0, f32 *, 0x24);
        var_f25 = 0.0f;
        func_8023A0DC(M2C_FIELD(temp_v0, f32 *, 0xC), M2C_FIELD(temp_v0, f32 *, 0x10), temp_a0, temp_a1, M2C_FIELD(temp_v0, s32 *, 0x14));
        temp_a0 = 0;
        if (M2C_FIELD(&D_80052770, s32 *, 4) > 0) {
            do {
                var_f20 = (var_f20 + sp18[2]) * temp_f23;
                var_f29 += sp18[1];
                var_f22 = (var_f22 + sp18[0]) * temp_f23;
                if (M2C_FIELD(M2C_FIELD(D_8007AFF8, M2C_UNK **, 0x10C), u16 *, 0x1C) & 0x20) {
                    var_f29 *= temp_f23;
                }
                var_f26 += var_f22;
                var_f24 += var_f29;
                temp_a0 += 1;
                var_f25 += var_f20;
            } while (temp_a0 < M2C_FIELD(&D_80052770, s32 *, 4));
        }
        p8006A4FC = D_8006A4FC;
        M2C_FIELD(p8006A4FC, f32 *, 0xC) = var_f22;
        M2C_FIELD(D_8006A4FC, f32 *, 0x10) = var_f29;
        M2C_FIELD(D_8006A4FC, f32 *, 0x14) = var_f20;
        if (!(M2C_FIELD(D_8007AFF8, s32 *, 0x44) & 0x100000)) {
            func_80276EC0(var_f26, var_f24, D_8007AFF8, var_f25, M2C_FIELD(M2C_FIELD(D_8007AFF8, M2C_UNK **, 0x10C), s16 *, 0x1C));
            return;
        }
        M2C_FIELD(D_8007AFDC, f32 *, 0x1C) = var_f26;
        M2C_FIELD(D_8007AFDC, f32 *, 0x20) = var_f24;
        M2C_FIELD(D_8007AFDC, f32 *, 0x24) = var_f25;
        func_80273C5C();
    }
}
