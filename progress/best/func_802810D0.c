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

s32 func_80270090();
f32 func_80271DE0(f32, s32);
s32 func_80280FB4();
extern char D_212078[];
extern u16 D_80052776;
extern void *D_8006A4FC;
extern void *D_8007AFF8;

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x10, 0x14, 0x18, 0x28, 0x2c, 0x38, 0x3c], gap at: 0x1c. */
typedef struct { unsigned char pad_0[64]; unsigned char field_40; unsigned char pad_41[47]; float field_70; float field_74; float field_78; unsigned char pad_7C[22]; unsigned short field_92; unsigned char pad_94[8]; unsigned short field_9C; unsigned char pad_9E[18]; float field_B0; float field_B4; float field_B8; float field_BC; } __repair_record_D_8007AFF8;
void func_802810D0(void) {
    char *__base_D_212078;
    f32 temp_fs0;
    f32 temp_fs0_2;
    f32 temp_fv1;
    f32 var_fs0f;
    f32 var_fv0f;
f32 __repair_var_fv0f_1;
    u16 temp_v1;
    void *temp_fs1f;
    f32 temp;

    temp_v1 = ((__repair_record_D_8007AFF8*)D_8007AFF8)->field_9C - D_80052776;
    ((__repair_record_D_8007AFF8*)D_8007AFF8)->field_9C = temp_v1;
    if ((temp_v1 << 0x10) <= 0) {
        temp_fs1f = *(void **)0x214ADC;
        temp = *(f32 *)0x214AE0;
        temp = temp;
        ((__repair_record_D_8007AFF8*)D_8007AFF8)->field_9C = 6U;
        __base_D_212078 = D_212078;
        var_fs0f = func_80271DE0(*(f32 *)0x214AD8, M2C_FIELD(((((__repair_record_D_8007AFF8*)D_8007AFF8)->field_40 * 0x6C) + __base_D_212078), f32 *, 0x30) + temp);
        if (var_fs0f == 0.0f) {
            var_fs0f = *(f32 *)0x214AE4;
        }
        temp_fs0_2 = *(f32 *)0x214AE8;
        var_fv0f = func_80271DE0(temp_fs0_2, M2C_FIELD(((((__repair_record_D_8007AFF8*)D_8007AFF8)->field_40 * 0x6C) + __base_D_212078), f32 *, 0x30) + temp);
        if (var_fv0f == 0.0f) {
            __repair_var_fv0f_1 = temp_fs0_2;
        }
        if ((var_fs0f < temp_fs0_2) || (__repair_var_fv0f_1 < temp_fs0_2)) {
            temp_fv1 = fabsf(var_fs0f - __repair_var_fv0f_1);
            if (temp_fs0_2 < temp_fv1) {
                if (var_fs0f < __repair_var_fv0f_1) {
                    if (((__repair_record_D_8007AFF8*)D_8007AFF8)->field_BC != *(f32 *)0x214AEC) {
                        ((__repair_record_D_8007AFF8*)D_8007AFF8)->field_92 -= 1;
                    }
                    ((__repair_record_D_8007AFF8*)D_8007AFF8)->field_BC = *(f32 *)(f32 *)0x214AF0;
                } else {
                    if (((__repair_record_D_8007AFF8*)D_8007AFF8)->field_BC != *(f32 *)0x214AF4) {
                        ((__repair_record_D_8007AFF8*)D_8007AFF8)->field_92 -= 1;
                    }
                    ((__repair_record_D_8007AFF8*)D_8007AFF8)->field_BC = *(f32 *)(f32 *)0x214AF8;
                }
            }
            if (temp_fv1 < *(f32 *)0x214AFC) {
                ((__repair_record_D_8007AFF8*)D_8007AFF8)->field_70 = (f32) ((__repair_record_D_8007AFF8*)D_8007AFF8)->field_B0;
                ((__repair_record_D_8007AFF8*)D_8007AFF8)->field_74 = (f32) ((__repair_record_D_8007AFF8*)D_8007AFF8)->field_B4;
                ((__repair_record_D_8007AFF8*)D_8007AFF8)->field_78 = (f32) ((__repair_record_D_8007AFF8*)D_8007AFF8)->field_B8;
                func_80280FB4(0x18);
                return;
            }
            M2C_FIELD(D_8006A4FC, f32 *, 0x1C) += ((__repair_record_D_8007AFF8*)D_8007AFF8)->field_BC;
            func_80270090(2);
        }
    }
}
