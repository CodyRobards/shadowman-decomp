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

s32 func_80114D60(s32, s32, s32, s32 *);            /* extern */
s32 func_80115120(s32, s32, s32, s32 *, s32);       /* extern */
s32 func_802DC87C(void *, M2C_UNK *, u8, s16 *, u32, u16 *, s32); /* extern */
s32 func_802DE1B0(void *, s32, s32, M2C_UNK, s32, s32 *); /* extern */
s32 func_802DE974(void *, M2C_UNK *, M2C_UNK, u32); /* extern */
s32 func_802DECCC(void *);                          /* extern */
s32 func_802DED94(void *);                          /* extern */

s32 func_802DC650(void *arg0, s32 arg1, s32 arg2, M2C_UNK arg3, s32 arg4) {
    s32 sp127;
    s32 unksp123;
    s32 unksp142;
    M2C_UNK sp20;
    s32 sp120;
    s16 sp124;
    u8 sp126;
    s8 sp128;
    s16 sp12A;
    M2C_UNK sp12F;
    s32 sp140;
    s16 sp144;
    u16 sp146;
    M2C_UNK *var_v0_2;
    M2C_UNK *var_v0_3;
    s32 var_v0;
    s32 var_v1;
    s32 var_v1_2;
    u32 var_s0;
    u8 var_s1;
    u8 var_s3;

    sp144 = 0;
    if (arg1 & 0xFFFF) {
        var_v0 = 5;
        if (arg2 != 0) {
            var_v0 = 5;
            if (M2C_FIELD(arg0, s32 *, 0) & 1) {
                var_v0 = 2;
                if ((func_802DECCC(arg0) != 2) && ((M2C_FIELD(arg0, u8 *, 0x65) == 0) || (M2C_FIELD(arg0, u8 *, 0x65) = 0U, var_v0 = func_802DED94(arg0), (var_v0 == 0)))) {
                    var_v0 = func_802DE1B0(arg0, arg1 & 0xFFFF, arg2, arg3, arg4, &sp140);
                    if (var_v0 == 0) {
                        if (sp140 == -1) {
                            goto block_8;
                        }
                        var_v0 = func_80114D60(M2C_FIELD(arg0, s32 *, 4), M2C_FIELD(arg0, s32 *, 8), (M2C_FIELD(arg0, u16 *, 0x5E) + M2C_FIELD(&sp140, u16 *, 2)) & 0xFFFF, &sp120);
                        if (var_v0 == 0) {
                            var_s1 = sp127;
                            var_s3 = sp126;
                            var_s0 = var_s3 & 0xFF;
                            if (var_s0 < (u8) M2C_FIELD(arg0, u8 *, 0x64)) {
loop_12:
                                var_v0 = func_802DE974(arg0, &sp20, 0, var_s0);
                                if (var_v0 == 0) {
                                    var_v0 = func_802DC87C(arg0, &sp20, var_s1, &sp144, var_s0, &sp146, 1);
                                    if (var_v0 == 0) {
                                        var_v0 = func_802DE974(arg0, &sp20, 1, var_s0);
                                        if (var_v0 == 0) {
                                            if ((sp146 == 1) || (var_s3 = (u8) sp146, var_s1 = M2C_FIELD(&sp146, u8 *, 1), var_s0 = var_s3 & 0xFF, ((var_s0 < (u8) M2C_FIELD(arg0, u8 *, 0x64)) == 0))) {
                                                var_v1 = 0xF;
                                                if (var_s3 >= (u8) M2C_FIELD(arg0, u8 *, 0x64)) {
                                                    goto block_18;
                                                }
                                                var_v0_2 = &sp12F;
                                                sp120 = 0;
                                                sp124 = 0;
                                                sp126 = 0;
                                                sp12A = 0;
                                                do {
                                                    M2C_FIELD(var_v0_2, s8 *, 0x10) = 0;
                                                    var_v1 -= 1;
                                                    var_v0_2 -= 1;
                                                } while (var_v1 >= 0);
                                                var_v1_2 = 3;
                                                var_v0_3 = &unksp123;
                                                do {
                                                    M2C_FIELD(var_v0_3, s8 *, 0xC) = 0;
                                                    var_v1_2 -= 1;
                                                    var_v0_3 -= 1;
                                                } while (var_v1_2 >= 0);
                                                sp128 = 0;
                                                var_v0 = func_80115120(M2C_FIELD(arg0, s32 *, 4), M2C_FIELD(arg0, s32 *, 8), (M2C_FIELD(arg0, u16 *, 0x5E) + unksp142) & 0xFFFF, &sp120, 0);
                                                /* Duplicate return node #24. Try simplifying control flow for better match */
                                                return var_v0;
                                            }
                                            goto loop_12;
                                        }
                                    }
                                }
                                /* Duplicate return node #24. Try simplifying control flow for better match */
                                return var_v0;
                            }
block_18:
                            return 3;
                        }
                        /* Duplicate return node #24. Try simplifying control flow for better match */
                        return var_v0;
                    }
                }
            }
        }
        return var_v0;
    }
block_8:
    return 5;
}
