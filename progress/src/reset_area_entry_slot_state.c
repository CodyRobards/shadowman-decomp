s32 set_mem();
extern char gAreaEntrySlotIds[];
extern char gAreaEntrySlotClaimedFlags[];
extern char D_8004ECB4[];
extern char D_8004ED08[];
extern char D_8004ED0C[];
/**
 * Resets area-entry slot state when a level loads: sets the six s16 slot ids at gAreaEntrySlotIds to -1
 * (empty, walking backwards from the last slot) and clears the matching gAreaEntrySlotClaimedFlags
 * bytes, then zeroes the first 4 bytes of the D_8004ECB4, D_8004ED0C and D_8004ED08 tables via set_mem.
 * Called by load_level between reset_level_globals and initialize_all_object_lists.
 */
void reset_area_entry_slot_state(void)
{
  char *slotIdBase;
  char *slotIdPtr;
  s32 slotIndex;
  char *claimedFlags;
  s16 emptySlotId;
 do { slotIndex = 6; emptySlotId = -1; claimedFlags = gAreaEntrySlotClaimedFlags; slotIdBase = gAreaEntrySlotIds; } while (0);
  slotIdPtr = slotIdBase + 0xC;
  do
  {
    slotIdPtr -= 2;
    slotIndex -= 1;
    *((s16 *) slotIdPtr) = emptySlotId;
    *((char *)((u32)slotIndex + (u32)claimedFlags)) = 0;
  }
  while (slotIndex != 0);
  set_mem(D_8004ECB4, 0, 4);
  set_mem(D_8004ED0C, 0, 4);
  set_mem(D_8004ED08, 0, 4);
}

