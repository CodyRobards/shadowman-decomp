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

M2C_UNK spawn_effect_from_motion_point_toward_camera(M2C_UNK, M2C_UNK);            /* extern */
extern void *gActor;

/**
 * Spawns the toward-camera effect at the current actor's motion points
 * 5 and 3, according to the mode byte at gActor+0x38:
 *  - mode 0: alternate between the two points on successive calls,
 *    tracked by flipping the u16 toggle at gActor+0x90 (0 -> point 5,
 *    1 -> point 3);
 *  - mode 1: spawn at both points on every call.
 * The second argument (0x32) is passed through to the spawner, whose
 * matched C only reads the motion point. Table-dispatched: no direct
 * callers are known.
 */
void spawn_effects_from_actor_motion_points_toward_camera(void) {
    u16 nextToggleValue;

    if (M2C_FIELD(gActor, u8 *, 0x38) == 0) {
        nextToggleValue = (M2C_FIELD(gActor, u16 *, 0x90) + 1) & 1;
        M2C_FIELD(gActor, u16 *, 0x90) = nextToggleValue;
        if (nextToggleValue == 0) {
            spawn_effect_from_motion_point_toward_camera(5, 0x32);
        } else {
            spawn_effect_from_motion_point_toward_camera(3, 0x32);
        }
    }
    if (M2C_FIELD(gActor, u8 *, 0x38) == 1) {
        spawn_effect_from_motion_point_toward_camera(5, 0x32);
        spawn_effect_from_motion_point_toward_camera(3, 0x32);
    }
}
