typedef struct ActorEffectKindEntry { s32 actorIndex; s32 kind; s32 values[4]; } ActorEffectKindEntry;
extern ActorEffectKindEntry gActorIndexLookupTable[];

/* Look up the effect kind for an actor index (the actor byte at +0x40)
 * in gActorIndexLookupTable, whose entries end at actorIndex -1. Returns
 * the entry's kind (callers compare it against 1, 2 and 3 to pick damage
 * and contact effects), or -1 when no entry matches. The sibling
 * lookup_actor_table_value reads the same entry's values[] instead. */
s32 lookup_effect_kind(s32 actorIndex) {
    s32 i;
    for (i = 0; gActorIndexLookupTable[i].actorIndex != -1; i++) {
        if (gActorIndexLookupTable[i].actorIndex == actorIndex) {
            return gActorIndexLookupTable[i].kind;
        }
    }
    return -1;
}
