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

extern M2C_UNK gPendingCameraWater;

/**
 * Clears both words of the pending camera-water state at gPendingCameraWater (offsets 0 and 4). Called
 * from update_frame_phase1 each frame.
 */
void clear_pending_camera_water(void) {
    M2C_FIELD(&gPendingCameraWater, s32 *, 0) = 0;
    M2C_FIELD(&gPendingCameraWater, s32 *, 4) = 0;
}

