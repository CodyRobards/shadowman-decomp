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

    var_t1 = ((*(u16 *)((s8 *)arg1 + 2)) * 0x18) + D_80056A00;
    if (var_t1 != NULL) {
        var_t0 = arg0;
        var_a2 = arg0 - 4;
        do {
            if ((*(u8 *)((s8 *)var_t1 + 0)) == 1) {
                if ((*(s32 *)((s8 *)var_t1 + 8)) != 0) {
                    var_a2 += 8;
                    if (D_80058E60 != (*(s32 *)((s8 *)var_t1 + 0xC))) {
                        if (D_80058E60 != 0) {
                            var_t0 += 8;
                            (*(s32 *)((s8 *)var_a2 + (-4))) = 0xD8380002;
                            (*(s32 *)((s8 *)var_a2 + 0)) = 0x40;
                            var_a2 += 8;
                        }
                        temp_a0 = var_t0;
                        var_t0 += 8;
                        var_v1 = 0xDA380000;
                        if ((*(u8 *)((s8 *)var_t1 + 0x11)) & 1) {
                            var_v1 = 0xDA380002;
                        }
                        (*(s32 *)((s8 *)temp_a0 + 0)) = var_v1;
                        (*(s32 *)((s8 *)temp_a0 + 4)) = (s32) (*(s32 *)((s8 *)var_t1 + 0xC));
                        D_80058E60 = (*(s32 *)((s8 *)var_t1 + 0xC));
                        var_a2 += 8;
                    }
                    (*(s32 *)((s8 *)var_a2 + (-4))) = 0xDE000000;
                    var_t0 += 8;
                    (*(s32 *)((s8 *)var_a2 + 0)) = (s32) (*(s32 *)((s8 *)var_t1 + 8));
                } else {
                    temp_v1 = (*(s32 *)((s8 *)var_t1 + 0xC));
                    if (temp_v1 != 0) {
                        var_a2 += 8;
                        if (D_80058E60 != temp_v1) {
                            if (D_80058E60 != 0) {
                                var_t0 += 8;
                                (*(s32 *)((s8 *)var_a2 + (-4))) = 0xD8380002;
                                (*(s32 *)((s8 *)var_a2 + 0)) = 0x40;
                                var_a2 += 8;
                            }
                            temp_a0_2 = var_t0;
                            var_t0 += 8;
                            var_v1_2 = 0xDA380000;
                            if ((*(u8 *)((s8 *)var_t1 + 0x11)) & 1) {
                                var_v1_2 = 0xDA380002;
                            }
                            (*(s32 *)((s8 *)temp_a0_2 + 0)) = var_v1_2;
                            (*(s32 *)((s8 *)temp_a0_2 + 4)) = (s32) (*(s32 *)((s8 *)var_t1 + 0xC));
                            D_80058E60 = (*(s32 *)((s8 *)var_t1 + 0xC));
                            goto block_20;
                        }
                    } else {
                        var_a2 += 8;
                        if (D_80058E60 != 0) {
                            var_t0 += 8;
                            (*(s32 *)((s8 *)var_a2 + (-4))) = 0xD8380002;
                            (*(s32 *)((s8 *)var_a2 + 0)) = 0x40;
                            D_80058E60 = 0;
block_20:
                            var_a2 += 8;
                        }
                    }
                    temp_v0 = (*(u8 *)((s8 *)var_t1 + 0x10));
                    (*(s32 *)((s8 *)var_a2 + (-4))) = (s32) (((temp_v0 << 0xC) | 0x01000000) | ((temp_v0 & 0x7F) * 2));
                    var_t0 += 8;
                    (*(s32 *)((s8 *)var_a2 + 0)) = (s32) (*(s32 *)((s8 *)var_t1 + 4));
                    var_a1 = 0;
                    if (((*(u8 *)((s8 *)var_t1 + 0x10)) - 4) >= 0) {
                        var_a3 = var_t0 - 4;
                        do {
                            var_a3 += 8;
                            var_a2 += 8;
                            do { temp_a0_3 = var_a1 + 2; } while (0);
                            temp_v1_2 = (temp_a0_3 * 2) & 0xFF;
                            (*(s32 *)((s8 *)var_a3 + (-4))) = (s32) ((((var_a1 + 1) << 9) & 0xFE00) | temp_v1_2 | 0x06000000);
                            (*(s32 *)((s8 *)var_a3 + 0)) = (s32) ((temp_v1_2 << 8) | (((var_a1 + 3) * 2) & 0xFF));
                            do { var_a1 = temp_a0_3; } while (0);
                            var_t0 += 8;
                        } while (((*(u8 *)((s8 *)var_t1 + 0x10)) - 4) >= var_a1);
                    }
                    if ((*(u8 *)((s8 *)var_t1 + 0x10)) & 1) {
                        var_a2 += 8;
                        var_t0 += 8;
                        (*(s32 *)((s8 *)var_a2 + (-4))) = (s32) ((((var_a1 + 1) << 9) & 0xFE00) | (((var_a1 + 2) * 2) & 0xFF) | 0x05000000);
                        (*(s32 *)((s8 *)var_a2 + 0)) = 0;
                    }
                }
            }
            var_t1 = (*(void **)((s8 *)var_t1 + 0x14));
        } while (var_t1 != NULL);
    }
    return var_t0;
}
