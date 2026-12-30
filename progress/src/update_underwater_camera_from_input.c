extern s32 gInputHeld, gInputPressed, gActorSlots[];
extern f32 D_8003AD50;
extern s32 gCameraMotion;
typedef struct { s32 pad[6]; s32 value; } Obj;
extern Obj gCamera;
void update_underwater_camera_motions(void);
void update_water_impulse(void);
s32 camera_under_water(void);
void start_motion(void *, void *, s32, s32, s32, s32);

/**
 * Per-frame underwater camera driver: updates the underwater camera motions and water impulse, clears
 * the camera frame word, then starts motion 0x24 while button 1 is held, 0x28 on a fresh 0x80 press, 0
 * when the camera is out of the water, or 0x23 when the 0x24 buttons are not both held. Finally it
 * sets D_8003AD50 from the ROM constants selected by whether actor slots 2 and 6 are occupied.
 */
void update_underwater_camera_from_input(void) {
    f32 selectedValue;

    update_underwater_camera_motions();
    gCamera.value = 0;
    update_water_impulse();
    if (gInputHeld & 1) {
        start_motion(&gCamera, &gCameraMotion, 0x24, 0xA, 0x8C, 2);
        return;
    }
    if (gInputPressed & 0x80)
        start_motion(&gCamera, &gCameraMotion, 0x28, 0xA, 0x1E, 2);
    if (camera_under_water() == 0)
        start_motion(&gCamera, &gCameraMotion, 0, 0xA, 0x28, 2);
    if ((gInputHeld & 0x24) != 0x24 && !(gInputHeld & 0x800000))
        start_motion(&gCamera, &gCameraMotion, 0x23, 0xA, 0x8C, 2);
    if (gActorSlots[2]) {
        if (gActorSlots[6]) {
            D_8003AD50 = *(f32 *)0x2187D8;
            return;
        }
        selectedValue = *(f32 *)0x2187DC;
    } else if (gActorSlots[6]) {
        selectedValue = *(f32 *)0x2187DC;
    } else {
        selectedValue = *(f32 *)0x2187E0;
    }
    D_8003AD50 = selectedValue;
}

