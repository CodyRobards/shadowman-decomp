extern void start_motion(void *, void *, s32, s32, s32, s32);
extern void update_camera_axis_speeds_from_input(void);
extern void update_camera_underwater_motion(void);
typedef struct { s32 a; s32 b; f32 c; } S30E40;
typedef struct { u8 pad[0x10]; f32 f; } S568;
typedef struct { u8 pad[0x2E]; s16 h; } S518;
extern s32 gInputHeld;
extern S30E40 gMotionAccum;
extern f32 gCameraInputAxisRateY;
extern S518 gCameraMotion;
extern S568 gCamera;

void func_802C76CC(void) {
    if (gCameraMotion.h == 0) {
        gMotionAccum.a = 0;
    }
    if (gCamera.f <= 0.0f) {
        if (gCameraMotion.h >= 7) {
            start_motion(&gCamera, &gCameraMotion, 0x97, 0xA, 0x28, 2);
        }
    }
    if (gMotionAccum.a >= 0x19) {
        start_motion(&gCamera, &gCameraMotion, 0x97, 0xA, 0x4B, 2);
    }
    if (gInputHeld & 0x80) {
        gMotionAccum.c = gCameraInputAxisRateY;
    }
    update_camera_axis_speeds_from_input();
    update_camera_underwater_motion();
}

