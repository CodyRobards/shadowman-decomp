typedef struct { f32 x, y, z; } CameraVec;
typedef struct { CameraVec in, out; } CameraVectors;
typedef struct { CameraVec offset, focus; f32 range; } CameraMode;
typedef struct { char pad[0x1C]; f32 angle; f32 unused; CameraVec pos; } CameraPlayer;
typedef struct { CameraVec pos, target, rot, rot2; } Camera;
typedef struct { char pad[4]; CameraVec pos; CameraVec dir; CameraVec dir2; char pad28[0x20]; CameraVec out; } CameraView;
typedef struct { char pad[0x10]; f32 unk10; } CameraFov;
typedef struct { char pad[0xE8]; f32 height; } CameraObject;
typedef struct { char pad[0x16]; s16 unk16; } CameraState;
typedef struct {
    u8 pad0[4];
    s16 id;
    u8 pad6[0x16];
    u16 flags;
    u8 pad1e[4];
    s16 mode;
    u8 pad24[0x1C];
    CameraObject *object;
} CameraSubject;

f32 fabsf(f32);
void reset_contact_entry_count(void);
s32 begin_contact_query(f32 *, f32);
void sweep_with_collision_response(CameraView *, f32);
s32 gather_sphere_contacts(f32 *, f32);
void calc_angles_to_target(f32 *, f32 *, f32 *);
void build_yaw_matrix(f32);
extern s32 D_8002D320;
extern f32 gYawMatrix[9];
extern s32 gInputHeld;
extern s32 gInputPressed;
extern s32 gTimedCameraOverrideState;
extern s32 D_8002DC40;
extern f32 gCameraRotRate;
extern f32 gCameraPosRate;
extern s32 gCameraSnapFrames;
extern s32 D_80030C78;
extern CameraView D_80030CD4;
extern CameraFov *D_80030D00;
extern CameraMode gCameraModes[];
extern s32 gCameraSlotCounter;
extern s32 D_80030E38;
extern s32 D_80044FB8;
extern f32 gTransitionRadiusSq;
extern s32 D_800458F0;
extern Camera gMode5Camera;
extern f32 gSavedCamAngle;
extern s32 gAltViewActive;
extern s32 gCameraModeIndex;
extern CameraState *D_80075510;
extern CameraSubject gCameraMotion;
extern CameraObject *gCameraTargets;
extern CameraPlayer gCamera;
extern f32 gCameraPitch;
extern f32 gCameraYaw;
extern s32 gUnderwater;

static inline void func_802630C8_xform(CameraVec *in, f32 *out) {
    f32 x = in->x;
    f32 y = in->y;
    f32 z = in->z;

    out[0] = x * gYawMatrix[0] + y * gYawMatrix[1] + z * gYawMatrix[2];
    out[1] = x * gYawMatrix[3] + y * gYawMatrix[4] + z * gYawMatrix[5];
    out[2] = x * gYawMatrix[6] + y * gYawMatrix[7] + z * gYawMatrix[8];
}

/**
 * Follow/orbit camera update, called by update_active_camera. Handles the trigger that switches to the
 * alternate view, the camera-slot and yaw-angle input cycling, and the per-mode offset adjustments
 * (underwater, low camera, specific subjects); then sweeps the desired position from the subject
 * against collision, eases the camera position toward it, and eases yaw/pitch the short way around
 * (through 360-degree wrap) toward the focus point.
 */
void update_orbit_camera(Camera *camera) {
    f32 sp10[3];
    CameraVec sp20;
    f32 sp30[3];
    CameraVec sp40;
    f32 range;
    f32 posRate;
    f32 rotRate;
    f32 angleDelta;
    f32 absDelta;
    f32 r;
    f32 d2;

    if (gCameraMotion.flags & 8) {
        return;
    }
    if ((gInputPressed & 0x8000) && !(gInputHeld & 0x01800020) && !(gCameraMotion.flags & 0x400) && (D_800458F0 == 0) &&
        (gTransitionRadiusSq == -1.0f) && (gTimedCameraOverrideState == 0) && (gCameraMotion.id != 0x76) && (gCameraMotion.id != 0x77) &&
        (gCameraMotion.id != 0x78) && (D_80075510->unk16 != 1)) {
        CameraVectors sp50 = { { 0.0f, 0.0f, 1.0f }, { 0.0f, 0.0f, 0.0f } };

        gCameraModeIndex = 6;
        gAltViewActive = 1;
        gSavedCamAngle = gCamera.angle;
        build_yaw_matrix(gSavedCamAngle);
        func_802630C8_xform(&sp50.in, &sp50.out.x);
        gMode5Camera.pos.y = gCamera.pos.y + 50.0f;
        gMode5Camera.pos.x = gCamera.pos.x + sp50.out.x * 30.0f;
        gMode5Camera.pos.z = gCamera.pos.z + sp50.out.z * 30.0f;
        gMode5Camera.rot.x = gMode5Camera.rot.z = 0.0f;
        gMode5Camera.rot.y = -gCamera.angle;
        gMode5Camera.target.z = gMode5Camera.target.y = gMode5Camera.target.x = 0.0f;
        gMode5Camera.rot2.x = 0.0f;
        gMode5Camera.rot2.y = -gCamera.angle;
        gMode5Camera.rot2.z = 0.0f;
    }
    if (gAltViewActive == 0) {
        if (gCameraSlotCounter == 3) {
            gCameraSlotCounter = D_80030E38;
        }
        D_80030E38 = gCameraSlotCounter;
        if (gInputPressed & 0x40000) {
            D_80030C78++;
            if (D_80030C78 >= 6) {
                D_80030C78 = 0;
            }
        }
        if (gInputPressed & 0x80000) {
            D_80030C78--;
            if (D_80030C78 < 0) {
                D_80030C78 = 5;
            }
        }
        if ((gInputPressed & 0x10000) && (gCameraSlotCounter > 0)) {
            gCameraSlotCounter--;
        }
        if ((gInputPressed & 0x20000) && (gCameraSlotCounter < 2)) {
            gCameraSlotCounter++;
        }
        if (gInputPressed & 0x100000) {
            D_80030C78 = 0;
            gCameraSlotCounter = 1;
        }
        if (gCameraSlotCounter < 3) {
            build_yaw_matrix(gCameraYaw + D_80030C78 * 60);
        } else {
            build_yaw_matrix(gCameraYaw);
        }
    }
    if ((D_80044FB8 != 0) || (gCameraMotion.flags & 0x200) || (gCameraMotion.mode == 0x40)) {
        sp20 = gCamera.pos;
        sp20.y = gCameraTargets->height;
        D_80030D00->unk10 = 10.0f;
    } else {
        sp20 = gCamera.pos;
        sp20.y = gCameraMotion.object->height;
        D_80030D00->unk10 = 24.0f;
    }
    sp40 = gCameraModes[gCameraSlotCounter].offset;
    if (D_8002DC40 != 0) {
        D_8002DC40 = 0;
        sp40.z *= 0.5f;
    }
    if ((gUnderwater != 0) && (gCameraSlotCounter == 0)) {
        r = gCameraPitch;
        if (90.0f < r) {
            r = 90.0f;
        }
        sp40.z -= r;
    }
    if ((gCameraMotion.flags & 0x400) && (gCameraSlotCounter == 2)) {
        sp40.z -= 50.0f;
        sp40.x -= 50.0f;
    }
    if ((gCameraSlotCounter == 0) && ((gCameraMotion.id == 0x14) || (gCameraMotion.id == 0x64))) {
        sp40.z -= 100.0f;
    }
    func_802630C8_xform(&sp40, sp10);
    if (gCameraMotion.flags & 0x400) {
        sp10[1] = 0.0f;
    }
    reset_contact_entry_count();
    D_8002D320 = 1;
    range = gCameraModes[gCameraSlotCounter].range;
    sp30[0] = sp20.x + sp10[0] * 0.5f;
    sp30[1] = sp20.y + sp10[1] * 0.5f;
    sp30[2] = sp20.z + sp10[2] * 0.5f;
    begin_contact_query(sp30, range);
    gather_sphere_contacts(sp30, range);
    D_8002D320 = 0;
    D_80030CD4.pos.x = sp20.x;
    D_80030CD4.pos.y = sp20.y;
    D_80030CD4.pos.z = sp20.z;
    D_80030CD4.dir.x = D_80030CD4.dir2.x = sp10[0];
    D_80030CD4.dir.y = D_80030CD4.dir2.y = sp10[1];
    D_80030CD4.dir.z = D_80030CD4.dir2.z = sp10[2];
    sweep_with_collision_response(&D_80030CD4, 0.0f);
    camera->target.x = D_80030CD4.out.x;
    camera->target.y = D_80030CD4.out.y;
    camera->target.z = D_80030CD4.out.z;
    if (gCameraSnapFrames != 0) {
        posRate = rotRate = 1.0f;
    } else if (gFrameDelta != 0.0f) {
        posRate = gCameraPosRate / gFrameDelta;
        rotRate = gCameraRotRate / gFrameDelta;
    } else {
        posRate = gCameraPosRate;
        rotRate = gCameraRotRate;
    }
    camera->pos.x += (camera->target.x - camera->pos.x) / posRate;
    camera->pos.y += (camera->target.y - camera->pos.y) / posRate;
    camera->pos.z += (camera->target.z - camera->pos.z) / posRate;
    func_802630C8_xform(&gCameraModes[gCameraSlotCounter].focus, sp10);
    sp10[0] += sp20.x;
    sp10[1] += sp20.y;
    sp10[2] += sp20.z;
    calc_angles_to_target(&camera->pos.x, sp10, &camera->rot2.x);
    camera->rot2.x = 360.0f - camera->rot2.x;
    camera->rot2.y = 360.0f - camera->rot2.y;
    angleDelta = camera->rot2.x - camera->rot.x;
    absDelta = fabsf(angleDelta);
    if (angleDelta >= 0.0f) {
        if (180.0f < absDelta) {
            camera->rot.x -= (360.0f - absDelta) / rotRate;
            if (camera->rot.x < 0.0f) {
                camera->rot.x += 360.0f;
            }
        } else {
            camera->rot.x = camera->rot.x + absDelta / rotRate;
        }
    } else {
        if (180.0f < absDelta) {
            camera->rot.x += (360.0f - absDelta) / rotRate;
            if (359.0f < camera->rot.x) {
                camera->rot.x -= 360.0f;
            }
        } else {
            camera->rot.x = camera->rot.x - absDelta / rotRate;
        }
    }
    angleDelta = camera->rot2.y - camera->rot.y;
    absDelta = fabsf(angleDelta);
    if (angleDelta >= 0.0f) {
        if (180.0f < absDelta) {
            camera->rot.y -= (360.0f - absDelta) / rotRate;
            if (camera->rot.y < 0.0f) {
                camera->rot.y += 360.0f;
            }
        } else {
            camera->rot.y = camera->rot.y + absDelta / rotRate;
        }
    } else {
        if (180.0f < absDelta) {
            camera->rot.y += (360.0f - absDelta) / rotRate;
            if (359.0f < camera->rot.y) {
                camera->rot.y -= 360.0f;
            }
        } else {
            camera->rot.y = camera->rot.y - absDelta / rotRate;
        }
    }
    if ((gCameraSlotCounter == 3) && (gAltViewActive == 0) &&
        (fabsf(camera->pos.x - camera->target.x) + fabsf(camera->pos.y - camera->target.y) + fabsf(camera->pos.z - camera->target.z) < 75.0f)) {
        gAltViewActive = 1;
    }
}

