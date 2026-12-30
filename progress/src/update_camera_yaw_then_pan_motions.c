void start_motion(void *, void *, s32, s32, s32, s32);
void update_camera_ground_contact(void);
void start_underwater_camera_motions(void);
void pan_camera_with_stick(f32);
void update_camera_yaw_to_aim_target(void);
void update_camera_underwater_motion(void);

/* Camera motion state at gCameraMotion. The s16 at +0xA is slot 2's
 * motion parameter field (start_motion stores its arg4 there for slot 2);
 * zero gates the underwater motion update below. */
typedef struct {
    char pad00[0xA];
    s16 slot2MotionParam;
} CameraMotionState;

extern s32 gInputHeld;
extern s32 gCameraButton80Latch;
extern CameraMotionState gCameraMotion;
extern char gCamera[];

/**
 * Per-frame camera update for this camera mode: starts motion 4 unless
 * buttons 0x24 are both held or bit 0x800000 is held, motion 0x32 when
 * bit 1 is not held, and latched motion 0x94 on held bit 0x80; then aims
 * yaw at the target before panning with the stick, updates ground
 * contact, and runs the underwater motion when the slot-2 motion
 * parameter is zero.
 */
void update_camera_yaw_then_pan_motions(void) {
    if ((gInputHeld & 0x24) != 0x24) {
        if (!(gInputHeld & 0x800000)) {
            start_motion(gCamera, &gCameraMotion, 4, 0xA, 0x2D, 2);
        }
    }
    if (!(gInputHeld & 1)) {
        start_motion(gCamera, &gCameraMotion, 0x32, 0xA, 0x2D, 2);
    }
    if ((gInputHeld & 0x80) && (gCameraButton80Latch == 0)) {
        gCameraButton80Latch = 1;
        start_motion(gCamera, &gCameraMotion, 0x94, 0xA, 0x2D, 2);
    }
    update_camera_yaw_to_aim_target();
    pan_camera_with_stick(*(f32 *)0x218480);
    update_camera_ground_contact();
    if (gCameraMotion.slot2MotionParam == 0) {
        update_camera_underwater_motion();
    }
    start_underwater_camera_motions();
}
