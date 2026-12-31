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
extern void update_pulsing_pool_light_intensity(void);

/**
 * One step of emit_entity_pool_lights for a pulsing pool light: first
 * refresh the pulsing light intensity, then bake this light into its
 * vertices only while its bounding sphere is inside the view frustum.
 */
void apply_pulsing_pool_light_if_visible(LightSphereRecord *light) {
    update_pulsing_pool_light_intensity();
    if (is_light_sphere_visible(light) != 0) {
        apply_light_to_vertices(light);
    }
}
