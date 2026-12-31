u16 *alloc_zeroed_block();
s32 mem_block_free();
s32 memcpy();
typedef struct 
{
  s32 w[2];
} __repair_words2;
/**
 * Merges an index-source object's tables into a shape (a load_shape result)
 * when the source has a nonzero index count (+4): copies the source's
 * 6-byte-entry table (+0x14) into the shape (+0x18), permutes the shape's
 * 8-byte table (+0x28) in place using the source index table (+0x10) via a
 * saved copy, and rewrites each id in the shape's 6-byte-stride id-pairs
 * (+0x20) to its index in the source table (the count itself if absent).
 * Then frees the saved copy and both source tables, clears the source
 * count/table, transfers the copied table to the source (+0x14), and marks
 * the shape (s16 at +0x3C) = 11. Called by apply_weapon_model/spawn_actor.
 */
void remap_shape_indices(void *indexSource, void *shape)
{
  s32 byteOffset;
  s32 entryIndex;
  s32 pairIndex;
  s32 foundIndex;
  
  u16 *savedTable;
  u16 *adoptedTable;
  char *searchCursor;
  char *searchCursor2;
  char *pairCursor;
  char *pairSecondCursor;
  u16 indexCount;
  u16 indexCount2;
  if ((*((u16 *) (((s8 *) indexSource) + 4))) != 0)
  {
    memcpy(*((u16 **) (((s8 *) shape) + 0x18)), *((u16 **) (((s8 *) indexSource) + 0x14)), (*((u16 *) (((s8 *) shape) + 0x32))) * 6);
    savedTable = alloc_zeroed_block((*((u16 *) (((s8 *) shape) + 0x32))) * 8, 2, 0);
    memcpy(savedTable, *((u16 **) (((s8 *) shape) + 0x28)), (*((u16 *) (((s8 *) shape) + 0x32))) * 8);
    entryIndex = 0;
    if ((*((u16 *) (((s8 *) shape) + 0x32))) != 0)
    {
      byteOffset = 0 * 8;
      do
      {
        ((__repair_words2 *) (*((u16 **) (((s8 *) shape) + 0x28))))[entryIndex] = *((__repair_words2 *) (((s8 *) ((void *) ((((*(u16 **) (((s8 *) indexSource) + 0x10))[entryIndex]) * 8) + ((s32) savedTable)))) + 0x0));
        entryIndex += 1;
        byteOffset = entryIndex * 8;
      }
      while (entryIndex < ((s32) (*((u16 *) (((s8 *) shape) + 0x32)))));
    }
    pairCursor = *((u16 **) (((s8 *) shape) + 0x20));
    pairIndex = 0;
    if ((*((u16 *) (((s8 *) shape) + 0x36))) != 0)
    {
      pairSecondCursor = (void *) (4 + ((s32) pairCursor));
      do
      {
        foundIndex = 0;
        indexCount = *((u16 *) (((s8 *) indexSource) + 4));
        if (indexCount != 0)
        {
          u16 soughtId = *((u16 *) pairCursor);
          searchCursor = *((u16 **) (((s8 *) indexSource) + 0x10));
          loop_8:
          if ((*((u16 *) searchCursor)) != soughtId)
          {
            foundIndex += 1;
            searchCursor += 2;
            if (foundIndex < ((s32) indexCount))
            {
              goto loop_8;
            }
          }

        }
        *((u16 *) pairCursor) = (u16) foundIndex;
        foundIndex = 0;
        indexCount2 = *((u16 *) (((s8 *) indexSource) + 4));
        if (indexCount2 != 0)
        {
          u16 soughtId = *((u16 *) pairSecondCursor);
          searchCursor2 = *((u16 **) (((s8 *) indexSource) + 0x10));
          loop_12:
          if ((*((u16 *) searchCursor2)) != soughtId)
          {
            foundIndex += 1;
            searchCursor2 += 2;
            if (foundIndex < ((s32) indexCount2))
            {
              goto loop_12;
            }
          }

        }
        pairIndex += 1;
        *((u16 *) pairSecondCursor) = (u16) foundIndex;
        pairSecondCursor += 6;
        pairCursor += 6;
      }
      while (pairIndex < ((s32) (*((u16 *) (((s8 *) shape) + 0x36)))));
    }
    mem_block_free(savedTable, pairIndex);
    mem_block_free(*((u16 **) (((s8 *) indexSource) + 0x14)));
    mem_block_free(*((u16 **) (((s8 *) indexSource) + 0x10)));
    adoptedTable = *((u16 **) (((s8 *) shape) + 0x18));
    *((u16 **) (((s8 *) indexSource) + 0x10)) = NULL;
    *((u16 *) (((s8 *) indexSource) + 4)) = 0U;
    *((u16 **) (((s8 *) indexSource) + 0x14)) = adoptedTable;
    *((s16 *) (((s8 *) shape) + 0x3C)) = 0xB;
  }
}
