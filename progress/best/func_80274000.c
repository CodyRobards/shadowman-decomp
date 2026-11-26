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

f32 func_80272214();
f32 func_80272260();
s32 func_802776D8();
extern char D_212078[];
extern void *D_8007AFF8;

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x10, 0x14, 0x18, 0x28, 0x2c], gap at: 0x1c. */
s32 func_80274000(s32 arg0, f32 arg1, s32 arg2) {
    f32 temp_fs0;
    f32 temp_fv0;

    if (M2C_FIELD(D_8007AFF8, s16 *, 0x20) == -1) {
        if (M2C_FIELD(D_8007AFF8, u8 *, 0x3C) == 4) {
            temp_fs0 = *(f32 *)0x214144;
            if ((func_80272214(D_8007AFF8) == temp_fs0) && (func_80272214(*(void **)&arg1) != temp_fs0)) {
                temp_fv0 = func_80272260();
                if ((*(f32 *)0x214148 < temp_fv0) && (temp_fv0 < *(f32 *)0x21414C)) {
                    M2C_FIELD(D_8007AFF8, s32 *, 0x44) |= 0x40;
                    func_802776D8(arg2 & 0xFF);
                    M2C_FIELD(D_8007AFF8, u8 *, 0x54) = (u8) M2C_FIELD(((M2C_FIELD(D_8007AFF8, u8 *, 0x40) * 0x6C) + D_212078), u8 *, 0x44);
                    return 1;
                }
            }
        }
        /* Duplicate return node #8. Try simplifying control flow for better match */
        return 0;
    }
    return 0;
}
