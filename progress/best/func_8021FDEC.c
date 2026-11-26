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

void func_8021FDEC(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s32 arg4, s32 arg5, u16 arg6, u16 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11) {
    s32 unksp23;
    s16 sp16;
    s16 sp1E;
    s32 sp20;
    f32 temp_fv0f;
    f32 temp_fv1;
    s32 temp_fv1f;
    s32 var_a1;
    void *temp_v0;

    sp16 = arg2;
    sp1E = arg3;
    sp20 = arg10;
    if ((arg11 & 0xFF) && (arg0 < (s32) D_8002C110) && ((arg0 + arg2) >= 0) && (arg1 < (s32) D_8002C112) && ((arg1 + arg3) >= 0) && (temp_v0 = func_8021F804(), (temp_v0 != NULL))) {
        M2C_FIELD(temp_v0, s16 *, 0) = arg0;
        M2C_FIELD(temp_v0, s16 *, 2) = arg1;
        M2C_FIELD(temp_v0, s16 *, 4) = arg2;
        M2C_FIELD(temp_v0, s16 *, 6) = arg3;
        M2C_FIELD(temp_v0, s16 *, 8) = arg2;
        M2C_FIELD(temp_v0, s16 *, 0xA) = arg3;
        M2C_FIELD(temp_v0, s32 *, 0xC) = arg4;
        M2C_FIELD(temp_v0, s8 *, 0x14) = (s8) arg6;
        M2C_FIELD(temp_v0, s8 *, 0x15) = (s8) arg7;
        M2C_FIELD(temp_v0, s8 *, 0x18) = (s8) arg8;
        M2C_FIELD(temp_v0, s8 *, 0x19) = (s8) arg9;
        M2C_FIELD(temp_v0, s32 *, 0x10) = arg5;
        M2C_FIELD(temp_v0, s8 *, 0x1B) = (s8) arg11;
        M2C_FIELD(temp_v0, u8 *, 0x1A) = unksp23;
        if (arg5 != 0) {
            var_a1 = 0x800;
            D_800569CC += 0xC;
        } else {
            var_a1 = 0x1000;
        }
        temp_fv1 = *(s32 *)(((arg7 & 0xFFFF) * 4) + D_800569E0);
        temp_fv0f = (f32) var_a1;
        if (temp_fv0f < ((f32) ((s16) (u16) sp16 * (s16) (u16) sp1E) * temp_fv1)) {
            temp_fv1f = (s32) (temp_fv0f / ((f32) (s16) (u16) sp16 * temp_fv1));
            M2C_FIELD(temp_v0, s16 *, 0x16) = 1;
            D_800569CC = D_800569CC + 1 + ((s16) ((s32) (((s16) (u16) sp1E + (s16) temp_fv1f) - 1) / (s16) temp_fv1f) * 0xB);
            return;
        }
        M2C_FIELD(temp_v0, s16 *, 0x16) = 0;
        D_800569CC += 0xC;
    }
}
