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
/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */

void *func_8021F804();
extern u16 D_8002C110;
extern u16 D_8002C112;
extern s32 D_800569CC;
extern char D_800569E0[];

typedef struct {
    s16 m0;
    s16 m2;
    s16 m4;
    s16 m6;
    s16 m8;
    s16 mA;
    s32 mC;
    s32 m10;
    s8 m14;
    s8 m15;
    s16 m16;
    u8 m18;
    u8 m19;
    u8 m1A;
    s8 m1B;
} Rec_func_8021F8CC_temp_v0;

void func_8021F8CC(f32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, u16 arg10, u16 arg11, s32 arg12, s32 arg13, s32 arg14, s32 arg15) {
    s32 unksp27;
    u16 sp16;
    u16 sp1E;
    s32 sp20;
    s32 sp24;
    s32 sp28;
    f32 temp_fv0f;
    f32 temp_fv1;
    short temp_ft1f;
    short temp_ft1f_2;
    short temp_ft1f_3;
    s32 temp_ft1f_4;
    s32 temp_ft1f_5;
    
    void *temp_v0;

    sp20 = arg12;
    sp24 = arg13;
    sp16 = (u16) arg6;
    sp1E = (u16) arg7;
    sp28 = arg14;
    if ((arg15 & 0xFF) && (temp_ft1f = (s32) (((arg0 - arg2) * arg4) + arg2), temp_ft1f_2 = (s32) (((arg1 - arg3) * arg5) + arg3), temp_ft1f_3 = (s32) ((f32) (s16) arg6 * arg4), temp_ft1f_4 = (s32) ((f32) (s16) arg7 * arg5), ((s16) temp_ft1f_3 > 0)) && ((s16) temp_ft1f_4 > 0) && ((s16) temp_ft1f < (s32) D_8002C110) && (((s16) temp_ft1f + (s16) temp_ft1f_3) >= 0) && ((s16) temp_ft1f_2 < (s32) D_8002C112) && (((s16) temp_ft1f_2 + (s16) temp_ft1f_4) >= 0) && (temp_v0 = func_8021F804((s16) temp_ft1f_3, (s16) temp_ft1f_4), (temp_v0 != NULL))) {
        (((Rec_func_8021F8CC_temp_v0 *) temp_v0)->m0) = (s16) temp_ft1f;
        (((Rec_func_8021F8CC_temp_v0 *) temp_v0)->m2) = (s16) temp_ft1f_2;
        (((Rec_func_8021F8CC_temp_v0 *) temp_v0)->m4) = (s16) temp_ft1f_3;
        (((Rec_func_8021F8CC_temp_v0 *) temp_v0)->m6) = (s16) temp_ft1f_4;
        (((Rec_func_8021F8CC_temp_v0 *) temp_v0)->m8) = (s16) arg6;
        (((Rec_func_8021F8CC_temp_v0 *) temp_v0)->mA) = (s16) arg7;
        (((Rec_func_8021F8CC_temp_v0 *) temp_v0)->mC) = arg8;
        do { do { (((Rec_func_8021F8CC_temp_v0 *) temp_v0)->m14) = (s8) arg10; } while (0); } while (0);
        (((Rec_func_8021F8CC_temp_v0 *) temp_v0)->m15) = (s8) arg11;
        (((Rec_func_8021F8CC_temp_v0 *) temp_v0)->m10) = arg9;
        (((Rec_func_8021F8CC_temp_v0 *) temp_v0)->m18) = arg8;
        (((Rec_func_8021F8CC_temp_v0 *) temp_v0)->m19) = unksp27;
        (((Rec_func_8021F8CC_temp_v0 *) temp_v0)->m1B) = (s8) arg15;
        (((Rec_func_8021F8CC_temp_v0 *) temp_v0)->m1A) = arg7;
        if (arg9 != 0) {
            unksp27 = 0x800;
            D_800569CC += 0xC;
        } else {
            unksp27 = 0x1000;
        }
        temp_fv0f = (f32) unksp27;
        if (temp_fv0f < ((f32) ((s16) sp16 * (s16) ((u16) arg7)) * (temp_fv1 = *(s32 *)(((arg11 & 0xFFFF) + ((arg11 & 0xFFFF) * 3)) + D_800569E0)))) {
            temp_ft1f_5 = (s32) (temp_fv0f / ((f32) (s16) sp16 * temp_fv1));
            (((Rec_func_8021F8CC_temp_v0 *) temp_v0)->m16) = 3;
            D_800569CC = ((D_800569CC)) + ((((s16) ((s32) (((s16) sp1E + (s16) temp_ft1f_5) - 1) / (s16) temp_ft1f_5) * 0xB) + 1));
            return;
        }
        (((Rec_func_8021F8CC_temp_v0 *) temp_v0)->m16) = 2;
        D_800569CC += 0xC;
    }
}
