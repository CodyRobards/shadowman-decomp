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

f32 func_8022EBE8(f32);                             /* extern */
f32 func_8022EC3C(f32);                             /* extern */
M2C_UNK func_8029BC3C(f32 *, f32 *, f32, f32, f32, s32, f32, f32, s32); /* extern */
M2C_UNK func_802A5D00(void *, f32 *);               /* extern */
M2C_UNK func_802A6448(void *);                      /* extern */
M2C_UNK func_802A6808();                            /* extern */
extern M2C_UNK D_8007DB88;

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x88, 0x8c, 0x90, 0x94, 0xa0, 0xa4, 0xb0, 0xb4], gap at: 0x98. */
typedef struct { u8 pad_0[0x8]; M2C_UNK * f8; u8 pad_C[0x24]; f32 f30; u8 pad_34[0x10]; s32 f44; u8 pad_48[0xC]; f32 f54; f32 f58; f32 f5C; f32 f60; u8 pad_64[0x8]; f32 f6C; f32 f70; f32 f74; } PtrRec_arg0;
void func_802A9170(void *arg0) {
    f32 sp28[3];
    f32 sp38[3];
    f32 sp48[3];
    f32 sp58[9];
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f11;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f20;
    f32 temp_f21;
    f32 temp_f22;
    f32 temp_f2;
    f32 temp_f6;
    f32 temp_f7;
    f32 var_f0;
    u32 var_s1;

    func_802A6808();
    if (M2C_FIELD(((((PtrRec_arg0 *) arg0)->f44 * 0x50) + M2C_FIELD(((PtrRec_arg0 *) arg0)->f8, s32 *, 8)), u8 *, 0x33) & 1) {
        ((PtrRec_arg0 *) arg0)->f70 = (f32) (((PtrRec_arg0 *) arg0)->f70 - (M2C_FIELD(&D_8007DB88, f32 *, 4) * *(f32 *)0x2163D0));
    }
    temp_f0 = ((PtrRec_arg0 *) arg0)->f60 + (M2C_FIELD(&D_8007DB88, f32 *, 4) * *(f32 *)0x2163D4);
    ((PtrRec_arg0 *) arg0)->f60 = temp_f0;
    if (*(f32 *)0x2163D8 < temp_f0) {
        ((PtrRec_arg0 *) arg0)->f60 = 0.0f;
    }
    func_802A5D00(arg0 + 0x6C, sp58);
    sp38[0] = ((PtrRec_arg0 *) arg0)->f6C;
    sp38[1] = ((PtrRec_arg0 *) arg0)->f70;
    sp38[2] = ((PtrRec_arg0 *) arg0)->f74;
    temp_f1 = *(f32 *)0x2163DC;
    var_s1 = 0;
    temp_f22 = *(f32 *)0x2163E0;
    temp_f21 = *(f32 *)0x2163E4;
    sp38[0] *= temp_f1;
    sp38[1] *= temp_f1;
    sp38[2] *= temp_f1;
    for (; var_s1 < 3U; var_s1++) {
        sp28[0] = func_8022EBE8(*(f32 *)0x2163E8);
        sp28[1] = func_8022EBE8(*(f32 *)0x2163EC);
        sp28[2] = func_8022EBE8(*(f32 *)0x2163F0) + *(f32 *)0x2163F4;
        if (sp28[0] < 0.0f) {
            var_f0 = sp28[0] - temp_f22;
            goto block_9;
        }
        if (sp28[0] > 0.0f) {
            var_f0 = sp28[0] + temp_f22;
block_9:
            sp28[0] = var_f0;
        }
        temp_f7 = M2C_FIELD(sp28, f32 *, 4);
        temp_f6 = M2C_FIELD(sp28, f32 *, 8);
        temp_f2 = (sp28[0] * sp58[0]) + (temp_f7 * sp58[1]) + (temp_f6 * sp58[2]);
        temp_f1_2 = (sp28[0] * sp58[3]) + (temp_f7 * sp58[4]) + (temp_f6 * sp58[5]);
        temp_f11 = (sp28[0] * sp58[6]) + (temp_f7 * sp58[7]) + (temp_f6 * sp58[8]);
        sp48[0] = temp_f2;
        sp48[1] = temp_f1_2;
        sp48[2] = temp_f11;
        sp48[0] = temp_f2 + ((PtrRec_arg0 *) arg0)->f54;
        sp48[1] = temp_f1_2 + ((PtrRec_arg0 *) arg0)->f58;
        sp48[2] = temp_f11 + ((PtrRec_arg0 *) arg0)->f5C;
        temp_f20 = func_8022EC3C(temp_f21) + temp_f21;
        func_8029BC3C(sp48, sp38, 0.96f, temp_f20, func_8022EC3C(*(f32 *)0x2163F8) + *(f32 *)0x2163FC, 7, *(f32 *)0x216400, *(f32 *)0x216404, 1);
    }
    temp_f0_2 = ((PtrRec_arg0 *) arg0)->f30 - M2C_FIELD(&D_8007DB88, f32 *, 4);
    ((PtrRec_arg0 *) arg0)->f30 = temp_f0_2;
    if (temp_f0_2 <= 0.0f) {
        ((PtrRec_arg0 *) arg0)->f30 = 0.0f;
    }
    if (((PtrRec_arg0 *) arg0)->f30 <= 0.0f) {
        func_802A6448(arg0);
    }
}
