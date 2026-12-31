extern char gAcquiredObjectTable[];
s32 touch_model_cache_entry(s32, void *);
s32 load_entry_asset_if_needed(s32, void *);
inline static char *inline_fn(char *arg0, int arg1) { return arg0 + arg1; }
inline static s32 *inline_fn2(char *arg0) { return (s32 *) arg0; }

/**
 * Returns the frame count (entry word at +4) for a particle/effect type
 * from the 12-byte entry table at gAcquiredObjectTable. Type 0x2F short-circuits
 * to 1; otherwise the entry is resolved or touched through its s16
 * asset id at +10 (depending on whether the word at +0 is zero), a zero
 * frame count is bumped to 1, and the count is returned.
 */
s32 get_particle_frame_count(s32 particleType) {
  char *entries;
  u8 *entryBytes;
  s32 *entryWords;
  if (particleType == 0x2F) return 1;
  entries = gAcquiredObjectTable;
  entryBytes = (u8 *)(entries + 12 * particleType);
  if (*(s32 *)entryBytes == 0) load_entry_asset_if_needed(particleType,entryBytes);
  else touch_model_cache_entry(*(s16 *)inline_fn((char *)entryBytes,0xA),entryBytes);
  entryWords = inline_fn2(inline_fn(gAcquiredObjectTable,particleType*12));
  __repair_rows: { if (entryWords[1] == 0) entryWords[1] = 1; }
if (0) goto __repair_rows;
  return entryWords[1];
}
