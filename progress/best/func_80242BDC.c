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

s32 func_80231D44(f32, f32, M2C_UNK *, s32, void *); /* extern */
f32 func_80236970(M2C_UNK *, f32 *, s32);           /* extern */
M2C_UNK func_802457C8(M2C_UNK *);                   /* extern */
extern s32 D_8002D480;
extern s32 D_8002D484;
extern s32 D_8005EA0C;
extern M2C_UNK D_8006A9D8;
extern M2C_UNK D_800707A8;
extern M2C_UNK D_80075568;
extern M2C_UNK D_8007558C;

void func_80242BDC(void) {
    f32 sp10;
    f32 sp14;
    f32 sp18;
    M2C_UNK *var_s3;
    s16 temp_v1;
    s32 temp_s0;
    s32 temp_v1_2;
    s32 var_a0;
    s32 var_a1;
    s32 var_s2;
    s32 var_s5;
    s32 var_v0;
    void *temp_s1;
    void *temp_s4;
    void *temp_v0;

    var_s5 = 0;
    if (D_8002D484 > 0) {
        var_s3 = &D_8006A9D8;
        do {
            temp_s1 = M2C_FIELD(var_s3, M2C_UNK **, 0x10);
            temp_s4 = M2C_FIELD(var_s3, M2C_UNK **, 0xC);
            if ((temp_s1 != NULL) && (temp_s4 != NULL) && (M2C_FIELD(temp_s1, s32 *, 4) != 0x7F)) {
                temp_v1 = M2C_FIELD(temp_s4, s16 *, 0x7A);
                if (temp_v1 == 0x7F) {
                    if (!(M2C_FIELD(temp_s1, s32 *, 0) & 0x20)) {
                        M2C_FIELD(temp_s1, s32 *, 4) = (s32) temp_v1;
                        goto block_35;
                    }
                    var_s3 += 0x50;
                } else {
                    M2C_FIELD(M2C_FIELD(temp_s4, M2C_UNK **, 0x84), s16 *, 0x14) = 0;
                    if (M2C_FIELD(temp_s1, s32 *, 0xC) == D_8005EA0C) {
                        if (M2C_FIELD(temp_s1, s32 *, 0) & 1) {
                            sp10 = M2C_FIELD(temp_s1, f32 *, 0x28);
                            sp14 = M2C_FIELD(temp_s1, f32 *, 0x2C);
                            sp18 = M2C_FIELD(temp_s1, f32 *, 0x30);
                            var_s2 = (s32) func_80236970(&D_8007558C, &sp10, M2C_FIELD(temp_s1, s32 *, 0x34));
                        } else {
                            var_s2 = func_80231D44(M2C_FIELD(&D_80075568, f32 *, 0x24), M2C_FIELD(&D_80075568, f32 *, 0x28) - *(f32 *)0x2027F0, &D_8007558C, M2C_FIELD(&D_80075568, s32 *, 0x2C), temp_s1 + 0x10);
                        }
                        temp_s0 = M2C_FIELD(temp_s1, s32 *, 4);
                        if (temp_s0 != 1) {
                            if (temp_s0 != 0) {
                                if (temp_s0 != 2) {
                                    var_s3 += 0x50;
                                } else {
                                    goto block_33;
                                }
                            } else {
                                if (var_s2 != 0) {
                                    var_a0 = 0;
                                    if (M2C_FIELD(temp_s1, s32 (**)(M2C_UNK *), 0x40)(var_s3) != 0) {
                                        M2C_FIELD(temp_s1, s32 *, 4) = 1;
                                        if (!(M2C_FIELD(temp_s1, s32 *, 0) & 0x80)) {
                                            temp_v0 = M2C_FIELD(temp_s4, M2C_UNK **, 0x88);
                                            if (temp_v0 != NULL) {
                                                var_v0 = 0;
                                                if (M2C_FIELD(temp_v0, s16 *, 0x14) == 0xD9) {
                                                    goto block_23;
                                                }
                                            } else {
                                                goto block_24;
                                            }
                                        } else {
block_23:
                                            var_a0 = 1;
block_24:
                                            var_v0 = var_a0;
                                        }
                                        if ((var_v0 != 0) && (M2C_FIELD(var_s3, s32 *, 8) == 0)) {
                                            func_802457C8(var_s3);
                                            M2C_FIELD(var_s3, s32 *, 8) = 1;
                                        }
                                    }
                                }
                                goto block_35;
                            }
                        } else {
                            if (M2C_FIELD(var_s3, s32 *, 8) == 0) {
                                func_802457C8(var_s3);
                                M2C_FIELD(var_s3, s32 *, 8) = temp_s0;
                            }
                            if (var_s2 == 0) {
                                M2C_FIELD(temp_s1, s32 *, 4) = 2;
block_33:
                                if (M2C_FIELD(temp_s1, s32 *, 0) & 0x20) {
                                    M2C_FIELD(temp_s1, s32 *, 4) = 0;
                                }
                            }
                            goto block_35;
                        }
                    } else {
                        goto block_35;
                    }
                }
            } else {
block_35:
                var_s3 += 0x50;
            }
            var_s5 += 1;
        } while (var_s5 < D_8002D484);
    }
    var_a1 = 0;
    if (D_8002D480 > 0) {
        do {
            temp_v1_2 = M2C_FIELD(((M2C_UNK *)((u8 *)&D_800707A8 + var_a1 * 92)), s32 *, 0);
            if (temp_v1_2 & 0x80) {
                M2C_FIELD(((M2C_UNK *)((u8 *)&D_800707A8 + var_a1 * 92)), s32 *, 4) = (s32) (((temp_v1_2 & 0x20) == 0) * 2);
            }
            var_a1 += 1;
        } while (var_a1 < D_8002D480);
    }
}
