extern void *D_8005E9F0;
extern f32 D_8005EA30;
s32 func_80232908(f32 *point)
{
  f32 delta[3];
  s32 index = 0;
  s16 *links;
  f32 *planes_1;
  f32 *planes_2;
  s16 *entry;
  f32 dot;
  delta[0] = point[0] - D_8005EA30;
  delta[1] = point[1] - (*((f32 *) (((u8 *) (&D_8005EA30)) + 4)));
  delta[2] = point[2] - (*((f32 *) (((u8 *) (&D_8005EA30)) + 8)));
  if (D_8005E9F0 != 0)
  {
    links = *((s16 **) (((u8 *) D_8005E9F0) + 4));
    planes_1 = *((f32 **) ((*((u8 **) (((u8 *) D_8005E9F0) + 0x14))) + 0x1C));
    do
    {
      entry = (s16 *) (((u8 *) links) + (index * 34));
      planes_2 = (f32 *) (((u8 *) planes_1) + (entry[0] * 16));
      dot = (((planes_2[0] * delta[0]) + (planes_2[1] * delta[1])) + (planes_2[2] * delta[2])) + planes_2[3];
      if (dot > 0.0f)
      {
        index = entry[1];
      }
      else
      {
        index = entry[2];
      }
      if (index < 0)
      {
        return ~index;
      }
    }
    while (1);
  }
  return index;
}
