extern void start_motion(s32 *, s32 *, s32, s32, s32, s32);
void update_camera_ground_contact(void);
void start_underwater_camera_motions(void);
void pan_camera_with_stick(f32);
void update_camera_yaw_to_aim_target(void);
void update_camera_underwater_motion(void);
extern s32 gInputHeld;
extern s32 gInputPressed;
extern f32 D_8003AFF8;
extern s32 gCameraButton80Latch;
extern s32 gCameraMotion;
extern s16 D_80075522;
extern s32 gCamera;

/**
 * Per-frame camera input handling: unless both Z/L-style bits 0x24 are held (and bit 0x800000 is
 * clear) start motion 0; held bit 1 starts motion 0x62 and resets D_8003AFF8; held bit 0x80
 * (edge-latched) starts motion 0x94; then yaw to aim target and pan with the stick; pressed bit 0x40
 * starts motion 0x99; finally ground contact, underwater motion when D_80075522 is clear, and
 * external-motion handling (start_underwater_camera_motions).
 */
void handle_camera_input_update(void) {
    if ((gInputHeld & 0x24) != 0x24) {
        if (!(gInputHeld & 0x800000)) {
            start_motion(&gCamera, &gCameraMotion, 0, 0xA, 0x2D, 2);
        }
    }
    if (gInputHeld & 1) {
        start_motion(&gCamera, &gCameraMotion, 0x62, 0xA, 0x2D, 2);
    }
    if (gInputHeld & 2) {
        D_8003AFF8 = *(f32 *)0x218470;
    }
    if ((*(volatile s32 *)&gInputHeld & 0x80) && (gCameraButton80Latch == 0)) {
        gCameraButton80Latch = 1;
        start_motion(&gCamera, &gCameraMotion, 0x94, 0xA, 0x2D, 2);
    }
    update_camera_yaw_to_aim_target();
    pan_camera_with_stick(*(f32 *)0x218474);
    if (gInputPressed & 0x40) {
        start_motion(&gCamera, &gCameraMotion, 0x99, 0xA, 0x2D, 2);
    }
    update_camera_ground_contact();
    if (D_80075522 == 0) {
        update_camera_underwater_motion();
    }
    start_underwater_camera_motions();
}

