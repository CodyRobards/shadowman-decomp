extern int gFrameCount;
void deactivate_light_pool_entry(void *);
int is_light_sphere_visible(void *);
void accumulate_light_shades(void *);

/* Slice of a light pool entry (the entity-pool record emit_entity_pool_lights
 * dispatches by kind): frameStamp at +0x30 is the frame in which the light
 * was submitted; the sibling handlers (e.g. apply_pulsing_pool_light) read
 * the same word the same way. */
typedef struct {
    u8 pad00[0x30];
    s32 frameStamp;
} LightPoolEntryStamp;

/**
 * Handle one kind-4 entity-pool light while emit_entity_pool_lights walks
 * the pool. If the entry's frame stamp (+0x30) is not the current frame
 * the light was not submitted this frame, so it is deactivated; otherwise,
 * when its bounding sphere is visible, its shades are accumulated into
 * the shade table (accumulate_light_shades). Unlike the pulsing variant
 * there is no intensity update or cached-shade reuse here.
 */
void accumulate_visible_pool_light(LightPoolEntryStamp *entry) {
    if (entry->frameStamp != gFrameCount) {
        deactivate_light_pool_entry(entry);
    } else if (is_light_sphere_visible(entry)) {
        accumulate_light_shades(entry);
    }
}
