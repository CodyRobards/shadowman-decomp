s32 evict_model_cache_entry(s16);
extern s32 gAcquiredObjectTable;
extern volatile short gPendingModelIndexTable[];
/**
 * Table-dispatched record handler with no direct callers. It evicts the pending model-cache entry
 * stored at gAcquiredObjectTable+0x1A2, replaces it with gPendingModelIndexTable indexed by the
 * record's +4 word, and returns the next 0xC-byte record.
 */
void *advance_pending_model_record(void *record)
{
  s32 *acquiredObjectTable;
  acquiredObjectTable = &gAcquiredObjectTable;
  evict_model_cache_entry(*((s16 *) (((char *) acquiredObjectTable) + 0x1A2)));
  *((s16 *) (((char *) acquiredObjectTable) + 0x1A2)) = (s16) gPendingModelIndexTable[*((s32 *) (((char *) record) + 4))];
  return record + 0xC;
}
