typedef struct { s32 object; s32 asset; s16 loadedFlag; s16 assetId; } AcquiredObjectEntry;
extern AcquiredObjectEntry gAcquiredObjectTable[];
extern s32 gDefaultEffectArchiveEntry;
s32 touch_model_cache_entry(s16);
s32 load_entry_asset_if_needed(s32, AcquiredObjectEntry *);

/**
 * Returns the acquired object word for a slot of the 77-entry acquire table
 * at gAcquiredObjectTable (12-byte entries: acquired object at +0, loaded asset at +4,
 * loaded flag byte at +8, asset id at +0xA). Slot 0x2F is special: it returns
 * the default effect-archive entry instead of a table slot. For a normal slot
 * whose object word is still zero, the slot's asset is loaded first; for an
 * already-acquired slot, its model-cache entry is touched (loaded if invalid,
 * otherwise restamped with the frame counter). Used by the effect spawners,
 * model drawing and particle updates to get a ready-to-use object by slot.
 */
s32 acquire_object(s32 index)
{
  AcquiredObjectEntry *table;
  AcquiredObjectEntry *entry;
  if (index == 0x2F)
  {
    return gDefaultEffectArchiveEntry;
  }
  table = gAcquiredObjectTable;
  entry = &table[index];
  if (entry->object == 0)
  {
    load_entry_asset_if_needed(index, entry);
  }
  else
  {
    touch_model_cache_entry(entry->assetId);
  }
  return gAcquiredObjectTable[index].object;
}
