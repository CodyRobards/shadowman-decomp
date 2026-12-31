void *find_overlay_entry_for_page();
s32 unlink_list_node();
s32 release_tlb_slot_page();
extern char gTlbPageManager[];

/**
 * Takes a free TLB slot from the head of the free list at gTlbPageManager+0x1378, unlinks it and
 * releases its page; if the slot still held a page index (+8 != 0xFFFF) it marks that page's byte 0xFF
 * via its overlay entry and resets the index to 0xFFFF, then clears the word at +0xC and returns the
 * slot. Called by handle_tlb_page_fault.
 */
void *acquire_free_tlb_slot(void) {
  char *tlbManager;
  void *slot;
  void *overlayEntry;
  tlbManager = gTlbPageManager;
  slot = (*(void **)((s8 *)tlbManager + 0x1378));
  do
  {
    unlink_list_node(tlbManager + 0x1378, slot);
  }
  while (0);
  release_tlb_slot_page(slot);
  if (((*(const u16 *)((s8 *)slot + 8))) != 0xFFFF)
  {
    overlayEntry = find_overlay_entry_for_page(((*(const u16 *)((s8 *)slot + 8))));
    *(u8 *)((*(const s32 *)((s8 *)overlayEntry + 0x10)) + ((*(const u16 *)((s8 *)slot + 8)) - (*(const u16 *)((s8 *)overlayEntry + 4)))) = 0xFF;
    (*(u16 *)((s8 *)slot + 8)) = 0xFFFFU;
  }
  (*(s32 *)((s8 *)slot + 0xC)) = 0;
  return slot;
}

