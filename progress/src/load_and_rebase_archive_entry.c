extern void *alloc_and_unpack_archive_entry(void *, s16);
extern char gGameArchive;
/**
 * Unpacks entry `entryId` from the game archive into a new buffer, then rebases the 0xDF pointer
 * fields stored at offset 0xE4 (8 bytes apart): each nonzero stored offset gains the buffer base so it
 * becomes a real pointer. Returns the buffer; callers load entry 0x35 this way and keep it in
 * D_8002D18C.
 */
u8 *load_and_rebase_archive_entry(s16 entryId)
{
  u8 *entryCursor;
  u32 entryIndex;
  u8 *assetBase;
 assetBase = alloc_and_unpack_archive_entry(&gGameArchive, entryId);
  entryIndex = 0;
  entryCursor = assetBase;
  loop_goto_1:
  {
    u32 *pointerField = (u32 *) (entryCursor + 0xE4);
    u32 storedOffset = *pointerField;
    entryIndex++;
    if (storedOffset != 0)
    {
      *pointerField = storedOffset + ((u32) assetBase);
    }
    entryCursor += 8;
  }
  if ((unsigned long long) (entryIndex < 0xDF))
  {
      goto loop_goto_1;
  }
  return assetBase;
}
