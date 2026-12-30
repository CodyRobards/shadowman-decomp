s32 find_object_by_id(s32, s32);
extern s8 D_80059640;
extern s32 gHighestModelEntryIndex;
extern s32 gObjectList;
f32 func_80228808(f32 arg0)
{
  unsigned char i = (s32) arg0;
  s32 dir = -1;
  if (((s8) i) > D_80059640)
  {
    dir = 1;
  }
  while (find_object_by_id(gObjectList, (s8) i) == 0)
  {
    i += dir;
    if (gHighestModelEntryIndex < ((s8) i))
    {
      i = 0;
      continue;
    }
    if (((s8) i) < 0)
    {
      i = *((u8 *) (((s8 *) (&gHighestModelEntryIndex)) + 3));
    }
  }

  return (f32) ((s8) i);
}


