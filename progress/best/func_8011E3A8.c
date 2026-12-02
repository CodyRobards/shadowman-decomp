s32 func_8011E150();
inline static int inline_fn(s32 arg0)
{
  return -arg0;
}

s32 func_8011E3A8(f32 arg0)
{
  f32 __repair_pin_0 = 0.0f;
  s32 temp_ret;
  s32 temp;
  do
  {
    do
    {
      if (!(arg0 < (__repair_pin_0 = 0.0f)))
      {
        return func_8011E150();
      }
    }
    while (0);
  }
  while (0);
  do
  {
    temp_ret = func_8011E150(inline_fn(arg0));
    temp = inline_fn((s32) ((u32) ((u64) temp_ret)));
  }
  while (0);
  return inline_fn(temp_ret) - (temp != 0);
}

