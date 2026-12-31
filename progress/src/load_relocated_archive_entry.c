s32 unpack_archive_entry_sync();
s32 alloc_and_unpack_archive_entry();
extern char gEntryUnpackReplyQueue[];
/**
 * Loads one entry from a ROM asset archive and relocates it in place.
 * If destBuffer is NULL a correctly sized zeroed buffer is allocated and
 * unpacked into (alloc_and_unpack_archive_entry); otherwise the entry is
 * unpacked into destBuffer. The first word holds the entry size in bytes,
 * so size/4 words follow; each word has the entry's base address added to
 * turn file offsets into absolute pointers. Returns the loaded entry.
 * archive is the archive descriptor, entryId the entry within it.
 */
u32 *load_relocated_archive_entry(s32 archive, s16 entryId, u32 *destBuffer) {
  u32 *entryData;
  s32 wordIndex;
  s32 wordCount;
  if (destBuffer == NULL) {
    entryData = (u32 *)(uintptr_t)alloc_and_unpack_archive_entry(archive, entryId);
  } else {
    entryData = destBuffer;
    unpack_archive_entry_sync(entryId, entryData, archive, gEntryUnpackReplyQueue);
  }
  wordCount = entryData[0] >> 2;
  for (wordIndex = 0; wordIndex < wordCount; wordIndex++) {
    entryData[wordIndex] += (u32)(uintptr_t)entryData;
  }
  return entryData;
}
