extern f32 math_sin(f32);
extern s32 sendMessage(void *, void *, s32);
extern u8 gSineOnMessage[];
extern u8 gSineToggleQueue[];
extern struct { u8 pad[0x2E]; s8 a; u8 pad2; s16 b; u8 pad3[6]; f32 f38, f3c, f40, f44, f48; } gSineOnOffState;
extern u16 gCameraMotionMode;

void start_sine_on_state(void *arg0) {
    f32 a, b, c, d;
    if (!(gCameraMotionMode & 4)) {
        a = *(f32 *)((u8 *)arg0 + 0xC);
        gSineOnOffState.f38 = a;
        b = *(f32 *)((u8 *)arg0 + 0x10);
        gSineOnOffState.f3c = b;
        gSineOnOffState.f40 = *(f32 *)((u8 *)arg0 + 0x14);
        c = gSineOnOffState.f40;
        if (!(b <= c)) c = b;
        d = *(f32 *)0x201E54 / (a / c);
        gSineOnOffState.a = 1;
        gSineOnOffState.f44 = d;
        gSineOnOffState.f48 = d + *(f32 *)0x201E58;
        gSineOnOffState.b = (s32)(math_sin(gSineOnOffState.f48) * gSineOnOffState.f3c);
        sendMessage(gSineToggleQueue, gSineOnMessage, 1);
    }
}
