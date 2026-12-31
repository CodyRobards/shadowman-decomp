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

s32 __osDisableInt(M2C_UNK, M2C_UNK);               /* extern */
M2C_UNK __osRestoreInt(s32);                        /* extern */
extern u8 D_11821C[];
extern void *D_800285DC;

void init_thread_control_block(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    s32 temp_v0;
    u32 temp_t3;
    void *temp_a0;

    M2C_FIELD(arg0, s32 *, 0x100) = (s32) ((s32) D_11821C >> 0x1F);
    M2C_FIELD(arg0, M2C_UNK **, 0x104) = D_11821C;
    M2C_FIELD(arg0, s32 *, 0x14) = arg1;
    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(arg0, s32 *, 8) = 0;
    M2C_FIELD(arg0, s32 *, 0x11C) = arg2;
    M2C_FIELD(arg0, s32 *, 0x38) = (s32) (arg3 >> 0x1F);
    M2C_FIELD(arg0, s32 *, 0x3C) = arg3;
    M2C_FIELD(arg0, s32 *, 0x118) = 0x0400FF03;
    M2C_FIELD(arg0, s32 *, 0x128) = 0x3F;
    M2C_FIELD(arg0, s32 *, 0x12C) = 0x01000800;
    M2C_FIELD(arg0, s32 *, 0x18) = 0;
    M2C_FIELD(arg0, s16 *, 0x10) = 1;
    M2C_FIELD(arg0, s16 *, 0x12) = 0;
    M2C_FIELD(arg0, s32 *, 4) = arg5;
    temp_t3 = arg4 - 0x10;
    M2C_FIELD(arg0, s32 *, 0xF0) = (s32) ((arg4 >> 0x1F) - 1 + ((arg4 - 0x10) < 0xFFFFFFF0U));
    M2C_FIELD(arg0, u32 *, 0xF4) = (arg4 - 0x10);
    temp_v0 = __osDisableInt(0x0400FF03, 0x01000800);
    temp_a0 = D_800285DC;
    D_800285DC = arg0;
    M2C_FIELD(arg0, M2C_UNK **, 0xC) = temp_a0;
    __osRestoreInt(temp_v0);
}
