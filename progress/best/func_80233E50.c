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

extern int D_8002C0F8;
extern int D_8002C0FC;
s32 func_8023988C();
extern u16 D_8002C110;
extern u16 D_8002C112;

typedef struct { unsigned char pad_0[216]; float field_D8; unsigned char pad_DC[4]; float field_E0; float field_E4; float field_E8; float field_EC; float field_F0; float field_F4; float field_F8; float field_FC; float field_100; } __repair_record_arg0;
void func_80233E50(void *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6) {
    f32 temp_f0;
    f32 temp_f11;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f4;
    f32 temp_f7;
    f32 temp_f8;

    temp_f11 = (f32) D_8002C0F8 / (f32) D_8002C110;
    temp_f2 = (f32) D_8002C0FC / (f32) D_8002C112;
    temp_f4 = (arg3 - arg1) * temp_f11;
    temp_f0 = *(f32 *)0x2022F0;
    temp_f1 = (arg4 - arg2) * temp_f2;
    ((__repair_record_arg0*)arg0)->field_FC = temp_f4;
    ((__repair_record_arg0*)arg0)->field_100 = temp_f1;
    temp_f7 = (arg1 * temp_f11) + (temp_f4 * temp_f0);
    temp_f8 = (arg2 * temp_f2) + (temp_f1 * temp_f0);
    ((__repair_record_arg0*)arg0)->field_E0 = temp_f7;
    ((__repair_record_arg0*)arg0)->field_E4 = temp_f8;
    ((__repair_record_arg0*)arg0)->field_D8 = arg5;
    ((__repair_record_arg0*)arg0)->field_F8 = arg6;
    ((__repair_record_arg0*)arg0)->field_E8 = (f32) (temp_f7 - (temp_f4 * temp_f0));
    ((__repair_record_arg0*)arg0)->field_EC = (f32) (temp_f7 + (temp_f4 * temp_f0));
    ((__repair_record_arg0*)arg0)->field_F0 = (f32) (temp_f8 - (((__repair_record_arg0*)arg0)->field_100 * temp_f0));
    ((__repair_record_arg0*)arg0)->field_F4 = (f32) (temp_f8 + (((__repair_record_arg0*)arg0)->field_100 * temp_f0));
    func_8023988C(arg0 + 0x3C);
    func_8023988C(arg0 + 0x6C);
}
