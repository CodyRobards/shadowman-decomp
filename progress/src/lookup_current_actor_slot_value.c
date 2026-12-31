/* One 16-byte current-actor slot in gActorSlots: the actor id it is
 * registered under and the value stored for that id. */
typedef struct {
    s32 unk00;
    s32 actorId;
    s32 unk08;
    s32 value;
} ActorSlotEntry;

extern s32 gCurrentActorSlotIndices[];
extern ActorSlotEntry gActorSlots[];

/**
 * Looks up soughtId among the two current actor slots listed in
 * gCurrentActorSlotIndices and returns the matching slot's value.
 * Returns 0 if neither slot has that actor id (a matching slot whose
 * value is 0 is indistinguishable from no match).
 */
s32 lookup_current_actor_slot_value(s32 soughtId) {
    s32 value = 0;
    s32 slotIndex = 0;
    ActorSlotEntry *slotsBase = gActorSlots;
    s32 *indexPtr = gCurrentActorSlotIndices;
    ActorSlotEntry *entry;

    do {
        entry = (ActorSlotEntry *)((*indexPtr << 4) + (s32)slotsBase);
        slotIndex++;
        if (entry->actorId == soughtId) {
            value = entry->value;
        }
        indexPtr++;
    } while (slotIndex < 2 && value == 0);
    return value;
}
