/* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2, tried by autopilot */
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

M2C_UNK start_motion(M2C_UNK *, M2C_UNK *, s16, M2C_UNK, s32, s32); /* extern */
extern f32 gTransitionRadiusSq;
extern M2C_UNK gCameraMotion;
extern M2C_UNK gCamera;

void func_802C3DA0(void) {
    M2C_UNK *__base_D_80075518;
    if ((gTransitionRadiusSq == *(f32 *)0x218410)) {
        __base_D_80075518 = &gCameraMotion;
        if ((M2C_FIELD(__base_D_80075518, u16 *, 0x1C) & 2)) {
            start_motion(&gCamera, __base_D_80075518, M2C_FIELD(__base_D_80075518, s16 *, 0x22), 0x14, (s32) M2C_FIELD(__base_D_80075518, s16 *, 0x28), 2);
        }
    }
}

