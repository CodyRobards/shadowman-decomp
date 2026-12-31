typedef s32 M2C_UNK; typedef s16 M2C_UNK16;
M2C_UNK set_mem(M2C_UNK *, M2C_UNK, M2C_UNK);
extern M2C_UNK gBlockDescriptorTable; extern M2C_UNK *gBlockDescriptorPoolHead; extern s32 gCachedFreeDescriptor;

/**
 * Initialises the static 100-entry heap-block descriptor pool at
 * gBlockDescriptorTable: zeroes all 2000 bytes (100 descriptors of
 * 20 bytes), then links each descriptor's poolNext (+0x10) to the next
 * one and clears its state byte (+0x0C) to 0 (free). Finally marks the
 * first descriptor state 2 (uncarved chunk head, as in take_free_block)
 * and caches its poolNext as the first free descriptor. Called by
 * init_main_heap and restore_heap_block_lists.
 */
void init_block_descriptor_pool(void) {
 s32 index; s16 nextIndex, i; s32 poolNextOffset;
  s32 nextFieldOffset;
 gBlockDescriptorPoolHead=&gBlockDescriptorTable; set_mem(&gBlockDescriptorTable,0,0x7D0); i=0;
 do {
  index=i;
  if(index<0x63) {
   poolNextOffset=index*5;
   poolNextOffset <<= 2;
   nextFieldOffset = poolNextOffset + 0x10;
   *(void **)((s8 *)gBlockDescriptorPoolHead + nextFieldOffset)=(void *)((s8 *)gBlockDescriptorPoolHead + (poolNextOffset + 0x14));
  }
  nextIndex=i+1; i=nextIndex;
  *((s8 *)gBlockDescriptorPoolHead+index*20+0xC)=0;
 } while(nextIndex<0x64);
 *((s8 *)gBlockDescriptorPoolHead+0xC)=2; gCachedFreeDescriptor=*(s32 *)((s8 *)gBlockDescriptorPoolHead+0x10);
}
