void start_motion(void *, void *, s32, s32, s32, s32);
void init_effect_channel(s32, s32);
extern s32 gInputPressed;
extern u8 gCamera[];
extern struct { u8 pad[0x44]; u8 *p; } gCameraMotion;

void func_802CE4F8(void) {
    if (gInputPressed & 0x100) {
        start_motion(gCamera, &gCameraMotion, 0xF2, 0xA, 0x14, 0);
        *(f32 *)(gCameraMotion.p + 0x14C) = *(f32 *)0x218838;
    } else {
        init_effect_channel(0, 0);
    }
}

