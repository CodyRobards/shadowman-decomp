extern f32 math_sin(f32);
extern s32 sendMessage(void *, void *, s32);
extern u8 D_8002D1B4[];
extern u8 D_8005901C[];
extern struct { u8 pad[0x2E]; s8 a; u8 pad2; s16 b; u8 pad3[6]; f32 f38, f3c, f40, f44, f48; } D_80059738;
extern u16 gCameraMotionMode;

void func_8022B274(void *arg0) {
    f32 a, b, c, d;
    if (!(gCameraMotionMode & 4)) {
        a = *(f32 *)((u8 *)arg0 + 0xC);
        D_80059738.f38 = a;
        b = *(f32 *)((u8 *)arg0 + 0x10);
        D_80059738.f3c = b;
        D_80059738.f40 = *(f32 *)((u8 *)arg0 + 0x14);
        c = D_80059738.f40;
        if (!(b <= c)) c = b;
        d = *(f32 *)0x201E54 / (a / c);
        D_80059738.a = 1;
        D_80059738.f44 = d;
        D_80059738.f48 = d + *(f32 *)0x201E58;
        D_80059738.b = (s32)(math_sin(D_80059738.f48) * D_80059738.f3c);
        sendMessage(D_8005901C, D_8002D1B4, 1);
    }
}
