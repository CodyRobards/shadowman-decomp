extern s32 gUpdateFlags;
extern s32 gEntryTotals;
extern s32 gAcquiredObjectTable;
/**
 * Behaviour callback for the actor at entry+8: when updates are enabled, the actor's behaviour id
 * (+0x7A) is 1 and its +0x14 field differs from the ROM sentinel, it clears the behaviour id,
 * registers a spawn point at the actor position (+0x24), sets the bit in gEntryTotals word 11 indexed
 * by the actor +0x0C value, plays sound 8, spawns a centre-screen particle, evicts the model-cache
 * entry stored in modelIndexTable[0xD1] (setting that slot to 0x37), and resets the actor +0x14 field.
 */
void trigger_actor_spawn_registration(void *entry) {
    f32 triggerValue;
    f32 threshold;
    s32 flagIndex;
    void *actor;
    void *position;
    s32 *entryTotals;
    s16 *modelIndexTable;

    if (gUpdateFlags & 1) {
        actor = ((void **)((s8 *)entry + 8))[0];
        if ((*(s16 *)((s8 *)actor + 0x7A) == 1) && (*(f32 *)((s8 *)actor + 0x14) != *(f32 *)0x203104)) {
            triggerValue = *(f32 *)((s8 *)actor + 0xC);
            threshold = *(f32 *)0x203108;
            if (threshold <= triggerValue) goto neg_path;
            flagIndex = (s32)triggerValue;
            goto joined;
neg_path:
            flagIndex = (s32)(triggerValue - threshold);
            flagIndex = flagIndex | 0x80000000U;
joined:
            position = (s8 *)actor + 0x24;
            *(s16 *)((s8 *)actor + 0x7A) = 0;
            register_spawn_at(position, 0);
            entryTotals = (s32 *)&gEntryTotals;
            entryTotals[11] = entryTotals[11] | (1 << flagIndex);
            play_sound(8, 0, 0);
            spawn_center_screen_particle();
            modelIndexTable = (s16 *)&gAcquiredObjectTable;
            evict_model_cache_entry(modelIndexTable[0xD1]);
            modelIndexTable[0xD1] = 0x37;
            *(f32 *)((s8 *)actor + 0x14) = *(f32 *)0x20310C;
        }
    }
}

