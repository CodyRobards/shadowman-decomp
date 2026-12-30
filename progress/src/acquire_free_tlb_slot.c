void *find_overlay_entry_for_page();
s32 unlink_list_node();
s32 release_tlb_slot_page();
extern char gTlbPageManager[];

void *acquire_free_tlb_slot(void) {
  char *__base_D_8004B420;
  void *temp_s0;
  void *temp_v0_2;
  __base_D_8004B420 = gTlbPageManager;
  temp_s0 = (*(void **)((s8 *)__base_D_8004B420 + 0x1378));
  do
  {
    unlink_list_node(__base_D_8004B420 + 0x1378, temp_s0);
  }
  while (0);
  release_tlb_slot_page(temp_s0);
  if (((*(const u16 *)((s8 *)temp_s0 + 8))) != 0xFFFF)
  {
    temp_v0_2 = find_overlay_entry_for_page(((*(const u16 *)((s8 *)temp_s0 + 8))));
    *(u8 *)((*(const s32 *)((s8 *)temp_v0_2 + 0x10)) + ((*(const u16 *)((s8 *)temp_s0 + 8)) - (*(const u16 *)((s8 *)temp_v0_2 + 4)))) = 0xFF;
    (*(u16 *)((s8 *)temp_s0 + 8)) = 0xFFFFU;
  }
  (*(s32 *)((s8 *)temp_s0 + 0xC)) = 0;
  return temp_s0;
}

