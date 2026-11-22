f32 func_80236880(f32 *, void *);
f32 func_802712B0(void);
extern u8 D_212078[];
extern void *D_8006A4FC;
extern void *D_8007AFF8;
inline static void *inline_fn(void *arg0, int arg1)
{
  return arg0 + arg1;
}

void func_8027A520(void)
{
  s32 *__base_D_212078;
  f32 sp10[3];
  f32 temp_fa1;
  f32 temp_fs0;
  f32 temp_fs0f;
  f32 temp_fv0f;
  f32 var_fs1;
  unsigned short temp_fv1;
  var_fs1 = *((f32 *) 0x214468);
  sp10[0] = *((f32 *) inline_fn((char *) D_8007AFF8, 0x70));
  sp10[1] = *((f32 *) (((char *) D_8007AFF8) + 0x74));
  sp10[2] = *((f32 *) (((char *) D_8007AFF8) + 0x78));
  temp_fv1 = (s32) func_80236880(sp10, inline_fn(D_8006A4FC, 0x24));
  temp_fa1 = (f32) (temp_fv1 & 0xFFFF);
  temp_fs0 = *((f32 *) inline_fn((char *) D_8006A4FC, 0x1C));
  temp_fs0f = temp_fs0 - temp_fa1;
  *((s16 *) (((char *) D_8007AFF8) + 0x2C)) = (s16) temp_fv1;
  if (temp_fs0f > 0.0f)
  {
    var_fs1 = *((f32 *) 0x21446C);
  }
  temp_fv0f = *((f32 *) 0x214470);
  if ((*((f32 *) 0x214470)) < func_802712B0())
  {
    var_fs1 = *((f32 *) 0x214470);
    do
    {
      if (temp_fs0f > 0.0f)
      {
        var_fs1 = *((f32 *) 0x214474);
      }
    }
    while (0);
  }
  __base_D_212078 = D_212078;
  *((u8 *) inline_fn((char *) D_8007AFF8, 0x5C)) = (u8) (*((u8 *) inline_fn((char *) (((*((u8 *) inline_fn((char *) D_8007AFF8, 0x40))) * 0x6C) + D_212078), 0xD)));
  if ((temp_fs0 - ((f32) (temp_fv1 & 0xFFFF))) < var_fs1)
  {
    *((u8 *) (((char *) D_8007AFF8) + 0x5C)) = (u8) (-((s32) (*((u8 *) (((char *) (((*((u8 *) (((char *) D_8007AFF8) + 0x40))) * 0x6C) + __base_D_212078)) + 0xD)))));
  }
}

