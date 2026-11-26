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
f32 func_80271DE0();
s32 func_80280FB4();
extern char D_212078[];
extern u16 D_80052776;
extern void *D_8006A4FC;
extern void *D_8007AFF8;

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x10, 0x14, 0x18, 0x28, 0x2c, 0x38, 0x3c], gap at: 0x1c. */
void func_802810D0(void) {
    f32 temp_f20;
    f32 temp_f20_2;
    f32 temp_f2;
    f32 var_f21;
    f32 var_f5;
    u16 temp_v1;
    void *temp_f23;

    temp_v1 = M2C_FIELD(D_8007AFF8, u16 *, 0x9C) - D_80052776;
    M2C_FIELD(D_8007AFF8, u16 *, 0x9C) = temp_v1;
    if ((temp_v1 << 0x10) <= 0) {
        temp_f23 = *(void **)0x214ADC;
        temp_f20 = *(f32 *)0x214AE0;
        M2C_FIELD(D_8007AFF8, u16 *, 0x9C) = 6U;
        var_f21 = func_80271DE0(*(f32 *)0x214AD8, M2C_FIELD(((M2C_FIELD(D_8007AFF8, u8 *, 0x40) * 0x6C) + D_212078), f32 *, 0x30) + temp_f20, D_8007AFF8, temp_f23);
        if (var_f21 == 0.0f) {
            var_f21 = *(f32 *)0x214AE4;
        }
        temp_f20_2 = *(f32 *)0x214AE8;
        var_f5 = func_80271DE0(temp_f20_2, M2C_FIELD(((M2C_FIELD(D_8007AFF8, u8 *, 0x40) * 0x6C) + D_212078), f32 *, 0x30) + temp_f20, temp_f23);
        if (var_f5 == 0.0f) {
            var_f5 = temp_f20_2;
        }
        if ((var_f21 < temp_f20_2) || (var_f5 < temp_f20_2)) {
            temp_f2 = fabsf(var_f21 - var_f5);
            if (temp_f20_2 < temp_f2) {
                if (var_f21 < var_f5) {
                    if (M2C_FIELD(D_8007AFF8, f32 *, 0xBC) != *(f32 *)0x214AEC) {
                        M2C_FIELD(D_8007AFF8, u16 *, 0x92) -= 1;
                    }
                    M2C_FIELD(D_8007AFF8, f32 *, 0xBC) = *(f32 *)(f32 *)0x214AF0;
                } else {
                    if (M2C_FIELD(D_8007AFF8, f32 *, 0xBC) != *(f32 *)0x214AF4) {
                        M2C_FIELD(D_8007AFF8, u16 *, 0x92) -= 1;
                    }
                    M2C_FIELD(D_8007AFF8, f32 *, 0xBC) = *(f32 *)(f32 *)0x214AF8;
                }
            }
            if (temp_f2 < *(f32 *)0x214AFC) {
                M2C_FIELD(D_8007AFF8, f32 *, 0x70) = (f32) M2C_FIELD(D_8007AFF8, f32 *, 0xB0);
                M2C_FIELD(D_8007AFF8, f32 *, 0x74) = (f32) M2C_FIELD(D_8007AFF8, f32 *, 0xB4);
                M2C_FIELD(D_8007AFF8, f32 *, 0x78) = (f32) M2C_FIELD(D_8007AFF8, f32 *, 0xB8);
                func_80280FB4(0x18);
                return;
            }
            M2C_FIELD(D_8006A4FC, f32 *, 0x1C) += M2C_FIELD(D_8007AFF8, f32 *, 0xBC);
            func_80270090(2, D_8006A4FC);
        }
    }
}
