s32 camera_motion_frame_before_limit();
void start_motion(void *, void *, s32, s32, s32, s32);
void trigger_camera_relative_motion();
void spawn_camera_event_effects();
extern s32 gInputHeld;
extern u8 gCameraMotion[];
extern u8 gCamera[];

/**
 * Camera input handler (called through a table): while slot 2's motion still has frames before its
 * limit and input bit 1 is not held, it (re)starts motion 0x35 in slot 2 (frame 0xA, blend 0x1E);
 * otherwise it falls back to trigger_camera_relative_motion and spawn_camera_event_effects.
 */
void trigger_camera_snap_or_relative_motion(void) {
    if (camera_motion_frame_before_limit() != 0 && !(gInputHeld & 2)) {
        start_motion(gCamera, gCameraMotion, 0x35, 0xA, 0x1E, 2);
    } else {
        trigger_camera_relative_motion();
        spawn_camera_event_effects();
    }
}

