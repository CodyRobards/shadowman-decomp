/**
 * Builds an array of cumulative offsets from a list of u16 steps,
 * starting at startOffset. For each step up to lastIndex (inclusive):
 * an even step stores the current offset unchanged and advances by
 * the step; an odd step stores the current offset with its low bit
 * set (offset | 1) and advances by step + 1, i.e. one extra unit of
 * padding after odd-sized entries.
 */
void build_cumulative_offsets(s32 *outOffsets, s32 currentOffset, u16 *steps, s32 lastIndex)
{
  s32 index;
  for (index = 0; index <= lastIndex; index++)
  {
    if ((*steps) & 1)
    {
      s32 nextOffset;
      *outOffsets = currentOffset | 1;
      nextOffset = currentOffset + 1; currentOffset = (nextOffset) + ((*steps));
    }
    else
    {
      *outOffsets = currentOffset;
      currentOffset += *steps;
    }
    steps++;
    outOffsets++;
  }
}
