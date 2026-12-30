extern s32 gCameraOffsetTimerX;
extern s32 gCameraOffsetTimerY;
extern s32 gCameraOffsetTimerZ;
extern f32 gCameraOffsetX;
extern f32 gCameraOffsetY;
extern f32 gCameraOffsetZ;

typedef struct { s32 a; s32 idx; f32 f; s32 v; } S;
S *func_802D441C(S *arg0) {
    S *p = arg0;
    s32 i = p->idx;
    if (i == 0) {
        gCameraOffsetX = arg0->f;
        gCameraOffsetTimerX = arg0->v;
    }
    if (i == 1) {
        gCameraOffsetY = arg0->f;
        gCameraOffsetTimerY = arg0->v;
    }
    if (i == 2) {
        gCameraOffsetZ = arg0->f;
        gCameraOffsetTimerZ = arg0->v;
    }
    return p + 1;
}

