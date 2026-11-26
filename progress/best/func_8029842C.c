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
s32 func_80296698(s32);                             /* extern */
s32 func_80296738(s32);                             /* extern */
extern s32 D_8002C1B0;
extern M2C_UNK D_8007DB78;

void func_8029842C(void *arg0) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f5_3;
    s32 temp_f3;
    s32 temp_f3_2;
    s32 temp_f3_3;
    s32 temp_f3_4;
    s32 temp_f3_5;
    s32 temp_v0;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 var_s2;
    void *temp_a2;
    void *temp_v0_2;

    M2C_FIELD(arg0, f32 *, 0x2C) = (f32) (M2C_FIELD(arg0, f32 *, 0x2C) + (M2C_FIELD(&D_8007DB78, f32 *, 0x14) * *(f32 *)0x2159A8));
    M2C_FIELD(arg0, f32 *, 0) = (f32) (M2C_FIELD(arg0, f32 *, 0) + (M2C_FIELD(arg0, f32 *, 0x18) * M2C_FIELD(&D_8007DB78, f32 *, 0x14)));
    M2C_FIELD(arg0, f32 *, 4) = (f32) (M2C_FIELD(arg0, f32 *, 4) + (M2C_FIELD(arg0, f32 *, 0x1C) * M2C_FIELD(&D_8007DB78, f32 *, 0x14)));
    M2C_FIELD(arg0, f32 *, 8) = (f32) (M2C_FIELD(arg0, f32 *, 8) + (M2C_FIELD(arg0, f32 *, 0x20) * M2C_FIELD(&D_8007DB78, f32 *, 0x14)));
    temp_f0 = M2C_FIELD(arg0, f32 *, 0x54) - M2C_FIELD(&D_8007DB78, f32 *, 0x14);
    M2C_FIELD(arg0, f32 *, 0x54) = temp_f0;
    if (temp_f0 <= 0.0f) {
        M2C_FIELD(arg0, f32 *, 0x54) = 0.0f;
    }
    temp_f5 = M2C_FIELD(arg0, f32 *, 0x58) + (M2C_FIELD(arg0, f32 *, 0x5C) * M2C_FIELD(&D_8007DB78, f32 *, 0x14));
    temp_v1 = func_80296698(M2C_FIELD(arg0, s32 *, 0x6C)) - 1;
    M2C_FIELD(arg0, f32 *, 0x58) = temp_f5;
    if ((temp_v1 != 0) && ((f32) temp_v1 < temp_f5)) {
        M2C_FIELD(arg0, f32 *, 0x58) = (f32) ((s32) temp_f5 % temp_v1);
    }
    temp_v0 = func_80296738(M2C_FIELD(arg0, s32 *, 0x6C));
    D_8002C1B0 = temp_v0;
    if (temp_v0 != 0) {
        temp_f0_2 = (M2C_FIELD(arg0, f32 *, 0x54) / M2C_FIELD(arg0, f32 *, 0x50)) * *(f32 *)0x2159AC;
        temp_f5_2 = *(f32 *)0x2159B0;
        if (temp_f5_2 <= temp_f0_2) {
            var_s2 = ((s32) (temp_f0_2 - temp_f5_2) | 0x80000000) & 0xFF;
        } else {
            var_s2 = (s32) temp_f0_2 & 0xFF;
        }
        if (var_s2 != 0) {
            temp_v0_2 = func_8021E37C(4);
            if (temp_v0_2 != NULL) {
                temp_f20 = *(f32 *)0x2159B4;
                temp_f20_2 = M2C_FIELD(arg0, f32 *, 0x4C) * func_801132A0(M2C_FIELD(arg0, f32 *, 0x2C) * temp_f20);
                temp_f0_3 = func_80113BE0(M2C_FIELD(arg0, f32 *, 0x2C) * temp_f20);
                M2C_FIELD(temp_v0_2, s16 *, 4) = 0;
                M2C_FIELD(temp_v0_2, s16 *, 0x14) = 0;
                M2C_FIELD(temp_v0_2, s16 *, 0x24) = 0;
                M2C_FIELD(temp_v0_2, s16 *, 0x34) = 0;
                temp_f3 = (s32) temp_f20_2;
                temp_f3_2 = (s32) -temp_f20_2;
                temp_f5_3 = M2C_FIELD(arg0, f32 *, 0x4C) * temp_f0_3;
                M2C_FIELD(temp_v0_2, s16 *, 0) = (s16) temp_f3;
                M2C_FIELD(temp_v0_2, s16 *, 0x12) = (s16) temp_f3_2;
                M2C_FIELD(temp_v0_2, s16 *, 0x20) = (s16) temp_f3_2;
                M2C_FIELD(temp_v0_2, s16 *, 0x32) = (s16) temp_f3;
                temp_f3_3 = (s32) temp_f5_3;
                M2C_FIELD(temp_v0_2, s16 *, 2) = (s16) temp_f3_3;
                M2C_FIELD(temp_v0_2, s16 *, 0x10) = (s16) temp_f3_3;
                temp_f3_4 = (s32) -temp_f5_3;
                M2C_FIELD(temp_v0_2, s16 *, 0x22) = (s16) temp_f3_4;
                M2C_FIELD(temp_v0_2, s16 *, 0x30) = (s16) temp_f3_4;
                M2C_FIELD(temp_v0_2, s16 *, 6) = 0;
                temp_f3_5 = (s32) M2C_FIELD(arg0, f32 *, 0x58);
                temp_a2 = (temp_f3_5 * 0x10) + D_8002C1B0;
                temp_v1_2 = var_s2 * 0x01010101;
                M2C_FIELD(temp_v0_2, s16 *, 0xA) = 0;
                M2C_FIELD(temp_v0_2, s32 *, 0xC) = temp_v1_2;
                M2C_FIELD(temp_v0_2, s16 *, 0x16) = 0;
                M2C_FIELD(temp_v0_2, s16 *, 8) = (s16) (M2C_FIELD(temp_a2, u8 *, 4) << 6);
                M2C_FIELD(temp_v0_2, s16 *, 0x18) = (s16) (M2C_FIELD(temp_a2, u8 *, 4) << 6);
                M2C_FIELD(temp_v0_2, s32 *, 0x1C) = temp_v1_2;
                M2C_FIELD(temp_v0_2, s16 *, 0x26) = 0;
                M2C_FIELD(temp_v0_2, s16 *, 0x28) = 0;
                M2C_FIELD(temp_v0_2, s16 *, 0x1A) = (s16) (M2C_FIELD(temp_a2, u8 *, 5) << 6);
                M2C_FIELD(temp_v0_2, s32 *, 0x2C) = temp_v1_2;
                M2C_FIELD(temp_v0_2, s16 *, 0x36) = 0;
                M2C_FIELD(temp_v0_2, s16 *, 0x3A) = 0;
                M2C_FIELD(temp_v0_2, s16 *, 0x2A) = (s16) (M2C_FIELD(temp_a2, u8 *, 5) << 6);
                M2C_FIELD(temp_v0_2, s16 *, 0x38) = 0;
                M2C_FIELD(temp_v0_2, s32 *, 0x3C) = temp_v1_2;
                func_8022E6D0(temp_v0_2, temp_f3_5, 0x46, arg0);
            }
        }
    }
}
