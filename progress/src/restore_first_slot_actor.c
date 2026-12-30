extern s32 gActorSlots[];
extern s16 gSlotActorSaveRecord[];
s32 set_slot_actor();
s32 entity_is_available();
s32 request_actor_scene();

/* Restores the first actor slot when it is empty (gActorSlots[1] == -1):
 * spawns the saved actor from slotRecord[4] when available, then falls
 * back to actor 7 if the slot is still empty. */
void restore_first_slot_actor(s32 arg0, s32 arg1) {
    s32 *actorSlots;
    s16 *slotRecord;
    s32 firstSlotActor, reloadedSlotActor;
    if (arg1 != 1 || gSlotActorSaveRecord[0] != 0) {
        actorSlots = gActorSlots;
        firstSlotActor = actorSlots[1];
        if (firstSlotActor == -1) {
            slotRecord = gSlotActorSaveRecord;
            if (entity_is_available(slotRecord[4]) != 0) {
                set_slot_actor(slotRecord[4], 0);
                request_actor_scene(slotRecord[4], 0, 0x50);
            }
            reloadedSlotActor = actorSlots[1];
            if (reloadedSlotActor == firstSlotActor && arg0 != 0 && actorSlots[5] != 7 && slotRecord[5] != 7) {
                set_slot_actor(7, 0);
                request_actor_scene(7, 0, 0x50);
                if (slotRecord[5] == 7) {
                    slotRecord[5] = reloadedSlotActor;
                }
            }
        }
    }
}
