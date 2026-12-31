extern void *gFrameCount;
void deactivate_light_pool_entry(void *);
void animate_two_phase_pool_light(void *);
int is_light_sphere_visible(void *);
void accumulate_light_shades(void *);
/**
 * Steps one two-phase (blinking) light-pool entry. If the entry's frame stamp at +0x30 is not the
 * current-frame marker (&gFrameCount), the entry goes inactive via deactivate_light_pool_entry;
 * otherwise its two-phase animation advances and, when the light sphere is visible, its shading is
 * accumulated into the level.
 */
void update_two_phase_pool_light(char *entry) {
    if (*(void **)(entry + 0x30) != gFrameCount) {
        deactivate_light_pool_entry(entry);
    } else {
        animate_two_phase_pool_light(entry);
        if (is_light_sphere_visible(entry)) {
            accumulate_light_shades(entry);
        }
    }
}

