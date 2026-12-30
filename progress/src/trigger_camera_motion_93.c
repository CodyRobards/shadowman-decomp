extern void start_motion(void *, void *, s32, s32, s32, s32);
extern void update_camera_axis_speeds_from_input(void);
extern void update_camera_underwater_motion(void);

/* Camera motion accumulator block at 0x80030E40. counter (+0x00) is the
 * tick count reset below and compared against 0x19; axisXRate (+0x04,
 * written as a float by update_camera_axis_speeds_from_input) and
 * axisYRate (+0x08, gMotionAccumY in other functions) are the per-axis
 * camera input rates. The fields stay together here as in the matched
 * source; do not fold the separately-declared globals into this struct. */
typedef struct {
    s32 counter;
    s32 axisXRate;
    f32 axisYRate;
} CameraMotionAccum;

/* Camera object: yOffset (+0x10) is the camera Y offset/position the
 * motion triggers test against zero. */
typedef struct {
    u8 pad[0x10];
    f32 yOffset;
} CameraMotionCamera;

/* Camera motion state: slot2Counter (+0x2E) counts frames of the
 * slot-2 motion currently playing. */
typedef struct {
    u8 pad[0x2E];
    s16 slot2Counter;
} CameraMotionState;

extern s32 gInputHeld;
extern CameraMotionAccum gMotionAccum;
extern f32 gCameraInputAxisRateY;
extern CameraMotionState gCameraMotion;
extern CameraMotionCamera gCamera;

/**
 * Per-frame camera handler for motion 0x93. Resets the motion
 * accumulator when the slot-2 counter is zero; starts slot-2 motion
 * 0x93 (frame 0xA, length 0x28) when the camera Y offset is at/below
 * zero and the counter is at least 7, or with length 0x4B once the
 * accumulator reaches 0x19. While input bit 0x80 is held, loads the
 * Y axis rate, then applies input axis speeds and underwater motion.
 */
void trigger_camera_motion_93(void)
{
    if (gCameraMotion.slot2Counter == 0) {
        gMotionAccum.counter = 0;
    }
    if (gCamera.yOffset <= 0.0f) {
        if (gCameraMotion.slot2Counter >= 7) {
            start_motion(&gCamera, &gCameraMotion, 0x93, 0xA, 0x28, 2);
        }
    }
    if (gMotionAccum.counter >= 0x19) {
        start_motion(&gCamera, &gCameraMotion, 0x93, 0xA, 0x4B, 2);
    }
    if (gInputHeld & 0x80) {
        gMotionAccum.axisYRate = gCameraInputAxisRateY;
    }
    update_camera_axis_speeds_from_input();
    update_camera_underwater_motion();
}
