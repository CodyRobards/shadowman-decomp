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

M2C_UNK func_8023A0DC(M2C_UNK, M2C_UNK, M2C_UNK, f32 *, void *); /* extern */
M2C_UNK func_802403F8(f32 *, f32 *, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_8026F8E8(f32, f32, f32, f32, f32, f32, s32, s32, s32); /* extern */
M2C_UNK func_80273FB8(s32);                         /* extern */
M2C_UNK func_802776D8(M2C_UNK);                     /* extern */
extern void *D_8006A4FC;
extern s32 D_8006A588;
extern M2C_UNK D_80075568;
extern void *D_8007AFF8;

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x48, 0x4c, 0x58, 0x5c], gap at: 0x50. */
s32 func_8028633C(f32 arg0) {
    f32 sp28;
    f32 sp2C;
    f32 sp30;
    f32 sp38;
    f32 sp3C;
    f32 sp40;
    s32 var_v0;

    func_8023A0DC(0, 0, 0, &sp28, D_8006A4FC + 0x34);
    sp28 += M2C_FIELD(D_8006A4FC, f32 *, 0x24);
    sp30 += M2C_FIELD(D_8006A4FC, f32 *, 0x2C);
    sp2C += M2C_FIELD(D_8006A4FC, f32 *, 0x28) + *(f32 *)0x214F5C;
    func_8023A0DC(0, 0, 0x432F0000, &sp38, D_8006A4FC + 0x34);
    sp38 += sp28;
    sp3C += sp2C;
    sp40 += sp30;
    func_802403F8(&sp28, &sp38, 0x41200000, 7);
    func_8026F8E8(sp28, sp2C, sp30, sp38, sp3C, sp40, 0xFF, 0, 0xFF);
    var_v0 = 0;
    if (D_8006A588 == 1) {
        M2C_FIELD(D_8007AFF8, s16 *, 0x94) = (s16) D_8006A588;
        if (arg0 == 0.0f) {
            M2C_FIELD(D_8007AFF8, s32 *, 0x44) = (s32) (M2C_FIELD(D_8007AFF8, s32 *, 0x44) | 0x40);
            M2C_FIELD(D_8007AFF8, f32 *, 0x70) = (f32) M2C_FIELD(&D_80075568, f32 *, 0x24);
            M2C_FIELD(D_8007AFF8, f32 *, 0x74) = (f32) M2C_FIELD(&D_80075568, f32 *, 0x28);
            M2C_FIELD(D_8007AFF8, f32 *, 0x78) = (f32) M2C_FIELD(&D_80075568, f32 *, 0x2C);
            func_802776D8(6);
            return 1;
        }
        func_80273FB8(D_8006A588);
        var_v0 = 1;
        /* Duplicate return node #4. Try simplifying control flow for better match */
        return var_v0;
    }
    return var_v0;
}
