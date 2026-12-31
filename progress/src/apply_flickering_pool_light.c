extern s32 gFrameCount;
void deactivate_light_pool_entry(void *);
void update_light_sphere_flicker(void *);
int is_light_sphere_visible(void *);
void accumulate_light_shades(void *);
void apply_flickering_pool_light(char *lightEntry) {
    if (*(s32 *)(lightEntry + 0x30) != gFrameCount) {
        deactivate_light_pool_entry(lightEntry);
    } else {
        update_light_sphere_flicker(lightEntry);
        if (is_light_sphere_visible(lightEntry)) {
            accumulate_light_shades(lightEntry);
        }
    }
}
