typedef struct { f32 x, y, z; } TrackedPoint;
typedef struct { s32 x; s32 y; f32 z; } MotionPointInput;
typedef struct { u8 pad00[0x66]; u8 contactFlag; u8 pad67[0x144 - 0x67]; TrackedPoint previousPoint; } CameraShakeTracker;
typedef struct { u8 pad00[0x10C]; s32 motionPointTable; } ActorWithMotionPoints;
extern ActorWithMotionPoints *gActor;
extern CameraShakeTracker *D_8007B1A0;
s32 shake_camera_on_segment_contact(TrackedPoint *, TrackedPoint *, f32);
void transform_motion_point(s32, s32, MotionPointInput *, TrackedPoint *);

/**
 * Update tracked motion point 19 and shake the camera if the segment
 * from the previous point to the new one touches the camera.
 *
 * The new world point comes from transforming (0, 0, constant at
 * 0x214CDC) through motion point 0x13 of the current actor. If no
 * contact has been flagged yet (byte at +0x66 of the tracker) and the
 * point has moved further than the squared-distance constant at
 * 0x214CE0 from the stored previous point (+0x144), the segment from
 * the new point to the previous point is tested with radius 27;
 * a hit sets the contact flag. The new point is then always stored
 * as the previous point for the next update.
 */
void update_tracked_motion_point_19_camera_shake(void) {
    MotionPointInput localPoint;
    TrackedPoint worldPoint;
    f32 dx, dy, dz;

    localPoint.x = 0;
    localPoint.y = 0;
    localPoint.z = *(f32 *)0x214CDC;
    transform_motion_point(gActor->motionPointTable, 0x13, &localPoint, &worldPoint);
    if (D_8007B1A0->contactFlag == 0) {
        dx = worldPoint.x - D_8007B1A0->previousPoint.x;
        dy = worldPoint.y - D_8007B1A0->previousPoint.y;
        dz = worldPoint.z - D_8007B1A0->previousPoint.z;
        if (*(f32 *)0x214CE0 < dx * dx + dy * dy + dz * dz) {
            if (shake_camera_on_segment_contact(&worldPoint, &D_8007B1A0->previousPoint, 27.000002f) & 0xFF) {
                D_8007B1A0->contactFlag = 1;
            }
        }
    }
    D_8007B1A0->previousPoint = worldPoint;
}
