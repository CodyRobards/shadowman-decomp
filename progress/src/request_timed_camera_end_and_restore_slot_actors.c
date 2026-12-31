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

M2C_UNK restore_slot_actors(M2C_UNK);                     /* extern */
extern s32 gTimedCameraOverrideState;

/**
 * Requests the end of any timed camera override (gTimedCameraOverrideState = 2, which
 * update_timed_camera_state treats as 'finish now' and then clears to 0) and restores both actor slots
 * from the saved record with restore mode 1. One of a row of small camera-slot action helpers next to
 * arm_camera_snap_and_restore_slot_counter.
 */
void request_timed_camera_end_and_restore_slot_actors(void) {
    gTimedCameraOverrideState = 2;
    restore_slot_actors(1);
}

