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

extern s32 is_light_sphere_visible(LightSphereRecord *);
extern void apply_light_to_vertices(LightSphereRecord *);
extern void update_light_sphere_flicker(void *);

/**
 * One step of emit_entity_pool_lights for a light-sphere pool light:
 * advance its flicker, then bake this light into its vertices only while
 * its bounding sphere is inside the view frustum.
 */
void apply_light_sphere_if_visible(LightSphereRecord *light) {
    update_light_sphere_flicker(light);
    if (is_light_sphere_visible(light) != 0) {
        apply_light_to_vertices(light);
    }
}
