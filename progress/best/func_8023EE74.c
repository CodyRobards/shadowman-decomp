inline static f32 inline_fn(char *arg0, int arg1)
{
  return *((f32 *) (arg0 + arg1));
}

inline static float inline_fn2(f32 arg0, f32 arg1)
{
  return arg0 * arg1;
}

void func_8023EE74(void *arg0, void *arg1)
{
  f32 temp_ft0f;
  f32 temp_ft1f;
  f32 temp_fv1f;
  f32 temp_ft1;
  f32 temp_fv0f;
  f32 temp_ft3;
  f32 temp_fv0;
  f32 temp_ft3f;
  f32 temp_fv1;
  f32 temp_fa0;
  f32 temp_ft0;
  f32 temp_fa0f;
  f32 temp_fv0f_2;
  f32 temp_fv1f_2;
  f32 temp_ft2;
  f32 temp_ft2f;
  loop_goto_1:
  {
 temp_ft0f = inline_fn((char *) arg0, 0);
  }
  if (0)
  {
      goto loop_goto_1;
  }
  temp_ft1f = inline_fn2(temp_ft0f, temp_ft0f);
  temp_fv1f = inline_fn((char *) arg0, 4);
  temp_ft1 = inline_fn2(temp_fv1f, temp_fv1f);
  temp_fv0f = inline_fn((char *) arg0, 8);
  temp_ft3 = inline_fn2(temp_fv0f, temp_fv0f);
  temp_fv0 = inline_fn((char *) arg0, 0xC);
  temp_ft3f = inline_fn2(temp_fv0, temp_fv0);
  temp_fv1 = inline_fn2(temp_fv1f, temp_fv0f);
  temp_fa0 = inline_fn2(temp_fv0, temp_ft0f);
  temp_ft0 = inline_fn2(temp_fv0, temp_fv1f);
  temp_fa0f = inline_fn2(temp_fv0f, temp_ft0f);
  temp_fv0f_2 = inline_fn2(temp_fv0f, temp_fv0);
  temp_fv1f_2 = inline_fn2(temp_fv1f, temp_ft0f);
  temp_ft2 = temp_ft1f + temp_ft1;
  temp_ft2 -= temp_ft3;
  temp_ft1f -= temp_ft1;
  temp_ft1 = temp_fv1 - temp_fa0;
  temp_fv1 += temp_fa0;
  temp_ft0f = temp_ft0 - temp_fa0f;
  temp_ft0 += temp_fa0f;
  temp_fv0 = temp_fv0f_2 - temp_fv1f_2;
  temp_fv0f = temp_fv1f_2 + temp_fv0f_2;
  temp_ft2 -= temp_ft3f;
  temp_ft2f = temp_ft1f + temp_ft3;
  temp_ft1 += temp_ft1;
  temp_fv1 += temp_fv1;
  temp_ft0f += temp_ft0f;
  temp_ft0 += temp_ft0;
  temp_fv0 += temp_fv0;
  temp_fv0f += temp_fv0f;
  temp_ft1f -= temp_ft3;
  *((f32 *) (((char *) arg1) + 4)) = temp_ft1;
  *((f32 *) (((char *) arg1) + 0xC)) = temp_fv1;
  temp_ft2f -= temp_ft3f;
  *((f32 *) (((char *) arg1) + 0x18)) = temp_ft0f;
  *((f32 *) (((char *) arg1) + 8)) = temp_ft0;
  *((f32 *) (((char *) arg1) + 0x14)) = temp_fv0;
  *((f32 *) (((char *) arg1) + 0x1C)) = temp_fv0f;
  temp_ft1f += temp_ft3f;
  *((f32 *) (((char *) arg1) + 0)) = temp_ft2;
  *((f32 *) (((char *) arg1) + 0x10)) = temp_ft2f;
  *((f32 *) (((char *) arg1) + 0x20)) = temp_ft1f;
}

