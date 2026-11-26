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

f32 func_80113BE0(f32);                             /* extern */
M2C_UNK func_80116EB0(M2C_UNK *, M2C_UNK *, M2C_UNK); /* extern */
extern M2C_UNK D_8002D1B4;
extern M2C_UNK D_8002D1C0;
extern M2C_UNK D_8005901C;
extern M2C_UNK D_80059738;
extern f32 D_80059780;

s32 func_8022B388(void) {
    M2C_UNK *var_a1;
    f32 temp_f5;
    f32 temp_f5_2;
    s32 var_v0;
    s32 var_v0_2;

    if (M2C_FIELD(&D_80059738, u8 *, 0x2E) != 0) {
        M2C_FIELD(&D_80059738, u16 *, 0x30) = (u16) (M2C_FIELD(&D_80059738, u16 *, 0x30) - 1);
        if ((M2C_FIELD(&D_80059738, u16 *, 0x30) << 0x10) <= 0) {
            M2C_FIELD(&D_80059738, u8 *, 0x2E) = 0U;
            var_a1 = &D_8002D1C0;
            var_v0_2 = (s32) (M2C_FIELD(&D_80059738, f32 *, 0x40) - (func_80113BE0(M2C_FIELD(&D_80059738, f32 *, 0x48)) * M2C_FIELD(&D_80059738, f32 *, 0x40)));
            goto block_5;
        }
    } else {
        M2C_FIELD(&D_80059738, u16 *, 0x30) = (u16) (M2C_FIELD(&D_80059738, u16 *, 0x30) - 1);
        if ((M2C_FIELD(&D_80059738, u16 *, 0x30) << 0x10) <= 0) {
            M2C_FIELD(&D_80059738, u8 *, 0x2E) = 1U;
            var_a1 = &D_8002D1B4;
            var_v0_2 = (s32) (func_80113BE0(M2C_FIELD(&D_80059738, f32 *, 0x48)) * M2C_FIELD(&D_80059738, f32 *, 0x3C));
block_5:
            M2C_FIELD(&D_80059738, u16 *, 0x30) = (u16) var_v0_2;
            func_80116EB0(&D_8005901C, var_a1, 1);
            M2C_FIELD(&D_80059738, f32 *, 0x48) = (f32) (M2C_FIELD(&D_80059738, f32 *, 0x48) + M2C_FIELD(&D_80059738, f32 *, 0x44));
        }
    }
    temp_f5 = *(f32 *)0x201E5C;
    if (temp_f5 <= M2C_FIELD(&D_80059738, f32 *, 0x48)) {
        if (M2C_FIELD(&D_80059738, s32 *, 0x34) == 2) {
            temp_f5_2 = temp_f5 - M2C_FIELD(&D_80059738, f32 *, 0x44);
            M2C_FIELD(&D_80059738, f32 *, 0x44) = (f32) -M2C_FIELD(&D_80059738, f32 *, 0x44);
            M2C_FIELD(&D_80059738, f32 *, 0x48) = temp_f5_2;
            if (M2C_FIELD(&D_80059738, u8 *, 0x2E) == 0) {
                M2C_FIELD(&D_80059738, u8 *, 0x2E) = 1U;
                func_80116EB0(&D_8005901C, &D_8002D1B4, 1);
                M2C_FIELD(&D_80059738, u16 *, 0x30) = (u16) (s32) (func_80113BE0(M2C_FIELD(&D_80059738, f32 *, 0x48)) * M2C_FIELD(&D_80059738, f32 *, 0x3C));
            } else {
                M2C_FIELD(&D_80059738, u8 *, 0x2E) = 0U;
                func_80116EB0(&D_8005901C, &D_8002D1C0, 1);
                M2C_FIELD(&D_80059738, u16 *, 0x30) = (u16) (s32) (M2C_FIELD(&D_80059738, f32 *, 0x40) - (func_80113BE0(M2C_FIELD(&D_80059738, f32 *, 0x48)) * M2C_FIELD(&D_80059738, f32 *, 0x40)));
            }
        }
    }
    var_v0 = 1;
    if (!(*(f32 *)0x201E60 <= D_80059780) && !(D_80059780 <= 0.0f)) {
        var_v0 = 0;
    }
    return var_v0;
}
