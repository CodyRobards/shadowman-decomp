extern s32 gInputHeld;
extern s32 gActorSlots[];
extern f32 D_8003AD20;
extern s32 gCameraMotion;
extern s32 gCamera;
extern s32 D_80075580;
extern f32 D_2187C0, D_2187C4, D_2187C8, D_2187CC, D_2187D0, D_2187D4;
void update_underwater_camera_motions(void);
void pan_camera_with_stick(f32);
void update_water_impulse(void);
s32 camera_under_water(void);
void start_motion(s32 *, s32 *, s32, s32, s32, s32);
void func_802CD170(void) {
    f32 f;
    update_underwater_camera_motions();
    if (gActorSlots[2] != 0) {
        if (gActorSlots[6] != 0) f = *(f32 *)0x2187C0;
        else f = *(f32 *)0x2187C4;
    } else {
        if (gActorSlots[6] != 0) f = *(f32 *)0x2187C4;
        else f = *(f32 *)0x2187C8;
    }
    pan_camera_with_stick(f);
    D_80075580 = 0;
    if (gActorSlots[2] != 0) {
        f32 f_a1;
        if (gActorSlots[6] != 0) f_a1 = *(f32 *)0x2187CC;
        else f_a1 = *(f32 *)0x2187D0;
        D_8003AD20 = f_a1;
    } else {
        f32 f_a2;
        if (gActorSlots[6] != 0) f_a2 = *(f32 *)0x2187D0;
        else f_a2 = *(f32 *)0x2187D4;
        D_8003AD20 = f_a2;
    }
    update_water_impulse();
    if ((gInputHeld & 2) == 0)
        start_motion(&gCamera, &gCameraMotion, 0x23, 0xA, 0x8C, 2);
    if (camera_under_water() == 0)
        start_motion(&gCamera, &gCameraMotion, 0x31, 0xA, 0x28, 2);
}
