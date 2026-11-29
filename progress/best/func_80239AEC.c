f32 func_801132A0(f32);
f32 func_80113BE0(f32);
inline static f32 *inline_fn(char *arg0)
{
  return (f32 *) arg0;
}

inline static float inline_fn2(f32 arg0, f32 arg1)
{
  return arg0 * arg1;
}

void func_80239AEC(void *arg0, void *arg1)
{
  f32 temp_fs0;
  f32 temp_fs0_2;
  f32 temp_fs0_3;
  f32 temp_fs0f;
  f32 temp_fs1;
  f32 temp_fs1f;
  f32 temp_fs2;
  f32 temp_ft0;
  f32 temp_ft0f;
  f32 temp_ft2;
  f32 temp_fv0;
  f32 temp_fv0_2;
  f32 temp_fv0f;
  f32 temp_fv1;
  f32 __repair_temp_fv1_1;
  f32 temp_fv1f;
  temp_fv1 = *((f32 *) (((char *) arg0) + 0));
  temp_fs0 = *((f32 *) 0x2024A0);
  temp_fs1f = func_80113BE0(inline_fn2(temp_fv1, temp_fs0));
  temp_fs2 = func_801132A0(inline_fn2(*((f32 *) (((char *) arg0) + 0)), temp_fs0));
  temp_fs1 = func_80113BE0(inline_fn2(*((f32 *) (((char *) arg0) + 4)), temp_fs0));
  temp_fs0f = func_801132A0(inline_fn2(*inline_fn(((char *) arg0) + 4), temp_fs0));
 do { temp_fs0_2 = func_80113BE0(inline_fn2(*((f32 *) (((char *) arg0) + 8)), temp_fs0)); temp_fv0 = func_801132A0(inline_fn2(*((f32 *) (((char *) arg0) + 8)), temp_fs0)); temp_fv1f = -temp_fs2; } while (0);
  do
  {
    do
    {
      temp_ft2 = inline_fn2(temp_fs2, temp_fv0); temp_ft0 = inline_fn2(temp_fs0f, temp_fv0); temp_ft0f = inline_fn2(temp_ft0, temp_fs1f); temp_fv1 = inline_fn2(temp_fs0_2, temp_fs0f); temp_fv0_2 = inline_fn2(temp_fv0, temp_fs1);
      ;
      ;
      temp_fv0f = inline_fn2(temp_fv1, temp_fs1f) + temp_fv0_2;
      *((f32 *) (((char *) arg1) + 0x1C)) = temp_fs1f;
      *((f32 *) (((char *) arg1) + 4)) = (f32) inline_fn2(temp_fv1f, temp_fs0_2);
      *((f32 *) (((char *) arg1) + 0x10)) = temp_ft2;
      *((f32 *) (((char *) arg1) + 0x18)) = (f32) inline_fn2(temp_fv1f, temp_fs1);
      *((f32 *) (((char *) arg1) + 0x20)) = (f32) inline_fn2(temp_fs2, temp_fs0f);
      *((f32 *) (((char *) arg1) + 8)) = temp_fv0f;
      *((f32 *) (((char *) arg1) + 0xC)) = (f32) (inline_fn2(temp_fv0_2, temp_fs1f) + temp_fv1);
      *((f32 *) (((char *) arg1) + 0x14)) = (f32) (inline_fn2(temp_fs0_2, temp_fs1) - temp_ft0f);
      *((f32 *) (((char *) arg1) + 0)) = (f32) (temp_ft0 - inline_fn2(inline_fn2(temp_fs0_2, temp_fs1), temp_fs1f));
    }
    while (0);
  }
  while (0);
}
