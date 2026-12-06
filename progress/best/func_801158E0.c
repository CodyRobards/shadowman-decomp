s32 func_801176C0(s32);
u8 *memcpy(u8 *, u8 *, s32);
typedef struct 
{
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
extern S_801158E0 D_8004F0A0;
S_801158E0 *func_801158E0(S_801158E0 *arg0)
{
  S_801158E0 *base;
  S_801158E0 *ret;
 do { base = &D_8004F0A0; ret = base; memcpy((u8 *) base, (u8 *) arg0, 0x40); if (base->unk10 != 0) { base->unk10 = func_801176C0(base->unk10); } if (base->unk18 != 0) { base->unk18 = func_801176C0(base->unk18); } if (base->unk20 != 0) { base->unk20 = func_801176C0(base->unk20); } if (base->unk28 != 0) { base->unk28 = func_801176C0(base->unk28); } } while (0);
  if (base->unk2C != 0)
  {
    base->unk2C = func_801176C0(base->unk2C);
  }
  if (base->unk30 != 0)
  {
    base->unk30 = func_801176C0(base->unk30);
  }
  if (base->unk38 != 0)
  {
    base->unk38 = func_801176C0(base->unk38);
  }
  return ret;
}
