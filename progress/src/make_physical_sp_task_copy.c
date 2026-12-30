s32 get_dram_physical_address(s32);
u8 *memcpy(u8 *, u8 *, s32);
typedef struct {
  s32 unk00[4];
  s32 unk10;
  s32 unk14;
  s32 unk18;
  s32 unk1C;
  s32 unk20;
  s32 unk24;
  s32 unk28;
  s32 unk2C;
  s32 unk30;
  s32 unk34;
  s32 unk38;
  s32 unk3C;
} S_801158E0;
extern S_801158E0 gSpTaskCopyBuffer;
S_801158E0 *make_physical_sp_task_copy(S_801158E0 *arg0)
{
  S_801158E0 *p = &gSpTaskCopyBuffer;
  S_801158E0 *ret = p;
  memcpy((u8 *) ret, (u8 *) arg0, 0x40);
  if (p->unk10 != 0) p->unk10 = get_dram_physical_address(p->unk10);
  if (p->unk18 != 0) p->unk18 = get_dram_physical_address(p->unk18);
  if (p->unk20 != 0) p->unk20 = get_dram_physical_address(p->unk20);
  if (p->unk28 != 0) p->unk28 = get_dram_physical_address(p->unk28);
  if (p->unk2C != 0) p->unk2C = get_dram_physical_address(p->unk2C);
  if (p->unk30 != 0) p->unk30 = get_dram_physical_address(p->unk30);
  if (p->unk38 != 0) p->unk38 = get_dram_physical_address(p->unk38);
  return ret;
}

