s32 load_asset_if_needed(s32 index, s32 data);
s32 func_80230D28(void *entry, s32 value);
extern s32 gFrameCounter;
extern char gModelCacheEntries[];
inline static s32 inline_fn(char *arg0)
{
  return (s32) (arg0 + 8);
}

void func_80230834(s16 index, s32 value)
{
  char *base = gModelCacheEntries;
  s32 offset = index * 0x28;
  char *entry = offset + base;
  if (!((*((u16 *) entry)) & 1))
  {
    load_asset_if_needed(index, offset + inline_fn(base));
    return;
  }
  *((s32 *) (entry + 4)) = gFrameCounter;
  func_80230D28(entry, value);
}


