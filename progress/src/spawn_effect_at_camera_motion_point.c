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

M2C_UNK set_mem(M2C_UNK *, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK transform_motion_point(M2C_UNK *, s32, M2C_UNK *, M2C_UNK *); /* extern */
s32 spawn_effect_at(M2C_UNK *, M2C_UNK *, M2C_UNK *, M2C_UNK, s32, s32); /* extern */
M2C_UNK play_indexed_sound(M2C_UNK *, M2C_UNK);          /* extern */
extern M2C_UNK D_21792C;
extern s32 D_80072BCC;
extern M2C_UNK gCameraMotion;

/**
 * Transforms the zero point by camera-motion entry D_80072BCC (so the result is that entry's
 * translation) and spawns effect definition D_21792C at that point with a zero direction; if the spawn
 * fails, it plays indexed sound 0x48 at the point instead.
 */
void spawn_effect_at_camera_motion_point(void) {
    char zeroPoint[0x10];
    char motionPoint[0x10];

    set_mem(zeroPoint, 0, 0xC);
    transform_motion_point(&gCameraMotion, D_80072BCC, zeroPoint, motionPoint);
    if (spawn_effect_at(motionPoint, zeroPoint, &D_21792C, 0, 0, 0) == 0) {
        play_indexed_sound(motionPoint, 0x48);
    }
}

