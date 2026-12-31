typedef struct { char pad[0x1C]; u16 flags; } S1;
typedef struct { char pad[0x18]; s32 v; } S2;
extern S1 gCameraMotion;
extern S2 gCamera;
s32 start_motion();
extern s32 gInputHeld;
extern f32 gTransitionRadiusSq;

void start_camera_transition_motion_on_input(void) {
    if ((gTransitionRadiusSq == *(f32 *)0x21840C) && (gCameraMotion.flags & 2)) {
        if (gInputHeld & 1) {
            gCamera.v = 0;
            start_motion(&gCamera, &gCameraMotion, 4, 0xA, 0x4B, 2);
        } else {
            gCamera.v = 0;
            start_motion(&gCamera, &gCameraMotion, 0, 0xA, 0x46, 2);
        }
    }
}

