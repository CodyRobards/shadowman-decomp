/* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2, tried by autopilot */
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
M2C_UNK apply_camera_input_to_axes();                            /* extern */
M2C_UNK func_802CC004(M2C_UNK *, M2C_UNK *);        /* extern */
M2C_UNK update_camera_underwater_motion();                            /* extern */
extern s32 gInputHeld;
extern s32 gMotionAccum;
extern f32 gMotionAccumY;
extern s16 gContactsActiveFlag;
extern f32 gCameraInputAxisRateY;
extern M2C_UNK gCameraMotion;
extern M2C_UNK gCamera;

/**
 * Per-frame camera handler for one motion mode: resets the motion accumulator ticks when the slot-2
 * counter at motionState+0x2E is zero, starts slot-2 motion 0x14 when the camera offset Y (+0x10) is
 * at/below zero, and, while the gContactsActiveFlag mode flag is set and that counter is at least 4, starts
 * motion 0x15 or 0x16 depending on held input bit 2. Then held bit 0x80 sets the Y axis rate, and the
 * input axes and underwater motion are applied.
 */
void update_camera_fall_and_turn_motion(void) {
    M2C_UNK *motionState;
    M2C_UNK *cameraObj;
    motionState = &gCameraMotion;
    if (M2C_FIELD(motionState, s16 *, 0x2E) == 0) {
        gMotionAccum = 0;
    }
    cameraObj = &gCamera;
    if (M2C_FIELD(cameraObj, f32 *, 0x10) <= 0.0f) {
        start_motion(cameraObj, motionState, 0x14, 0xA, 0x1E, 2);
    }
    if ((gContactsActiveFlag != 0) && (M2C_FIELD(motionState, s16 *, 0x2E) >= 4)) {
        if (gInputHeld & 2) {
            start_motion(cameraObj, motionState, 0x15, 0xA, 0x28, 2);
        } else {
            start_motion(cameraObj, motionState, 0x16, 0xA, 0x28, 2);
        }
        goto block_10;
    }
block_10:
    if (gInputHeld & 0x80) {
        gMotionAccumY = gCameraInputAxisRateY;
    }
    apply_camera_input_to_axes();
    update_camera_underwater_motion();
}
