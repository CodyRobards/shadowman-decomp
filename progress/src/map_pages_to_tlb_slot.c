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
void map_pages_to_tlb_slot(s32 arg0_in, Obj7554 *arg1, s32 arg2, u8 *arg3)
{
  unsigned short arg0;
  u8 *list = arg3;
  s16 idx;
  Slot7554 *s;
  Ent7554 *e;
  arg0 = arg0_in;
  if (arg0 & 1)
  {
    list = arg3 - 1;
  }
  if ((list[0] != 0xFF) && (gTlbPageManager.ent[list[0]].unkB != 0xFF))
  {
    idx = gTlbPageManager.ent[list[0]].unkB;
    gTlbPageManager.slot[idx].unk3 = arg1->unkA;
  }
  else
    if ((list[1] != 0xFF) && (gTlbPageManager.ent[list[1]].unkB != 0xFF))
  {
    idx = gTlbPageManager.ent[list[1]].unkB;
    gTlbPageManager.slot[idx].unk2 = arg1->unkA;
  }
  else
  {
    idx = alloc_next_tlb_slot();
    if (arg0 & 1)
    {
      gTlbPageManager.slot[idx].unk3 = arg1->unkA;
      if (list[0] != 0xFF)
      {
        Ent7554 *e0 = &gTlbPageManager.ent[list[0]];
        gTlbPageManager.slot[idx].unk2 = e0->unkA;
        e0->unkB = idx;
        unlink_list_node(gTlbPageManager.unk1378, e0);
        link_list_node(gTlbPageManager.unk1378, e0);
      }
    }
    else
    {
      gTlbPageManager.slot[idx].unk2 = arg1->unkA;
      if (list[1] != 0xFF)
      {
        e = &gTlbPageManager.ent[list[1]];
        gTlbPageManager.slot[idx].unk3 = e->unkA;
        e->unkB = idx;
        unlink_list_node(gTlbPageManager.unk1378, e);
        link_list_node(gTlbPageManager.unk1378, e);
      }
    }
    gTlbPageManager.slot[idx].unk0 = arg0 & 0xFFFE;
  }
  arg1->unk8 = arg0;
  arg1->unkB = idx;
  *arg3 = arg1->unkA;
  set_tlb_entry(idx, 0, gTlbPageManager.slot[idx].unk0 << 12, (gTlbPageManager.slot[idx].unk2 != 0xFF) ? ((((u32) D_80080000) & 0x3FFFFFF) + (gTlbPageManager.slot[idx].unk2 << 12)) : (-1), (gTlbPageManager.slot[idx].unk3 != 0xFF) ? ((((u32) D_80080000) & 0x3FFFFFF) + (gTlbPageManager.slot[idx].unk3 << 12)) : (-1), 7);
}


