void load_texture_entry_into_heap(u8 *); void free_texture_table_entry(void *); void compact_texture_slots_once(void);
extern u32 gRamSize; extern void *gTextureTable; extern s32 gTextureHeapFailedAllocSize;
/**
 * With more than 4 MB RAM, sweep all 0x76C texture-table entries (0x20 bytes each). If loadTextures is
 * 0, free each entry flagged bit 1, compact the texture heap, and mark it bit 0 for later reload;
 * otherwise load each bit-0 entry into the heap and clear the failed-allocation size.
 */
void sweep_texture_slots(s32 loadTextures) {
 u8 *entry=gTextureTable; u32 index;
 if(gRamSize>0x400000U) return;
 if(!(loadTextures&0xFF)) {
  for(index=0;index<0x76CU;index++,entry+=0x20) if(*(u16 *)(entry+6)&2) {
   *(u16 *)(entry+6)&=0xFFFE; free_texture_table_entry(entry); compact_texture_slots_once(); *(u16 *)(entry+6)|=1;
  }
  return;
 }
 for(index=0;index<0x76CU;index++,entry+=0x20) if(*(u16 *)(entry+6)&1) load_texture_entry_into_heap(entry);
 gTextureHeapFailedAllocSize=0;
}
