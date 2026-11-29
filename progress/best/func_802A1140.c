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

f32 sqrtf(f32, f32);                        /* extern */
f32 func_8022EC3C(f32);                             /* extern */
void *func_80296BC0();
extern char D_80036CF8[];

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x10, 0x14, 0x18, 0x1c, 0x20, 0x24, 0x30, 0x34, 0x38, 0x3c], gap at: 0x28. */
void *func_802A1140(s32 arg0, void *arg1, f32 arg2, f32 arg3, f32 arg4, s32 arg5, f32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10) {
    f32 temp_fs0;
    f32 temp_fv0f;
    void *temp_v0;

    temp_v0 = func_80296BC0(arg0, arg1, D_80036CF8);
    if (temp_v0 != NULL) {
        do { M2C_FIELD(temp_v0, s8 *, 0x73) = 0; } while (0);
        do { M2C_FIELD(temp_v0, f32 *, 0x50) = arg4; } while (0);
        do { M2C_FIELD(temp_v0, f32 *, 0x54) = arg4; } while (0);
        { M2C_FIELD(temp_v0, f32 *, 0xC) = arg3; }
        { M2C_FIELD(temp_v0, f32 *, 0x58) = arg6; }
        { M2C_FIELD(temp_v0, s8 *, 0x68) = (s8) arg7; }
        { M2C_FIELD(temp_v0, s8 *, 0x69) = (s8) arg8; }
        do { M2C_FIELD(temp_v0, s8 *, 0x6A) = (s8) arg9; } while (0);
        do { M2C_FIELD(temp_v0, f32 *, 0x5C) = arg2; } while (0);
        do { M2C_FIELD(temp_v0, s32 *, 0x6C) = arg5; } while (0);
        do { M2C_FIELD(temp_v0, s32 *, 0x24) = 0; } while (0);
        do { M2C_FIELD(temp_v0, f32 *, 0x4C) = *(f32 *)(f32 *)0x215F48; } while (0);
        do { M2C_FIELD(temp_v0, s8 *, 0x72) = (s8) arg10; } while (0);
        temp_fs0 = -((sqrtf(M2C_FIELD(arg1, f32 *, 8), M2C_FIELD(arg1, f32 *, 0)) - *(f32 *)0x215F4C) * *(f32 *)0x215F50);
        temp_fv0f = func_8022EC3C(*(f32 *)0x215F54) + *(f32 *)0x215F58;
        if (temp_fs0 > 0.0f) {
            if (temp_fs0 != *(f32 *)0x215F5C) {
                do { M2C_FIELD(temp_v0, f32 *, 0x30) = temp_fv0f; } while (0);
            } else {
                goto block_7;
            }
        } else if (temp_fs0 <= *(f32 *)0x215F60) {
block_7:
            M2C_FIELD(temp_v0, f32 *, 0x30) = (f32) -temp_fv0f;
        } else {
            do { M2C_FIELD(temp_v0, f32 *, 0x30) = temp_fv0f; } while (0);
        }
    }
    return temp_v0;
}
