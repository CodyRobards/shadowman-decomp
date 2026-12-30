#define n ((u16) size)
typedef struct 
{
  u16 id;
  u16 len;
  s32 val;
} EFCBC;
extern EFCBC *gTextureHeapSlots;
extern s32 D_8005987C;
extern u16 gTextureHeapSlotCount;
s32 func_8022FCBC(u32 size, u16 id)
{
  s32 i;
  s32 j;
  u8 ok;
  size += 0xFF;
  size >>= 8;
  i = 0;
  j = gTextureHeapSlotCount;
  D_8005987C = 0;
  if (j != 0)
  {
    do
    {
      i++;
    }
    while (i < j);
  }
  if (id & 0x8000)
  {
    for (i = gTextureHeapSlotCount - 1; i >= 0; i--)
    {
      if (gTextureHeapSlots[i].id == 0xFFFF)
      {
        ok = 1;
        for (j = 0; j < n; j++)
        {
          if (gTextureHeapSlots[i + j].id != 0xFFFF)
          {
            ok = 0;
          }
        }

        if (ok)
        {
          for (j = 0; j < n; j++)
          {
            gTextureHeapSlots[i + j].id = id;
            gTextureHeapSlots[i + j].len = size;
          }

          return gTextureHeapSlots[i].val;
        }
      }
    }

  }
  else
  {
    for (i = 0; i < gTextureHeapSlotCount; i++)
    {
      if (gTextureHeapSlots[i].id == 0xFFFF)
      {
        ok = 1;
        for (j = 0; j < n; j++)
        {
          if (gTextureHeapSlots[i + j].id != 0xFFFF)
          {
            ok = 0;
          }
        }

        if (ok)
        {
          for (j = 0; j < n; j++)
          {
            gTextureHeapSlots[i + j].id = id;
            gTextureHeapSlots[i + j].len = size;
          }

          return gTextureHeapSlots[i].val;
        }
      }
    }

  }
  return 0;
}


