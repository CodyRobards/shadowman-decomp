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

M2C_UNK start_motion(M2C_UNK *, M2C_UNK *, M2C_UNK, M2C_UNK, s32, s32); /* extern */
M2C_UNK func_802C7278();                            /* extern */
M2C_UNK func_802CC004(M2C_UNK *, M2C_UNK *);        /* extern */
M2C_UNK update_camera_underwater_motion();                            /* extern */
extern s32 gInputHeld;
extern s32 gMotionAccum;
extern f32 D_80030E48;
extern s16 D_80044EC6;
extern f32 D_800458A8;
extern M2C_UNK gCameraMotion;
extern M2C_UNK gCamera;

void func_802CBF54(void) {
    M2C_UNK *__base_D_80075518;
    M2C_UNK *__base_D_80075568;
    __base_D_80075518 = &gCameraMotion;
    if (M2C_FIELD(__base_D_80075518, s16 *, 0x2E) == 0) {
        gMotionAccum = 0;
    }
    __base_D_80075568 = &gCamera;
    if (M2C_FIELD(__base_D_80075568, f32 *, 0x10) <= 0.0f) {
        start_motion(__base_D_80075568, __base_D_80075518, 0x14, 0xA, 0x1E, 2);
    }
    if ((D_80044EC6 != 0) && (M2C_FIELD(__base_D_80075518, s16 *, 0x2E) >= 4)) {
        if (gInputHeld & 2) {
            start_motion(__base_D_80075568, __base_D_80075518, 0x15, 0xA, 0x28, 2);
        } else {
            start_motion(__base_D_80075568, __base_D_80075518, 0x16, 0xA, 0x28, 2);
        }
        goto block_10;
    }
block_10:
    if (gInputHeld & 0x80) {
        D_80030E48 = D_800458A8;
    }
    func_802C7278();
    update_camera_underwater_motion();
}

