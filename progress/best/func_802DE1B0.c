s32 func_80114D60();
s32 func_802DECCC();
s32 func_802DE1B0(S_D_80058F4C *arg0, s32 arg1, s32 arg2, u8 *arg3, u8 *arg4, s32 *arg5)
{
  u8 sp[32];
  s32 i;
  s32 j;
  s32 result;
  u16 half;
  s32 word;
  u8 *bytes;
  u8 *small;
  u8 *temp;
  if (func_802DECCC() == 2)
  {
    return 2;
  }
  for (i = 0; i < arg0->unk_50; i++)
  {
    result = func_80114D60(arg0->unk_04, arg0->unk_08, (u16) (arg0->unk_5C + i), sp);
 if (result) { return result;
    }
    temp = sp + 16;
    half = *((u16 *) (sp + 4)); word = *((s32 *) sp);
    if ((half != ((u16) arg1)) || (word != arg2))
    {
      continue;
    }
    bytes = temp;
    if (arg3)
    {
      for (j = 0; 0 < 16; j++)
      {
        if (bytes[j] != arg3[j])
        {
          break;
        }
      }

      if (j < 16)
      {
        continue;
      }
    }
    small = sp + 12;
    if (arg4)
    {
      for (j = 0; j < 4; j++)
      {
        if (small[j] != arg4[j])
        {
          break;
        }
      }

      if (j < 4)
      {
        continue;
      }
    }
    *arg5 = i;
    return 0;
  }

  *arg5 = -1;
  return 5;
}
