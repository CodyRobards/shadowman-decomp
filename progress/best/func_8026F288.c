extern u8 D_212078[];
extern void *D_8006A4FC;
extern u32 D_80075568[];
extern f32 D_8007AFC0[];
extern f32 D_8007AFD0[];
extern void *D_8007AFF8;
extern f32 D_8007B0A4;
s32 func_8026FCC4(s32, f32, s32, s32, f32, s32, f32);
s32 func_80270090(s32);
f32 func_80272260(void *);
inline static f32 inline_fn(f32 *arg0)
{
  return *arg0;
}

s32 func_8026F288(u8 arg0, f32 arg1)
{
  void *p8006A4FC;
  f32 temp_f0;
  f32 temp_f0_4;
  f32 temp_f5;
  f32 temp_f5_2;
  u8 *entry;
  *((s32 *) (((u8 *) D_8007AFF8) + 0x44)) |= 0x80000000;
  do
  {
    do
    {
      temp_f0 = func_80272260(D_8007AFF8);
      if ((temp_f0 < (*((f32 *) 0x213ED0))) || ((*((f32 *) 0x213ED4)) < temp_f0))
      {
        func_80270090(arg0 & 0xFF);
        return 1;
      }
      entry = (void *) D_212078; entry = (void *) (((char *) entry) + ((s32) ((*((u8 *) (((u8 *) D_8007AFF8) + 0x40))) * 0x6C)));
      temp_f5 = *((f32 *) (((u8 *) D_8007AFF8) + 0x80));
      if (((temp_f5 < ((*((f32 *) (entry + 0x14))) * (*((f32 *) (entry + 0x14))))) || (((*((f32 *) (entry + 0x18))) * (*((f32 *) (entry + 0x18)))) < temp_f5)) || (arg1 > 0.0f))
      {
        func_80270090(arg0 & 0xFF);
        return 1;
      }
      temp_f0_4 = *((f32 *) (((u8 *) D_8007AFF8) + 0x6C));
      temp_f5_2 = *((f32 *) 0x213ED8);
      D_8007B0A4 = temp_f0_4;
      if (temp_f0_4 != temp_f5_2)
      {
        *((f32 *) (((u8 *) D_8007AFF8) + 0x6C)) = temp_f5_2;
        *((s32 *) (((u8 *) D_8007AFF8) + 0x44)) &= ~0x400;
      }
    }
    while (0);
    D_8007AFD0[0] = *((f32 *) (&D_80075568[9]));
    D_8007AFD0[2] = *((f32 *) (&D_80075568[11]));
    D_8007AFD0[1] = (*((f32 *) 0x213EDC)) + (*((f32 *) (&D_80075568[10])));
    p8006A4FC = D_8006A4FC;
    D_8007AFC0[0] = *((f32 *) (&((u32 *) p8006A4FC)[9]));
    p8006A4FC = D_8006A4FC;
    D_8007AFC0[1] = ((*((f32 *) (((u8 *) p8006A4FC) + 0x28))) + (*((f32 *) (entry + 0x30)))) + (*((f32 *) 0x213EE0));
    do
    {
      p8006A4FC = D_8006A4FC;
      D_8007AFC0[2] = *((f32 *) (&((u32 *) p8006A4FC)[11]));
    }
    while (0);
  }
  while (0);
  func_8026FCC4(*((s32 *) (&D_8007AFC0[0])), D_8007AFC0[1], *((s32 *) (&D_8007AFC0[2])), *((s32 *) (&D_8007AFD0[0])), D_8007AFD0[1], *((s32 *) (&D_8007AFD0[2])), inline_fn((f32 *) 0x213EE4));
  return 0;
}

