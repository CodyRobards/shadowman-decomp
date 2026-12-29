void start_motion(void *, void *, s32, s32, s32, s32);
void func_8026B618(s32, s32);
extern s32 gInputPressed;
extern u8 gCamera[];
extern struct { u8 pad[0x44]; u8 *p; } gCameraMotion;

void func_802CE65C(void) {
    if (gInputPressed & 0x200) {
        start_motion(gCamera, &gCameraMotion, 0xFB, 0xA, 0x32, 1);
        *(f32 *)(gCameraMotion.p + 0x20C) = *(f32 *)0x218844;
    } else {
        func_8026B618(1, 0);
    }
}

