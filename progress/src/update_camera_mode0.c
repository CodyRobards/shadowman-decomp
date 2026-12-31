/* Camera object update_camera_mode0 drives: world position, camera-space
 * velocity, current orientation and target orientation (index 0 = pitch,
 * 1 = yaw, 2 = roll), then unused space and the matrix transform_vec3() uses. */
typedef struct {
    f32 pos[3];
    f32 vel[3];
    f32 rot[3];
    f32 tgt[3];
    u8 pad30[0x3C];
    u8 unk6C[1];
} CamObj;

/* Controller state; the analogue stick bytes sit at the end of it. */
typedef struct {
    u8 pad[0x190];
    s8 stickX;
    s8 stickY;
} CtlState;

void calc_angles_to_target(f32 *, f32 *, f32 *);
void set_matrix_rot_x(f32);
void transform_vec3(void *, void *, void *);
extern f32 gCamEaseTable[];
extern f32 gCamDragTable[];
extern f32 gCamAccelTable[];
extern s32 gCamTuneIdx;
extern f32 gOrbitCamTimer;
extern s32 gOrbitCamActive;
extern f32 gRotMatrix[9];
extern s32 gFrameCounters[];
extern CtlState gPadState;
extern s32 gPadButtons;
extern f32 gOrbitOffset[3];
extern S_D_80075568_Layout gCamera;
extern f64 fabs(f64);

static inline void xform(f32 *dst, f32 *v, f32 *m)
{
    f32 x = v[0];
    f32 y = v[1];
    f32 z = v[2];
    dst[0] = x * m[0] + y * m[1] + z * m[2];
    dst[1] = x * m[3] + y * m[4] + z * m[5];
    dst[2] = x * m[6] + y * m[7] + z * m[8];
}

/**
 * Updates the camera in mode 0. While the orbit camera is running it rotates
 * the orbit offset around the subject and eases the camera's pitch and yaw
 * onto the angles to the look-at target; otherwise it turns the D-pad and the
 * analogue stick into camera velocity and target angles, then integrates
 * position, drags the velocity down and eases the rotations toward their
 * targets.
 */
void update_camera_mode0(void *obj)
{
    CamObj *cam = obj;
    f32 moveDelta[3];
    f32 scratch[3];
    f32 rate;
    f32 curRot;
    f32 ang;
    f32 wrap;
    f32 newRot;
    s32 diff;
    s32 stick;

    if (gOrbitCamActive != 0) {
        gOrbitCamTimer += (f32)(gFrameCounters[1] + 1);
        rate = *(f32 *)0x202300;
        if (*(f32 *)0x2022FC <= gOrbitCamTimer) {
            gOrbitCamActive = 0;
            gOrbitCamTimer = 0.0f;
            return;
        }
        set_matrix_rot_x(gFrameDelta);
        xform(scratch, gOrbitOffset, gRotMatrix);
        gOrbitOffset[0] = scratch[0];
        gOrbitOffset[1] = scratch[1];
        gOrbitOffset[2] = scratch[2];
        cam->pos[0] = gCamera.pos.x + scratch[0];
        cam->pos[1] = gCamera.pos.y + scratch[1];
        cam->pos[2] = gCamera.pos.z + scratch[2];
        calc_angles_to_target(cam->pos, &gCamera.pos.x, scratch);
        ang = scratch[0];
        wrap = *(f32 *)0x202304;
        scratch[0] = wrap - ang;
        scratch[1] = wrap - scratch[1];
        cam->tgt[0] = scratch[0];
        cam->tgt[1] = scratch[1];

        curRot = cam->rot[0];
        diff = cam->tgt[0] - curRot;
        ang = fabs(diff);
        if (diff >= 0) {
            if (*(f32 *)0x202308 < ang) {
                cam->rot[0] = newRot = curRot - (wrap - ang) / rate;
                if (newRot < 0.0f) {
                    cam->rot[0] = newRot + wrap;
                }
            } else {
                cam->rot[0] = curRot + ang / rate;
            }
        } else {
            if (*(f32 *)0x20230C < ang) {
                cam->rot[0] = newRot = curRot + (wrap - ang) / rate;
                if (*(f32 *)0x202310 < newRot) {
                    cam->rot[0] = newRot - wrap;
                }
            } else {
                cam->rot[0] = curRot - ang / rate;
            }
        }

        { f32 yawDiff = cam->tgt[1]; curRot = cam->rot[1]; yawDiff -= curRot; diff = yawDiff; }
        ang = fabs(diff);
        if (diff >= 0) {
            if (*(f32 *)0x202314 < ang) {
                wrap = *(f32 *)0x202318;
                cam->rot[1] = newRot = curRot - (wrap - ang) / rate;
                if (newRot < 0.0f) {
                    cam->rot[1] = newRot + wrap;
                }
            } else {
                cam->rot[1] = curRot + ang / rate;
            }
        } else {
            if (*(f32 *)0x20231C < ang) {
                wrap = *(f32 *)0x202320;
                cam->rot[1] = newRot = curRot + (wrap - ang) / rate;
                if (*(f32 *)0x202324 < newRot) {
                    cam->rot[1] = newRot - wrap;
                }
            } else {
                cam->rot[1] = curRot - ang / rate;
            }
        }
    } else {
        if (gPadButtons & 8) {
            cam->vel[2] += gCamAccelTable[gCamTuneIdx] * gFrameDelta;
        } else if (gPadButtons & 4) {
            cam->vel[2] -= gCamAccelTable[gCamTuneIdx] * gFrameDelta;
        }
        if (gPadButtons & 2) {
            cam->vel[0] -= gCamAccelTable[gCamTuneIdx] * gFrameDelta;
        } else if (gPadButtons & 1) {
            cam->vel[0] += gCamAccelTable[gCamTuneIdx] * gFrameDelta;
        }
        stick = gPadState.stickX;
        if ((stick < 0 ? -stick : stick) >= 31) {
            cam->tgt[1] -= stick * *(f32 *)0x202328;
        }
        stick = gPadState.stickY;
        if ((stick < 0 ? -stick : stick) >= 31) {
            cam->tgt[0] -= stick * *(f32 *)0x20232C;
        }
        transform_vec3(cam->vel, moveDelta, cam->unk6C);
        cam->pos[0] += moveDelta[0];
        cam->pos[1] += moveDelta[1];
        cam->pos[2] += moveDelta[2];
        cam->vel[0] -= cam->vel[0] / gCamDragTable[gCamTuneIdx];
        cam->vel[1] -= cam->vel[1] / gCamDragTable[gCamTuneIdx];
        cam->vel[2] -= cam->vel[2] / gCamDragTable[gCamTuneIdx];
        cam->rot[0] += (cam->tgt[0] - cam->rot[0]) / gCamEaseTable[gCamTuneIdx];
        cam->rot[1] += (cam->tgt[1] - cam->rot[1]) / gCamEaseTable[gCamTuneIdx];
        cam->rot[2] += (cam->tgt[2] - cam->rot[2]) / gCamEaseTable[gCamTuneIdx];
    }
}
