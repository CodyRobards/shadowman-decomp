typedef struct { char pad[0x2C]; s16 v; } T;
extern T gCameraMotion;
extern char gCamera[];
extern s32 gInputPressed;
s32 start_motion();
s32 func_8026B618();

void func_802CDA2C(void) {
    func_8026B618(1, 0);
    if (gCameraMotion.v >= 0x1C) {
        if (gInputPressed & 0x200) {
            start_motion(gCamera, &gCameraMotion, 0xCF, 0xA, 0x14, 1);
        }
    }
    if (gCameraMotion.v >= 0x65) {
        start_motion(gCamera, &gCameraMotion, 0xC8, 0xA, 0x78, 1);
    }
}

