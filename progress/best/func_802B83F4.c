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

s32 func_80113AD0();                                /* extern */
M2C_UNK func_8011BA20(M2C_UNK *, M2C_UNK, M2C_UNK); /* extern */
f32 func_8022EBE8(f32);                             /* extern */
f32 func_8022EC3C();                      /* extern */
M2C_UNK func_8023E724(void *, u32, M2C_UNK *, f32 *); /* extern */
M2C_UNK func_80299D50(M2C_UNK, f32 *, f32 *, f32, f32, s32); /* extern */
M2C_UNK func_8029B14C(f32 *, f32 *, M2C_UNK, f32, s32); /* extern */
extern M2C_UNK D_217D88;

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x58, 0x5c, 0x60, 0x64, 0x68, 0x6c, 0x70, 0x74, 0x80, 0x84, 0x90, 0x94], gap at: 0x78. */
void func_802B83F4(void *arg0, void *arg1, void *arg2) {
    M2C_UNK sp18;
    f32 sp28;
    f32 sp2C;
    f32 sp30;
    f32 sp38;
    f32 sp3C;
    f32 sp40;
    f32 sp48;
    f32 sp4C;
    f32 sp50;
    f32 temp_fs0;
    f32 temp_fs0_2;
    f32 temp_fs0_3;
    f32 temp_fs0f;
    f32 temp_fs0f_2;
    f32 temp_fs1;
    f32 temp_fs1f;
    f32 temp_fv0;
    f32 temp_fv0f;
    f32 temp_fv1;
    s32 temp_ret;
    u32 var_s0;
    void *temp_s2;
    void *temp_v0;
    void *var_s1;
    void *var_s4;

    func_8011BA20(&sp18, 0, 0xC);
    sp38 = M2C_FIELD(&D_217D88, f32 *, 0);
    sp3C = M2C_FIELD(&D_217D88, f32 *, 4);
    sp40 = M2C_FIELD(&D_217D88, f32 *, 8);
    temp_v0 = M2C_FIELD(arg0, M2C_UNK **, 0x20);
    temp_s2 = M2C_FIELD(arg1, M2C_UNK **, 0x10C);
    var_s4 = NULL;
    if (temp_v0 != NULL) {
        var_s4 = temp_v0;
    }
    var_s0 = 0;
    if (temp_s2 != NULL) {
        if (M2C_FIELD(temp_s2, s16 *, 0x3E) != 0) {
            var_s1 = var_s4;
            temp_fs1 = *(f32 *)0x217D94;
            temp_fs0f = *(f32 *)0x217D98;
            temp_fs1f = *(f32 *)0x217D9C;
            __repair_rows: {
                func_8023E724(temp_s2, var_s0, &sp18, &sp28);
                sp48 = sp28 + func_8022EBE8(temp_fs1);
                sp4C = sp2C + func_8022EBE8(temp_fs1);
                sp50 = sp30 + func_8022EBE8(temp_fs1);
                if ((M2C_FIELD(arg0, u8 *, 0x16) == 1) && (M2C_FIELD(arg0, M2C_UNK **, 0x20) != NULL)) {
                    temp_fv1 = (sp28 - M2C_FIELD(var_s1, f32 *, 0)) * temp_fs0f;
                    sp38 = temp_fv1;
                    temp_fv0 = (sp2C - M2C_FIELD(var_s1, f32 *, 4)) * temp_fs0f;
                    sp3C = temp_fv0;
                    temp_fv0f = (sp30 - M2C_FIELD(var_s1, f32 *, 8)) * temp_fs0f;
                    sp28 -= temp_fv1;
                    sp2C -= temp_fv0;
                    sp40 = temp_fv0f;
                    sp30 -= temp_fv0f;
                    sp3C += func_8022EC3C(*(f32 *)0x217DA0) + *(f32 *)0x217DA4;
                } else {
                    sp3C = func_8022EC3C(*(f32 *)0x217DA8) + *(f32 *)0x217DAC;
                }
                if ((func_80113AD0() % 10) >= 5) {
                    func_8029B14C(&sp28, &sp38, 0x3F666666, 15.0f, 2);
                } else {
                    temp_fs0 = func_8022EC3C(*(f32 *)0x217DB0, &sp28) + temp_fs1f;
                    func_80299D50(0x2C, &sp28, &sp38, temp_fs0, func_8022EC3C(*(f32 *)0x217DB4) + temp_fs1f, 1);
                }
                if (var_s4 != NULL) {
                    M2C_FIELD(var_s1, f32 *, 0) = sp28;
                    M2C_FIELD(var_s1, f32 *, 4) = sp2C;
                    M2C_FIELD(var_s1, f32 *, 8) = sp30;
                }
                temp_ret = func_80113AD0();
                if ((temp_ret % 10) >= 9) {
                    temp_fs0_2 = func_8022EC3C(*(f32 *)0x217DB8, (f32 *) (temp_ret / 10)) + *(f32 *)0x217DBC;
                    func_80299D50(0x2B, &sp28, &sp38, temp_fs0_2, func_8022EC3C(*(f32 *)0x217DC0) + *(f32 *)0x217DC4, 1);
                }
                var_s0 += 1;
                var_s1 += 0xC;
            }
if (var_s0 < (u32) M2C_FIELD(temp_s2, s16 *, 0x3E)) goto __repair_rows;
        }
    } else {
        temp_fs0f_2 = *(f32 *)0x217DC8;
        sp30 = 0.0f;
        sp2C = 0.0f;
        sp28 = 0.0f;
        do {
            sp48 = M2C_FIELD(arg2, f32 *, 0x24) + func_8022EBE8(temp_fs0f_2);
            sp4C = M2C_FIELD(arg2, f32 *, 0x28);
            var_s0 += 1;
            sp50 = M2C_FIELD(arg2, f32 *, 0x2C) + func_8022EBE8(temp_fs0f_2);
            temp_fs0_3 = func_8022EC3C(*(f32 *)0x217DCC) + temp_fs0f_2;
            func_8029B14C(&sp28, &sp38, 0x3F7AE148, temp_fs0_3, (func_80113AD0() % 2) + 1);
        } while (var_s0 < 0xAU);
    }
}
