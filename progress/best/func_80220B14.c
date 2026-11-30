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

void *func_8021E344(s32);                           /* extern */
s32 *func_80220028(void *, u8, u8, s32, f32);       /* extern */
s32 *func_802203FC(void *, s16 *);                  /* extern */
s32 *func_802206D4(void *, s16 *);                  /* extern */
extern u8 *D_80056998;
extern void *D_800569C0;
extern s32 D_800569CC;

void func_80220B14(void) {
    s16 *var_s1;
    s32 *temp_a0_2;
    s32 *temp_a0_4;
    s32 *temp_v0_2;
    s32 *temp_v1;
    s32 *temp_v1_3;
    s32 *var_t3;
    s32 var_s3;
    s32 var_s4;
    s32 var_t2;
    s32 var_v0;
    u16 temp_v1_4;
    u8 *temp_a0;
    void *temp_a0_3;
    void *temp_a1;
    void *temp_t3;
    void *temp_t3_10;
    void *temp_t3_11;
    void *temp_t3_12;
    void *temp_t3_13;
    void *temp_t3_14;
    void *temp_t3_15;
    void *temp_t3_16;
    void *temp_t3_17;
    void *temp_t3_2;
    void *temp_t3_3;
    void *temp_t3_4;
    void *temp_t3_5;
    void *temp_t3_6;
    void *temp_t3_7;
    void *temp_t3_8;
    void *temp_t3_9;
    void *temp_v0;
    void *temp_v1_2;
    void *temp_v1_5;
    void *var_a1;
    void *var_a2;
    void *var_a3;
    void *var_s0;
    void *var_s2;
    void *var_t0;
    void *var_t3_2;

    if (D_800569C0 != NULL) {
        temp_v0 = func_8021E344(D_800569CC);
        if (temp_v0 != NULL) {
            var_s3 = 0;
            var_s2 = D_800569C0;
            temp_v1 = D_80056998;
            M2C_FIELD(temp_v1, void **, 4) = temp_v0;
            temp_t3 = (void *) ((8) + (s32) temp_v0);
            temp_t3_2 = (void *) ((8) + (s32) temp_t3);
            var_t3 = (void *) ((8) + (s32) temp_t3_2);
            D_80056998 += 8;
            M2C_FIELD(temp_v1, s32 *, 0) = 0xDE000000;
            M2C_FIELD(temp_v0, s32 *, 0) = 0xE7000000;
            M2C_FIELD(temp_v0, s32 *, 4) = 0;
            M2C_FIELD(temp_v0, s32 *, 8) = 0xE200001C;
            M2C_FIELD(temp_t3, s32 *, 4) = 0x504240;
            M2C_FIELD(temp_t3, s32 *, 8) = 0xE3000C00;
            M2C_FIELD(temp_t3_2, s32 *, 4) = 0;
            if (var_s2 != NULL) {
                var_s1 = (void *) ((8) + (s32) var_s2);
                do {
                    var_s4 = 0;
                    if (M2C_FIELD(var_s2, s16 *, 6) > 0) {
                        var_s0 = (void *) ((0x14) + (s32) var_s2);
                        __repair_rows: {
                            if (M2C_FIELD(var_s0, s32 *, 4) != 0) {
                                temp_v0_2 = var_t3;
                                if (var_s3 == 0) {
                                    temp_t3_3 = (s8 *) var_t3 + 8;
                                    do { temp_a0 = temp_t3_3; } while (0);
                                    do { temp_t3_4 = temp_t3_3 + 8; } while (0);
                                    temp_v1_2 = temp_t3_4;
                                    var_t3 = (void *) ((8) + (s32) temp_t3_4);
                                    var_s3 = 1;
                                    M2C_FIELD(temp_v0_2, s32 *, 0) = 0xE7000000;
                                    M2C_FIELD(temp_v0_2, s32 *, 4) = 0;
                                    M2C_FIELD(temp_a0, s32 *, 0) = 0xE3001001;
                                    M2C_FIELD(temp_a0, s32 *, 4) = 0x8000;
                                    M2C_FIELD(temp_v1_2, s32 *, 0) = 0xE7000000;
                                    M2C_FIELD(temp_v1_2, s32 *, 4) = 0;
                                }
                                temp_a0_2 = var_t3;
                                if (M2C_FIELD(var_s0, u8 *, 9) == 0) {
                                    temp_t3_5 = (void *) ((8) + (s32) var_t3);
                                    var_a1 = temp_t3_5;
                                    temp_t3_6 = (void *) ((8) + (s32) temp_t3_5);
                                    var_a3 = temp_t3_6;
                                    temp_t3_7 = (void *) ((8) + (s32) temp_t3_6);
                                    temp_t3_8 = (void *) ((8) + (s32) temp_t3_7);
                                    var_t0 = temp_t3_8;
                                    var_t3_2 = (void *) ((8) + (s32) temp_t3_8);
                                    var_t2 = 0x07030000;
                                    var_a2 = temp_t3_7;
                                } else {
                                    temp_t3_9 = (void *) ((8) + (s32) var_t3);
                                    var_a1 = temp_t3_9;
                                    temp_t3_10 = (void *) ((8) + (s32) temp_t3_9);
                                    var_a3 = temp_t3_10;
                                    temp_t3_11 = (void *) ((8) + (s32) temp_t3_10);
                                    temp_t3_12 = (void *) ((8) + (s32) temp_t3_11);
                                    var_t0 = temp_t3_12;
                                    var_t3_2 = (void *) ((8) + (s32) temp_t3_12);
                                    var_t2 = 0x073F0000;
                                    var_a2 = temp_t3_11;
                                }
                                M2C_FIELD(temp_a0_2, s32 *, 0) = 0xFD100000;
                                var_t3 = (void *) ((8) + (s32) var_t3_2);
                                M2C_FIELD(temp_a0_2, s32 *, 4) = (s32) M2C_FIELD(var_s0, s32 *, 4);
                                M2C_FIELD(var_a1, s32 *, 0) = 0xE8000000;
                                M2C_FIELD(var_a1, s32 *, 4) = 0;
                                M2C_FIELD(var_a3, s32 *, 4) = 0x07000000;
                                M2C_FIELD(var_a3, s32 *, 0) = 0xF5000100;
                                M2C_FIELD(var_a2, s32 *, 0) = 0xE6000000;
                                M2C_FIELD(var_a2, s32 *, 4) = 0;
                                M2C_FIELD(var_t0, s32 *, 0) = 0xF0000000;
                                do {
                                    M2C_FIELD(var_t0, s32 *, 4) = (s32) (var_t2 | 0xC000);
                                } while (0);
                                M2C_FIELD(var_t3_2, s32 *, 0) = 0xE7000000;
                                M2C_FIELD(var_t3_2, s32 *, 4) = 0;
                            } else {
                                temp_v1_3 = var_t3;
                                if (var_s3 != 0) {
                                    temp_t3_13 = (void *) ((8) + (s32) var_t3);
                                    temp_a0_3 = temp_t3_13;
                                    temp_t3_14 = (void *) ((8) + (s32) temp_t3_13);
                                    temp_v0 = temp_t3_14;
                                    var_t3 = (void *) ((8) + (s32) temp_t3_14);
                                    var_s3 = 0;
                                    M2C_FIELD(temp_v1_3, s32 *, 0) = 0xE7000000;
                                    M2C_FIELD(temp_v1_3, s32 *, 4) = 0;
                                    M2C_FIELD(temp_a0_3, s32 *, 0) = 0xE3001001;
                                    M2C_FIELD(temp_a0_3, s32 *, 4) = 0;
                                    M2C_FIELD(temp_v0, s32 *, 0) = 0xE7000000;
                                    M2C_FIELD(temp_v0, s32 *, 4) = 0;
                                }
                            }
                            M2C_FIELD(var_t3, s32 *, 0) = 0xFA000000;
                            M2C_FIELD(var_t3, s32 *, 4) = (s32) ((M2C_FIELD(var_s0, u8 *, 0xC) << 0x18) | (M2C_FIELD(var_s0, u8 *, 0xD) << 0x10) | (M2C_FIELD(var_s0, u8 *, 0xE) << 8) | M2C_FIELD(var_s0, u8 *, 0xF));
                            temp_v1_4 = M2C_FIELD(var_s0, u16 *, 0xA);
                            temp_t3_15 = (void *) ((8) + (s32) var_t3);
                            if (temp_v1_4 & 1) {
                                if (temp_v1_4 & 2) {
                                    var_t3 = func_802206D4(temp_t3_15, var_s1);
                                } else {
                                    var_t3 = func_802203FC(temp_t3_15, var_s1);
                                }
                            } else {
                                if (temp_v1_4 & 2) {
                                    var_v0 = M2C_FIELD(var_s0, s16 *, -0xA) + M2C_FIELD(var_s0, s16 *, -6);
                                } else {
                                    var_v0 = M2C_FIELD(var_s0, s16 *, -0xA) + M2C_FIELD(var_s0, s16 *, -2);
                                }
                                var_t3 = func_80220028(temp_t3_15, M2C_FIELD(var_s0, u8 *, 9), M2C_FIELD(var_s0, u8 *, 8), M2C_FIELD(var_s0, s32 *, 0), (f32) var_v0);
                            }
                            var_s4 += 1;
                            var_s0 += 0x1C;
                            var_s1 += 14;
                        }
if (var_s4 < M2C_FIELD(var_s2, s16 *, 6)) goto __repair_rows;
                    }
                    var_s2 = M2C_FIELD(var_s2, void **, 0);
                    var_s1 = (void *) ((8) + (s32) var_s2);
                } while (var_s2 != NULL);
            }
            temp_a0_4 = var_t3;
            if (var_s3 != 0) {
                temp_t3_16 = (void *) ((8) + (s32) var_t3);
                temp_a1 = temp_t3_16;
                temp_t3_17 = (void *) ((8) + (s32) temp_t3_16);
                temp_v1_5 = temp_t3_17;
                var_t3 = (void *) ((8) + (s32) temp_t3_17);
                M2C_FIELD(temp_a0_4, s32 *, 0) = 0xE7000000;
                M2C_FIELD(temp_a0_4, s32 *, 4) = 0;
                M2C_FIELD(temp_a1, s32 *, 0) = 0xE3001001;
                M2C_FIELD(temp_a1, s32 *, 4) = 0;
                M2C_FIELD(temp_v1_5, s32 *, 0) = 0xE7000000;
                M2C_FIELD(temp_v1_5, s32 *, 4) = 0;
            }
            M2C_FIELD(var_t3, s32 *, 0) = 0xDF000000;
            M2C_FIELD(var_t3, s32 *, 4) = 0;
        }
    }
}
