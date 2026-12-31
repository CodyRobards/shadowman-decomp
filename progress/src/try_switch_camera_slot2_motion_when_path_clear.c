typedef struct { char p0[4]; s16 slot2MotionId; } CameraMotionSlotIds;
extern s32 gInputHeld;
extern CameraMotionSlotIds gCameraMotion;
extern char gCamera[];
s32 camera_path_clear();
s32 start_motion(void *, void *, s32, s32, s32, s32);

/**
 * While input bit 0 is held and the camera's forward path is clear,
 * switch camera motion slot 2 to its alternate motion: 0x4B becomes
 * 0x47 and 0x4C becomes 0x48 (frame 0xA, arg 0x28, slot 2).
 */
void try_switch_camera_slot2_motion_when_path_clear(void) {
    if ((gInputHeld & 1) && (camera_path_clear() != 0)) {
        if (gCameraMotion.slot2MotionId == 0x4B) {
            start_motion(gCamera, &gCameraMotion, 0x47, 0xA, 0x28, 2);
        }
        if (gCameraMotion.slot2MotionId == 0x4C) {
            start_motion(gCamera, &gCameraMotion, 0x48, 0xA, 0x28, 2);
        }
    }
}
