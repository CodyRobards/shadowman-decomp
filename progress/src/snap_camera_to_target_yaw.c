typedef struct { f32 x, y, z; } CameraVec;
typedef struct {
    u8 pad0[0x1C];
    f32 angle;
    u8 pad20[4];
    CameraVec pos;
    u8 pad30[4];
    f32 matrix[3][3];
} CameraObject;
typedef struct { u8 pad0; u8 flags; } TracedTarget;
typedef struct {
    u8 pad0[0x78];
    s32 unk78;
    u8 pad7C[0x14];
    TracedTarget *target;
} SweepState;
extern SweepState gSweepState;
extern s32 gInputHeld;
extern CameraObject gCamera;
extern u8 gCameraMotion[];
s32 camera_motion_frame_before_limit(void);
void trigger_camera_relative_motion(void);
void spawn_camera_event_effects(void);
void trace_line_mode1(CameraVec *, CameraVec *, f32);
f32 get_object_longest_edge_yaw(TracedTarget *);
void start_motion(void *, void *, s32, s32, s32, s32);

static inline void rotate(CameraVec *out, CameraVec *in, f32 m[3][3]) {
    out->x = in->x * m[0][0] + in->y * m[0][1] + in->z * m[0][2];
    out->y = in->x * m[1][0] + in->y * m[1][1] + in->z * m[1][2];
    out->z = in->x * m[2][0] + in->y * m[2][1] + in->z * m[2][2];
}

/**
 * Camera mode update that tries to align the camera with a target ahead.
 *
 * If the current camera motion is near its end (camera_motion_frame_before_limit) and input
 * bit 4 is not held, it immediately starts camera motion 0x35 and
 * returns. Otherwise it runs the relative-motion trigger and event
 * effects, traces a segment from camera-local (-64, 0, 0) to (-64, 0, 80),
 * and checks the swept target: when the target exists (flag 0x8 set) and
 * its longest-edge yaw is within 10 degrees of the camera angle (allowing
 * 360-degree wraparound), it snaps gCamera.angle to that yaw and returns.
 * In all other cases it falls back to starting camera motion 0x35.
 * Note: camera_motion_frame_before_limit was renamed camera_motion_near_end in the symbol
 * table but this candidate still refers to it by its old name.
 */
void snap_camera_to_target_yaw(void) {
    if (camera_motion_frame_before_limit() != 0 && !(gInputHeld & 4)) {
        start_motion(&gCamera, gCameraMotion, 0x35, 0xA, 0x1E, 2);
        return;
    }
    {
        CameraVec localVec;
        CameraVec traceStart;
        CameraVec traceEnd;

        trigger_camera_relative_motion();
        spawn_camera_event_effects();
        localVec.x = -64.0f;
        localVec.y = 0.0f;
        localVec.z = 0.0f;
        rotate(&traceStart, &localVec, gCamera.matrix);
        traceStart.x += gCamera.pos.x;
        traceStart.y += gCamera.pos.y;
        traceStart.z += gCamera.pos.z;
        localVec.x = -64.0f;
        localVec.y = 0.0f;
        localVec.z = 80.0f;
        rotate(&traceEnd, &localVec, gCamera.matrix);
        traceEnd.x += gCamera.pos.x;
        traceEnd.y += gCamera.pos.y;
        traceEnd.z += gCamera.pos.z;
        trace_line_mode1(&traceStart, &traceEnd, 1.0f);
        if (gSweepState.target == 0 || gSweepState.unk78 == 0 || !(gSweepState.target->flags & 8)) {
            start_motion(&gCamera, gCameraMotion, 0x35, 0xA, 0x1E, 2);
            return;
        }
        {
            f32 targetYaw = get_object_longest_edge_yaw(gSweepState.target);
            f32 yawDiff = fabsf(targetYaw - gCamera.angle);

            if (yawDiff > 360.0f) {
                yawDiff -= 360.0f;
            }
            if (yawDiff < 10.0f || yawDiff > 350.0f) {
                gCamera.angle = targetYaw;
                return;
            }
        }
    }
    start_motion(&gCamera, gCameraMotion, 0x35, 0xA, 0x1E, 2);
}
