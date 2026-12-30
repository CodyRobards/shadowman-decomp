typedef struct { s16 motionIndex0; s16 motionIndex1; char pad04[0x2C]; struct { char pad00[4]; u16 flags; char pad06[0x32]; } *motionTable; } CameraMotionState;
extern CameraMotionState gCameraMotion;
extern char gCamera[];
void start_motion(void *, void *, s32, s32, s32, s32);
void update_camera_action_motion(void);
void start_camera_held_motion(void);
void update_camera_ground_contact(void);
void start_camera_button_motions(void);
void update_camera_contact_motion(void);
void update_camera_underwater_motion(void);

/**
 * Per-frame camera motion update. If either of the two active motion
 * slots names a table entry with flag bit 1 set, restart that motion
 * (0x5F for slot 0, 0x60 for slot 1). Then run the action, button, held,
 * contact, ground-contact and underwater camera motion updates.
 */
void update_camera_frame_motions(void) {
    if (gCameraMotion.motionIndex0 != -1 && (gCameraMotion.motionTable[gCameraMotion.motionIndex0].flags & 2)) {
        start_motion(gCamera, &gCameraMotion, 0x5F, 10, 0x28, 2);
    }
    if (gCameraMotion.motionIndex1 != -1 && (gCameraMotion.motionTable[gCameraMotion.motionIndex1].flags & 2)) {
        start_motion(gCamera, &gCameraMotion, 0x60, 10, 0x28, 2);
    }
    update_camera_action_motion();
    start_camera_button_motions();
    start_camera_held_motion();
    update_camera_contact_motion();
    update_camera_ground_contact();
    update_camera_underwater_motion();
}
