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

s32 func_80236B20(void *);                          /* extern */
M2C_UNK func_80237054(void *);                      /* extern */
M2C_UNK func_80237470();                            /* extern */
extern s32 D_80069738;

void func_80237638(void *arg0) {
    u16 temp_v0;
    u16 temp_v0_2;

    if (M2C_FIELD(arg0, s32 *, 0x30) != D_80069738) {
        func_80237470();
        return;
    }
    temp_v0 = M2C_FIELD(arg0, u16 *, 0x42) - 1;
    M2C_FIELD(arg0, u16 *, 0x42) = temp_v0;
    if ((temp_v0 << 0x10) <= 0) {
        temp_v0_2 = M2C_FIELD(arg0, u16 *, 0x40) + 1;
        M2C_FIELD(arg0, u16 *, 0x40) = temp_v0_2;
        M2C_FIELD(arg0, u16 *, 0x42) = (u16) M2C_FIELD(arg0, u16 *, 0x50);
        if (*(s32 *)(M2C_FIELD(arg0, s32 *, 0x44) + (s16) temp_v0_2) == 0) {
            M2C_FIELD(arg0, u16 *, 0x40) = 0U;
        }
        M2C_FIELD(arg0, f32 *, 0x18) = (f32) ((f32) (*(s32 *)(M2C_FIELD(arg0, s32 *, 0x44) + (s16) M2C_FIELD(arg0, u16 *, 0x40)) - 0x30) * *(f32 *)0x202418);
    }
    if (func_80236B20(arg0) != 0) {
        func_80237054(arg0);
    }
}
