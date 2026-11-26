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

void *func_8021F804();
extern u16 D_8002C110;
extern u16 D_8002C112;
extern s32 D_800569CC;
extern char D_800569E0[];

void func_8021F8CC(f32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, u16 arg10, u16 arg11, s32 arg12, s32 arg13, s32 arg14, s32 arg15) {
    s32 unksp23;
    s32 unksp27;
    s32 unksp2B;
    u16 sp16;
    u16 sp1E;
    s32 sp20;
    s32 sp24;
    s32 sp28;
    f32 temp_fv0f;
    f32 temp_fv1;
    s32 temp_ft1f;
    s32 temp_ft1f_2;
    s32 temp_ft1f_3;
    s32 temp_ft1f_4;
    s32 temp_ft1f_5;
    s32 var_a1;
    void *temp_v0;

    sp20 = arg12;
    sp24 = arg13;
    sp16 = (u16) arg6;
    sp1E = (u16) arg7;
    sp28 = arg14;
    if ((arg15 & 0xFF) && (temp_ft1f = (s32) (((arg0 - arg2) * arg4) + arg2), temp_ft1f_2 = (s32) (((arg1 - arg3) * arg5) + arg3), temp_ft1f_3 = (s32) ((f32) (s16) arg6 * arg4), temp_ft1f_4 = (s32) ((f32) (s16) arg7 * arg5), ((s16) temp_ft1f_3 > 0)) && ((s16) temp_ft1f_4 > 0) && ((s16) temp_ft1f < (s32) D_8002C110) && (((s16) temp_ft1f + (s16) temp_ft1f_3) >= 0) && ((s16) temp_ft1f_2 < (s32) D_8002C112) && (((s16) temp_ft1f_2 + (s16) temp_ft1f_4) >= 0) && (temp_v0 = func_8021F804((s16) temp_ft1f_3, (s16) temp_ft1f_4), (temp_v0 != NULL))) {
        M2C_FIELD(temp_v0, s16 *, 0) = (s16) temp_ft1f;
        M2C_FIELD(temp_v0, s16 *, 2) = (s16) temp_ft1f_2;
        M2C_FIELD(temp_v0, s16 *, 4) = (s16) temp_ft1f_3;
        M2C_FIELD(temp_v0, s16 *, 6) = (s16) temp_ft1f_4;
        M2C_FIELD(temp_v0, s16 *, 8) = (s16) arg6;
        M2C_FIELD(temp_v0, s16 *, 0xA) = (s16) arg7;
        M2C_FIELD(temp_v0, s32 *, 0xC) = arg8;
        M2C_FIELD(temp_v0, s8 *, 0x14) = (s8) arg10;
        M2C_FIELD(temp_v0, s8 *, 0x15) = (s8) arg11;
        M2C_FIELD(temp_v0, s32 *, 0x10) = arg9;
        M2C_FIELD(temp_v0, u8 *, 0x18) = unksp23;
        M2C_FIELD(temp_v0, u8 *, 0x19) = unksp27;
        M2C_FIELD(temp_v0, s8 *, 0x1B) = (s8) arg15;
        M2C_FIELD(temp_v0, u8 *, 0x1A) = unksp2B;
        if (arg9 != 0) {
            var_a1 = 0x800;
            D_800569CC += 0xC;
        } else {
            var_a1 = 0x1000;
        }
        temp_fv1 = *(s32 *)(((arg11 & 0xFFFF) * 4) + D_800569E0);
        temp_fv0f = (f32) var_a1;
        if (temp_fv0f < ((f32) ((s16) sp16 * (s16) sp1E) * temp_fv1)) {
            temp_ft1f_5 = (s32) (temp_fv0f / ((f32) (s16) sp16 * temp_fv1));
            M2C_FIELD(temp_v0, s16 *, 0x16) = 3;
            D_800569CC = D_800569CC + 1 + ((s16) ((s32) (((s16) sp1E + (s16) temp_ft1f_5) - 1) / (s16) temp_ft1f_5) * 0xB);
            return;
        }
        M2C_FIELD(temp_v0, s16 *, 0x16) = 2;
        D_800569CC += 0xC;
    }
}
