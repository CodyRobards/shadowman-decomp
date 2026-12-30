/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

M2C_UNK start_motion(M2C_UNK *, M2C_UNK *, M2C_UNK, M2C_UNK, s32, s32); /* extern */
M2C_UNK update_camera_ground_contact();                            /* extern */
M2C_UNK start_underwater_camera_motions();                            /* extern */
M2C_UNK pan_camera_with_stick(f32);                         /* extern */
M2C_UNK update_camera_yaw_to_aim_target();                            /* extern */
M2C_UNK update_camera_underwater_motion();                            /* extern */
extern s32 gInputHeld;
extern s32 gCameraButton80Latch;
extern M2C_UNK gCameraMotion;
extern s16 D_80075522;
extern M2C_UNK gCamera;

/**
 * Per-frame camera update for this camera mode: starts motion 4 unless buttons 0x28 are both held or
 * bit 0x01000000 is held, starts motion 0x33 when bit 1 is not held and motion 0x98 once for held bit
 * 0x80 (latched by gCameraButton80Latch), then pans with the stick, aims yaw at the target, updates
 * ground contact, runs the underwater motion while the camera-motion field at +0xA is zero, and starts
 * underwater camera motions.
 */
void update_camera_pan_then_yaw_motions(void) {
    if ((gInputHeld & 0x28) != 0x28) {
        if (!(gInputHeld & 0x01000000)) {
            start_motion(&gCamera, &gCameraMotion, 4, 0xA, 0x2D, 2);
        }
    }
    if (!(gInputHeld & 1)) {
        start_motion(&gCamera, &gCameraMotion, 0x33, 0xA, 0x2D, 2);
    }
    if ((gInputHeld & 0x80) && (gCameraButton80Latch == 0)) {
        gCameraButton80Latch = 1;
        start_motion(&gCamera, &gCameraMotion, 0x98, 0xA, 0x2D, 2);
    }
    pan_camera_with_stick(*(f32 *)0x218484);
    update_camera_yaw_to_aim_target();
    update_camera_ground_contact();
    if (D_80075522 == 0) {
        update_camera_underwater_motion();
    }
    start_underwater_camera_motions();
}

