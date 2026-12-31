extern s32 gInputHeld;
extern s32 gActorSlots[];
extern f32 D_8003AD20;
extern s32 gCameraMotion;
extern s32 gCamera;
extern s32 gCameraPitch;
extern f32 D_2187C0, D_2187C4, D_2187C8, D_2187CC, D_2187D0, D_2187D4;
void update_underwater_camera_motions(void);
void pan_camera_with_stick(f32);
void update_water_impulse(void);
s32 camera_under_water(void);
void start_motion(s32 *, s32 *, s32, s32, s32, s32);
/**
 * Per-frame underwater camera control: updates underwater camera motions, pans the camera with the
 * stick using a speed scale picked from ROM constants by the gActorSlots flags at +8/+0x18, zeroes the
 * camera field at gCamera+0x18, stores a second picked scale into D_8003AD20, updates the water
 * impulse, then starts camera motion 0x23 when input bit 2 is clear and motion 0x31 when the camera is
 * not underwater.
 */
void update_underwater_camera_control(void) {
    f32 panSpeedScale;
    update_underwater_camera_motions();
    if (gActorSlots[2] != 0) {
        if (gActorSlots[6] != 0) panSpeedScale = *(f32 *)0x2187C0;
        else panSpeedScale = *(f32 *)0x2187C4;
    } else {
        if (gActorSlots[6] != 0) panSpeedScale = *(f32 *)0x2187C4;
        else panSpeedScale = *(f32 *)0x2187C8;
    }
    pan_camera_with_stick(panSpeedScale);
    gCameraPitch = 0;
    if (gActorSlots[2] != 0) {
        f32 secondaryPanScale;
        if (gActorSlots[6] != 0) secondaryPanScale = *(f32 *)0x2187CC;
        else secondaryPanScale = *(f32 *)0x2187D0;
        D_8003AD20 = secondaryPanScale;
    } else {
        f32 secondaryPanScaleAlt;
        if (gActorSlots[6] != 0) secondaryPanScaleAlt = *(f32 *)0x2187D0;
        else secondaryPanScaleAlt = *(f32 *)0x2187D4;
        D_8003AD20 = secondaryPanScaleAlt;
    }
    update_water_impulse();
    if ((gInputHeld & 2) == 0)
        start_motion(&gCamera, &gCameraMotion, 0x23, 0xA, 0x8C, 2);
    if (camera_under_water() == 0)
        start_motion(&gCamera, &gCameraMotion, 0x31, 0xA, 0x28, 2);
}
