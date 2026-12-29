extern s32 func_80109A1C(s32);
extern s32 start_motion(void *, void *, s32, s32, s32, s32);
extern s32 func_8026B618(s32, s32);
extern s32 gInputHeld;
extern s32 D_80075500[];
extern u8 gCameraMotion[];
extern u8 gCamera[];

void func_802CF56C(void) {
    if (gInputHeld & 0x200) {
        start_motion(gCamera, gCameraMotion, 0x105, 0xA, 0x1E, 1);
    }
    if (D_80075500[1] != 0) {
        func_80109A1C(D_80075500[1]);
        D_80075500[1] = 0;
    }
    func_8026B618(1, 0);
}

