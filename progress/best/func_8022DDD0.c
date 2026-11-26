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

M2C_UNK func_80104980(M2C_UNK, s32, M2C_UNK *, M2C_UNK *); /* extern */
s32 func_80104BC0(M2C_UNK *, M2C_UNK);              /* extern */
M2C_UNK func_8022FE7C(s32);                         /* extern */
s32 func_802304E0(s32);                             /* extern */
extern M2C_UNK D_8004AE08;
extern M2C_UNK D_8004AE18;
extern M2C_UNK D_80059848;

void func_8022DDD0(u8 arg0, s16 arg1, s8 arg2, s8 arg3, s32 arg4) {
    s32 temp_v0;

    if (arg0 < 7U) {
        M2C_FIELD(&D_80059848, u8 *, 0) = arg0;
        M2C_FIELD(&D_80059848, s8 *, 5) = 4;
        M2C_FIELD(&D_80059848, s8 *, 6) = 2;
        M2C_FIELD(&D_80059848, u8 *, 1) = arg0;
        M2C_FIELD(&D_80059848, s16 *, 0xA) = arg1;
        M2C_FIELD(&D_80059848, s16 *, 8) = arg1;
        M2C_FIELD(&D_80059848, s8 *, 2) = arg2;
        M2C_FIELD(&D_80059848, s8 *, 3) = arg3;
        M2C_FIELD(&D_80059848, s8 *, 4) = (s8) arg4;
        if ((u32) (arg0 - 4) < 2U) {
            if (M2C_FIELD(&D_80059848, s32 *, 0xC) == 0) {
                temp_v0 = func_802304E0(func_80104BC0(&D_8004AE08, 0x3A));
                M2C_FIELD(&D_80059848, s32 *, 0xC) = temp_v0;
                func_80104980(0x3A, temp_v0, &D_8004AE08, &D_8004AE18);
            }
        } else if (M2C_FIELD(&D_80059848, s32 *, 0xC) != 0) {
            func_8022FE7C(M2C_FIELD(&D_80059848, s32 *, 0xC));
            M2C_FIELD(&D_80059848, s32 *, 0xC) = 0;
        }
    }
}
