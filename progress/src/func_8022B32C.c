extern s32 sendMessage(void *, void *, s32);
extern u8 gSineOnMessage[];
extern u8 gSineToggleQueue[];
extern struct { u8 pad[0x2E]; s8 a; u8 pad2; s16 b; } gSineOnOffState;
extern u16 gCameraMotionMode;

void func_8022B32C(void *arg0) {
    if (!(gCameraMotionMode & 4)) {
        gSineOnOffState.a = 1;
        gSineOnOffState.b = (s32)*(f32 *)((u8 *)arg0 + 0xC);
        sendMessage(gSineToggleQueue, gSineOnMessage, 1);
    }
}

