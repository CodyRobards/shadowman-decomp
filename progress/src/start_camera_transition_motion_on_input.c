typedef struct { char pad[0x1C]; u16 flags; } CameraMotionState;
typedef struct { char pad[0x18]; s32 field18; } CameraObjectState;
extern CameraMotionState gCameraMotion;
extern CameraObjectState gCamera;
s32 start_motion();
extern s32 gInputHeld;
extern f32 gTransitionRadiusSq;

/**
 * Starts a camera transition motion from the held input when the
 * transition radius equals the ROM sentinel float at 0x21840C and the
 * camera-motion flags bit 1 is set. Clears gCamera.field18, then starts
 * slot-2 motion 4 (arg 0x4B) if button 1 is held, otherwise slot-2
 * motion 0 (arg 0x46); both start at frame 0xA.
 */
void start_camera_transition_motion_on_input(void) {
    if ((gTransitionRadiusSq == *(f32 *)0x21840C) && (gCameraMotion.flags & 2)) {
        if (gInputHeld & 1) {
            gCamera.field18 = 0;
            start_motion(&gCamera, &gCameraMotion, 4, 0xA, 0x4B, 2);
        } else {
            gCamera.field18 = 0;
            start_motion(&gCamera, &gCameraMotion, 0, 0xA, 0x46, 2);
        }
    }
}
