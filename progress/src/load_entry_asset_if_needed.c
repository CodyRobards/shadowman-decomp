s32 load_asset_if_needed(s16, void *);
extern char gAcquiredObjectTable[];
/**
 * Loads the asset for one entry of the 12-byte acquire table (gAcquiredObjectTable, indexed by
 * entryIndex; asset id at +0xA, object word at +0, frame-count word at +4, loaded flag byte at +8).
 * When the entry has an asset id, it calls load_asset_if_needed with the entry as the output pointer,
 * stores the returned frame count at +4 and sets the loaded flag. The no-asset-id (id -1) case loads
 * the same way only while the object word is still zero; if it is non-zero, both words are cleared
 * instead. Called by acquire_object/get_particle_frame_count when an entry's object word is zero.
 */
void load_entry_asset_if_needed(s32 entryIndex)
{
  char *acquireTable = gAcquiredObjectTable;
  s32 *entry = (s32 *) (acquireTable + (entryIndex * 12));
  s16 assetId = *((s16 *) (((char *) entry) + 10));
  if (assetId != (-1))
  {
 do { entry[1] = load_asset_if_needed(assetId, entry); *((u8 *) (((char *) entry) + 8)) = 1; return; } while (0);
  }
  if ((*entry) == 0)
  {
    entry[1] = load_asset_if_needed(assetId, entry);
    *((u8 *) (((char *) entry) + 8)) = 1;
  }
  else
  {
    *entry = 0;
    entry[1] = 0;
  }
}

