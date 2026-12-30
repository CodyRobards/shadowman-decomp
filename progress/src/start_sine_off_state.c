extern f32 math_sin(f32);
extern s32 sendMessage(void *, void *, s32);
extern u8 gSineOffMessage[];
extern u8 gSineToggleQueue[];
extern struct { u8 pad[0x2E]; s8 a; u8 pad2; s16 b; u8 pad3[0x6]; f32 f38, f3c, f40, f44, f48; } gSineOnOffState;
extern u16 gCameraMotionMode;

void start_sine_off_state(void *arg0) {
    f32 a, b, c, d;
    if (!(gCameraMotionMode & 4)) {
        a = *(f32 *)((u8 *)arg0 + 0xC);
        gSineOnOffState.f38 = a;
        b = *(f32 *)((u8 *)arg0 + 0x10);
        gSineOnOffState.f3c = b;
        c = *(f32 *)((u8 *)arg0 + 0x14);
        gSineOnOffState.f40 = c;
        if (!(b <= c)) c = b;
        c = a / c;
        gSineOnOffState.a = 0;
        d = *(f32 *)0x201E50 / c;
        gSineOnOffState.f44 = d;
        gSineOnOffState.f48 = d;
        gSineOnOffState.b = (s32)(gSineOnOffState.f40 - math_sin(d) * gSineOnOffState.f40);
        sendMessage(gSineToggleQueue, gSineOffMessage, 1);
    }
}

