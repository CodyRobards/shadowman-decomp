typedef struct { f32 x, y, z; } SwingVec;
typedef struct {
    u8 pad0[0xC];
    SwingVec velocity;
    u8 pad18[4];
    f32 angle;
    u8 pad20[4];
    SwingVec position;
    u8 pad30[4];
    f32 matrix[3][3];
} SwingActor;
typedef struct {
    u8 pad0[0x78];
    s32 active;
    u8 pad7C[0x14];
    u8 *target;
} SwingState;

extern SwingVec D_218414, gExternalMotion;
extern SwingActor gCamera;
extern u8 gCameraMotion[];
extern f32 gCameraMatrix[3][3];
extern SwingState gSweepState;
extern s32 gInputHeld;

void start_motion(void *, void *, s32, s32, s32, s32);
void trace_line_mode1(SwingVec *, SwingVec *, f32);
void trigger_camera_relative_motion(void);
void spawn_camera_event_effects(void);
f32 get_object_longest_edge_yaw(void *);
f32 fabsf(f32);

static inline void swingRotate(SwingVec *out, SwingVec *in, f32 m[3][3]) {
    out->x = in->x * m[0][0] + in->y * m[0][1] + in->z * m[0][2];
    out->y = in->x * m[1][0] + in->y * m[1][1] + in->z * m[1][2];
    out->z = in->x * m[2][0] + in->y * m[2][1] + in->z * m[2][2];
}

static inline void swingOffset(SwingVec *out, SwingActor *actor) {
    out->x += actor->position.x;
    out->y += actor->position.y;
    out->z += actor->position.z;
}

/**
 * Camera input handler: zeroes camera velocity, then for each held input bit traces ahead of (bit 0,
 * up 86 units), to the left (bit 2) or right (bit 3) of the camera; when the trace hits an active
 * swing-flagged target it starts the matching camera motion (0x34/0x9F/0xA0, yaw-snapping to the
 * target's longest edge), bit 1 starts motion 0xA1 directly, and with no forward target it falls back
 * to motion 0x12 before spawning camera event effects.
 */
void update_camera_traced_input_motion(void) {
    SwingVec v;
    SwingVec start;
    SwingVec end;
    SwingVec axis;
    f32 angle_1;
    f32 angle_2;
    f32 wrap_1;
    f32 wrap_2;
    f32 height;
    u8 *target_1;
    u8 *target_2;
    u8 *target_3;
    u8 *target_4;

    axis = D_218414;
    gCamera.velocity.x = 0.0f;
    gCamera.velocity.y = 0.0f;
    gCamera.velocity.z = 0.0f;
    if (gInputHeld & 1) {
        height = 85.99999f;
        v.x = 0.0f;
        v.y = height;
        v.z = 50.0f;
        swingRotate(&start, &v, gCamera.matrix);
        swingOffset(&start, &gCamera);
        v = gCamera.position;
        v.y += height;
        trace_line_mode1(&v, &start, 1.0f);
        target_1 = gSweepState.target;
        if (target_1 && gSweepState.active && (target_1[1] & 8)) {
            start_motion(&gCamera, gCameraMotion, 0x34, 0xA, 0x1E, 2);
        }
    } else {
        if (gInputHeld & 4) {
            v.x = -64.0f;
            v.y = 0.0f;
            v.z = 0.0f;
            swingRotate(&start, &v, gCamera.matrix);
            swingOffset(&start, &gCamera);
            v.y = 0.0f;
            v.z = 80.0f;
            swingRotate(&end, &v, gCamera.matrix);
            swingOffset(&end, &gCamera);
            trace_line_mode1(&start, &end, 1.0f);
            target_2 = gSweepState.target;
            if (target_2 && gSweepState.active && (target_2[1] & 8)) {
                angle_1 = fabsf(get_object_longest_edge_yaw(target_2) - gCamera.angle);
                wrap_1 = 360.0f;
                if (wrap_1 < angle_1) {
                    angle_1 -= wrap_1;
                }
                if (angle_1 < 10.0f || 350.0f < angle_1) {
                    swingRotate(&gExternalMotion, &axis, gCamera.matrix);
                    start_motion(&gCamera, gCameraMotion, 0x9F, 0xA, 0x1E, 2);
                }
            }
        }
        if (gInputHeld & 8) {
v.x = 64.0f;v.y = 0.0f;v.z = 0.0f;swingRotate(&start, &v, gCamera.matrix);swingOffset(&start, &gCamera);v.x = 64.0f;v.y = 0.0f;v.z = 80.0f;swingRotate(&end, &v, gCamera.matrix);swingOffset(&end, &gCamera);
            trace_line_mode1(&start, &end, 1.0f);
            target_3 = gSweepState.target;
            if (target_3 && gSweepState.active && (target_3[1] & 8)) {
                angle_2 = fabsf(get_object_longest_edge_yaw(target_3) - gCamera.angle);
                wrap_2 = 360.0f;
                if (wrap_2 < angle_2) {
                    angle_2 -= wrap_2;
                }
                if (angle_2 < 10.0f || 350.0f < angle_2) {
                    swingRotate(&gExternalMotion, &axis, gCamera.matrix);
                    start_motion(&gCamera, gCameraMotion, 0xA0, 0xA, 0x1E, 2);
                }
            }
        }
        if (gInputHeld & 2) {
            start_motion(&gCamera, gCameraMotion, 0xA1, 0xA, 0x1E, 2);
        }
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = 50.0f;
        swingRotate(&start, &v, gCamera.matrix);
        swingOffset(&start, &gCamera);
        v = gCamera.position;
        trace_line_mode1(&v, &start, 1.0f);
        target_4 = gSweepState.target;
        if (!target_4 || !gSweepState.active) {
            gCamera.velocity.x = 0.0f;
            gCamera.velocity.y = 0.0f;
            gCamera.velocity.z = 0.0f;
            start_motion(&gCamera, gCameraMotion, 0x12, 0xA, 0x28, 2);
        } else {
            gCamera.angle = get_object_longest_edge_yaw(target_4);
        }
        spawn_camera_event_effects();
        trigger_camera_relative_motion();
    }
}
