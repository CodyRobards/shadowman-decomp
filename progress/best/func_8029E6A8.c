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

M2C_UNK func_8021E990(f32, f32, f32, f32, f32, f32, s32, s32, s32, s32, s32); /* extern */
M2C_UNK func_80260AF0(void *, s32);                 /* extern */
s32 func_80296738(M2C_UNK);                         /* extern */
M2C_UNK func_8029931C(s32, void *);                 /* extern */
extern s32 D_8002C1B0;
extern M2C_UNK D_80075568;
extern M2C_UNK D_8007DB78;

void func_8029E6A8(void *arg0) {
    s32 unksp50;
    s32 sp41;
    s32 sp42;
    s32 sp43;
    u8 sp40;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f0_5;
    f32 temp_f0_6;
    f32 temp_f0_7;
    f32 temp_f0_8;
    f32 temp_f0_9;
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f9;
    f32 temp_f9_2;
    f32 temp_f9_3;
    f32 temp_f9_4;
    f32 var_f0;
    s32 temp_a0;
    s32 temp_v0;
    s32 var_t0;
    s32 var_v0;
    s32 var_v1;
    s32 var_v1_2;
    u32 var_s0;
    u8 *var_v1_3;
    void *temp_s1;

    if (M2C_FIELD(arg0, s8 *, 0x73) == 0) {
        M2C_FIELD(arg0, f32 *, 0x28) = (f32) (M2C_FIELD(arg0, f32 *, 0x28) + (M2C_FIELD(&D_8007DB78, f32 *, 0x14) * *(f32 *)0x215D78));
        temp_f0 = M2C_FIELD(arg0, f32 *, 0x54) - M2C_FIELD(&D_8007DB78, f32 *, 0x14);
        M2C_FIELD(arg0, f32 *, 0x54) = temp_f0;
        if (temp_f0 <= 0.0f) {
            M2C_FIELD(arg0, f32 *, 0x54) = 0.0f;
        }
        temp_f0_2 = M2C_FIELD(arg0, f32 *, 0) - M2C_FIELD(&D_80075568, f32 *, 0x24);
        temp_f0_3 = M2C_FIELD(arg0, f32 *, 4) - M2C_FIELD(&D_80075568, f32 *, 0x28);
        temp_f9 = M2C_FIELD(arg0, f32 *, 8) - M2C_FIELD(&D_80075568, f32 *, 0x2C);
        if (((temp_f0_2 * temp_f0_2) + (temp_f0_3 * temp_f0_3) + (temp_f9 * temp_f9)) < *(f32 *)0x215D7C) {
            func_80260AF0(arg0, M2C_FIELD(arg0, s32 *, 0xC));
            temp_f0_4 = *(f32 *)0x215D80;
            M2C_FIELD(arg0, f32 *, 0x50) = temp_f0_4;
            M2C_FIELD(arg0, f32 *, 0x54) = temp_f0_4;
            M2C_FIELD(arg0, s8 *, 0x73) = (s8) ((u8) M2C_FIELD(arg0, s8 *, 0x73) + 1);
        }
    } else {
        M2C_FIELD(arg0, f32 *, 0x28) = (f32) (M2C_FIELD(arg0, f32 *, 0x28) + (M2C_FIELD(&D_8007DB78, f32 *, 0x14) * *(f32 *)0x215D84));
        temp_f0_5 = M2C_FIELD(arg0, f32 *, 0x4C) - (M2C_FIELD(&D_8007DB78, f32 *, 0x14) * *(f32 *)0x215D88);
        M2C_FIELD(arg0, f32 *, 0x4C) = temp_f0_5;
        if (temp_f0_5 < 0.0f) {
            M2C_FIELD(arg0, f32 *, 0x4C) = 0.0f;
        }
        temp_f0_6 = M2C_FIELD(arg0, f32 *, 0x54) - M2C_FIELD(&D_8007DB78, f32 *, 0x14);
        M2C_FIELD(arg0, f32 *, 0x54) = temp_f0_6;
        if (temp_f0_6 <= 0.0f) {
            M2C_FIELD(arg0, f32 *, 0x54) = 0.0f;
        }
    }
    temp_s1 = M2C_FIELD(arg0, M2C_UNK **, 0x44);
    if (temp_s1 != NULL) {
        var_s0 = 0;
        if (M2C_FIELD(temp_s1, u32 *, 0) != 0) {
            do {
                temp_a0 = *(s32 *)((var_s0 * 4) + M2C_FIELD(temp_s1, s32 *, 4));
                if (temp_a0 != 0) {
                    func_8029931C(temp_a0, arg0);
                }
                var_s0 += 1;
            } while (var_s0 < (u32) M2C_FIELD(temp_s1, u32 *, 0));
        }
    }
    temp_v0 = func_80296738(0x17);
    D_8002C1B0 = temp_v0;
    if (temp_v0 != 0) {
        if (M2C_FIELD(arg0, s8 *, 0x73) == 0) {
            temp_f0_7 = (M2C_FIELD(arg0, f32 *, 0x54) / M2C_FIELD(arg0, f32 *, 0x50)) * *(f32 *)0x215D8C;
            temp_f9_2 = *(f32 *)0x215D90;
            if (temp_f9_2 <= temp_f0_7) {
                var_v1 = (s32) (temp_f0_7 - temp_f9_2) | 0x80000000;
            } else {
                var_v1 = (s32) temp_f0_7;
            }
            var_f0 = *(f32 *)0x215D94;
            var_t0 = var_v1;
        } else {
            temp_f0_8 = (M2C_FIELD(arg0, f32 *, 0x54) / M2C_FIELD(arg0, f32 *, 0x50)) * *(f32 *)0x215D98;
            temp_f9_3 = *(f32 *)0x215D9C;
            if (temp_f9_3 <= temp_f0_8) {
                var_v1_2 = (s32) (temp_f0_8 - temp_f9_3) | 0x80000000;
            } else {
                var_v1_2 = (s32) temp_f0_8;
            }
            var_f0 = (M2C_FIELD(arg0, f32 *, 0x54) / M2C_FIELD(arg0, f32 *, 0x50)) * *(f32 *)0x215DA0;
            var_t0 = var_v1_2;
        }
        temp_f9_4 = var_f0 * M2C_FIELD(arg0, f32 *, 0x4C);
        var_v1_3 = &sp40;
        temp_f3 = *(f32 *)0x215DA8;
        __repair_rows: {
            temp_f2 = M2C_FIELD(arg0, f32 *, 0x50);
            if (temp_f2 == 0.0f) {
                M2C_FIELD(var_v1_3, s8 *, 2) = 0xFF;
                M2C_FIELD(var_v1_3, s8 *, 1) = 0xFF;
                M2C_FIELD(var_v1_3, u8 *, 0) = 0xFF;
            } else {
                temp_f0_9 = (M2C_FIELD(arg0, f32 *, 0x54) / temp_f2) * *(f32 *)0x215DA4;
                if (!(temp_f3 <= temp_f0_9)) {
                    var_v0 = (s32) temp_f0_9;
                    M2C_FIELD(var_v1_3, s8 *, 2) = (s8) var_v0;
                } else {
                    var_v0 = (s32) (temp_f0_9 - temp_f3) | 0x80000000;
                    M2C_FIELD(var_v1_3, s8 *, 2) = (s8) var_v0;
                }
                M2C_FIELD(var_v1_3, s8 *, 1) = (s8) var_v0;
                M2C_FIELD(var_v1_3, u8 *, 0) = (u8) var_v0;
            }
            M2C_FIELD(var_v1_3, s8 *, 3) = (s8) var_t0;
            var_v1_3 += 4;
        }
if ((u32) var_v1_3 < (u32) &unksp50) goto __repair_rows;
        if (D_8002C1B0 != 0) {
            func_8021E990(M2C_FIELD(arg0, f32 *, 0), M2C_FIELD(arg0, f32 *, 4), M2C_FIELD(arg0, f32 *, 8), temp_f9_4, temp_f9_4, *(f32 *)0x215DAC, (s32) sp40, (s32) sp41, (s32) sp42, (s32) sp43, D_8002C1B0);
        }
    }
}
