typedef struct { f32 x, y, z; } V2F4;
typedef struct { u8 pad0[0x20]; V2F4 col; f32 alpha; } E2F4;
typedef struct { u8 pad0[0x1C]; u16 flags; u8 pad1E[0x26]; E2F4 *entries; } G2F4;
typedef struct { u8 pad0[0x110]; V2F4 col; } C2F4;
extern s32 gFrameTicks;
extern G2F4 gCameraMotion;
extern C2F4 *D_8007555C;
extern s32 gUnderwater;
extern s32 gAimTargetPos;
extern s32 gPrevAimTargetPos;
f64 fabs(f64);

void func_802BC2F4(void) {
    s32 i;
    s32 idx = 3;

    if (gUnderwater != 0 || gAimTargetPos == 0 || gAimTargetPos != gPrevAimTargetPos || (gCameraMotion.flags & 0x400)) {
        if (gCameraMotion.entries[idx].alpha != 0.0f) {
            for (i = 0; i < gFrameTicks; i++) {
                gCameraMotion.entries[idx].alpha -= gCameraMotion.entries[idx].alpha * *(f32 *)0x218018;
            }
            if (fabs(gCameraMotion.entries[idx].alpha) < *(f64 *)0x218020) {
                gCameraMotion.entries[idx].alpha = 0.0f;
                gCameraMotion.entries[idx].col.x = 0.0f;
                gCameraMotion.entries[idx].col.y = 0.0f;
                gCameraMotion.entries[idx].col.z = 0.0f;
            }
        }
    } else {
        for (i = 0; i < gFrameTicks; i++) {
            gCameraMotion.entries[idx].alpha += (*(f32 *)0x218028 - gCameraMotion.entries[idx].alpha) * *(f32 *)0x21802C;
        }
        ((E2F4 *)D_8007555C)[idx].col = ((E2F4 *)D_8007555C)[5].col;
    }
}

