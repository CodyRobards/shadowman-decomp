extern s32 gInputHeld;
extern s32 D_8003AE38;
extern char gCameraMotion[];
extern struct { char pad[0x18]; f32 f18; } gCamera;
void start_motion(void *, void *, int, int, int, int);
void func_802CC388(int);
void func_802CC640(void);
void update_camera_from_input(f32);
extern s32 gUnderwater;

void func_802CC9D8(void) {
    if (!(gInputHeld & 3)) {
        s32 t = (s32)(gCamera.f18 - *(f32 *)0x21873C);
        if (t >= 4) {
            gCamera.f18 = gCamera.f18 - *(f32 *)0x218740;
        } else if (t < -3) {
            gCamera.f18 = gCamera.f18 + *(f32 *)0x218744;
        }
        *(f32 *)&D_8003AE38 = *(f32 *)0x218748;
    } else {
        D_8003AE38 = 0;
    }
    update_camera_from_input(*(f32 *)0x21874C);
    if (gUnderwater == 0) {
        func_802CC640();
    }
    if (gInputHeld & 0x80) {
        start_motion(&gCamera, gCameraMotion, 0x2B, 0xA, 0x28, 2);
    }
    func_802CC388(0x10);
}

