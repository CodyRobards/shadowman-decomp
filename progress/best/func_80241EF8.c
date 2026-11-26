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

extern M2C_UNK D_80052770;
extern M2C_UNK D_8006A710;
extern M2C_UNK D_8006A820;
extern u8 D_8006A920;
extern f32 D_80074BC0;

void func_80241EF8(void) {
    s32 temp_a0;
    s32 temp_a3;
    s32 temp_a3_2;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 var_a0;
    s32 var_a1;
    s32 var_a1_2;
    s32 var_t0;
    s32 var_t2;
    u16 temp_v0_2;
    u16 temp_v0_3;
    u16 temp_v1;
    u16 temp_v1_4;
    u8 *var_a2;
    u8 *var_t1;
    u8 temp_v0;
    u8 temp_v0_4;

    var_t1 = &D_8006A920;
    var_t2 = 0;
    var_a2 = &D_8006A920 + 1;
    do {
        var_t0 = M2C_FIELD(&D_80052770, s32 *, 4);
        if (var_t0 != 0) {
            do {
                if ((*var_t1 != 0) && (temp_v1 = M2C_FIELD(var_a2, u16 *, 5), M2C_FIELD(var_a2, u16 *, 5) = (u16) (temp_v1 - 1), (temp_v1 & 0x8000))) {
                    M2C_FIELD(var_a2, u16 *, 5) = (u16) M2C_FIELD(var_a2, u16 *, 3);
                    if (M2C_FIELD(var_a2, u8 *, 2) == 0) {
                        var_a1 = 0;
                        temp_a3 = (M2C_FIELD(var_a2, u8 *, 1) - M2C_FIELD(var_a2, u8 *, 0)) + 1;
                        M2C_FIELD(var_a2, u16 *, 9) = (u16) (M2C_FIELD(var_a2, u16 *, 9) + 1);
                        if (temp_a3 > 0) {
                            do {
                                temp_a0 = (s32) (var_a1 + (s16) M2C_FIELD(var_a2, u16 *, 9)) % temp_a3;
                                temp_v0 = M2C_FIELD(var_a2, u8 *, 0);
                                temp_v1_2 = var_a1 + temp_v0;
                                var_a1 += 1;
                                *(s32 *)(temp_v1_2 + &D_8006A820) = temp_v0 + temp_a0;
                            } while (var_a1 < temp_a3);
                            var_t0 -= 1;
                        } else {
                            goto block_20;
                        }
                    } else {
                        temp_a3_2 = M2C_FIELD(var_a2, u8 *, 1) - M2C_FIELD(var_a2, u8 *, 0);
                        if (M2C_FIELD(var_a2, s16 *, 7) != 0) {
                            temp_v0_2 = M2C_FIELD(var_a2, u16 *, 9) + 1;
                            M2C_FIELD(var_a2, u16 *, 9) = temp_v0_2;
                            if ((s16) temp_v0_2 >= temp_a3_2) {
                                M2C_FIELD(var_a2, s16 *, 7) = 0;
                                goto block_15;
                            }
                            var_a1_2 = 0;
                        } else {
                            temp_v0_3 = M2C_FIELD(var_a2, u16 *, 9) - 1;
                            M2C_FIELD(var_a2, u16 *, 9) = temp_v0_3;
                            var_a1_2 = 0;
                            if ((temp_v0_3 << 0x10) <= 0) {
                                M2C_FIELD(var_a2, s16 *, 7) = 1;
block_15:
                                var_a1_2 = 0;
                            }
                        }
                        if (temp_a3_2 >= 0) {
                            __repair_rows: {
                                var_a0 = (s16) M2C_FIELD(var_a2, u16 *, 9) + var_a1_2;
                                if (temp_a3_2 < var_a0) {
                                    var_a0 = temp_a3_2 - (var_a0 - temp_a3_2);
                                }
                                temp_v0_4 = M2C_FIELD(var_a2, u8 *, 0);
                                temp_v1_3 = var_a1_2 + temp_v0_4;
                                var_a1_2 += 1;
                                *(s32 *)(temp_v1_3 + &D_8006A820) = temp_v0_4 + var_a0;
                            }
if (temp_a3_2 >= var_a1_2) goto __repair_rows;
                        }
                        goto block_20;
                    }
                } else {
block_20:
                    var_t0 -= 1;
                }
            } while (var_t0 != 0);
        }
        var_a2 += 0xC;
        var_t2 += 1;
        var_t1 += 0xC;
    } while (var_t2 < 8);
    temp_v1_4 = M2C_FIELD(&D_8006A710, u16 *, 0) - (M2C_FIELD(&D_80052770, s32 *, 4) * 8);
    M2C_FIELD(&D_8006A710, u16 *, 0) = temp_v1_4;
    if (temp_v1_4 & 0x8000) {
        M2C_FIELD(&D_8006A710, u16 *, 0) = (u16) (temp_v1_4 + 0x1000);
    }
    M2C_FIELD(&D_8006A710, f32 *, 4) = (f32) (M2C_FIELD(&D_8006A710, f32 *, 4) + (D_80074BC0 * *(f32 *)0x2027B0));
    M2C_FIELD(&D_8006A710, f32 *, 8) = (f32) (M2C_FIELD(&D_8006A710, f32 *, 8) + (D_80074BC0 * *(f32 *)0x2027B4));
}
