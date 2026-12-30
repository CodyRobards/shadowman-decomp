extern s32 gActorSlots[];
extern s16 gMenuEntries[][16];
extern char gCameraMotion[];
extern char gCamera[];
s32 start_motion();
s32 set_slot_actor();

/**
 * If any of the 30 menu entries is of type 7, this puts actor 7 into the requested slot: when the
 * other slot already holds actor 7 (gActorSlots word 5 for slot 0, word 1 for slot 1) it instead
 * starts camera motion 0x28 in slot 10, otherwise it spawns actor 7 into slot via set_slot_actor. Does
 * nothing when no type-7 entry exists.
 */
void place_actor7_in_slot_if_present(s32 slot) {
    s32 entryIndex;
    for (entryIndex = 0; entryIndex < 0x1E; entryIndex++) {
        if (gMenuEntries[entryIndex][0] == 7) {
            if (slot == 0 && gActorSlots[5] == 7) {
                start_motion(gCamera, gCameraMotion, -1, 10, 0x28, 0);
            } else if (slot == 1 && gActorSlots[1] == 7) {
                start_motion(gCamera, gCameraMotion, -1, 10, 0x28, slot);
            } else {
                set_slot_actor(7, slot);
            }
            return;
        }
    }
}

