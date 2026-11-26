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

void *func_801088D4();                              /* extern */
M2C_UNK func_80116EB0(M2C_UNK *, void *, M2C_UNK);  /* extern */
extern u8 D_8004DAD4;
extern M2C_UNK D_8004DAE0;
extern M2C_UNK D_8004DF20;

u8 func_80108908(s16 arg0, s8 arg1, s8 arg2, s16 arg3, f32 arg4, u8 arg5) {
    s32 var_v0_2;
    u8 var_v0;
    void *temp_v0;

    if ((D_8004DAD4 << 0x18) > 0) {
        var_v0 = -1U;
        if (arg3 >= 0xFA0) {
            temp_v0 = func_801088D4();
            if (temp_v0 == NULL) {
                goto block_3;
            }
            var_v0_2 = 2;
            if (!(arg5 & 0xFF)) {
                var_v0_2 = 1;
            }
            M2C_FIELD(temp_v0, s32 *, 0) = var_v0_2;
            M2C_FIELD(temp_v0, s32 *, 4) = 5;
            M2C_FIELD(temp_v0, s8 *, 9) = arg1;
            M2C_FIELD(temp_v0, s8 *, 0xA) = arg2;
            M2C_FIELD(temp_v0, s16 *, 0xC) = arg0;
            M2C_FIELD(temp_v0, s16 *, 0xE) = arg3;
            M2C_FIELD(temp_v0, f32 *, 0x10) = arg4;
            M2C_FIELD(temp_v0, u8 *, 8) = (u8) M2C_FIELD(&D_8004DAE0, u8 *, 0x128);
            func_80116EB0(&D_8004DF20, temp_v0, 1);
            M2C_FIELD(&D_8004DAE0, u8 *, 0x128) = (u8) ((M2C_FIELD(&D_8004DAE0, u8 *, 0x128) + 1) & 0x7F);
            D_8004DAD4 -= 1;
            var_v0 = M2C_FIELD(temp_v0, u8 *, 8);
            /* Duplicate return node #7. Try simplifying control flow for better match */
            return var_v0;
        }
        return var_v0;
    }
block_3:
    return -1U;
}
