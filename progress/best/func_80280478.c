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

s32 func_80113AD0();             /* extern */
f32 func_80271E98(f32, s32, u8, s32);               /* extern */
extern void *D_8006A4FC;
extern void *D_8007AFF8;
extern s32 D_8007B120;
extern f32 D_8007B124;

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x10, 0x14, 0x18, 0x28, 0x2c, 0x30, 0x34], gap at: 0x1c. */
void func_80280478(void) {
    f32 temp_f0;
    f32 temp_f21;
    f32 temp_f22;
    f32 temp_f2;
    s32 temp_a0;
    s32 temp_hi;
    s32 temp_ret;
    s32 temp_v0_2;
    s32 temp_v1;
    u16 temp_v0;
    void *var_v0;

    temp_f2 = M2C_FIELD(D_8006A4FC, f32 *, 0x28);
    D_8007B124 = temp_f2;
    if (D_8007B120 != 0) {
        var_v0 = D_8007AFF8;
        if (*(f64 *)0x214A08 < fabs((f64) (M2C_FIELD(var_v0, f32 *, 0x74) - temp_f2))) {
            M2C_FIELD(var_v0, f32 *, 0xBC) = *(f32 *)(f32 *)0x214A10;
            if (temp_f2 < M2C_FIELD(var_v0, f32 *, 0x74)) {
                goto block_15;
            }
        } else {
            goto block_5;
        }
    } else {
block_5:
        temp_v0 = M2C_FIELD(D_8007AFF8, u16 *, 0xA2);
        M2C_FIELD(D_8007AFF8, u16 *, 0xA2) = (u16) (temp_v0 - 1);
        if (temp_v0 & 0x8000) {
            if (D_8007B120 == 0) {
                temp_f22 = *(f32 *)0x214A14;
                M2C_FIELD(D_8007AFF8, f32 *, 0xBC) = temp_f22;
                temp_ret = func_80113AD0(D_8007AFF8);
                if ((temp_ret % 100) < 0x32) {
                    M2C_FIELD(D_8007AFF8, f32 *, 0xBC) = *(f32 *)(f32 *)0x214A18;
                }
                temp_f21 = *(f32 *)0x214A1C;
                temp_f0 = func_80271E98(temp_f21, temp_ret / 100, M2C_FIELD(D_8007AFF8, u8 *, 0x3B), MULT_HI(temp_ret, 0x51EB851F));
                if (temp_f0 != temp_f22) {
                    M2C_FIELD(D_8007AFF8, u16 *, 0xA2) = (u16) ((func_80113AD0() % 25) + 0x37);
                    if ((temp_f0 > 0.0f) && (temp_f0 < temp_f21)) {
                        M2C_FIELD(D_8007AFF8, f32 *, 0xBC) = *(f32 *)(f32 *)0x214A20;
                    }
                }
            } else {
                temp_v0_2 = func_80113AD0(D_8007AFF8);
                temp_hi = MULT_HI(temp_v0_2, 0x88888889);
                temp_v1 = temp_v0_2 >> 0x1F;
                M2C_FIELD(D_8007AFF8, f32 *, 0xBC) = *(f32 *)(f32 *)0x214A24;
                temp_a0 = ((s32) (temp_hi + temp_v0_2) >> 4) - temp_v1;
                M2C_FIELD(D_8007AFF8, u16 *, 0xA2) = (u16) ((temp_v0_2 - (temp_a0 * 0x1E)) + 0x32);
                if ((func_80113AD0((void *) temp_a0, D_8007AFF8, temp_hi) % 100) < 0x3C) {
                    var_v0 = D_8007AFF8;
block_15:
                    M2C_FIELD(var_v0, f32 *, 0xBC) = *(f32 *)(f32 *)0x214A28;
                }
            }
        }
    }
    M2C_FIELD(D_8006A4FC, f32 *, 0x10) = (f32) M2C_FIELD(D_8007AFF8, f32 *, 0xBC);
}
