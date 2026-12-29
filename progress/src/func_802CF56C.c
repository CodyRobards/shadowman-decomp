extern s32 stop_sound(s32);
extern s32 start_motion(void *, void *, s32, s32, s32, s32);
extern s32 init_effect_channel(s32, s32);
extern s32 gInputHeld;
extern s32 D_80075500[];
extern u8 gCameraMotion[];
extern u8 gCamera[];

void func_802CF56C(void) {
    if (gInputHeld & 0x200) {
        start_motion(gCamera, gCameraMotion, 0x105, 0xA, 0x1E, 1);
    }
    if (D_80075500[1] != 0) {
        stop_sound(D_80075500[1]);
        D_80075500[1] = 0;
    }
    init_effect_channel(1, 0);
}

