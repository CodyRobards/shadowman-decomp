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

f32 func_8011BA50(f32);                        /* extern */
s32 func_8023A0DC(f32, f32, s32, void *, s32); /* extern */
extern s32 D_209890;
extern f32 D_80030E40;
extern s32 D_800453D8;
extern f32 D_80045418;
extern u16 D_8004541C;
extern s32 D_80052770;
extern s32 D_80074BB0;
extern f32 D_80075518;
extern u16 D_80075534;
extern s32 D_8007BE08;
extern s32 D_8007BE68;
extern s32 D_8007BEB8;

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x38, 0x3c, 0x40, 0x44, 0x48, 0x4c, 0x50, 0x54, 0x58, 0x5c, 0x60, 0x64, 0x70, 0x74], gap at: 0x68. */
void func_80266F18(void *arg0) {
    s32 *__base_D_209890;
    s32 *hoist_D_800453D8;
    f32 sp18[3];
    f32 sp28[3];
    f32 *var_a1;
    f32 *var_v0;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f11;
    f32 temp_f11_2;
    f32 temp_f17;
    f32 temp_f20;
    f32 temp_f22;
    f32 temp_f23;
    f32 temp_f25;
    f32 temp_f2;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f4_3;
    f32 temp_f6;
    f32 temp_f9;
    f32 temp_f9_2;
    f32 var_f20;
    f32 var_f22;
    f32 var_f25;
    f32 var_f6;
    s16 temp_s3;
    s32 var_a0;
    s32 temp_s6;
    s32 var_a0_2;
    s32 var_s0;
    s32 var_s1;
    s32 var_s4;
    s32 var_s5;
    void *temp_s0;
    int temp;

    temp_f22 = (*(f32 *)((s8 *)arg0 + 0xC));
    temp_f20 = (*(f32 *)((s8 *)arg0 + 0x10));
    temp_s6 = (*(s32 *)((s8 *)&D_80075518 + 0x30));
    do { temp_s3 = (*(s16 *)((s8 *)&D_80075518 + 4)); } while (0);
    do { temp_s0 = (temp_s3 * 0x38) + temp_s6; } while (0);
    var_s4 = 0;
    temp_f25 = (*(f32 *)((s8 *)arg0 + 0x14));
    temp_f23 = func_8011BA50((*(f32 *)((s8 *)temp_s0 + 0x24)));
    func_8023A0DC((*(f32 *)((s8 *)temp_s0 + 0xC)), (*(f32 *)((s8 *)temp_s0 + 0x10)), (*(s32 *)((s8 *)temp_s0 + 0x14)), sp18, arg0 + 0x34);
    var_s5 = 0;
    var_s1 = 0;
    
    if ((D_8004541C != 0) || (*(f32 *)0x20DF0C < (((*(f32 *)((s8 *)&D_8007BE08 + 0)) * (*(f32 *)((s8 *)&D_8007BE08 + 0))) + ((*(f32 *)((s8 *)&D_8007BE08 + 4)) * (*(f32 *)((s8 *)&D_8007BE08 + 4))) + ((*(f32 *)((s8 *)&D_8007BE08 + 8)) * (*(f32 *)((s8 *)&D_8007BE08 + 8)))))) {
        var_s0 = 1;
    } else { var_s0=0; }
    if (var_s0 == 0) {
        temp = D_80075534 & 0x10;
        var_a1 = &D_80030E40;
        if (temp) {
            sp18[0] = 0.0f;
            sp18[2] = 0.0f;
        }
        var_a0 = D_80075534 & 0x20;
        var_s1 = var_a0 != 0;
        (*(s32 *)&D_80030E40) = M2C_BITWISE(f32, (M2C_BITWISE(s32, (*(s32 *)&D_80030E40)) + (*(s32 *)((s8 *)&D_80052770 + 4))));
    } else {
        var_a1 = &D_80075518;
        var_a0 = (*(s16 *)((s8 *)&D_80075518 + 0x2E));
        (*(s32 *)&D_80030E40) = 0.0f;
        if ((*(s32 *)((s8 *)&D_80052770 + 4)) >= var_a0) {
            var_s1 = ((*(u16 *)((s8 *)&D_80075518 + 0x1C)) & 1) == 0;
        } else if (!((*(u16 *)((s8 *)&D_80075518 + 0x1C)) & 1)) {
            var_s1 = 1;
        } else {
            var_s5 = 1;
        }
    }
    if (!(D_80075534 & 0x40)) {
        var_s4 = 1;
    }
    if ((var_s4 != 0) && (temp_f11 = *(f32 *)0x20DF10, temp_f2 = sp18[1] + temp_f11, sp18[1] = temp_f2, (var_s0 != 0))) {
        if (D_80045418 < *(f32 *)0x20DF14) {
            var_v0 = &D_80030E40;
            if (*(f32 *)0x20DF18 < D_80045418) {
                sp18[1] = (temp_f2 + temp_f11) - D_80045418;
                goto block_20;
            }
        } else {
            goto block_21;
        }
    } else {
block_20:
block_21:
        var_v0 = &D_80030E40;
    }
    func_8023A0DC((*(f32 *)((s8 *)var_v0 + 4)), (*(f32 *)((s8 *)var_v0 + 8)), (s32) var_a0, var_a1, (*(s32 **)((s8 *)var_v0 + 0xC)));
    sp18[0] += sp28[0];
    sp18[1] += sp28[1];
    sp18[2] += sp28[2];
    temp_f4 = (*(f32 *)((s8 *)((temp_s3 * 0x38) + temp_s6) + 0x24));
    temp_f9 = *(f32 *)0x20DF1C;
    var_f6 = temp_f9;
    if (temp_f4 != temp_f9) {
        var_f6 = (temp_f4 * (temp_f9 - temp_f23)) / (temp_f9 - temp_f4);
    }
    if (var_s1 != 0) {
        var_f22 = (temp_f22 * temp_f23) + (var_f6 * sp18[0]);
        var_f20 = (temp_f20 * temp_f23) + (var_f6 * sp18[1]);
        var_f25 = (temp_f25 * temp_f23) + (var_f6 * sp18[2]);
    } else if (var_s5 != 0) {
        var_f22 = (temp_f22 * temp_f23) + (var_f6 * sp18[0]);
        var_f25 = (temp_f25 * temp_f23) + (var_f6 * sp18[2]);
        var_f20 = temp_f20 + (D_80074BC0 * sp18[1]);
    } else {
        var_f20 = temp_f20 + (D_80074BC0 * sp18[1]);
        var_f25 = temp_f25 + (D_80074BC0 * sp18[2]);
        var_f22 = temp_f22 + (D_80074BC0 * sp18[0]);
    }
    if (D_80074BB0 != 0xC) {
        __base_D_209890 = &D_209890;
        if ((*(s16 *)((s8 *)((D_80074BB0 * 0x34) + __base_D_209890) + 8)) == 1) {
            temp_f0 = *(f32 *)0x20DF20;
            if (var_f20 < temp_f0) {
                var_f20 = temp_f0;
            }
        }
    }
    (*(f32 *)((s8 *)arg0 + 0xC)) = var_f22;
    temp_f17 = var_f22 * D_80074BC0;
    (*(f32 *)((s8 *)arg0 + 0x10)) = var_f20;
    (*(f32 *)((s8 *)arg0 + 0x14)) = var_f25;
    hoist_D_800453D8 = &D_800453D8;
    (*(f32 *)((s8 *)hoist_D_800453D8 + 0x1C)) = temp_f17;
    temp_f4_2 = (*(f32 *)((s8 *)arg0 + 0x10)) * D_80074BC0;
    (*(f32 *)((s8 *)hoist_D_800453D8 + 0x20)) = temp_f4_2;
    temp_f6 = (*(f32 *)((s8 *)arg0 + 0x14)) * D_80074BC0;
    var_a0_2 = 0;
    (*(f32 *)((s8 *)hoist_D_800453D8 + 0x24)) = temp_f6;
    (*(f32 *)((s8 *)hoist_D_800453D8 + 0x1C)) = (f32) (temp_f17 + ((*(f32 *)((s8 *)&D_8007BE68 + 0)) * D_80074BC0));
    (*(f32 *)((s8 *)hoist_D_800453D8 + 0x20)) = (f32) (temp_f4_2 + ((*(f32 *)((s8 *)&D_8007BE68 + 4)) * D_80074BC0));
    (*(f32 *)((s8 *)hoist_D_800453D8 + 0x24)) = (f32) (temp_f6 + ((*(f32 *)((s8 *)&D_8007BE68 + 8)) * D_80074BC0));
    if ((*(s32 *)((s8 *)&D_80052770 + 4)) > 0) {
        temp_f11_2 = *(f32 *)0x20DF24;
        do {
            var_a0_2 += 1;
            (*(f32 *)((s8 *)&D_8007BE68 + 0)) = (f32) ((*(f32 *)((s8 *)&D_8007BE68 + 0)) * temp_f11_2);
            (*(f32 *)((s8 *)&D_8007BE68 + 4)) = (f32) ((*(f32 *)((s8 *)&D_8007BE68 + 4)) * temp_f11_2);
            (*(f32 *)((s8 *)&D_8007BE68 + 8)) = (f32) ((*(f32 *)((s8 *)&D_8007BE68 + 8)) * temp_f11_2);
        } while (var_a0_2 < (*(s32 *)((s8 *)&D_80052770 + 4)));
    }
    temp_f0_2 = (*(f32 *)((s8 *)&D_8007BEB8 + 0));
    (*(f32 *)((s8 *)&D_8007BEB8 + 0)) = 0.0f;
    temp_f4_3 = (*(f32 *)((s8 *)&D_8007BEB8 + 8));
    temp_f9_2 = (*(f32 *)((s8 *)hoist_D_800453D8 + 0x20)) + (*(f32 *)((s8 *)&D_8007BEB8 + 4));
    (*(f32 *)((s8 *)&D_8007BEB8 + 4)) = 0.0f;
    (*(f32 *)((s8 *)&D_8007BEB8 + 8)) = 0.0f;
    (*(f32 *)((s8 *)hoist_D_800453D8 + 0x1C)) = (f32) ((*(f32 *)((s8 *)hoist_D_800453D8 + 0x1C)) + temp_f0_2);
    (*(f32 *)((s8 *)hoist_D_800453D8 + 0x20)) = temp_f9_2;
    (*(f32 *)((s8 *)hoist_D_800453D8 + 0x24)) = (f32) ((*(f32 *)((s8 *)hoist_D_800453D8 + 0x24)) + temp_f4_3);
}
