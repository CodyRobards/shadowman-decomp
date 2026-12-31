s32 mem_block_alloc_aligned(s32, s32, s32, s32);
s32 set_mem(s32, s32, s32);
/**
 * Allocates `size` bytes from the heap, aligned to 1 << alignmentShift, and zeroes the block before
 * returning it (0 for a zero-size request). The allocation is carved untracked (flags bit 3 set,
 * passed as 8 to mem_block_alloc_aligned); `unused` is forwarded to mem_block_alloc_aligned, which ignores
 * it.
 */
s32 mem_block_alloc_zeroed(s32 size, s32 alignmentShift, s32 unused)
{
  s32 block;
  if (size == 0)
  {
    return 0;
  }
  block = mem_block_alloc_aligned(size, alignmentShift, unused, 8);
  set_mem(block, 0, size);
  return block;
}

