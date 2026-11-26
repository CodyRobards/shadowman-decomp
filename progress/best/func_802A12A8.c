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

f32 func_801132A0(f32);                             /* extern */
f32 func_80113BE0(f32);                             /* extern */
void *func_8021E37C(M2C_UNK);                       /* extern */
M2C_UNK func_8022E6D0(void *, s32, M2C_UNK, void *); /* extern */
s32 func_80296738(s32);                             /* extern */
M2C_UNK func_80297174(void *, s32);                 /* extern */
extern s32 D_8002C1B0;
extern M2C_UNK D_8007DB78;

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x18, 0x1c, 0x20, 0x30, 0x34], gap at: 0x24. */
void func_802A12A8(void *arg0) {
    s32 unksp13;
    s32 sp10;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f0_5;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 temp_f21;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f7;
    f32 temp_f7_2;
    f32 temp_f7_3;
    f32 temp_f7_4;
    f32 temp_f7_5;
    s32 *var_v0;
    s32 temp_f4;
    s32 temp_f4_2;
    s32 temp_f4_3;
    s32 temp_f4_4;
    s32 temp_v0;
    s32 temp_v1;
    s32 var_a3;
    s32 var_v1;
    u8 var_a0;
    u8 var_t0;
    u8 var_v1_2;
    void *temp_a2;
    void *temp_v0_2;

    if (M2C_FIELD(arg0, s8 *, 0x73) == 0) {
        temp_f2 = *(f32 *)0x215F64;
        temp_f7 = M2C_FIELD(arg0, f32 *, 0x50) - temp_f2;
        temp_f0 = M2C_FIELD(arg0, f32 *, 0x54);
        if (temp_f7 < temp_f0) {
            M2C_FIELD(arg0, f32 *, 0x4C) = (f32) ((temp_f2 - (temp_f0 - temp_f7)) * M2C_FIELD(arg0, f32 *, 0xC) * *(f32 *)0x215F68);
        } else {
            M2C_FIELD(arg0, f32 *, 0x4C) = (f32) M2C_FIELD(arg0, f32 *, 0xC);
            M2C_FIELD(arg0, s8 *, 0x73) = (s8) ((u8) M2C_FIELD(arg0, s8 *, 0x73) + 1);
        }
    }
    temp_f0_2 = M2C_FIELD(arg0, f32 *, 0x54) - M2C_FIELD(&D_8007DB78, f32 *, 0x14);
    M2C_FIELD(arg0, f32 *, 0x54) = temp_f0_2;
    if (temp_f0_2 <= 0.0f) {
        M2C_FIELD(arg0, f32 *, 0x54) = 0.0f;
    }
    M2C_FIELD(arg0, f32 *, 0) = (f32) (M2C_FIELD(arg0, f32 *, 0) + (M2C_FIELD(arg0, f32 *, 0x18) * M2C_FIELD(&D_8007DB78, f32 *, 0x14)));
    M2C_FIELD(arg0, f32 *, 4) = (f32) (M2C_FIELD(arg0, f32 *, 4) + (M2C_FIELD(arg0, f32 *, 0x1C) * M2C_FIELD(&D_8007DB78, f32 *, 0x14)));
    M2C_FIELD(arg0, f32 *, 8) = (f32) (M2C_FIELD(arg0, f32 *, 8) + (M2C_FIELD(arg0, f32 *, 0x20) * M2C_FIELD(&D_8007DB78, f32 *, 0x14)));
    if (!(M2C_FIELD(arg0, u8 *, 0x72) & 1)) {
        M2C_FIELD(arg0, f32 *, 0x1C) = (f32) (M2C_FIELD(arg0, f32 *, 0x1C) - (M2C_FIELD(&D_8007DB78, f32 *, 0x14) * *(f32 *)0x215F6C));
    }
    M2C_FIELD(arg0, f32 *, 0x24) = (f32) (M2C_FIELD(arg0, f32 *, 0x24) + (M2C_FIELD(arg0, f32 *, 0x30) * M2C_FIELD(&D_8007DB78, f32 *, 0x14)));
    M2C_FIELD(arg0, f32 *, 0x28) = (f32) (M2C_FIELD(arg0, f32 *, 0x28) + (M2C_FIELD(arg0, f32 *, 0x34) * M2C_FIELD(&D_8007DB78, f32 *, 0x14)));
    M2C_FIELD(arg0, f32 *, 0x30) = (f32) (M2C_FIELD(arg0, f32 *, 0x30) * *(f32 *)0x215F70);
    M2C_FIELD(arg0, f32 *, 0x2C) = (f32) (M2C_FIELD(arg0, f32 *, 0x2C) + (M2C_FIELD(arg0, f32 *, 0x38) * M2C_FIELD(&D_8007DB78, f32 *, 0x14)));
    func_80297174(arg0, M2C_FIELD(arg0, s32 *, 0x5C));
    temp_f7_2 = M2C_FIELD(arg0, f32 *, 0xC);
    M2C_FIELD(arg0, f32 *, 0x4C) = (f32) (temp_f7_2 - ((M2C_FIELD(arg0, f32 *, 0x54) / M2C_FIELD(arg0, f32 *, 0x50)) * temp_f7_2));
    temp_v0 = func_80296738(M2C_FIELD(arg0, s32 *, 0x6C));
    D_8002C1B0 = temp_v0;
    if (temp_v0 != 0) {
        temp_f0_3 = (M2C_FIELD(arg0, f32 *, 0x54) / M2C_FIELD(arg0, f32 *, 0x50)) * *(f32 *)0x215F74;
        temp_f7_3 = *(f32 *)0x215F78;
        if (temp_f7_3 <= temp_f0_3) {
            var_v1 = (s32) (temp_f0_3 - temp_f7_3) | 0x80000000;
            sp10 = var_v1;
        } else {
            var_v1 = (s32) temp_f0_3;
            sp10 = var_v1;
        }
        if (var_v1 != 0) {
            temp_v0_2 = func_8021E37C(4);
            if (temp_v0_2 != NULL) {
                temp_f20 = *(f32 *)0x215F7C;
                temp_f21 = *(f32 *)0x215F80;
                temp_f20_2 = M2C_FIELD(arg0, f32 *, 0x4C) * (func_801132A0(M2C_FIELD(arg0, f32 *, 0x24) * temp_f20) * temp_f21);
                temp_f0_4 = func_80113BE0(M2C_FIELD(arg0, f32 *, 0x24) * temp_f20) * temp_f21;
                M2C_FIELD(temp_v0_2, s16 *, 4) = 0;
                M2C_FIELD(temp_v0_2, s16 *, 0x14) = 0;
                M2C_FIELD(temp_v0_2, s16 *, 0x24) = 0;
                M2C_FIELD(temp_v0_2, s16 *, 0x34) = 0;
                temp_f4 = (s32) temp_f20_2;
                temp_f4_2 = (s32) -temp_f20_2;
                temp_f7_4 = M2C_FIELD(arg0, f32 *, 0x4C) * temp_f0_4;
                M2C_FIELD(temp_v0_2, s16 *, 0) = (s16) temp_f4;
                M2C_FIELD(temp_v0_2, s16 *, 0x12) = (s16) temp_f4_2;
                M2C_FIELD(temp_v0_2, s16 *, 0x20) = (s16) temp_f4_2;
                M2C_FIELD(temp_v0_2, s16 *, 0x32) = (s16) temp_f4;
                temp_f4_3 = (s32) temp_f7_4;
                M2C_FIELD(temp_v0_2, s16 *, 2) = (s16) temp_f4_3;
                M2C_FIELD(temp_v0_2, s16 *, 0x10) = (s16) temp_f4_3;
                temp_f4_4 = (s32) -temp_f7_4;
                M2C_FIELD(temp_v0_2, s16 *, 0x22) = (s16) temp_f4_4;
                M2C_FIELD(temp_v0_2, s16 *, 0x30) = (s16) temp_f4_4;
                var_v1_2 = M2C_FIELD(arg0, u8 *, 0x68);
                var_a0 = M2C_FIELD(arg0, u8 *, 0x69);
                var_t0 = M2C_FIELD(arg0, u8 *, 0x6A);
                if (!(M2C_FIELD(arg0, u8 *, 0x72) & 2)) {
                    temp_f2_2 = M2C_FIELD(arg0, f32 *, 0x54) / M2C_FIELD(arg0, f32 *, 0x50);
                    var_v1_2 = (u8) (s32) ((f32) var_v1_2 * temp_f2_2);
                    var_a0 = (u8) (s32) ((f32) var_a0 * temp_f2_2);
                    var_t0 = (u8) (s32) ((f32) var_t0 * temp_f2_2);
                }
                temp_f0_5 = M2C_FIELD(arg0, f32 *, 0x58);
                temp_f7_5 = *(f32 *)0x215F84;
                if (temp_f7_5 <= temp_f0_5) {
                    var_a3 = (s32) (temp_f0_5 - temp_f7_5) | 0x80000000;
                    var_v0 = &D_8002C1B0;
                } else {
                    var_a3 = (s32) temp_f0_5;
                    var_v0 = (s32 *)0x80030000;
                }
                M2C_FIELD(temp_v0_2, s16 *, 6) = 0;
                temp_a2 = (var_a3 * 0x10) + *var_v0;
                M2C_FIELD(temp_v0_2, s16 *, 0xA) = 0;
                M2C_FIELD(temp_v0_2, s16 *, 0x16) = 0;
                temp_v1 = (var_v1_2 << 0x18) + ((var_a0 & 0xFF) << 0x10) + ((var_t0 & 0xFF) << 8) + unksp13;
                M2C_FIELD(temp_v0_2, s32 *, 0xC) = temp_v1;
                M2C_FIELD(temp_v0_2, s16 *, 8) = (s16) (M2C_FIELD(temp_a2, u8 *, 4) << 6);
                M2C_FIELD(temp_v0_2, s16 *, 0x18) = (s16) (M2C_FIELD(temp_a2, u8 *, 4) << 6);
                M2C_FIELD(temp_v0_2, s32 *, 0x1C) = temp_v1;
                M2C_FIELD(temp_v0_2, s16 *, 0x26) = 0;
                M2C_FIELD(temp_v0_2, s16 *, 0x28) = 0;
                M2C_FIELD(temp_v0_2, s16 *, 0x1A) = (s16) (M2C_FIELD(temp_a2, u8 *, 5) << 6);
                M2C_FIELD(temp_v0_2, s32 *, 0x2C) = temp_v1;
                M2C_FIELD(temp_v0_2, s16 *, 0x36) = 0;
                M2C_FIELD(temp_v0_2, s16 *, 0x3A) = 0;
                M2C_FIELD(temp_v0_2, s16 *, 0x38) = 0;
                M2C_FIELD(temp_v0_2, s32 *, 0x3C) = temp_v1;
                M2C_FIELD(temp_v0_2, s16 *, 0x2A) = (s16) (M2C_FIELD(temp_a2, u8 *, 5) << 6);
                func_8022E6D0(temp_v0_2, var_a3, 6, arg0);
            }
        }
    }
}
