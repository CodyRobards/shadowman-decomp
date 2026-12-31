extern void set_slot_actor(s32, s32);
typedef struct { s16 id; u8 unk2; u8 flags; u8 pad[0x1C]; } Entry802601F4;
extern Entry802601F4 gMenuEntries[];
extern s8 gRemainingInstanceCounts[];

/**
 * Finds entries in the 30-entry gMenuEntries table whose id matches actorId and whose flags have any of
 * bits 0x38 set. For a match it clears the entry's slot flags 0x10 and 0x20, calling
 * set_slot_actor(-1, 0) and set_slot_actor(-1, 1) to empty those actor slots; then for actor ids 23,
 * 20 and 1 it pre-decrements the remaining-instance counters gRemainingInstanceCounts[1], gRemainingInstanceCounts[0] and
 * gRemainingInstanceCounts[2] respectively, sets flag bit 0x08 when the counter is still positive, and returns; for
 * any other id it clears flag bit 0x08 and continues scanning. Always returns 0.
 */
s32 decrement_actor_instance_count(s32 actorId) {
    s32 entryIndex;

    for (entryIndex = 0; entryIndex < 30; entryIndex++) {
        if (gMenuEntries[entryIndex].id == actorId && (gMenuEntries[entryIndex].flags & 0x38)) {
            if (gMenuEntries[entryIndex].flags & 0x10) {
                gMenuEntries[entryIndex].flags &= ~0x10;
                set_slot_actor(-1, 0);
            }
            if (gMenuEntries[entryIndex].flags & 0x20) {
                gMenuEntries[entryIndex].flags &= ~0x20;
                set_slot_actor(-1, 1);
            }
            switch (actorId) {
            case 23:
                if (--gRemainingInstanceCounts[1] > 0) gMenuEntries[entryIndex].flags |= 8;
                return 0;
            case 20:
                if (--gRemainingInstanceCounts[0] > 0) gMenuEntries[entryIndex].flags |= 8;
                return 0;
            case 1:
                if (--gRemainingInstanceCounts[2] > 0) gMenuEntries[entryIndex].flags |= 8;
                return 0;
            default:
                gMenuEntries[entryIndex].flags &= ~8;
                break;
            }
        }
    }
    return 0;
}
