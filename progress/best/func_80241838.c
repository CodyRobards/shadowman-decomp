/* machine draft (m2c) for sn-n64-281 -G8 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64 -ffast-math, tried by autopilot */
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

extern u8 D_8005EA30[];

typedef struct { float field_0; float field_4; float field_8; } __repair_record_D_8005EA30;
void func_80241838(void *arg0, void *arg1, f32 arg2, void *arg3) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f0_5;
    f32 temp_f15;
    f32 temp_f15_2;
    f32 temp_f15_3;
    f32 temp_f15_4;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp;

    M2C_FIELD(arg3, f32 *, 0) = (f32) (M2C_FIELD(arg0, f32 *, 0) - ((__repair_record_D_8005EA30*)D_8005EA30)->field_0);
    M2C_FIELD(arg3, f32 *, 4) = (f32) (M2C_FIELD(arg0, f32 *, 4) - ((__repair_record_D_8005EA30*)D_8005EA30)->field_4);
    temp_f15 = M2C_FIELD(arg0, f32 *, 8) - ((__repair_record_D_8005EA30*)D_8005EA30)->field_8;
    M2C_FIELD(arg3, f32 *, 0x28) = (f32) (M2C_FIELD(arg3, f32 *, 0) - arg2);
    M2C_FIELD(arg3, f32 *, 8) = temp_f15;
    M2C_FIELD(arg3, f32 *, 0x34) = (f32) (M2C_FIELD(arg3, f32 *, 0) + arg2);
    M2C_FIELD(arg3, f32 *, 0x18) = arg2;
    M2C_FIELD(arg3, f32 *, 0x2C) = (f32) (M2C_FIELD(arg3, f32 *, 4) - arg2);
    M2C_FIELD(arg3, f32 *, 0x30) = (f32) (temp_f15 - arg2);
    M2C_FIELD(arg3, f32 *, 0x3C) = (f32) (temp_f15 + arg2);
    M2C_FIELD(arg3, f32 *, 0x38) = (f32) (M2C_FIELD(arg3, f32 *, 4) + arg2);
    temp_f0 = M2C_FIELD(arg1, f32 *, 0) - ((__repair_record_D_8005EA30*)D_8005EA30)->field_0;
    M2C_FIELD(arg3, f32 *, 0x80) = temp_f0;
    M2C_FIELD(arg3, f32 *, 0xC) = temp_f0;
    temp_f0_2 = M2C_FIELD(arg1, f32 *, 4) - ((__repair_record_D_8005EA30*)D_8005EA30)->field_4;
    M2C_FIELD(arg3, f32 *, 0x84) = temp_f0_2;
    M2C_FIELD(arg3, f32 *, 0x10) = temp_f0_2;
    temp_f0_3 = M2C_FIELD(arg1, f32 *, 8) - ((__repair_record_D_8005EA30*)D_8005EA30)->field_8;
    M2C_FIELD(arg3, f32 *, 0x88) = temp_f0_3;
    M2C_FIELD(arg3, f32 *, 0x14) = temp_f0_3;
    temp_f15_2 = M2C_FIELD(arg3, f32 *, 0xC) - M2C_FIELD(arg3, f32 *, 0);
    temp_f0_4 = M2C_FIELD(arg3, f32 *, 0x10) - M2C_FIELD(arg3, f32 *, 4);
    M2C_FIELD(arg3, f32 *, 0x1C) = temp_f15_2;
    M2C_FIELD(arg3, f32 *, 0x20) = temp_f0_4;
    temp_f15_3 = M2C_FIELD(arg3, f32 *, 0x14) - M2C_FIELD(arg3, f32 *, 8);
    temp_f0_5 = *(f32 *)0x2027A0;
    M2C_FIELD(arg3, f32 *, 0x24) = temp_f15_3;
    M2C_FIELD(arg3, f32 *, 0x44) = (f32) (M2C_FIELD(arg3, f32 *, 0x10) - arg2);
    M2C_FIELD(arg3, f32 *, 0x40) = (f32) (M2C_FIELD(arg3, f32 *, 0xC) - arg2);
    M2C_FIELD(arg3, f32 *, 0x4C) = (f32) (M2C_FIELD(arg3, f32 *, 0xC) + arg2);
    M2C_FIELD(arg3, f32 *, 0x48) = (f32) (M2C_FIELD(arg3, f32 *, 0x14) - arg2);
    temp = temp_f15_3 * temp_f15_3;
    temp_f3 = (temp_f0_4 * temp_f0_4) + (temp_f15_2 * temp_f15_2) + temp;
    M2C_FIELD(arg3, f32 *, 0x50) = (f32) (M2C_FIELD(arg3, f32 *, 0x10) + arg2);
    M2C_FIELD(arg3, f32 *, 0x54) = (f32) (M2C_FIELD(arg3, f32 *, 0x14) + arg2);
    M2C_FIELD(arg3, f32 *, 0x6C) = (f32) (M2C_FIELD(arg3, f32 *, 4) + (M2C_FIELD(arg3, f32 *, 0x20) * temp_f0_5));
    M2C_FIELD(arg3, f32 *, 0x5C) = temp_f3;
    temp_f3_2 = sqrtf(temp_f3);
    M2C_FIELD(arg3, f32 *, 0x68) = (f32) (M2C_FIELD(arg3, f32 *, 0) + (M2C_FIELD(arg3, f32 *, 0x1C) * temp_f0_5));
    M2C_FIELD(arg3, f32 *, 0x58) = temp_f3_2;
    M2C_FIELD(arg3, f32 *, 0x70) = (f32) (M2C_FIELD(arg3, f32 *, 8) + (temp_f15_3 * temp_f0_5));
    M2C_FIELD(arg3, s32 *, 0x78) = 0;
    M2C_FIELD(arg3, s32 *, 0x98) = 0;
    temp_f15_4 = M2C_FIELD(arg3, f32 *, 0x58) + arg2;
    D_8006A5B0 = 0;
    M2C_FIELD(arg3, f32 *, 0x60) = (f32) (*(f32 *)0x2027A4 / M2C_FIELD(arg3, f32 *, 0x5C));
    __repair_rows: { do { M2C_FIELD(arg3, f32 *, 0x74) = (f32) (2.0f * temp_f3_2); } while (0); }
if (0) goto __repair_rows;
    M2C_FIELD(arg3, f32 *, 0x7C) = temp_f15_4;
    M2C_FIELD(arg3, f32 *, 0x64) = temp_f15_4;
}
