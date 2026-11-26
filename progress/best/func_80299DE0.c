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

M2C_UNK func_8021E990(f32, f32, u8, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32); /* extern */
s32 func_80296738(s32);                             /* extern */
extern s32 D_8002C1B0;
extern M2C_UNK D_80036B28;
extern M2C_UNK D_8007DB78;

void func_80299DE0(void *arg0) {
    s32 unksp33;
    s32 sp30;
    f32 temp_f0;
    f32 temp_f5;
    s32 temp_v0;
    s32 temp_v1;
    s32 var_a3;

    M2C_FIELD(arg0, f32 *, 0) = (f32) (M2C_FIELD(arg0, f32 *, 0) + (M2C_FIELD(arg0, f32 *, 0x18) * M2C_FIELD(&D_8007DB78, f32 *, 0x14)));
    M2C_FIELD(arg0, f32 *, 4) = (f32) (M2C_FIELD(arg0, f32 *, 4) + (M2C_FIELD(arg0, f32 *, 0x1C) * M2C_FIELD(&D_8007DB78, f32 *, 0x14)));
    M2C_FIELD(arg0, f32 *, 8) = (f32) (M2C_FIELD(arg0, f32 *, 8) + (M2C_FIELD(arg0, f32 *, 0x20) * M2C_FIELD(&D_8007DB78, f32 *, 0x14)));
    if (!(M2C_FIELD(arg0, u8 *, 0x72) & 1)) {
        M2C_FIELD(arg0, f32 *, 0x1C) = (f32) (M2C_FIELD(arg0, f32 *, 0x1C) - (M2C_FIELD(&D_8007DB78, f32 *, 0x14) * *(f32 *)0x215A7C));
    }
    temp_f5 = M2C_FIELD(arg0, f32 *, 0x58) + (M2C_FIELD(arg0, f32 *, 0x5C) * M2C_FIELD(&D_8007DB78, f32 *, 0x14));
    temp_f0 = (f32) ((s32) M2C_FIELD(arg0, f32 *, 0x50) - 1);
    M2C_FIELD(arg0, f32 *, 0x58) = temp_f5;
    if (temp_f0 < temp_f5) {
        M2C_FIELD(arg0, f32 *, 0x58) = temp_f0;
        M2C_FIELD(arg0, f32 *, 0x54) = 0.0f;
    }
    temp_v0 = func_80296738(M2C_FIELD(arg0, s32 *, 0x6C));
    D_8002C1B0 = temp_v0;
    if (temp_v0 != 0) {
        if (M2C_FIELD(arg0, u8 *, 0x72) & 2) {
            sp30 = (s32) ((M2C_FIELD(arg0, f32 *, 0x54) / M2C_FIELD(arg0, f32 *, 0x50)) * *(f32 *)0x215A80);
        } else {
            sp30 = 0xFF;
        }
        temp_v1 = M2C_FIELD(arg0, s32 *, 0x6C);
        if ((temp_v1 == 0x2C) || (var_a3 = 0x10, (temp_v1 == 0x3A))) {
            var_a3 = 8;
        }
        if (D_8002C1B0 != 0) {
            func_8021E990(M2C_FIELD(arg0, f32 *, 0), M2C_FIELD(arg0, f32 *, 4), M2C_FIELD(&D_80036B28, u8 *, 0), D_8002C1B0, M2C_FIELD(arg0, f32 *, 8), (f32) var_a3, *(f32 *)0x215A84, M2C_FIELD(arg0, f32 *, 0x4C), (s32) M2C_FIELD(&D_80036B28, u8 *, 0), (s32) M2C_FIELD(&D_80036B28, u8 *, 1), (s32) M2C_FIELD(&D_80036B28, u8 *, 2), (s32) unksp33, D_8002C1B0 + ((s32) M2C_FIELD(arg0, f32 *, 0x58) * 0x10));
        }
    }
}
