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

M2C_UNK func_80108AAC(M2C_UNK, M2C_UNK, M2C_UNK);   /* extern */
s32 func_80108B30();                                /* extern */
s32 func_80113AD0();                                /* extern */
M2C_UNK func_8023DF7C(void *, s32, M2C_UNK, M2C_UNK, s32, s32); /* extern */
s32 func_8026E2F4(M2C_UNK);                         /* extern */
M2C_UNK func_802D2180(void *);                      /* extern */
extern s32 D_80033CE0;
extern s32 D_800458F0;
extern void *D_8006A4FC;
extern void *D_8007AF84;
extern void *D_8007AFF8;

typedef struct { unsigned char pad_0[24]; int field_18; float field_1C; int field_20; float field_24; float field_28; float field_2C; unsigned char pad_30[52]; void * field_64; } __repair_record_D_8006A4FC;
void func_80285930(void) {
    M2C_UNK var_a0;
    f32 temp_fs0;
    s16 var_v0;
    s32 temp_v0;
    void **var_v0_2;
    void *temp_v1;

    if (D_800458F0 == 1) {
        func_802D2180(D_8006A4FC);
    }
    if (D_800458F0 == 0) {
        if (D_80033CE0 != 0) {
            M2C_FIELD(((__repair_record_D_8006A4FC*)D_8006A4FC)->field_64, s16 *, 0xC) = 0;
            M2C_FIELD(((__repair_record_D_8006A4FC*)D_8006A4FC)->field_64, s16 *, 0xE) = 0;
            D_80033CE0 = 0;
            M2C_FIELD(((__repair_record_D_8006A4FC*)D_8006A4FC)->field_64, s16 *, 0x10) = 0;
        }
        ((__repair_record_D_8006A4FC*)D_8006A4FC)->field_1C = (temp_fs0 = *(f32 *)0x214EC0);
        if (func_8026E2F4(0x20) != 0) {
            if (M2C_FIELD(D_8007AF84, s16 *, 4) != 3) {
                func_8023DF7C(D_8006A4FC, M2C_FIELD(D_8007AFF8, s32 *, 0x10C), 3, 0, 0, 2);
            }
            ((__repair_record_D_8006A4FC*)D_8006A4FC)->field_24 = *(f32 *)(f32 *)0x214EC4;
            ((__repair_record_D_8006A4FC*)D_8006A4FC)->field_28 = *(f32 *)(f32 *)0x214EC8;
            ((__repair_record_D_8006A4FC*)D_8006A4FC)->field_2C = *(f32 *)(f32 *)0x214ECC;
            ((__repair_record_D_8006A4FC*)D_8006A4FC)->field_18 = 0;
            ((__repair_record_D_8006A4FC*)D_8006A4FC)->field_1C = temp_fs0;
            ((__repair_record_D_8006A4FC*)D_8006A4FC)->field_20 = 0;
            return;
        }
        if (M2C_FIELD(D_8007AFF8, s16 *, 0x9C) > 0) {
            if (func_80108B30() == 0) {
                var_v0 = (u16) M2C_FIELD(D_8007AFF8, s16 *, 0x9C) - 1;
                M2C_FIELD(D_8007AFF8, s16 *, 0x9C) = var_v0;
                goto block_21;
            }
            goto block_21;
        }
        var_v0_2 = &D_8007AFF8;
        if (M2C_FIELD(D_8007AFF8, f32 *, 0x80) < *(f32 *)0x214ED0) {
            if (func_8026E2F4(0x1A) != 0) {
                M2C_FIELD(D_8007AFF8, s16 *, 0x9C) = 0x1F4;
                var_v0_2 = &D_8007AFF8;
                if (func_8026E2F4(0x10) == 0) {
                    (void)&temp_v0;
                    temp_v0 = func_80113AD0() % 2;
                    var_a0 = 6;
                    if (temp_v0 != 0) {
                        var_v0_2 = &D_8007AFF8;
                        if (temp_v0 == 1) {
                            var_a0 = 7;
                            goto block_18;
                        }
                    } else {
block_18:
                        func_80108AAC(var_a0, 0x3F, 0x7FFF);
                        var_v0_2 = (void **)0x80080000;
                    }
                }
            } else {
                goto block_21;
            }
        }
        goto block_22;
    }
    D_80033CE0 = 1;
    var_v0 = 0x1F4;
block_20:
    M2C_FIELD(D_8007AFF8, s16 *, 0x9C) = var_v0;
block_21:
    var_v0_2 = &D_8007AFF8;
block_22:
    temp_v1 = *var_v0_2;
    if (M2C_FIELD(temp_v1, u16 *, 0x1C) != 0) {
        M2C_FIELD(temp_v1, u16 *, 0x1C) = 0U;
        if (func_80108B30() == 0) {
            func_80108AAC(8, 0x3F, 0x7FFF);
        }
    }
}
