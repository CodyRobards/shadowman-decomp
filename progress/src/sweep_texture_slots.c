void load_texture_entry_into_heap(u8 *); void free_texture_table_entry(void *); void compact_texture_slots_once(void);
extern u32 gRamSize; extern void *gTextureTable; extern s32 gTextureHeapFailedAllocSize;
void sweep_texture_slots(s32 arg0) {
 u8 *p=gTextureTable; u32 i;
 if(gRamSize>0x400000U) return;
 if(!(arg0&0xFF)) {
  for(i=0;i<0x76CU;i++,p+=0x20) if(*(u16 *)(p+6)&2) {
   *(u16 *)(p+6)&=0xFFFE; free_texture_table_entry(p); compact_texture_slots_once(); *(u16 *)(p+6)|=1;
  }
  return;
 }
 for(i=0;i<0x76CU;i++,p+=0x20) if(*(u16 *)(p+6)&1) load_texture_entry_into_heap(p);
 gTextureHeapFailedAllocSize=0;
}
