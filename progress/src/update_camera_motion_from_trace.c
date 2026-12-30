typedef struct { f32 x, y, z; } CameraVec3;
typedef struct {
    u8 pad0[0xC];
    f32 rootOffsetX, rootOffsetY, rootOffsetZ;
    u8 pad18[4];
    f32 yaw;
    u8 pad20[4];
    CameraVec3 position;
    u8 pad30[4];
    f32 rotation[3][3];
} CameraObject;
typedef struct { u8 pad0; u8 flags; } TracedObject;
typedef struct { u8 pad0[0x78]; s32 traceHit; u8 pad7C[0x14]; TracedObject *tracedObject; } SweepTraceState;
void start_motion(void *, void *, s32, s32, s32, s32);
s32 camera_motion_frame_before_limit(void);
void spawn_camera_event_effects(void);
void trigger_camera_relative_motion(void);
void trace_line_mode1(CameraVec3 *, CameraVec3 *, f32);
f32 get_object_longest_edge_yaw(TracedObject *);
extern s32 gInputHeld;
extern SweepTraceState gSweepState;
extern char gCameraMotion[];
extern CameraObject gCamera;

/**
 * Per-frame camera update driven by a look-ahead trace. While the current
 * camera motion has not passed its frame limit and button 1 is not held,
 * motion 0x35 is simply restarted. Otherwise camera event effects and
 * relative motion run, a trace is cast from above the camera position to
 * a point ahead of it (the look offset rotated by the camera matrix);
 * when the trace finds no object the camera root offsets are zeroed and
 * motion 0x36 starts, and when the traced object carries flag 8 its
 * longest-edge yaw is adopted before motion 0x35 restarts.
 */
void update_camera_motion_from_trace(void) {
    CameraVec3 aheadOffset;
    CameraVec3 traceEnd;
    CameraVec3 *src;
    f32 (*rotation)[3];
    CameraObject *camera;
    TracedObject *traced;
    f32 verticalOffset;
    f32 zeroOffset;

    if (camera_motion_frame_before_limit() != 0 && !(gInputHeld & 1)) {
    start_motion(&gCamera, gCameraMotion, 0x35, 0xA, 0x1E, 2);return;}
    {
        spawn_camera_event_effects();
        trigger_camera_relative_motion();
        src = &aheadOffset;
        verticalOffset = *(f32 *)0x2184C4;
        aheadOffset.x = 0.0f;
        aheadOffset.y = verticalOffset;
        aheadOffset.z = *(f32 *)0x2184C8;
        rotation = gCamera.rotation;
        traceEnd.x = src->y * rotation[0][1] + src->z * rotation[0][2];
        traceEnd.y = src->y * rotation[1][1] + src->z * rotation[1][2];
        traceEnd.z = src->y * rotation[2][1] + src->z * rotation[2][2];
        camera = &gCamera;
        traceEnd.x += camera->position.x;
        traceEnd.y += camera->position.y;
        traceEnd.z += camera->position.z;
        zeroOffset = aheadOffset.x;
        aheadOffset = camera->position;
        aheadOffset.y += verticalOffset;
        trace_line_mode1(&aheadOffset, &traceEnd, 5.0f);
        traced = gSweepState.tracedObject;
        if (traced == 0 || gSweepState.traceHit == 0) {
            camera->rootOffsetX = zeroOffset;
            camera->rootOffsetY = zeroOffset;
            camera->rootOffsetZ = zeroOffset;
            start_motion(camera, gCameraMotion, 0x36, 0xA, 0x1E, 2);
            return;
        } else if (traced->flags & 8) {
            goto angle;
        }
    }
normal:
    start_motion(&gCamera, gCameraMotion, 0x35, 0xA, 0x1E, 2);
    return;
angle:
    camera->yaw = get_object_longest_edge_yaw(traced);
}
