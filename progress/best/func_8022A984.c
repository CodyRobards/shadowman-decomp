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

extern unsigned char D_8007DC06;
s32 func_80221A50(u8 *, s32, s16, s16, s32, s32, f32, f32, s32); /* extern */
s32 func_80221CE8(u8 *, s32, s16, s16, s32, s32, f32, f32); /* extern */
f32 func_8022A308();
s32 func_8022A358();
extern char D_8002D180[];
extern char D_8007DB78[];

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x38, 0x3c, 0x40, 0x44, 0x48, 0x4c, 0x50, 0x54, 0x58, 0x68, 0x6c], gap at: 0x5c. */
void func_8022A984(s32 arg0, void *arg1, s16 arg2) {
    s32 sp28;
    u8 sp2B;
    f32 sp30;
    f32 sp34;
    f32 temp_fs0;
    f32 temp_fs0f;
    f32 temp_fv0;
    u16 var_s0;
    u16 var_s3;
    u8 *temp_s2;
    void *var_s1;

    var_s1 = arg1;
    if (var_s1 != NULL) {
        func_8022A358(arg0, arg2, &sp30, &sp34);
        temp_fs0f = func_8022A308(arg0, arg2);
        var_s3 = M2C_FIELD(var_s1, u16 *, 0x18);
        var_s0 = M2C_FIELD(var_s1, u16 *, 0x1A);
        temp_fs0 = *(f32 *)0x201E44;
        do {
            temp_s2 = *((M2C_FIELD(var_s1, s8 *, 0x1D) * 4) + D_8002D180);
            sp28 = M2C_UNALIGNED32(M2C_FIELD(var_s1, s32 *, 0x20));
            if (arg2 != 0) {
                temp_fv0 = (f32) sp2B * temp_fs0f;
                if (temp_fs0 <= temp_fv0) {
                    sp2B = (s32) (temp_fv0 - temp_fs0) | 0x80000000;
                } else {
                    sp2B = (u8) (s32) temp_fv0;
                }
            }
            if (M2C_FIELD(var_s1, s32 *, 0x18) != 0) {
                var_s3 = (u16) M2C_FIELD(var_s1, s32 *, 0x18);
                var_s0 = M2C_FIELD(var_s1, u16 *, 0x1A);
            }
            if (M2C_FIELD(var_s1, u16 *, 0x1E) != 0) {
                func_80221A50(temp_s2, *(s32 *)(var_s1 + (D_8007DC06 * 4)), (s16) var_s3, (s16) var_s0, (s32) M2C_FIELD(var_s1, u8 *, 0x1C), M2C_UNALIGNED32(sp28), sp30, sp34, (s32) (s16) M2C_FIELD(var_s1, u16 *, 0x1E));
            } else {
                func_80221CE8(temp_s2, *(s32 *)(var_s1 + (D_8007DC06 * 4)), (s16) var_s3, (s16) var_s0, (s32) M2C_FIELD(var_s1, u8 *, 0x1C), M2C_UNALIGNED32(sp28), sp30, sp34);
            }
            var_s1 = M2C_FIELD(var_s1, s32 **, 0x24);
            var_s0 += *temp_s2 & 0x7F;
        } while (var_s1 != NULL);
    }
}
