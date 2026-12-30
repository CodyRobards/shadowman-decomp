void setMem(s32, s32, s32);
s32 evict_oldest_texture_entry(s32);
s32 allocate_texture_heap_block(s32, s32);
s32 compact_texture_slots_once();
extern u16 gTextureHeapNextBlockId;
s32 alloc_zeroed_memory(s32 arg0) {
  u32 i;
  s32 r;
  s32 seed;
  u16 t;
  t = gTextureHeapNextBlockId + 1;
  gTextureHeapNextBlockId = t;
  if ((u32)(t & 0xFFFF) >= 0x7FFFU) gTextureHeapNextBlockId = 0;
  i = 1;
  seed = gTextureHeapNextBlockId | 0x8000;
  do {
    r = allocate_texture_heap_block(arg0, seed);
    if (r != 0) {
      setMem(r, 0, arg0);
      return r;
    }
    if (i < 0x32U) evict_oldest_texture_entry(0);
    else evict_oldest_texture_entry(1);
    i++;
    compact_texture_slots_once();
  } while (i < 0x64U);
  return 0;
}
