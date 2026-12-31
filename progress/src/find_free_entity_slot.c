extern u32 gEntityPoolCount;
extern EntityPoolSlot *gEntityPool;

/**
 * find_free_entity_slot — scan the entity pool (gEntityPoolCount slots of
 * 0x5C bytes) for the first slot whose state is -1 (free) and return its
 * index, or -1 if the pool is full. Callers (actor spawn/light refresh,
 * puzzle and emitter updates) then claim that slot for a new entity.
 */
s32 find_free_entity_slot(void) {
    u32 i = 0;
    u32 n;
    EntityPoolSlot *slot;
    s32 freeState;
    if (gEntityPoolCount != 0) {
        freeState = -1;
        n = gEntityPoolCount;
        slot = gEntityPool;
        do {
            if (slot->state == freeState) {
                return i;
            }
            i++;
            slot++;
        } while (i < n);
    }
    return -1;
}
