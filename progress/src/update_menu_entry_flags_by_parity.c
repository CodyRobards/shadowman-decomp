extern u8 gMenuEntries[];
extern u8 gLevels[];
extern s32 gLevelId;
void clear_slot_actors(s32 arg0);

/**
 * Applies the parity of (int)value to two menu-entry flag bytes (dispatched
 * through a table; no direct callers found). Odd: sets bit 1 (value 2) at
 * gMenuEntries+0x1A3 and +0x263. Even: clears that bit in both bytes and,
 * when the current level entry (gLevels + gLevelId*0x34) has the s16 at +8
 * equal to 1, calls clear_slot_actors(0) to unload the slot actors. Returns
 * value unchanged. The uninitialized `limit` threshold and the split
 * conversion below are the matched build's float-to-int sequence, kept
 * verbatim.
 */
f32 update_menu_entry_flags_by_parity(f32 value)
{
  u8 *levelsBase;
  f32 limit;
  s32 convertedValue;
  s32 levelIndex;
  u8 *levelEntry;
  if (!(limit <= value))
  {
    convertedValue = (s32) value;
  }
  else
  {
    convertedValue = (s32) (value - limit);
    convertedValue |= 0x80000000;
  }
  if (convertedValue & 1)
  {
    gMenuEntries[0x1A3] |= 2;
    gMenuEntries[0x263] = gMenuEntries[0x263] | 2;
  }
  else
  {
    levelsBase = gLevels;
    levelIndex = gLevelId;
    levelEntry = levelsBase + (levelIndex * 0x34);
    if ((*((s16 *) (levelEntry + 8))) == 1)
    {
      clear_slot_actors(0);
    }
    gMenuEntries[0x1A3] &= 0xFD;
    gMenuEntries[0x263] &= 0xFD;
  }
  return value;
}
