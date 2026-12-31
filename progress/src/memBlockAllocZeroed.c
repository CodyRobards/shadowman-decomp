s32 memBlockAllocAligned(s32, s32, s32, s32);
s32 setMem(s32, s32, s32);
/**
 * Allocates `size` bytes from the heap, aligned to 1 << alignmentShift, and zeroes the block before
 * returning it (0 for a zero-size request). The allocation is carved untracked (flags bit 3 set,
 * passed as 8 to memBlockAllocAligned); `unused` is forwarded to memBlockAllocAligned, which ignores
 * it.
 */
s32 memBlockAllocZeroed(s32 size, s32 alignmentShift, s32 unused)
{
  s32 block;
  if (size == 0)
  {
    return 0;
  }
  block = memBlockAllocAligned(size, alignmentShift, unused, 8);
  setMem(block, 0, size);
  return block;
}

