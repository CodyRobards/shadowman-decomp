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

M2C_UNK transform_motion_point(s32, M2C_UNK, s32 *, s32);    /* extern */
M2C_UNK update_tracked_motion_point_23_camera_shake();                            /* extern */
extern void *gActor;
extern s32 gActorObject4;

/**
 * Primes the camera-shake tracker for motion point 23 (0x17): transforms the local zero point through
 * the current actor's motion-point table (at gActor+0x10C) into the tracker's stored previous point
 * (gActorObject4+0x15C), then runs update_tracked_motion_point_23_camera_shake, which recomputes the
 * point, tests its segment against the camera and stores it back as the previous point. Sibling of
 * prime_tracked_motion_point_19/27_camera_shake.
 */
void prime_tracked_motion_point_23_camera_shake(void) {
    s32 localPoint[3];

    localPoint[0] = 0;
    localPoint[1] = 0;
    localPoint[2] = 0;
    transform_motion_point(M2C_FIELD(gActor, const s32 *, 0x10C), 0x17, localPoint, gActorObject4 + 0x15C);
    update_tracked_motion_point_23_camera_shake();
}

