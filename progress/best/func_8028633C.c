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
/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */

s32 func_8023A0DC(f32, f32, f32, f32 *, f32 *); /* extern */
s32 func_802403F8(f32 *, f32 *, f32, s32); /* extern */
s32 func_8026F8E8(f32, f32, f32, f32, f32, f32, s32, s32, s32); /* extern */
s32 func_80273FB8();
s32 func_802776D8();
extern void *D_8006A4FC;
extern u16 D_8006A588;
extern s32 D_80075568;
extern void *D_8007AFF8;

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x48, 0x4c, 0x58, 0x5c], gap at: 0x50. */
s32 func_8028633C(f32 arg0, s32 arg1) {
    f32 sp28[3];
    f32 sp38[3];
    s32 pad[1];
    s32 var_v0;

    func_8023A0DC(0, 0, 0.0f, sp28, D_8006A4FC + 0x34);
    sp28[0] += (*(f32 *)((s8 *)D_8006A4FC + 0x24));
    sp28[2] += (*(f32 *)((s8 *)D_8006A4FC + 0x2C));
    sp28[1] += (*(f32 *)((s8 *)D_8006A4FC + 0x28)) + *(f32 *)0x214F5C;
    func_8023A0DC(0, 0, 175.0f, sp38, D_8006A4FC + 0x34);
    sp38[0] += sp28[0];
    sp38[1] += sp28[1];
    sp38[2] += sp28[2];
    func_802403F8(sp28, sp38, 10.0f, 7);
    func_8026F8E8(sp28[0], sp28[1], sp28[2], sp38[0], sp38[1], sp38[2], 0xFF, 0, 0xFF);
    var_v0 = 0;
    if ((*(s32 *)&D_8006A588) == 1) {
        s32 temp;
        temp = *(s32 *)&D_8006A588;
        (*(s16 *)((s8 *)D_8007AFF8 + 0x94)) = (s16) temp;
        if (arg0 == 0.0f) {
            (*(s32 *)((s8 *)D_8007AFF8 + 0x44)) = (s32) ((*(s32 *)((s8 *)D_8007AFF8 + 0x44)) | 0x40);
            (*(f32 *)((s8 *)D_8007AFF8 + 0x70)) = (f32) (*(f32 *)((s8 *)D_80075568 + 0x24));
            (*(f32 *)((s8 *)D_8007AFF8 + 0x74)) = (f32) (*(f32 *)((s8 *)D_80075568 + 0x28));
            (*(f32 *)((s8 *)D_8007AFF8 + 0x78)) = (f32) (*(f32 *)((s8 *)D_80075568 + 0x2C));
            func_802776D8(6);
            return 1;
        }
        func_80273FB8();
        var_v0 = 1;
        /* Duplicate return node #4. Try simplifying control flow for better match */
        return var_v0;
    }
    return var_v0;
}
