typedef struct { f32 x, y, z; } Vec3f;
typedef struct {
    Vec3f pos;
    Vec3f target;
    f32 pitch;
    f32 yaw;
    f32 roll;
    f32 pitchTgt;
    f32 yawTgt;
} CamState;
typedef struct { u8 pad00[4]; u16 flags; u8 pad06[0x32]; } AnimEntry;
typedef struct { u8 pad00[4]; s16 cur; u8 pad06[0x2A]; AnimEntry *entries; } AnimObj;
typedef struct { u8 pad00[4]; f32 unk04; u8 pad08[0x14]; f32 angle; u8 pad20[4]; Vec3f pos; } PlayerObj;

void set_mem(void *, s32, s32);
void build_yaw_matrix(f32);
void transform_motion_point(AnimObj *, s32, Vec3f *, Vec3f *);
extern f32 gYawMatrix[3][3];
extern s32 gInputPressed;
extern s32 gCameraSnapFrames;
extern s8 gPadStickX;
extern s8 gPadStickY;
extern f32 gSavedCamAngle;
extern s32 gAltViewActive;
extern s32 gCameraModeIndex;
extern AnimObj gCameraMotion;
extern PlayerObj gCamera;
extern u8 gInvertPitchAxis[];
#define D_20DDCC (*(f32 *)0x20DDCC)
#define D_20DDD0 (*(f32 *)0x20DDD0)
#define D_20DDD4 (*(f32 *)0x20DDD4)
#define D_20DDD8 (*(f32 *)0x20DDD8)
#define D_20DDDC (*(f32 *)0x20DDDC)
#define D_20DDE0 (*(f32 *)0x20DDE0)

/**
 * Camera mode 5: a stick-look camera anchored to the player. The analogue
 * stick (deadzone 10) steers the target yaw and pitch angles, which are
 * copied straight to the current angles (pitch target/current are then
 * clamped to the ROM pitch limits; invert-pitch flag flips the pitch
 * direction). The look-at point is the player's position plus the camera
 * motion point 5 height and a yaw-rotated offset, and the camera position
 * snaps to it. Pressing A (0x8000) leaves the mode: the player's angle is
 * restored from gSavedCamAngle (or negated current yaw when motion entry
 * flag 4 is set), and the camera returns to mode 0 with a 3-frame snap.
 */
void update_camera_mode5(CamState *cam) {
    Vec3f workVec;
    Vec3f anchor;
    Vec3f yawOffset;
    Vec3f *offset;
    f32 yawDelta;
    f32 pitchDelta;
    s32 stick;
    s32 stickPastDeadzone;

    set_mem(&workVec, 0, sizeof(Vec3f));
    stick = gPadStickX;
    if (stick > 10) {
        stickPastDeadzone = stick - 10;
        yawDelta = stickPastDeadzone * D_20DDCC;
    } else if (stick < -10) {
        yawDelta = (stick + 10) * D_20DDCC;
    } else {
        yawDelta = 0.0f;
    }
    stick = gPadStickY;
    if (stick > 10) {
        pitchDelta = (stick - 10) * D_20DDD0;
    } else if (stick < -10) {
        pitchDelta = (stick + 10) * D_20DDD0;
    } else {
        pitchDelta = 0.0f;
    }
    cam->yawTgt -= yawDelta;
    if (*(u8 *) gInvertPitchAxis == 1) {
        cam->pitchTgt -= pitchDelta;
    } else {
        cam->pitchTgt += pitchDelta;
    }
    transform_motion_point(&gCameraMotion, 5, &workVec, &anchor);
    anchor.y -= D_20DDD4;
    build_yaw_matrix(gCamera.angle);
    workVec.y = 0.0f;
    workVec.z = D_20DDD8;
    workVec.x = 0.0f;
    offset = &workVec;
    yawOffset.x = offset->y * gYawMatrix[0][1] + offset->z * gYawMatrix[0][2];
    yawOffset.y = offset->y * gYawMatrix[1][1] + offset->z * gYawMatrix[1][2];
    yawOffset.z = offset->y * gYawMatrix[2][1] + offset->z * gYawMatrix[2][2];
    cam->target = gCamera.pos;
    cam->target.y += anchor.y - gCamera.unk04;
    cam->target.x += yawOffset.x;
    cam->target.y += yawOffset.y;
    cam->target.z += yawOffset.z;
    cam->pos.x += cam->target.x - cam->pos.x;
    cam->pos.y += cam->target.y - cam->pos.y;
    cam->pos.z += cam->target.z - cam->pos.z;
    cam->pitch += cam->pitchTgt - cam->pitch;
    {
        f32 pitchTargetKept = cam->pitchTgt;
        f32 pitchMax, pitchMin, pitchTargetNow;
        cam->yaw += cam->yawTgt - cam->yaw;
        pitchMax = D_20DDDC;
        if (pitchMax < pitchTargetKept) {
            cam->pitchTgt = pitchMax;
        }
        pitchTargetNow = cam->pitchTgt;
        pitchMin = D_20DDE0;
        if (pitchTargetNow < pitchMin) {
            cam->pitchTgt = pitchMin;
        }
        if (pitchMax < cam->pitch) {
            cam->pitch = pitchMax;
        }
        if (cam->pitch < pitchMin) {
            cam->pitch = pitchMin;
        }
    }
    if (gInputPressed & 0x8000) {
        if (!(gCameraMotion.entries[gCameraMotion.cur].flags & 4)) {
            gCamera.angle = gSavedCamAngle;
        } else {
            gCamera.angle = -cam->yaw;
        }
        gCameraSnapFrames = 3;
        gAltViewActive = 0;
        gCameraModeIndex = 0;
    }
}
