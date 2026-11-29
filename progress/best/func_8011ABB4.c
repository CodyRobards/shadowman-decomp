extern u16 D_80028708[];
extern s16 D_80028726;
extern f32 D_80028728[];
inline static s16 inline_fn()
{
  return D_80028726;
}

inline static int inline_fn2(char arg0)
{
  return arg0 + 0xA0;
}

s32 func_8011ABB4(s32 arg0, s32 arg1)
{
  s16 i;
  s16 j;
  s16 jstart;
  f32 scale;
  s16 *src;
  u16 *tbl;
  f32 *div;
  src = (s16 *) (int) (arg1 + 0xA0);
  tbl = D_80028708;
  div = D_80028728;
  jstart = 0;
  do
  {
    scale = *((f32 *) 0x102874);
  }
  while (0);
  i = 0;
  do
  {
    j = jstart;
    while (j < tbl[i])
    {
      *((f32 *) (arg0 + (j * 4))) = (((f32) src[j]) / div[((s16 *) arg1)[i]]) * scale;
      j++;
    }

    jstart = tbl[i];
    i++;
  }
  while (i < 0x10);
  i = inline_fn();
  if (D_80028726 < 0x100)
  {
    do
    {
      *((s32 *) (arg0 + (i * 4))) = 0;
      i++;
    }
    while (i < 0x100);
  }
  return 1;
}

