typedef struct 
{
  u8 pad0[0xA];
  u8 unkA;
  u8 unkB;
  u8 padC[4];
} Ent7554;
typedef struct 
{
  u16 unk0;
  u8 unk2;
  u8 unk3;
} Slot7554;
typedef struct 
{
  u8 pad0[0x928];
  Ent7554 ent[0xA5];
  u8 unk1378[0x208];
  Slot7554 slot[1];
} Bank7554;
typedef struct 
{
  u8 pad0[8];
  s16 unk8;
  u8 unkA;
  u8 unkB;
} Obj7554;
extern Bank7554 gTlbPageManager;
extern u8 D_80080000[];
s32 unlink_list_node();
s32 link_list_node();
s16 alloc_next_tlb_slot();
void set_tlb_entry();
/**
 * TLB fault-path helper: registers a faulting page in a TLB slot. The pageEntries pair holds the
 * even/odd page ids (0xFF = absent); bit 0 of page picks which is primary. If the primary (or partner)
 * page node is already assigned a slot, that slot is reused; otherwise the next cycling slot is
 * allocated, the partner node is linked to it, and set_tlb_entry programs the entry mapping both 4K
 * pages (mask 7), with physical page ids node->unkA / partner->unkA. Finally the node records its
 * page, slot and id.
 */
void map_pages_to_tlb_slot(s32 page, Obj7554 *node, s32 arg2, u8 *pageEntries)
{
  unsigned short pageNum;
  u8 *entries = pageEntries;
  s16 tlbSlot;
  Slot7554 *s;
  Ent7554 *e;
  pageNum = page;
  if (pageNum & 1)
  {
    entries = pageEntries - 1;
  }
  if ((entries[0] != 0xFF) && (gTlbPageManager.ent[entries[0]].unkB != 0xFF))
  {
    tlbSlot = gTlbPageManager.ent[entries[0]].unkB;
    gTlbPageManager.slot[tlbSlot].unk3 = node->unkA;
  }
  else
    if ((entries[1] != 0xFF) && (gTlbPageManager.ent[entries[1]].unkB != 0xFF))
  {
    tlbSlot = gTlbPageManager.ent[entries[1]].unkB;
    gTlbPageManager.slot[tlbSlot].unk2 = node->unkA;
  }
  else
  {
    tlbSlot = alloc_next_tlb_slot();
    if (pageNum & 1)
    {
      gTlbPageManager.slot[tlbSlot].unk3 = node->unkA;
      if (entries[0] != 0xFF)
      {
        Ent7554 *e0 = &gTlbPageManager.ent[entries[0]];
        gTlbPageManager.slot[tlbSlot].unk2 = e0->unkA;
        e0->unkB = tlbSlot;
        unlink_list_node(gTlbPageManager.unk1378, e0);
        link_list_node(gTlbPageManager.unk1378, e0);
      }
    }
    else
    {
      gTlbPageManager.slot[tlbSlot].unk2 = node->unkA;
      if (entries[1] != 0xFF)
      {
        e = &gTlbPageManager.ent[entries[1]];
        gTlbPageManager.slot[tlbSlot].unk3 = e->unkA;
        e->unkB = tlbSlot;
        unlink_list_node(gTlbPageManager.unk1378, e);
        link_list_node(gTlbPageManager.unk1378, e);
      }
    }
    gTlbPageManager.slot[tlbSlot].unk0 = pageNum & 0xFFFE;
  }
  node->unk8 = pageNum;
  node->unkB = tlbSlot;
  *pageEntries = node->unkA;
  set_tlb_entry(tlbSlot, 0, gTlbPageManager.slot[tlbSlot].unk0 << 12, (gTlbPageManager.slot[tlbSlot].unk2 != 0xFF) ? ((((u32) D_80080000) & 0x3FFFFFF) + (gTlbPageManager.slot[tlbSlot].unk2 << 12)) : (-1), (gTlbPageManager.slot[tlbSlot].unk3 != 0xFF) ? ((((u32) D_80080000) & 0x3FFFFFF) + (gTlbPageManager.slot[tlbSlot].unk3 << 12)) : (-1), 7);
}


