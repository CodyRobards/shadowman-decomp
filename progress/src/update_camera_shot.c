typedef struct {
    f32 x, y, z;
} Vec64180;

typedef struct {
    Vec64180 current;
    Vec64180 desired;
    Vec64180 angles;
    Vec64180 output;
} Camera64180;

typedef struct {
    u8 pad00[0x24];
    Vec64180 target;
    u8 pad30[0x10];
} CameraTarget64180;

typedef struct { u8 pad00[0x24]; Vec64180 target; f32 unk30; f32 matrix[3][3]; } Player64180;
extern Player64180 gCamera;
extern CameraTarget64180 *gCameraTargets;
extern struct {
    f32 unused;
    f32 matrix[3][3];
} gCameraTransform;
extern s32 gFrameTicks;
extern f32 gCameraPosRate;
extern s32 gCameraTargetIndex, gCameraShotTicks, gCameraMode;
f32 math_cos(f32);
f32 math_sin(f32);
void calc_angles_to_target(f32 *, f32 *, f32 *);

static inline void transform64180(Vec64180 *out, const Vec64180 *in, f32 m[3][3]) {
    out->x = in->x * m[0][0] + in->y * m[0][1] + in->z * m[0][2];
    out->y = in->x * m[1][0] + in->y * m[1][1] + in->z * m[1][2];
    out->z = in->x * m[2][0] + in->y * m[2][1] + in->z * m[2][2];
}

static inline Player64180 *player64180(void) { return &gCamera; }
/**
 * Computes the camera's desired position for the current shot mode (orbiting flyby, circling path, or
 * weight-blended follow of the player frame), eases camera->current toward it once per frame tick,
 * then aims camera->angles at the target and advances the shot's tick counter.
 */
void update_camera_shot(Camera64180 *camera) {
    Vec64180 desired;
    Vec64180 target;
    Vec64180 weights;
    f32 amplitude;
    f32 phase;
    f32 y;
    s32 i;

    switch (gCameraMode) {
    case 0:
        amplitude = math_cos((f32)(gCameraShotTicks + 30) * 0.008726647f) * 75.0f + 125.0f;
        desired.x = player64180()->target.x + amplitude * math_sin((f32)(gCameraShotTicks + 180) * 0.017453294f);
        y = player64180()->target.y;
        if (gCameraShotTicks < 300) {
            y += (f32)(300 - gCameraShotTicks);
        }
        desired.y = y;
        desired.z = player64180()->target.z + amplitude * math_cos((f32)(gCameraShotTicks + 180) * 0.017453294f);
        {
CameraTarget64180 *t = gCameraTargets;
        target.x = t[gCameraTargetIndex].target.x;
        target.y = t[gCameraTargetIndex].target.y;
        target.z = t[gCameraTargetIndex].target.z;
        }
        break;
    case 1:
        amplitude = math_cos((f32)(gCameraShotTicks + 30) * 0.008726647f) * 75.0f + 175.0f;
        phase = math_sin((f32)gCameraShotTicks * 0.017453294f) * 360.0f;
        desired.x = player64180()->target.x + amplitude * math_sin(phase * 0.017453294f);
        y = player64180()->target.y;
        if (gCameraShotTicks < 200) {
            y += (f32)(50 - gCameraShotTicks / 4);
        }
        desired.y = y;
        desired.z = player64180()->target.z + amplitude * math_cos(phase * 0.017453294f);
        {
CameraTarget64180 *t = gCameraTargets;
        target.x = t[gCameraTargetIndex].target.x;
        target.y = t[gCameraTargetIndex].target.y;
        target.z = t[gCameraTargetIndex].target.z;
        }
        break;
    case 2:
        amplitude = (f32)gCameraShotTicks * 0.4f;
        weights.x = weights.z = amplitude + 80.0f;
        weights.y = 20.0f - amplitude;
        transform64180(&desired, &weights, gCamera.matrix);
        desired.x += gCamera.target.x;
        desired.y += gCamera.target.y;
        desired.z += gCamera.target.z;
        target.x = gCamera.target.x;
        target.y = gCamera.target.y + 40.0f;
        target.z = gCamera.target.z;
        break;
    }
    camera->desired = desired;
    if (gCameraShotTicks == 0) {
        camera->current = camera->desired;
    } else {
        for (i = 0; i < (gFrameTicks > 0 ? gFrameTicks : 1); i++) {
            camera->current.x += (camera->desired.x - camera->current.x) / gCameraPosRate;
            camera->current.y += (camera->desired.y - camera->current.y) / gCameraPosRate;
            camera->current.z += (camera->desired.z - camera->current.z) / gCameraPosRate;
        }
    }
    calc_angles_to_target(&camera->current.x, &target.x, &camera->angles.x);
    camera->angles.x = -camera->angles.x;
    camera->angles.y = -camera->angles.y;
    camera->output = camera->angles;
    gCameraShotTicks += gFrameTicks;
}
