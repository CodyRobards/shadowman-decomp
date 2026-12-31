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

s32 is_light_sphere_visible(void *);                          /* extern */
M2C_UNK apply_light_to_vertices(void *);                      /* extern */
M2C_UNK update_pulsing_pool_light_intensity(void *);                      /* extern */
s32 is_light_entry_cache_valid(void *);                          /* extern */
M2C_UNK accumulate_light_shades(void *);                      /* extern */
M2C_UNK deactivate_light_pool_entry();                            /* extern */
extern s32 gFrameCount;

/**
 * Handles one pulsing entity-pool light: if the entry's frame stamp (+0x30) is not the current frame
 * it is deactivated; otherwise its intensity is pulsed, and when its sphere is visible the light is
 * applied to its vertices if the cached shades are still valid, or accumulated into the shade list if
 * they are not.
 */
void apply_pulsing_pool_light(void *entry) {
    if (M2C_FIELD(entry, s32 *, 0x30) != gFrameCount) {
        deactivate_light_pool_entry();
        return;
    }
    update_pulsing_pool_light_intensity(entry);
    if (is_light_sphere_visible(entry) != 0) {
        if (is_light_entry_cache_valid(entry) != 0) {
            apply_light_to_vertices(entry);
            return;
        }
        accumulate_light_shades(entry);
    }
}

