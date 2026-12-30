typedef struct { char pad[0x1C]; f32 f; } S;
s32 camera_motion_frame_before_limit();
void start_motion(void *, void *, s32, s32, s32, s32);
extern s32 gInputHeld;
extern s32 gCameraMotion;
extern S gCamera;
void func_802C7F40(void) {
    if (camera_motion_frame_before_limit() != 0) {
        if (gInputHeld & 2) {
            gCamera.f += *(f32 *)0x00218568;
            start_motion(&gCamera, &gCameraMotion, 0x75, 0xA, 0, 2);
        } else if (gInputHeld & 0x40) {
            start_motion(&gCamera, &gCameraMotion, 0x73, 0xA, 0, 2);
        } else {
            start_motion(&gCamera, &gCameraMotion, 0x74, 0xA, 0, 2);
        }
    }
}
