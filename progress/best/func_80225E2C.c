/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_BITS_F32(expr) (m2c_bits = (u32)(expr), *(f32 *)&m2c_bits)
extern u32 m2c_bits;
#define M2C_PTR_FROM_F32(type, expr) ((type)(m2c_fbits = (expr), *(u32 *)&m2c_fbits))
extern f32 m2c_fbits;
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

s32 func_80224820();
extern s32 D_8002C1B0;
extern u16 D_800591F0;
extern u16 D_800591F2;
extern u16 D_800591F4;
extern char D_80059200[];
extern u16 D_80059400;
extern u16 D_80059402;
extern u16 D_80059404;
extern u16 D_8005941C;
extern void *D_8005EA2C;
extern s32 D_800619D8;
extern void *D_80061A10;

void func_80225E2C(void *arg0, s32 arg1) {
    f32 temp_f20;
    f32 temp_f22;
    f32 temp_f25;
    s32 temp_v0;
    s32 var_a1;
    s32 var_s0;
    s32 var_t3;
    char *var_v1;
    u16 *var_v1_2;
    u16 temp_a0;
    u16 temp_v0_3;
    u16 temp_v1_2;
    s32 var_t1;
    s32 var_t1_2;
    u16 var_t2;
    u16 var_t2_2;
    char *var_t0;
    u8 temp_v1_3;
    u8 temp_v1_5;
    s32 var_a0;
    void *temp_a0_2;
    void *temp_a0_3;
    void *temp_s1;
    
    void *temp_v1_4;
    void *var_a1_2;
    void *var_a3;

    D_800591F0 += (*(u8 *)((s8 *)arg0 + 0xA));
    D_800591F2 += (*(u8 *)((s8 *)arg0 + 0xB));
    var_s0 = arg1;
    D_800591F4 += (*(u8 *)((s8 *)arg0 + 0x24));
    temp_s1 = D_80061A10;
    temp_f22 = (*(f32 *)((s8 *)D_8005EA2C + 0x30));
    temp_f25 = (*(f32 *)((s8 *)D_8005EA2C + 0x34));
    temp_f20 = (*(f32 *)((s8 *)D_8005EA2C + 0x38));
    if (var_s0 & 0xFF) {
        temp_v0 = func_80224820(temp_s1, (*(u16 *)((s8 *)arg0 + 4)), (*(u16 *)((s8 *)arg0 + 6)));
        if (temp_v0 != 0) {
            if (temp_v0 == 1) {
                var_s0 = 0;
            }
            goto block_4;
        }
    } else {
block_4:
        temp_a0 = (*(u16 *)((s8 *)arg0 + 0));
        var_t0 = (*(s32 *)((s8 *)temp_s1 + 0x14)) + (temp_a0 * 0x12);
        var_t3 = 0;
        if (var_s0 & 0xFF) {
            var_t1 = (*(u16 *)((s8 *)arg0 + 2));
            var_t2 = temp_a0;
            if (var_t1 != 0) {
                do {
                    if (!((*(u8 *)((s8 *)((void *) (var_t0 + 2)) + (-1))) & 4)) {
                        temp_a0_2 = (*(s32 *)((s8 *)temp_s1 + 0x1C)) + ((*(u16 *)((s8 *)((void *) (var_t0 + 2)) + 6)) * 0x10);
                        if (!((((*(f32 *)((s8 *)temp_a0_2 + 0)) * temp_f22) + ((*(f32 *)((s8 *)temp_a0_2 + 4)) * temp_f25) + ((*(f32 *)((s8 *)temp_a0_2 + 8)) * temp_f20) + (*(f32 *)((s8 *)temp_a0_2 + 0xC))) >= 0.0f)) {
                            var_a1 = 0xFF;
                            var_a0 = *(u8 *)var_t0;
                            var_v1 = (*(s32 *)((s8 *)temp_s1 + 0x20)) + ((*(u16 *)((s8 *)((void *) (var_t0 + 2)) + 4)) * 6);
                            if (var_a0 != 0) {
                                do {
                                    var_a0 -= 1;
                                    temp_v0 = (*(s32 *)((s8 *)(((*(u16 *)var_v1 - (*(u16 *)((s8 *)arg0 + 4))) * 0x10) + D_800619D8) + 0xC));
                                    var_v1 += 6;
                                    var_a1 &= temp_v0;
                                } while (var_a0 != 0);
                            }
                            if (var_a1 == 0) {
                                var_t3 += *(u8 *)var_t0;
                                temp_v1_2 = *(((*(u8 *)((s8 *)((void *) (var_t0 + 2)) + 0)) * 2) + D_80059200);
                                (*(u16 *)((s8 *)((void *) (var_t0 + 2)) + 2)) = temp_v1_2;
                                if ((s16) temp_v1_2 == -1) {
                                    
                                    temp_v1_3 = (*(u8 *)((s8 *)(((*(u8 *)((s8 *)((void *) (var_t0 + 2)) + 0)) * 0x10) + D_8002C1B0) + 0));
                                    switch (temp_v1_3) { /* switch 1; irregular */
                                        (*(u16 *)((s8 *)temp_a0_2 + 2)) = (u16) D_80059400;
                                        D_800591F0 += 0xD;
                                        D_80059400 = (u16) (*(u8 *)((s8 *)((void *) (var_t0 + 2)) + 0));
                                        break;
                                        (*(u16 *)((s8 *)temp_a0_2 + 2)) = (u16) D_80059402;
                                        D_800591F2 += 7;
                                        D_80059402 = (u16) (*(u8 *)((s8 *)((void *) (var_t0 + 2)) + 0));
                                        break;
                                        (*(u16 *)((s8 *)temp_a0_2 + 2)) = (u16) D_80059404;
                                        D_800591F4 += 0xD;
                                        D_80059404 = (u16) (*(u8 *)((s8 *)((void *) (var_t0 + 2)) + 0));
                                        break;
                                    }
                                }
                                *(((*(u8 *)((s8 *)((void *) (var_t0 + 2)) + 0)) * 2) + D_80059200) = var_t2;
                            }
                        }
                    }
                    var_t2 += 1;
                    do { do { do { var_t1 -= 1; } while (0); } while (0); } while (0);
                    var_t0 += 0x12;
                } while (var_t1 != 0);
                var_v1_2 = (u16 *)0x80060000;
            } else {
                goto block_42;
            }
        } else {
            var_t1_2 = (*(u16 *)((s8 *)arg0 + 2));
            var_t2_2 = temp_a0;
            if (var_t1_2 != 0) {
                do {
                    if (!((*(u8 *)((s8 *)((void *) (var_t0 + 2)) + (-1))) & 4)) {
                        temp_v1_4 = (*(s32 *)((s8 *)temp_s1 + 0x1C)) + ((*(u16 *)((s8 *)((void *) (var_t0 + 2)) + 6)) * 0x10);
                        if (!((((*(f32 *)((s8 *)temp_v1_4 + 0)) * temp_f22) + ((*(f32 *)((s8 *)temp_v1_4 + 4)) * temp_f25) + ((*(f32 *)((s8 *)temp_v1_4 + 8)) * temp_f20) + (*(f32 *)((s8 *)temp_v1_4 + 0xC))) >= 0.0f)) {
                            var_t3 += *(u8 *)var_t0;
                            temp_v0_3 = *(((*(u8 *)((s8 *)((void *) (var_t0 + 2)) + 0)) * 2) + D_80059200);
                            (*(u16 *)((s8 *)((void *) (var_t0 + 2)) + 2)) = temp_v0_3;
                            if ((s16) temp_v0_3 == -1) {
                                temp_a0_3 = ((*(u8 *)((s8 *)((void *) (var_t0 + 2)) + 0)) * 0x10) + D_8002C1B0;
                                temp_v1_5 = (*(u8 *)((s8 *)temp_a0_3 + 0));
                                switch (temp_v1_5) { /* switch 2; irregular */
                                    (*(u16 *)((s8 *)temp_a0_3 + 2)) = (u16) D_80059400;
                                    D_800591F0 += 0xD;
                                    D_80059400 = (u16) (*(u8 *)((s8 *)((void *) (var_t0 + 2)) + 0));
                                    break;
                                    (*(u16 *)((s8 *)temp_a0_3 + 2)) = (u16) D_80059402;
                                    D_800591F2 += 7;
                                    D_80059402 = (u16) (*(u8 *)((s8 *)((void *) (var_t0 + 2)) + 0));
                                    break;
                                    (*(u16 *)((s8 *)temp_a0_3 + 2)) = (u16) D_80059404;
                                    D_800591F4 += 0xD;
                                    D_80059404 = (u16) (*(u8 *)((s8 *)((void *) (var_t0 + 2)) + 0));
                                    break;
                                }
                            }
                            *(((*(u8 *)((s8 *)((void *) (var_t0 + 2)) + 0)) * 2) + D_80059200) = var_t2_2;
                        }
                    var_t2_2 += 1; } else { var_t2_2 += 1; }
                    var_t1_2 -= 1;
                    var_t0 += 0x12;
                } while (var_t1_2 != 0);
            }
block_42:
            var_v1_2 = &D_8005941C;
        }
        *var_v1_2 += var_t3;
    }
}
