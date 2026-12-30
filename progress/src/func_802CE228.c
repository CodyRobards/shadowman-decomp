typedef struct { u16 a; u16 flags; } E;
typedef struct { char p0[4]; s16 idx; char p1[0x2A]; E *tbl; } S;
extern s32 gInputPressed;
extern S gCameraMotion;
extern char gCamera[];
extern u8 gEffectChannel1Index;
s32 start_motion(void *, void *, s32, s32, s32, s32);

void func_802CE228(void) {
    if (gEffectChannel1Index == 0) {
        if (*(u16 *)((char *)gCameraMotion.tbl + gCameraMotion.idx * 0x38 + 4) & 4) {
            if (gInputPressed & 0x200) {
                start_motion(gCamera, &gCameraMotion, 0xE5, 0xA, 0x14, 1);
            }
        } else if (gInputPressed & 0x200) {
            start_motion(gCamera, &gCameraMotion, 0xE3, 0xA, 0, 1);
        }
    }
}

