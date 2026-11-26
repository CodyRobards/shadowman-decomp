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

s32 func_8023A048();
extern void *D_8005EA2C;
extern s32 D_800619D8;

s32 func_802250C4(s32 arg0, void *arg1, u16 *arg2, s32 arg3, s32 arg4, u8 arg5) {
    f32 sp10;
    s32 sp14;
    s32 sp18;
    s16 var_v0_7;
    s32 var_a0;
    s32 var_a0_3;
    s32 var_a1;
    s32 var_a1_2;
    s32 var_s1;
    s32 var_s2;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_3;
    s32 var_v0_5;
    char *var_s0;
    char *var_v1;
    char *var_v1_2;
    u16 var_v0_4;
    u16 var_v0_6;
    u8 temp_a2;
    u8 temp_a2_2;
    void *temp_v1;
    void *temp_v1_2;
    void *var_a0_2;
    void *var_a3;
    void *var_a3_2;

    var_s0 = arg2;
    var_s1 = arg3;
    var_s2 = 0;
    if (arg4 & 1) {
        if (arg4 & 2) {
            func_8023A048(D_8005EA2C, &sp10, arg0 + 0x34);
            var_v0_2 = arg5 & 0xFF;
        } else {
            sp10 = M2C_FIELD(D_8005EA2C, f32 *, 0x30);
            sp14 = M2C_FIELD(D_8005EA2C, s32 *, 0x34);
            sp18 = M2C_FIELD(D_8005EA2C, s32 *, 0x38);
            var_v0_2 = arg5 & 0xFF;
        }
        if (var_v0_2 != 0) {
            if (var_s1 != 0) {
                var_a3 = var_s0 + 6;
                do {
                    if (!(M2C_FIELD(var_a3, u8 *, -5) & 4)) {
                        temp_v1 = M2C_FIELD(arg1, s32 *, 0x1C) + (M2C_FIELD(var_a3, u16 *, 2) * 0x10);
                        var_v0_3 = 1;
                        if (((M2C_FIELD(temp_v1, f32 *, 0) * sp10) + (M2C_FIELD(temp_v1, f32 *, 4) * M2C_FIELD(&sp10, f32 *, 4)) + (M2C_FIELD(temp_v1, f32 *, 8) * M2C_FIELD(&sp10, f32 *, 8)) + M2C_FIELD(temp_v1, f32 *, 0xC)) < 0.0f) {
                            var_v0_3 = 0;
                        }
                        var_a1 = 0xFF;
                        if (var_v0_3 != 0) {
                            var_v0_4 = *(u16 *)var_s0 & 0xFF7F;
                        } else {
                            var_a0 = 0;
                            temp_a2 = (u8) *(u16 *)var_s0;
                            var_v1 = M2C_FIELD(arg1, s32 *, 0x20) + (M2C_FIELD(var_a3, u16 *, 0) * 6);
                            if (temp_a2 != 0) {
                                do {
                                    var_a0 += 1;
                                    var_a1 &= M2C_FIELD(((*(u16 *)var_v1 * 0x10) + D_800619D8), s32 *, 0xC);
                                    var_v1 += 6;
                                } while (var_a0 < (s32) temp_a2);
                            }
                            if (var_a1 != 0) {
                                var_v0_4 = *(u16 *)var_s0 & 0xFF7F;
                            } else {
                                var_s2 += (u8) *(u16 *)var_s0;
                                var_v0_4 = *(u16 *)var_s0 | 0x80;
                            }
                        }
                        *(u16 *)var_s0 = var_v0_4;
                    }
                    var_s1 -= 1;
                    var_a3 += 0x12;
                    var_s0 += 0x12;
                } while (var_s1 != 0);
                return var_s2;
            }
            goto block_45;
        }
        if (var_s1 != 0) {
            var_a0_2 = var_s0 + 8;
            do {
                if (!(M2C_FIELD(var_a0_2, u8 *, -7) & 4)) {
                    temp_v1_2 = M2C_FIELD(arg1, s32 *, 0x1C) + (M2C_FIELD(var_a0_2, u16 *, 0) * 0x10);
                    var_v0_5 = 1;
                    if (((M2C_FIELD(temp_v1_2, f32 *, 0) * sp10) + (M2C_FIELD(temp_v1_2, f32 *, 4) * M2C_FIELD(&sp10, f32 *, 4)) + (M2C_FIELD(temp_v1_2, f32 *, 8) * M2C_FIELD(&sp10, f32 *, 8)) + M2C_FIELD(temp_v1_2, f32 *, 0xC)) < 0.0f) {
                        var_v0_5 = 0;
                    }
                    if (var_v0_5 != 0) {
                        var_v0_6 = *(u16 *)var_s0 & 0xFF7F;
                    } else {
                        var_s2 += (u8) *(u16 *)var_s0;
                        var_v0_6 = *(u16 *)var_s0 | 0x80;
                    }
                    *(u16 *)var_s0 = var_v0_6;
                }
                var_s1 -= 1;
                var_a0_2 += 0x12;
                var_s0 += 0x12;
            } while (var_s1 != 0);
            return var_s2;
        }
        goto block_45;
    }
    if (arg5 & 0xFF) {
        if (var_s1 != 0) {
            var_a3_2 = var_s0 + 6;
            do {
                if (!(M2C_FIELD(var_a3_2, u8 *, -5) & 4)) {
                    var_a1_2 = 0xFF;
                    var_a0_3 = 0;
                    temp_a2_2 = *(u16 *)var_s0;
                    var_v1_2 = M2C_FIELD(arg1, s32 *, 0x20) + (M2C_FIELD(var_a3_2, u16 *, 0) * 6);
                    if (temp_a2_2 != 0) {
                        do {
                            var_a0_3 += 1;
                            var_a1_2 &= M2C_FIELD(((*(u16 *)var_v1_2 * 0x10) + D_800619D8), s32 *, 0xC);
                            var_v1_2 += 6;
                        } while (var_a0_3 < (s32) temp_a2_2);
                    }
                    if (var_a1_2 != 0) {
                        var_v0_7 = (u16) *(u16 *)var_s0 & 0xFF7F;
                    } else {
                        var_s2 += *(u16 *)var_s0;
                        var_v0_7 = (u16) *(u16 *)var_s0 | 0x80;
                    }
                    *(u16 *)var_s0 = var_v0_7;
                }
                var_s1 -= 1;
                var_a3_2 += 0x12;
                var_s0 += 0x12;
            } while (var_s1 != 0);
            return var_s2;
        }
        goto block_45;
    }
    var_v0 = 0;
    if (var_s1 != 0) {
        do {
            var_s1 -= 1;
            var_s2 += *(u16 *)var_s0;
            *(u16 *)var_s0 = (u16) *(u16 *)var_s0 | 0x80;
            var_s0 += 0x12;
        } while (var_s1 != 0);
block_45:
        var_v0 = var_s2;
    }
    return var_v0;
}
