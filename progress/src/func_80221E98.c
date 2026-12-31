extern void *alloc_and_unpack_archive_entry(void *, s16);
extern char gGameArchive;
u8 *func_80221E98(s16 arg0)
{
  u8 *p;
  u32 i;
  u8 *base;
 base = alloc_and_unpack_archive_entry(&gGameArchive, arg0);
  i = 0;
  p = base;
  loop_goto_1:
  {
    u32 *f = (u32 *) (p + 0xE4);
    u32 v = *f;
    i++;
    if (v != 0)
    {
      *f = v + ((u32) base);
    }
    p += 8;
  }
  if ((unsigned long long) (i < 0xDF))
  {
      goto loop_goto_1;
  }
  return base;
}

