typedef struct { s32 x; s32 y; s32 z; } MotionPointInput23;
typedef struct { f32 x; f32 y; f32 z; } TrackedPoint23;
typedef struct { u8 pad00[0x66]; u8 contactFlag; u8 pad67[0x15C - 0x67]; TrackedPoint23 previousPoint; } CameraShakeTracker23;
typedef struct { u8 pad00[0x10C]; s32 motionPointTable; } ActorWithMotionPoints23;
extern ActorWithMotionPoints23 *gActor;
extern CameraShakeTracker23 *gActorObject4;
s32 shake_camera_on_segment_contact(TrackedPoint23 *, TrackedPoint23 *, f32);
void transform_motion_point(s32, s32, MotionPointInput23 *, TrackedPoint23 *);

/**
 * Update tracked motion point 23 and shake the camera if the segment
 * from the previous point to the new one touches the camera.
 *
 * The new world point comes from transforming the zero point through
 * motion point 0x17 of the current actor. If no contact has been
 * flagged yet (byte at +0x66 of the tracker), the segment from the new
 * point to the stored previous point (+0x15C) is tested with radius
 * 15; a hit flags the contact (shaking the camera inside the test).
 * The new point is then always stored as the previous point for the
 * next update. Sibling of update_tracked_motion_point_19/27_camera_shake.
 */
void update_tracked_motion_point_23_camera_shake(void) {
    MotionPointInput23 localPoint;
    TrackedPoint23 worldPoint;

    localPoint.x = 0;
    localPoint.y = 0;
    localPoint.z = 0;
    transform_motion_point(gActor->motionPointTable, 0x17, &localPoint, &worldPoint);
    if (gActorObject4->contactFlag == 0) {
        if (shake_camera_on_segment_contact(&worldPoint, &gActorObject4->previousPoint, 15.000001f) & 0xFF) {
            gActorObject4->contactFlag = 1;
        }
    }
    gActorObject4->previousPoint = worldPoint;
}
