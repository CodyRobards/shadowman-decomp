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
s32 func_801032F0(f32, s32 *, s16);             /* extern */
s32 func_801186D0();
s16 func_80221788();
s32 func_80221CE8(u8 *, s32 *, s16, s16, s32, s32, f32, f32); /* extern */
f32 func_802296C4();
f32 func_8022A308();
s32 func_8022A358();
extern char D_201E28[];
extern char D_201E30[];
extern u16 D_8002C110;
extern char D_8002D180[];
extern u8 D_8005E6C0;
extern char D_8007DB78[];

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x138, 0x13c, 0x140, 0x144, 0x148, 0x14c, 0x150, 0x154, 0x158, 0x15c, 0x168, 0x16c], gap at: 0x160. */
void func_8022A3B4(s32 arg0, u16 arg1, u16 arg2, void *arg3, s32 arg4, s32 arg5) {
    s32 sp20;
    u8 sp120;
    u8 sp121;
    u8 sp122;
    u8 sp123;
    f32 sp128;
    f32 sp12C;
    u16 sp136;
    s32 *var_a1;
    s32 *var_s0;
    f32 temp_fs0;
    f32 temp_fs0f;
    f32 temp_fv0;
    f32 temp_fv0_2;
    f32 var_fa0;
    s16 temp_a1;
    s16 var_a2_2;
    s32 temp_a3;
    s32 temp_v1_2;
    s32 var_a2;
    s32 var_a3;
    u16 temp_a0;
    u16 temp_v1;
    u16 temp_v1_3;
    u16 var_s1;
    u16 var_s4;
    u16 var_s5;
    u16 var_s7;
    u16 var_v0;
    u8 *temp_s3;
    void *temp_s0;
    void *var_s2;

    var_s2 = arg3;
    var_s7 = arg1;
    var_s5 = arg2;
    sp136 = (u16) arg5;
    func_8022A358(arg0, (s16) arg5, &sp128, &sp12C);
    temp_fs0f = func_8022A308(arg0, (s16) arg5);
    if (var_s2 != NULL) {
        temp_fs0 = *(f32 *)0x201E38;
        do {
            temp_a0 = M2C_FIELD(var_s2, u16 *, 0x1E);
            temp_s3 = *((M2C_FIELD(var_s2, s16 *, 0x20) * 4) + D_8002D180);
            if (temp_a0 & 1) {
                var_s1 = M2C_FIELD(var_s2, u16 *, 0x18);
                var_s4 = M2C_FIELD(var_s2, u16 *, 0x1A);
            } else {
                var_s1 = var_s7;
                if (temp_a0 & 0x10) {
                    var_s1 = M2C_FIELD(var_s2, u16 *, 0x18);
                    var_s5 = M2C_FIELD(var_s2, u16 *, 0x1A);
                    var_s7 = var_s1;
                }
                var_s4 = var_s5;
            }
            sp120 = M2C_UNALIGNED32(M2C_FIELD(var_s2, s32 *, 0x22));
            if (var_s2 != arg4) {
                sp123 = 0x5A;
                if (M2C_FIELD(var_s2, u16 *, 0x1E) & 0x80) {
                    sp120 = (u8) (sp120 >> 1);
                    sp122 = (u8) (sp122 >> 1);
                    sp121 = (u8) (sp121 >> 1);
                }
            }
            if ((sp136 << 0x10) != 0) {
                temp_fv0 = (f32) sp123 * temp_fs0f;
                if (temp_fs0 <= temp_fv0) {
                    sp123 = (s32) (temp_fv0 - temp_fs0) | 0x80000000;
                } else {
                    sp123 = (u8) (s32) temp_fv0;
                }
            }
            temp_s0 = M2C_FIELD(var_s2, s32 **, 0x28);
            if (temp_s0 != NULL) {
                temp_v1 = M2C_FIELD(temp_s0, u16 *, 8);
                var_fa0 = func_802296C4(temp_s0);
                if (temp_v1 & 4) {
                    temp_fv0_2 = M2C_FIELD(temp_s0, f32 *, 0x14);
                    var_fa0 = (var_fa0 - temp_fv0_2) * (*(f32 *)0x201E3C / (M2C_FIELD(temp_s0, f32 *, 0x10) - temp_fv0_2));
                } else if (temp_v1 & 8) {
                    temp_v1_2 = (s32) var_fa0;
                    var_fa0 = 0.0f;
                    if (temp_v1_2 & (s32) M2C_FIELD(temp_s0, f32 *, 0xC)) {
                        var_fa0 = *(f32 *)0x201E40;
                    }
                }
                temp_a3 = M2C_FIELD(temp_s0, s32 *, 0x18);
                if (temp_a3 != 0) {
                    if (M2C_FIELD(temp_s0, u16 *, 8) & 0x20) {
                        var_a2 = *(s32 *)(var_s2 + (D_8007DC06 * 4));
                        var_a3 = *(s32 *)(((((s32) var_fa0 * 6) + D_8007DC06) * 4) + temp_a3);
                        var_a1 = D_201E28;
                    } else {
                        var_a3 = *(s32 *)(((s32) var_fa0 * 4) + temp_a3);
                        var_a2 = *(s32 *)(var_s2 + (D_8007DC06 * 4));
                        var_a1 = D_201E28;
                    }
                } else {
                    temp_a1 = M2C_FIELD(temp_s0, s16 *, 0xA);
                    if (temp_a1 != 0) {
                        var_a1 = D_201E28;
                        var_a2 = *(s32 *)(var_s2 + (D_8007DC06 * 4));
                        var_a3 = func_801032F0(var_fa0, &sp20, temp_a1);
                    } else {
                        var_a1 = D_201E30;
                        var_a2 = *(s32 *)(var_s2 + (D_8007DC06 * 4));
                        var_a3 = (s32) var_fa0;
                    }
                }
                func_801186D0(&sp20, var_a1, var_a2, var_a3);
                var_s0 = &sp20;
            } else {
                var_s0 = *(s32 *)(var_s2 + (D_8007DC06 * 4));
            }
            if (!(M2C_FIELD(var_s2, u16 *, 0x1E) & 0x100) || (D_8005E6C0 != 0)) {
                temp_v1_3 = M2C_FIELD(var_s2, u16 *, 0x1C);
                if (temp_v1_3 & 4) {
                    if (!(temp_v1_3 & 1)) {
                        if (temp_v1_3 & 2) {
                            var_s1 -= func_80221788(temp_s3, *(s32 *)(var_s2 + (D_8007DC06 * 4)));
                        }
                    } else {
                        var_s1 = (u16) ((u32) (D_8002C110 - func_80221788(temp_s3, *(s32 *)(var_s2 + (D_8007DC06 * 4)))) >> 1);
                    }
                    var_a2_2 = (s16) var_s1;
                    var_v0 = M2C_FIELD(var_s2, u16 *, 0x1C) & 0xFFFC;
                } else {
                    var_v0 = M2C_FIELD(var_s2, u16 *, 0x1C);
                    var_a2_2 = (s16) var_s1;
                }
                func_80221CE8(temp_s3, var_s0, var_a2_2, (s16) var_s4, (s32) var_v0, M2C_UNALIGNED32(sp120), sp128, sp12C);
            }
            var_s2 = M2C_FIELD(var_s2, s32 **, 0x34);
            var_s5 += *temp_s3 & 0x7F;
        } while (var_s2 != NULL);
    }
}
