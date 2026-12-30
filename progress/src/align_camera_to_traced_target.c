typedef struct { f32 x, y, z; } Vec587C;
typedef struct {
    u8 pad0[0x1C];
    f32 angle;
    u8 pad20[4];
    Vec587C pos;
    u8 pad30[4];
    f32 matrix[3][3];
} Obj587C;
typedef struct { u8 unk0; u8 flags; } Target587C;
typedef struct {
    u8 pad0[0x78];
    s32 unk78;
    u8 pad7C[0x14];
    Target587C *target;
} State587C;
extern State587C gSweepState;
extern s32 gInputHeld;
extern Obj587C gCamera;
extern u8 gCameraMotion[];
s32 camera_motion_frame_before_limit(void);
void trigger_camera_relative_motion(void);
void spawn_camera_event_effects(void);
void trace_line_mode1(Vec587C *, Vec587C *, f32);
f32 get_object_longest_edge_yaw(Target587C *);
void start_motion(void *, void *, s32, s32, s32, s32);

static inline void rotate(Vec587C *out, Vec587C *in, f32 m[3][3]) {
    out->x = in->x * m[0][0] + in->y * m[0][1] + in->z * m[0][2];
    out->y = in->x * m[1][0] + in->y * m[1][1] + in->z * m[1][2];
    out->z = in->x * m[2][0] + in->y * m[2][1] + in->z * m[2][2];
}

/**
 * Camera alignment handler (called via a table). If the current camera-motion timing check passes and
 * input bit 8 is not held, it starts camera motion 0x35 and returns. Otherwise it traces a line from
 * the camera-rotated offset (64,0,0) to (64,0,80) ahead of the camera; if that trace found a flagged
 * target (gSweepState.target, +0x78 set, flags & 8) whose longest-edge yaw is within 10 degrees of the
 * camera yaw (wrapping at 360), it snaps gCamera.angle to the target yaw, otherwise it starts camera
 * motion 0x35.
 */
void align_camera_to_traced_target(void) {
    if (camera_motion_frame_before_limit() != 0 && !(gInputHeld & 8)) {
        start_motion(&gCamera, gCameraMotion, 0x35, 0xA, 0x1E, 2);
        return;
    }
    {
        Vec587C offset;
        Vec587C start;
        Vec587C end;

        trigger_camera_relative_motion();
        spawn_camera_event_effects();
        offset.x = 64.0f;
        offset.y = 0.0f;
        offset.z = 0.0f;
        rotate(&start, &offset, gCamera.matrix);
        start.x += gCamera.pos.x;
        start.y += gCamera.pos.y;
        start.z += gCamera.pos.z;
        offset.x = 64.0f;
        offset.y = 0.0f;
        offset.z = 80.0f;
        rotate(&end, &offset, gCamera.matrix);
        end.x += gCamera.pos.x;
        end.y += gCamera.pos.y;
        end.z += gCamera.pos.z;
        trace_line_mode1(&start, &end, 1.0f);
        if (gSweepState.target == 0 || gSweepState.unk78 == 0 || !(gSweepState.target->flags & 8)) {
    start_motion(&gCamera, gCameraMotion, 0x35, 0xA, 0x1E, 2);
            return;
        }
        {
            f32 angle = get_object_longest_edge_yaw(gSweepState.target);
            f32 diff = fabsf(angle - gCamera.angle);

            if (diff > 360.0f) {
                diff -= 360.0f;
            }
            if (diff < 10.0f || diff > 350.0f) {
                gCamera.angle = angle;
                return;
            }
        }
    }
    start_motion(&gCamera, gCameraMotion, 0x35, 0xA, 0x1E, 2);
}
