/* One light entry in the entity pool: a type word (light kind + 2) at +0
 * followed by the kind-specific light state the per-kind handlers read. */
typedef struct { u16 kind; u8 pad02[0x5A]; } LightPoolEntry;
extern u8 *gEntityPool;
extern s32 gEntityPoolCount;
extern s32 gSavedShadeCount;
extern void apply_pulsing_pool_light_if_visible(void *);
extern void process_two_phase_pool_light(void *);
extern void apply_light_sphere_if_visible(void *);
extern void animate_timed_pool_light(void *);
extern void accumulate_visible_pool_light(void *);
extern void apply_pulsing_pool_light(void *);
extern void update_two_phase_pool_light(void *);
extern void apply_flickering_pool_light(void *);
extern void animate_sequenced_pool_light(void *);
extern void setup_actor_spot_light(void);

/**
 * Emits the lights held in the entity pool: clears the saved shade count,
 * walks every pool entry and dispatches each by its kind word (kind - 2,
 * kinds 0..8) to that light kind's animator/applier, then applies the
 * spotlights. Called while collecting an active model, before its faces
 * are traversed for lighting.
 */
void emit_entity_pool_lights(void) {
    LightPoolEntry *entry = (LightPoolEntry *)gEntityPool;
    s32 count;
    u32 index = 0;
    gSavedShadeCount = 0;
    if (gEntityPoolCount != 0) {
        do {
            s32 lightType = (s16)(entry->kind - 2);
            if ((u32)lightType < 9) {
                switch (lightType) {
                case 0: apply_pulsing_pool_light_if_visible(entry); break;
                case 1: process_two_phase_pool_light(entry); break;
                case 2: apply_light_sphere_if_visible(entry); break;
                case 3: animate_timed_pool_light(entry); break;
                case 4: accumulate_visible_pool_light(entry); break;
                case 5: apply_pulsing_pool_light(entry); break;
                case 6: update_two_phase_pool_light(entry); break;
                case 7: apply_flickering_pool_light(entry); break;
                case 8: animate_sequenced_pool_light(entry); break;
                }
            }
            entry++;
            index++;
            count = gEntityPoolCount;
        } while (index < (u32)count);
    }
    setup_actor_spot_light();
}
