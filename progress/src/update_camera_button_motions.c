typedef struct {
    char pad0[0xA];
    s16 unkA;
} S80075518;

s32 start_motion();
void update_camera_ground_contact();
void start_underwater_camera_motions();
void pan_camera_with_stick(f32);
void update_camera_yaw_to_aim_target();
void update_camera_underwater_motion();
extern s32 gInputHeld;
extern s32 gInputPressed;
extern f32 D_8003B030;
extern s32 gCameraButton80Latch;
extern S80075518 gCameraMotion;
extern char gCamera[];

/**
 * Per-frame camera update for this camera mode: starts the default camera motion unless buttons 0x28
 * are both held or 0x01000000 is held, starts one-shot motions for held bits 1 and 0x80 (the latter
 * latched by gCameraButton80Latch) and for pressed bit 0x40, stores a ROM constant on held bit 2, then
 * pans with the stick, aims yaw, updates ground contact, and runs underwater motion when the
 * camera-motion field at +0xA is zero.
 */
void update_camera_button_motions(void) {
    s32 heldButtons = gInputHeld;

    if ((heldButtons & 0x28) != 0x28 && !(heldButtons & 0x01000000)) {
        start_motion(gCamera, &gCameraMotion, 0, 0xA, 0x2D, 2);
    }
    if (*(volatile s32 *)&gInputHeld & 1) {
        start_motion(gCamera, &gCameraMotion, 0x63, 0xA, 0x2D, 2);
    }
    if (*(volatile s32 *)&gInputHeld & 2) {
        D_8003B030 = *(f32 *)0x218478;
    }
    if (*(volatile s32 *)&gInputHeld & 0x80) {
        if (gCameraButton80Latch == 0) {
            gCameraButton80Latch = 1;
            start_motion(gCamera, &gCameraMotion, 0x98, 0xA, 0x2D, 2);
        }
    }
    if (gInputPressed & 0x40) {
        start_motion(gCamera, &gCameraMotion, 0x9C, 0xA, 0x2D, 2);
    }
    pan_camera_with_stick(*(f32 *)0x21847C);
    update_camera_yaw_to_aim_target();
    update_camera_ground_contact();
    if (gCameraMotion.unkA == 0) {
        update_camera_underwater_motion();
    }
    start_underwater_camera_motions();
}

