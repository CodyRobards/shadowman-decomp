typedef struct {
    f32 pos[3];
    f32 vel[3];
    f32 rot[3];
    f32 tgt[3];
    u8 pad30[0x3C];
    u8 unk6C[1];
} CamObj;

typedef struct {
    u8 pad[0x190];
    s8 stickX;
    s8 stickY;
} CtlState;

void calcAnglesToTarget(f32 *, f32 *, f32 *);
void set_matrix_rot_x(f32);
void transform_vec3(void *, void *, void *);
extern f32 gCamEaseTable[];
extern f32 gCamDragTable[];
extern f32 gCamAccelTable[];
extern s32 gCamTuneIdx;
extern f32 gOrbitCamTimer;
extern s32 gOrbitCamActive;
extern f32 gRotMatrix[9];
extern s32 D_80052770[];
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

void update_camera_mode0(void *a0)
{
    CamObj *arg0 = a0;
    f32 sp10[3];
    f32 sp20[3];
    f32 rate;
    f32 cur;
    f32 ad;
    f32 k;
    f32 v;
    s32 d;
    s32 s;

    if (gOrbitCamActive != 0) {
        gOrbitCamTimer += (f32)(D_80052770[1] + 1);
        rate = *(f32 *)0x202300;
        if (*(f32 *)0x2022FC <= gOrbitCamTimer) {
            gOrbitCamActive = 0;
            gOrbitCamTimer = 0.0f;
            return;
        }
        set_matrix_rot_x(gFrameDelta);
        xform(sp20, gOrbitOffset, gRotMatrix);
        gOrbitOffset[0] = sp20[0];
        gOrbitOffset[1] = sp20[1];
        gOrbitOffset[2] = sp20[2];
        arg0->pos[0] = gCamera.pos.x + sp20[0];
        arg0->pos[1] = gCamera.pos.y + sp20[1];
        arg0->pos[2] = gCamera.pos.z + sp20[2];
        calcAnglesToTarget(arg0->pos, &gCamera.pos.x, sp20);
        ad = sp20[0];
        k = *(f32 *)0x202304;
        sp20[0] = k - ad;
        sp20[1] = k - sp20[1];
        arg0->tgt[0] = sp20[0];
        arg0->tgt[1] = sp20[1];

        cur = arg0->rot[0];
        d = arg0->tgt[0] - cur;
        ad = fabs(d);
        if (d >= 0) {
            if (*(f32 *)0x202308 < ad) {
                arg0->rot[0] = v = cur - (k - ad) / rate;
                if (v < 0.0f) {
                    arg0->rot[0] = v + k;
                }
            } else {
                arg0->rot[0] = cur + ad / rate;
            }
        } else {
            if (*(f32 *)0x20230C < ad) {
                arg0->rot[0] = v = cur + (k - ad) / rate;
                if (*(f32 *)0x202310 < v) {
                    arg0->rot[0] = v - k;
                }
            } else {
                arg0->rot[0] = cur - ad / rate;
            }
        }

        { f32 delta = arg0->tgt[1]; cur = arg0->rot[1]; delta -= cur; d = delta; }
        ad = fabs(d);
        if (d >= 0) {
            if (*(f32 *)0x202314 < ad) {
                k = *(f32 *)0x202318;
                arg0->rot[1] = v = cur - (k - ad) / rate;
                if (v < 0.0f) {
                    arg0->rot[1] = v + k;
                }
            } else {
                arg0->rot[1] = cur + ad / rate;
            }
        } else {
            if (*(f32 *)0x20231C < ad) {
                k = *(f32 *)0x202320;
                arg0->rot[1] = v = cur + (k - ad) / rate;
                if (*(f32 *)0x202324 < v) {
                    arg0->rot[1] = v - k;
                }
            } else {
                arg0->rot[1] = cur - ad / rate;
            }
        }
    } else {
        if (gPadButtons & 8) {
            arg0->vel[2] += gCamAccelTable[gCamTuneIdx] * gFrameDelta;
        } else if (gPadButtons & 4) {
            arg0->vel[2] -= gCamAccelTable[gCamTuneIdx] * gFrameDelta;
        }
        if (gPadButtons & 2) {
            arg0->vel[0] -= gCamAccelTable[gCamTuneIdx] * gFrameDelta;
        } else if (gPadButtons & 1) {
            arg0->vel[0] += gCamAccelTable[gCamTuneIdx] * gFrameDelta;
        }
        s = gPadState.stickX;
        if ((s < 0 ? -s : s) >= 31) {
            arg0->tgt[1] -= s * *(f32 *)0x202328;
        }
        s = gPadState.stickY;
        if ((s < 0 ? -s : s) >= 31) {
            arg0->tgt[0] -= s * *(f32 *)0x20232C;
        }
        transform_vec3(arg0->vel, sp10, arg0->unk6C);
        arg0->pos[0] += sp10[0];
        arg0->pos[1] += sp10[1];
        arg0->pos[2] += sp10[2];
        arg0->vel[0] -= arg0->vel[0] / gCamDragTable[gCamTuneIdx];
        arg0->vel[1] -= arg0->vel[1] / gCamDragTable[gCamTuneIdx];
        arg0->vel[2] -= arg0->vel[2] / gCamDragTable[gCamTuneIdx];
        arg0->rot[0] += (arg0->tgt[0] - arg0->rot[0]) / gCamEaseTable[gCamTuneIdx];
        arg0->rot[1] += (arg0->tgt[1] - arg0->rot[1]) / gCamEaseTable[gCamTuneIdx];
        arg0->rot[2] += (arg0->tgt[2] - arg0->rot[2]) / gCamEaseTable[gCamTuneIdx];
    }
}


