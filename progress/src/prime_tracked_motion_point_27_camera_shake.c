/* Point handed to transform_motion_point: x/z are zeroed as integers and
 * y carries a ROM float, matching how the update builds the same point. */
typedef struct { s32 x; f32 y; s32 z; } MotionPoint27;
typedef struct { u8 pad0[0x144]; MotionPoint27 previousPoint; } CameraShakeTracker27;
typedef struct { u8 pad0[0x10C]; s32 motionPointTable; } ActorWithMotionPoints27;
extern ActorWithMotionPoints27 *gActor;
extern CameraShakeTracker27 *gActorObject4;
void transform_motion_point(s32, s32, MotionPoint27 *, MotionPoint27 *);
void update_tracked_motion_point_27_camera_shake(void);

/**
 * Seed the stored previous point for tracked motion point 27, then run
 * its camera-shake update.
 *
 * Transforms (0, ROM float at 0x21437C, 0) through motion point 0x1B of
 * the current actor into the tracker's previous-point slot at +0x144,
 * so the segment test in update_tracked_motion_point_27_camera_shake
 * starts from this point instead of a stale one.
 */
void prime_tracked_motion_point_27_camera_shake(void) {
    MotionPoint27 localPoint;
    localPoint.x = 0;
    localPoint.z = 0;
    *(f32 *)&localPoint.y = *(f32 *)0x21437C;
    transform_motion_point(gActor->motionPointTable, 0x1B, &localPoint, &gActorObject4->previousPoint);
    update_tracked_motion_point_27_camera_shake();
}
