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

s32 func_8011BA20();
f32 func_8022EBE8(f32);                             /* extern */
f32 func_8022EC3C(f32);                             /* extern */
s32 func_8023E724();
s32 func_80299D50(s32, s32 *, f32 *, f32, f32, s32); /* extern */
s32 func_802BA2B0();
extern char D_8007DB88[];

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x48, 0x4c, 0x50, 0x54, 0x58, 0x5c, 0x60, 0x64, 0x70, 0x74, 0x80, 0x84], gap at: 0x68. */
void func_802B9940(void *arg0, void *arg1) {
    f32 sp18;
    s32 sp28;
    f32 sp38;
    f32 sp3C;
    f32 sp40;
    s32 var_a0;
    f32 *var_v0;
    f32 temp_fs0f;
    f32 temp_fs1;
    f32 temp_fs1f;
    f32 temp_fv0f;
    f32 temp_fv1;
    f32 var_fs0;
    f32 var_fv0;
    s16 temp_v1;
    s32 var_s0;
    s32 var_s1;
    u32 temp_v0;
    void *temp_s3;
    void *temp_s5;

    if (M2C_FIELD(arg0, u8 *, 0x16) == 1) {
        func_8011BA20(&sp18, 0, 0xC);
        func_8011BA20(&sp38, 0, 0xC);
        temp_s5 = M2C_FIELD(arg0, s32 **, 0x24);
        temp_fv1 = M2C_FIELD(temp_s5, f32 *, 0);
        temp_s3 = M2C_FIELD(arg1, s32 **, 0x10C);
        if (temp_fv1 > 0.0f) {
            var_v0 = D_8007DB88 + 4;
            if (temp_s3 != NULL) {
                temp_v1 = M2C_FIELD(temp_s3, s16 *, 0x3E);
                temp_fv0f = (f32) temp_v1;
                var_s1 = (s32) (temp_fv0f - ((temp_fv1 * temp_fv0f) / M2C_FIELD(temp_s5, f32 *, 4)));
                if (var_s1 < 0) {
                    var_s1 = 0;
                }
                if (temp_v1 < var_s1) {
                    var_s1 = (s32) temp_v1;
                }
                var_s0 = 0;
                if (var_s1 > 0) {
                    temp_fs0f = *(f32 *)0x217E9C;
                    temp_fs1f = *(f32 *)0x217EA0;
                    temp_fs1 = *(f32 *)0x217EA4;
                    do {
                        sp38 = func_8022EBE8(temp_fs0f);
                        sp3C = func_8022EC3C(temp_fs0f);
                        sp40 = func_8022EBE8(temp_fs0f);
                        func_8023E724(temp_s3, var_s0, &sp18, &sp28);
                        temp_v0 = M2C_FIELD(arg0, u32 *, 0x10);
                        if (temp_v0 == 1) {
                            var_fs0 = func_8022EC3C(*(f32 *)0x217EA8) + temp_fs1f;
                            var_fv0 = func_8022EC3C(*(f32 *)0x217EAC);
                            var_a0 = 0x4B;
                            goto block_14;
                        }
                        if ((temp_v0 != 0) && (temp_v0 < 4U)) {
                            var_fs0 = func_8022EC3C(*(f32 *)0x217EB0) + temp_fs1f;
                            var_fv0 = func_8022EC3C(*(f32 *)0x217EB4);
                            var_a0 = 3;
block_14:
                            func_80299D50(var_a0, &sp28, &sp38, var_fs0, var_fv0 + temp_fs1, 1);
                        }
                        var_s0 += 1;
                    } while (var_s0 < var_s1);
                }
                var_v0 = D_8007DB88 + 4;
            }
            M2C_FIELD(temp_s5, f32 *, 0) -= *var_v0;
        }
    } else {
        func_802BA2B0(4, M2C_FIELD(arg0, s32 *, 0), M2C_FIELD(arg0, s32 *, 8));
    }
}
