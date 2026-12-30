s32 camera_motion_frame_before_limit();
void start_motion(void *, void *, s32, s32, s32, s32);
void trigger_camera_relative_motion();
void spawn_camera_event_effects();
extern s32 gInputHeld;
extern u8 gCameraMotion[];
extern u8 gCamera[];

void func_802C5AD0(void) {
    if (camera_motion_frame_before_limit() != 0 && !(gInputHeld & 2)) {
        start_motion(gCamera, gCameraMotion, 0x35, 0xA, 0x1E, 2);
    } else {
        trigger_camera_relative_motion();
        spawn_camera_event_effects();
    }
}

