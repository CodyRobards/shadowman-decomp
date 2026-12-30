typedef struct 
{
  u8 pad[0x60];
  s32 unk60;
} Obj;
s32 __osPfsICsum(Obj *, u8, u16 *, s32);
struct __rows_table_2
{
  struct 
  {
    u16 m0;
  } e[1];
};
/**
 * Frees a Controller Pak inode-page chain (called per bank by osPfsDeleteFile): starts from the inode
 * table entry for startPage, validates its low byte against the chain limit (pfs+0x60 when the page's
 * bank is 0 or the page is the end marker 1 in bank 0, otherwise 1), marks visited entries 3 (free),
 * and accumulates the blocks' checksums via __osPfsICsum. The last page reached is reported through
 * lastPage so the caller can continue in the next bank. Returns 3 for an out-of-range start page, an
 * __osPfsICsum error, or 0.
 */
s32 pfs_free_inode_chain(Obj *pfs, u16 *inodeTable, u8 startPage, u16 *dataSum, u8 bank, u16 *lastPage, s32 markStart)
{
  
  u16 pageId;
  s32 limit;
  s32 result;
  s32 flag;
  u16 currentPage;
  u16 *startEntry;
  startEntry = (u16 *) (((u32) inodeTable) + (startPage * 2));
  pageId = *startEntry;
  if (pageId != 1)
  {
    limit = 1;
    if (!(pageId >> 8))
    {
      limit = pfs->unk60;
    }
  }
  else
  {
    limit = 1;
    if (!bank)
    {
      limit = pfs->unk60;
    }
  }
  if (((pageId & 0xFF) < limit) && (pageId != 1))
  {
    return 3;
  }
  *lastPage = pageId;
  if (markStart == 1)
  {
    ((struct __rows_table_2 *) inodeTable)->e[startPage].m0 = 3;
  }
  flag = bank;
  result = __osPfsICsum(pfs, startPage, dataSum, flag);
  if (result != 0)
  {
    return result;
  }
  if (pageId != 1)
  {
    if (pageId >= pfs->unk60)
    {
      do
      {
        currentPage = pageId;
        pageId = ((struct __rows_table_2 *) inodeTable)->e[(u8) currentPage].m0;
        ((struct __rows_table_2 *) inodeTable)->e[(u8) currentPage].m0 = 3;
        result = __osPfsICsum(pfs, (u8) currentPage, dataSum, flag);
        if (result != 0)
        {
          return result;
        }
      }
      while (((pageId >> 8) == flag) && (pageId >= pfs->unk60));
      if ((pageId >= pfs->unk60) && ((pageId >> 8) == flag))
      {
        ((struct __rows_table_2 *) inodeTable)->e[pageId & 0xFF].m0 = 3;
      }
    }
    *lastPage = pageId;
  }
  return 0;
}

