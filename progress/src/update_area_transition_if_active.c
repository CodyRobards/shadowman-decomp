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

M2C_UNK update_area_transition();                            /* extern */
extern f32 gTransitionRadiusSq;

/**
 * Runs one step of the area-transition wipe by calling update_area_transition, but only while a
 * transition is in progress: gTransitionRadiusSq is compared against the idle sentinel float stored in
 * ROM at the absolute address 0x218134 (the value the finished wipe resets gTransitionRadiusSq to),
 * and the update is skipped once that sentinel is reached. Called by
 * build_transition_lists_for_instance.
 */
void update_area_transition_if_active(void) {
    if (gTransitionRadiusSq != *(f32 *)0x218134) {
        update_area_transition();
    }
}

