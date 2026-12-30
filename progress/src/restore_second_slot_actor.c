extern s16 gSecondSlotSaveFlag;
extern s32 gActorSlots[];
extern s16 gSlotActorSaveRecord[];
s32 set_slot_actor();
s32 entity_is_available();
s32 request_actor_scene();

/**
 * Restores the actor saved for slot 1 (savedSlotActors[5] in the
 * gSlotActorSaveRecord record): if slot 1 is empty and that saved actor is
 * available, it is put back in slot 1 and its scene is requested. If slot 1
 * is still empty afterwards, allowFallback is set, and neither slot holds
 * actor 7, it falls back to putting actor 7 in slot 1 instead. The whole
 * restore is skipped when restoreMode is 1 and the slot-1 flag halfword
 * gSecondSlotSaveFlag is 0.
 */
void restore_second_slot_actor(s32 allowFallback, s32 restoreMode) {
    s32 *actorSlots;
    s16 *savedSlotActors;
    s32 secondSlotActorId, secondSlotActorIdAfter;
    if (restoreMode != 1 || gSecondSlotSaveFlag != 0) {
        actorSlots = gActorSlots;
        secondSlotActorId = actorSlots[5];
        if (secondSlotActorId == -1) {
            savedSlotActors = gSlotActorSaveRecord;
            if (entity_is_available(savedSlotActors[5]) != 0) {
                set_slot_actor(savedSlotActors[5], 1);
                request_actor_scene(savedSlotActors[5], 1, 0x50);
            }
            secondSlotActorIdAfter = actorSlots[5];
            if (secondSlotActorIdAfter == secondSlotActorId && allowFallback != 0 && actorSlots[1] != 7 && savedSlotActors[4] != 7) {
                set_slot_actor(7, 1);
                request_actor_scene(7, 1, 0x50);
                if (savedSlotActors[4] == 7) {
                    savedSlotActors[4] = secondSlotActorIdAfter;
                }
            }
        }
    }
}
