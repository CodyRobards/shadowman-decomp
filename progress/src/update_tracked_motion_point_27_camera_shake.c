/* Point handed to transform_motion_point: x/z are zeroed as integers and
 * y carries a ROM float, matching how the caller builds the same point. */
typedef struct { s32 x; f32 y; s32 z; } MotionPoint27;
typedef struct { u8 pad0[0x66]; u8 contactFlag; u8 pad67[0x144 - 0x67]; MotionPoint27 previousPoint; } CameraShakeTracker27;
typedef struct { u8 pad0[0x10C]; s32 motionPointTable; } ActorWithMotionPoints27;
extern ActorWithMotionPoints27 *gActor;
extern CameraShakeTracker27 *gActorObject4;
s32 shake_camera_on_segment_contact(MotionPoint27 *, MotionPoint27 *, f32);
void transform_motion_point(s32, s32, MotionPoint27 *, MotionPoint27 *);

/**
 * Update tracked motion point 27 and shake the camera if the segment
 * from the previous point to the new one touches the camera.
 *
 * The new world point comes from transforming (0, ROM float at
 * 0x214378, 0) through motion point 0x1B of the current actor. If no
 * contact has been flagged yet (byte at +0x66 of the tracker), the
 * segment from the new point to the stored previous point (+0x144)
 * is tested with radius 30; a hit sets the contact flag. The new
 * point is then always stored as the previous point for the next
 * update. Sibling of update_tracked_motion_point_19_camera_shake.
 */
void update_tracked_motion_point_27_camera_shake(void) {
    MotionPoint27 localPoint;
    MotionPoint27 worldPoint;
    localPoint.x = 0;
    localPoint.z = 0;
    *(f32 *)&localPoint.y = *(f32 *)0x214378;
    transform_motion_point(gActor->motionPointTable, 0x1B, &localPoint, &worldPoint);
    if (gActorObject4->contactFlag == 0) {
        if ((u8)shake_camera_on_segment_contact(&worldPoint, &gActorObject4->previousPoint, 30.000002f)) {
            gActorObject4->contactFlag = 1;
        }
    }
    gActorObject4->previousPoint = worldPoint;
}
