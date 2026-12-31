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

s32 is_light_sphere_visible(s32);                             /* extern */
M2C_UNK apply_light_to_vertices(s32);                         /* extern */
M2C_UNK animate_two_phase_pool_light();                            /* extern */

/**
 * Advances the two-phase (blinking) pool light's animation for this entity-pool entry, then, if the
 * light's bounding sphere is inside the view frustum, bakes its contribution into its vertices. Called
 * per entry by emit_entity_pool_lights.
 */
void process_two_phase_pool_light(s32 light) {
    animate_two_phase_pool_light();
    if (is_light_sphere_visible(light) != 0) {
        apply_light_to_vertices(light);
    }
}

