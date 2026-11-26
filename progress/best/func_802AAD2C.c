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

void *func_802A5EC4();
extern u32 D_8007BD44;

void *func_802AAD2C(s32 arg0, void *arg1, void *arg2, s32 arg3, s32 arg4) {
    f32 temp_fv1;
    void *temp_v0;

    if ((u32) D_8007BD44 >= 5U) {
        return NULL;
    }
    temp_v0 = func_802A5EC4(arg1, arg3, arg4, 0, 0);
    if (temp_v0 != NULL) {
        M2C_FIELD(temp_v0, s16 *, 0x4E) = 0;
        M2C_FIELD(temp_v0, s32 **, 0x10) = arg2;
        if (arg2 != NULL) {
            M2C_FIELD(temp_v0, f32 *, 0x60) = (f32) M2C_FIELD(arg2, f32 *, 0x24);
            M2C_FIELD(temp_v0, f32 *, 0x64) = (f32) M2C_FIELD(arg2, f32 *, 0x28);
            M2C_FIELD(temp_v0, f32 *, 0x68) = (f32) M2C_FIELD(arg2, f32 *, 0x2C);
        } else {
            M2C_FIELD(temp_v0, f32 *, 0x60) = (f32) M2C_FIELD(temp_v0, f32 *, 0x54);
            M2C_FIELD(temp_v0, f32 *, 0x64) = (f32) M2C_FIELD(temp_v0, f32 *, 0x58);
            M2C_FIELD(temp_v0, f32 *, 0x68) = (f32) M2C_FIELD(temp_v0, f32 *, 0x5C);
            temp_fv1 = *(f32 *)0x2164E0;
            M2C_FIELD(temp_v0, f32 *, 0x60) += (M2C_FIELD(arg1, f32 *, 0) * temp_fv1);
            M2C_FIELD(temp_v0, f32 *, 0x64) += (M2C_FIELD(arg1, f32 *, 4) * temp_fv1);
            M2C_FIELD(temp_v0, f32 *, 0x68) += (M2C_FIELD(arg1, f32 *, 8) * temp_fv1);
        }
        M2C_FIELD(temp_v0, u8 *, 0x48) = 0xFF;
        M2C_FIELD(temp_v0, u8 *, 0x49) = 0xFF;
        M2C_FIELD(temp_v0, u8 *, 0x4A) = 0xFF;
        M2C_FIELD(temp_v0, u8 *, 0x50) |= 1;
        M2C_FIELD(temp_v0, f32 *, 0x38) = *(f32 *)(f32 *)0x2164E4;
        D_8007BD44 += 1;
    }
    return temp_v0;
}
