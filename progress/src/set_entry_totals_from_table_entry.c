extern u8 gEntryTotals[2];
extern char D_21A15C[];
/**
 * Loads the entry totals for a game-mode/reset table entry: entryIndex selects a 20-byte entry in the
 * ROM table at D_21A15C, and the entry's bytes at +3 and +7 are copied into gEntryTotals[0] and
 * gEntryTotals[1]. Called by reset_effect_state_by_game_mode in game mode 4, with gEffectTableIndex as
 * the index.
 */
void set_entry_totals_from_table_entry(s32 entryIndex)
{
  char *tableEntries = D_21A15C;
  char *entry = tableEntries + (entryIndex * 0x14);
  u8 firstTotal = entry[3];
  entry = (char *)(u32)entry[7];
  gEntryTotals[0] = firstTotal;
 do { gEntryTotals[1] = (u8)(u32)entry; } while (0);
}
