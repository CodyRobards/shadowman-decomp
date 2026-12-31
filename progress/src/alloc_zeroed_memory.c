void set_mem(s32, s32, s32);
s32 evict_oldest_texture_entry(s32);
s32 allocate_texture_heap_block(s32, s32);
s32 compact_texture_slots_once();
extern u16 gTextureHeapNextBlockId;
/**
 * Allocates zeroed memory from the texture heap. It takes a fresh locked block id from
 * gTextureHeapNextBlockId (incremented each call, wrapping at 0x7FFF) and tries
 * allocate_texture_heap_block up to 99 times; on each failure it evicts the oldest texture entry (mode
 * 0 for the first 50 attempts, mode 1 after) and compacts the heap once before retrying. On success it
 * zeroes the block with set_mem and returns its data pointer, or returns 0 if no attempt fits.
 */
s32 alloc_zeroed_memory(s32 size) {
  u32 attempt;
  s32 blockData;
  s32 lockedBlockId;
  u16 nextBlockId;
  nextBlockId = gTextureHeapNextBlockId + 1;
  gTextureHeapNextBlockId = nextBlockId;
  if ((u32)(nextBlockId & 0xFFFF) >= 0x7FFFU) gTextureHeapNextBlockId = 0;
  attempt = 1;
  lockedBlockId = gTextureHeapNextBlockId | 0x8000;
  do {
    blockData = allocate_texture_heap_block(size, lockedBlockId);
    if (blockData != 0) {
      set_mem(blockData, 0, size);
      return blockData;
    }
    if (attempt < 0x32U) evict_oldest_texture_entry(0);
    else evict_oldest_texture_entry(1);
    attempt++;
    compact_texture_slots_once();
  } while (attempt < 0x64U);
  return 0;
}
