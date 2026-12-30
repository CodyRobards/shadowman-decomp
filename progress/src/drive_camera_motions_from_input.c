extern s32 start_motion(void *, void *, s32, s32, s32, s32);
extern void update_camera_action_motion(void);
extern void start_camera_held_motion(void);
extern void update_camera_ground_contact(void);
extern void start_underwater_camera_motions(void);
extern void pan_camera_with_stick(f32);
extern void try_snap_camera_yaw_to_target(void);
extern void update_camera_contact_motion(void);
extern void update_camera_underwater_motion(void);
extern s32 gInputHeld;
extern s32 gCameraMotion, gCamera;

/**
 * Per-frame camera driver: while the 0x20 input bit is held, bit 4
 * starts motion 0x62 in slot 2 (skipping the bit-8 check) and bit 8
 * starts motion 0x63; the 0x800000 / 0x1000000 bits do the same
 * outside that gate. It then runs the camera sub-updates in order:
 * action motion, contact motion, stick panning, ground contact,
 * underwater motion, underwater motion starts, yaw snap, and the
 * held motion. Called through a table, not directly.
 */
void drive_camera_motions_from_input(void) {
    if (gInputHeld & 0x20) {
        if (gInputHeld & 4) {
            start_motion(&gCamera, &gCameraMotion, 0x62, 0xA, 0x4B, 2);
            goto rest;
        }
        if (gInputHeld & 8) {
            start_motion(&gCamera, &gCameraMotion, 0x63, 0xA, 0x4B, 2);
        }
    }
rest:
    if (gInputHeld & 0x800000) {
        start_motion(&gCamera, &gCameraMotion, 0x62, 0xA, 0x4B, 2);
    }
    if (gInputHeld & 0x1000000) {
        start_motion(&gCamera, &gCameraMotion, 0x63, 0xA, 0x4B, 2);
    }
    update_camera_action_motion();
    update_camera_contact_motion();
    pan_camera_with_stick(*(f32 *)0x218508);
    update_camera_ground_contact();
    update_camera_underwater_motion();
    start_underwater_camera_motions();
    try_snap_camera_yaw_to_target();
    start_camera_held_motion();
}
