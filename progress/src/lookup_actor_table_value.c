typedef struct ActorIndexLookupEntry { s32 actorIndex; s32 kind; s32 values[4]; } ActorIndexLookupEntry;
extern ActorIndexLookupEntry gActorIndexLookupTable[];

/**
 * Returns values[valueIndex] from the gActorIndexLookupTable entry whose
 * actorIndex (the actor byte at +0x40) matches actorIndex, or -1 when
 * valueIndex >= 4 or no entry matches (the table ends at actorIndex -1).
 * Callers use the per-slot values for animation states (play_actor_state_animation)
 * and sound slots (manage_actor_sound_node); a sibling lookup reads the
 * entry's kind field instead.
 */
s32 lookup_actor_table_value(s32 actorIndex, u32 valueIndex) {
    s32 entryIndex;
    if (valueIndex >= 4) {
        return -1;
    }
    for (entryIndex = 0; gActorIndexLookupTable[entryIndex].actorIndex != -1; entryIndex++) {
        if (gActorIndexLookupTable[entryIndex].actorIndex == actorIndex) {
            return gActorIndexLookupTable[entryIndex].values[valueIndex];
        }
    }
    return -1;
}
