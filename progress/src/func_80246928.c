extern u8 gMenuEntries[];
extern u8 D_00209890[];
extern s32 gLevelId;
void clear_slot_actors(s32 arg0);

f32 func_80246928(f32 arg0)
{
  u8 *__base_D_00209890;
  f32 k;
  s32 v;
  s32 idx;
  u8 *temp;
  if (!(k <= arg0))
  {
    v = (s32) arg0;
  }
  else
  {
    v = (s32) (arg0 - k);
    v |= 0x80000000;
  }
  if (v & 1)
  {
    gMenuEntries[0x1A3] |= 2;
    gMenuEntries[0x263] = gMenuEntries[0x263] | 2;
  }
  else
  {
    __base_D_00209890 = D_00209890;
    idx = gLevelId;
    temp = __base_D_00209890 + (idx * 0x34);
    if ((*((s16 *) (temp + 8))) == 1)
    {
      clear_slot_actors(0);
    }
    gMenuEntries[0x1A3] &= 0xFD;
    gMenuEntries[0x263] &= 0xFD;
  }
  return arg0;
}

