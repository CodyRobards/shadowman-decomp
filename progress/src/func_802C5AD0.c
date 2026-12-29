s32 func_802C4308();
void start_motion(void *, void *, s32, s32, s32, s32);
void func_802C5290();
void func_802C651C();
extern s32 gInputHeld;
extern u8 gCameraMotion[];
extern u8 gCamera[];

void func_802C5AD0(void) {
    if (func_802C4308() != 0 && !(gInputHeld & 2)) {
        start_motion(gCamera, gCameraMotion, 0x35, 0xA, 0x1E, 2);
    } else {
        func_802C5290();
        func_802C651C();
    }
}

