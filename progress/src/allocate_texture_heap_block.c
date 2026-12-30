#define NUM_SLOTS ((u16) size)
#define SLOT_FREE_ID 0xFFFF
#define SLOT_LOCKED_BIT 0x8000

typedef struct
{
  u16 id;
  u16 len;
  s32 val;
} TextureHeapSlot;

extern TextureHeapSlot *gTextureHeapSlots;
extern s32 gTextureHeapFailedAllocSize;
extern u16 gTextureHeapSlotCount;

/**
 * Allocates a run of free texture-heap slots for a block of `size` bytes
 * (rounded up to 256-byte slots) tagged with `id`: every slot in the run
 * gets id and the run length in len, and the first slot's data pointer
 * (val) is returned, or 0 when no run fits. Free slots carry id
 * SLOT_FREE_ID; when id has the locked bit set the heap is searched from
 * the end backwards (locked blocks are never compacted), otherwise from
 * the start. Clears gTextureHeapFailedAllocSize, which the texture loader
 * sets when this returns 0 so its caller can compact the heap and retry.
 */
s32 allocate_texture_heap_block(u32 size, u16 id)
{
  s32 startIndex;
  s32 slotIndex;
  u8 fits;
  size += 0xFF;
  size >>= 8;
  startIndex = 0;
  slotIndex = gTextureHeapSlotCount;
  gTextureHeapFailedAllocSize = 0;
  if (slotIndex != 0)
  {
    do
    {
      startIndex++;
    }
    while (startIndex < slotIndex);
  }
  if (id & SLOT_LOCKED_BIT)
  {
    for (startIndex = gTextureHeapSlotCount - 1; startIndex >= 0; startIndex--)
    {
      if (gTextureHeapSlots[startIndex].id == SLOT_FREE_ID)
      {
        fits = 1;
        for (slotIndex = 0; slotIndex < NUM_SLOTS; slotIndex++)
        {
          if (gTextureHeapSlots[startIndex + slotIndex].id != SLOT_FREE_ID)
          {
            fits = 0;
          }
        }

        if (fits)
        {
          for (slotIndex = 0; slotIndex < NUM_SLOTS; slotIndex++)
          {
            gTextureHeapSlots[startIndex + slotIndex].id = id;
            gTextureHeapSlots[startIndex + slotIndex].len = size;
          }

          return gTextureHeapSlots[startIndex].val;
        }
      }
    }

  }
  else
  {
    for (startIndex = 0; startIndex < gTextureHeapSlotCount; startIndex++)
    {
      if (gTextureHeapSlots[startIndex].id == SLOT_FREE_ID)
      {
        fits = 1;
        for (slotIndex = 0; slotIndex < NUM_SLOTS; slotIndex++)
        {
          if (gTextureHeapSlots[startIndex + slotIndex].id != SLOT_FREE_ID)
          {
            fits = 0;
          }
        }

        if (fits)
        {
          for (slotIndex = 0; slotIndex < NUM_SLOTS; slotIndex++)
          {
            gTextureHeapSlots[startIndex + slotIndex].id = id;
            gTextureHeapSlots[startIndex + slotIndex].len = size;
          }

          return gTextureHeapSlots[startIndex].val;
        }
      }
    }

  }
  return 0;
}
