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

M2C_UNK apply_variant_to_body_records(s32, s32);                    /* extern */
extern s32 gOverlayEffectAngle;

/**
 * Applies an angle-derived body variant for the actor entry passed in: takes the body pointer at
 * entry+8 and writes variant (gOverlayEffectAngle >> 1) & 7 into every record of that body's model via
 * apply_variant_to_body_records. Table-dispatched (no direct callers), sitting between
 * set_actor_state_to_1_if_flag_a4_set and update_actor.
 */
void apply_overlay_angle_variant_to_body(void *entry) {
    apply_variant_to_body_records(M2C_FIELD(entry, s32 *, 8), ((s32) gOverlayEffectAngle >> 1) & 7);
}

