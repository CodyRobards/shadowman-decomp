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

extern u16 gCameraMotionMode;

/**
 * Table-dispatched actor handler (no direct callers are known): when bit 0x400
 * of gCameraMotionMode is set, sets the actor entity's mode word (+0x7A,
 * entry->entity->mode) to 2. Otherwise it does nothing.
 */
void maybe_set_actor_mode_2_for_camera_motion(ShadowmanActorEntry *entry) {
    if (gCameraMotionMode & 0x400) {
        entry->entity->mode = 2;
    }
}
