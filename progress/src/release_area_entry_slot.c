extern unsigned char gAreaEntrySlotIds[];
extern unsigned char gAreaEntrySlotClaimedFlags[];
extern s32 *gActor;

/**
 * Release one area-entry slot: clear its cached entry id (set to -1, empty) and its claimed flag,
 * indexing by slot & 0xFF. Also updates the current actor's flags44 word: sets bit 0x10 and clears
 * bits 0x80 and 0x02. Called through a table (no direct callers found).
 */
void release_area_entry_slot(s32 slot) {
    s32 slotIndex;
    s32 actorFlags;
    unsigned char *slotIdBase;

    slotIdBase = gAreaEntrySlotIds;

    slotIndex = slot & 0xFF;
    *(s16 *)(slotIdBase + slotIndex * 2) = -1;
    gAreaEntrySlotClaimedFlags[slotIndex] = 0;
    actorFlags = gActor[0x44 / 4];
    actorFlags |= 0x10;
    actorFlags &= ~0x80;
    actorFlags &= ~2;
    gActor[0x44 / 4] = actorFlags;
}
