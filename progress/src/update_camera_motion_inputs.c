typedef struct CameraState802C {
    char pad[0x1C];
    f32 field1C;
} CameraState802C;
s32 camera_motion_frame_before_limit();
void start_motion(void *, void *, s32, s32, s32, s32);
extern s32 gInputHeld;
extern s32 gCameraMotion;
extern CameraState802C gCamera;

/**
 * Per-frame camera-mode handler with no direct callers (dispatched through a
 * table, like its sibling handlers). While the current camera motion's frame
 * is before its limit (camera_motion_frame_before_limit), it starts a slot-2
 * camera motion from frame 10 based on the held input bits: bit 0x2 advances
 * the camera field at +0x1C by the float constant at 0x00218568 and selects
 * motion 0x75, bit 0x40 selects motion 0x73, and neither held selects 0x74.
 */
void update_camera_motion_inputs(void) {
    if (camera_motion_frame_before_limit() != 0) {
        if (gInputHeld & 2) {
            gCamera.field1C += *(f32 *)0x00218568;
            start_motion(&gCamera, &gCameraMotion, 0x75, 0xA, 0, 2);
        } else if (gInputHeld & 0x40) {
            start_motion(&gCamera, &gCameraMotion, 0x73, 0xA, 0, 2);
        } else {
            start_motion(&gCamera, &gCameraMotion, 0x74, 0xA, 0, 2);
        }
    }
}
