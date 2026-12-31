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

/* Point handed to transform_motion_point, zeroed as integers. */
typedef struct { s32 x; s32 y; s32 z; } MotionPoint4;
typedef struct { u8 pad0[0x150]; MotionPoint4 previousPoint; } CameraShakeTracker4;
typedef struct { u8 pad0[0x10C]; s32 motionPointTable; } ActorWithMotionPoints4;
extern ActorWithMotionPoints4 *gActor;
extern CameraShakeTracker4 *gActorObject4;
void transform_motion_point(s32, s32, MotionPoint4 *, MotionPoint4 *);
void check_camera_shake_on_motion_segment(void);

/**
 * Seed the stored previous point for tracked motion point 4, then run
 * its camera-shake update. Transforms the origin (0, 0, 0) through
 * motion point 4 of the current actor into the tracker's
 * previous-point slot at +0x150, so the segment test in
 * check_camera_shake_on_motion_segment starts from this point instead
 * of a stale one. Sibling of prime_tracked_motion_point_27_camera_shake.
 */
void prime_tracked_motion_point_4_camera_shake(void) {
    MotionPoint4 originPoint;

    originPoint.x = 0;
    originPoint.y = 0;
    originPoint.z = 0;
    transform_motion_point(gActor->motionPointTable, 4, &originPoint, &gActorObject4->previousPoint);
    check_camera_shake_on_motion_segment();
}
