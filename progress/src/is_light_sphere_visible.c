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

s32 classify_sphere_vs_frustum(f32 *);                           /* extern */

/**
 * Returns nonzero when the pool light's bounding sphere is not outside the
 * view frustum, so the light should be applied to its vertices. The light's
 * centre and radius are copied into classify_sphere_vs_frustum's sphere[4]
 * (xyz + radius); its class 1 (outside/behind) maps to 0 here.
 */
s32 is_light_sphere_visible(LightSphereRecord *light) {
    f32 sphere[4];

    sphere[0] = light->centerX;
    sphere[1] = light->centerY;
    sphere[2] = light->centerZ;
    sphere[3] = light->radius;
    return (classify_sphere_vs_frustum(sphere) & 1) ^ 1;
}
