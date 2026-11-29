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

extern char D_80056A00[];
extern s32 D_80058E60;

void *func_8021F1FC(void *arg0, void *arg1) {
    s32 temp_a0_3;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 var_a1;
    s32 var_v1;
    s32 var_v1_2;
    u8 temp_v0;
    void *temp_a0;
    void *temp_a0_2;
    void *var_a2;
    void *var_a3;
    void *var_t0;
    void *var_t1;

    var_t1 = (M2C_FIELD(arg1, u16 *, 2) * 0x18) + D_80056A00;
    if (var_t1 != NULL) {
        var_t0 = arg0;
        var_a2 = arg0 - 4;
        do {
            if (M2C_FIELD(var_t1, u8 *, 0) == 1) {
                if (M2C_FIELD(var_t1, s32 *, 8) != 0) {
                    var_a2 += 8;
                    if (D_80058E60 != M2C_FIELD(var_t1, s32 *, 0xC)) {
                        if (D_80058E60 != 0) {
                            var_t0 += 8;
                            M2C_FIELD(var_a2, s32 *, -4) = 0xD8380002;
                            M2C_FIELD(var_a2, s32 *, 0) = 0x40;
                            var_a2 += 8;
                        }
                        temp_a0 = var_t0;
                        var_t0 += 8;
                        var_v1 = 0xDA380000;
                        if (M2C_FIELD(var_t1, u8 *, 0x11) & 1) {
                            var_v1 = 0xDA380002;
                        }
                        M2C_FIELD(temp_a0, s32 *, 0) = var_v1;
                        M2C_FIELD(temp_a0, s32 *, 4) = (s32) M2C_FIELD(var_t1, s32 *, 0xC);
                        D_80058E60 = M2C_FIELD(var_t1, s32 *, 0xC);
                        var_a2 += 8;
                    }
                    M2C_FIELD(var_a2, s32 *, -4) = 0xDE000000;
                    var_t0 += 8;
                    M2C_FIELD(var_a2, s32 *, 0) = (s32) M2C_FIELD(var_t1, s32 *, 8);
                } else {
                    temp_v1 = M2C_FIELD(var_t1, s32 *, 0xC);
                    if (temp_v1 != 0) {
                        var_a2 += 8;
                        if (D_80058E60 != temp_v1) {
                            if (D_80058E60 != 0) {
                                var_t0 += 8;
                                M2C_FIELD(var_a2, s32 *, -4) = 0xD8380002;
                                M2C_FIELD(var_a2, s32 *, 0) = 0x40;
                                var_a2 += 8;
                            }
                            temp_a0_2 = var_t0;
                            var_t0 += 8;
                            var_v1_2 = 0xDA380000;
                            if (M2C_FIELD(var_t1, u8 *, 0x11) & 1) {
                                var_v1_2 = 0xDA380002;
                            }
                            M2C_FIELD(temp_a0_2, s32 *, 0) = var_v1_2;
                            M2C_FIELD(temp_a0_2, s32 *, 4) = (s32) M2C_FIELD(var_t1, s32 *, 0xC);
                            D_80058E60 = M2C_FIELD(var_t1, s32 *, 0xC);
                            goto block_20;
                        }
                    } else {
                        var_a2 += 8;
                        if (D_80058E60 != 0) {
                            var_t0 += 8;
                            M2C_FIELD(var_a2, s32 *, -4) = 0xD8380002;
                            M2C_FIELD(var_a2, s32 *, 0) = 0x40;
                            D_80058E60 = 0;
block_20:
                            var_a2 += 8;
                        }
                    }
                    temp_v0 = M2C_FIELD(var_t1, u8 *, 0x10);
                    M2C_FIELD(var_a2, s32 *, -4) = (s32) ((temp_v0 << 0xC) | (((temp_v0 & 0x7F) * 2) | 0x01000000));
                    var_t0 += 8;
                    M2C_FIELD(var_a2, s32 *, 0) = (s32) M2C_FIELD(var_t1, s32 *, 4);
                    var_a1 = 0;
                    if ((M2C_FIELD(var_t1, u8 *, 0x10) - 4) >= 0) {
                        var_a3 = var_t0 - 4;
                        do {
                            var_a3 += 8;
                            var_a2 += 8;
                            temp_a0_3 = var_a1 + 2;
                            temp_v1_2 = (temp_a0_3 * 2) & 0xFF;
                            M2C_FIELD(var_a3, s32 *, -4) = (s32) ((((var_a1 + 1) << 9) & 0xFE00) | temp_v1_2 | 0x06000000);
                            M2C_FIELD(var_a3, s32 *, 0) = (s32) ((temp_v1_2 << 8) | (((var_a1 + 3) * 2) & 0xFF));
                            var_a1 = temp_a0_3;
                            var_t0 += 8;
                        } while ((M2C_FIELD(var_t1, u8 *, 0x10) - 4) >= var_a1);
                    }
                    if (M2C_FIELD(var_t1, u8 *, 0x10) & 1) {
                        var_a2 += 8;
                        var_t0 += 8;
                        M2C_FIELD(var_a2, s32 *, -4) = (s32) ((((var_a1 + 1) << 9) & 0xFE00) | (((var_a1 + 2) * 2) & 0xFF) | 0x05000000);
                        M2C_FIELD(var_a2, s32 *, 0) = 0;
                    }
                }
            }
            var_t1 = M2C_FIELD(var_t1, void **, 0x14);
        } while (var_t1 != NULL);
    }
    return var_t0;
}
