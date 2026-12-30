s32 func_80106EB4(); s32 link_list_node(s32 *,s32); s32 func_80107424(s32 *,s32); s32 map_pages_to_tlb_slot(s16,s32,u8,u8 *); s32 sendMessage(s32 *,void *,s32); s32 func_801171A0(void *); s32 invalidate_dcache(s32,s32); s32 func_80118410(s32,s32); extern s32 D_8004C648,D_8004C798;
void func_80106E34(void *arg0) {
 if (*(*(u8 **)((char*)arg0+0x18)) == 0xFF) {
  link_list_node(&D_8004C798,*(s32*)((char*)arg0+0x10));
  map_pages_to_tlb_slot(*(s16*)((char*)arg0+0xE),*(s32*)((char*)arg0+0x10),*(u8*)((char*)*(void**)((char*)arg0+0x14)+0x17),*(u8**)((char*)arg0+0x18));
  invalidate_dcache((u16)*(s16*)((char*)arg0+0xE)<<12,0x1000); func_80118410((u16)*(s16*)((char*)arg0+0xE)<<12,0x1000);
  goto L_shared;
 }
 func_80107424(&D_8004C798,*(s32*)((char*)arg0+0x10));
L_shared:
 *(s16*)((char*)*(void**)((char*)arg0+0x14)+0x12)=2;
 func_801171A0(*(void**)((char*)arg0+0x14)); sendMessage(&D_8004C648,arg0,1);
}
