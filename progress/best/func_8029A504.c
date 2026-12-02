#define FIELD(p, t, o) (*(t *)((s8 *)(p) + (o)))
f32 func_8022EC3C(f32);
s32 func_80296738(s32);
s32 func_802968C0(s32, s32);
void func_8025DD7C(void *, s32, s32, s32);
extern s32 D_8007DB78[];
void func_8029A504(void *arg0)
{
  u8 sp[0x90];
  f32 temp_fv0;
  f32 temp_fv0_2;
  f32 temp_fv0f;
  f32 temp_fv0f_2;
  f32 temp_fv1;
  s32 temp_v0;
  f32 dt;
  *((f32 *) (((s8 *) arg0) + 4)) = (*((f32 *) (((s8 *) arg0) + 4))) + (*((f32 *) (((s8 *) arg0) + 0x1C)));
  temp_fv0f = (*((f32 *) (((s8 *) arg0) + 0x1C))) + ((func_8022EC3C(*((f32 *) 0x215AAC)) + (*((f32 *) 0x215AB0))) * (*((f32 *) (((s8 *) (&D_8007DB78)) + 0x14))));
  *((f32 *) (((s8 *) arg0) + 0x28)) = (*((f32 *) (((s8 *) arg0) + 0x28))) + (*((f32 *) (((s8 *) arg0) + 0x34)));
  *((f32 *) (((s8 *) arg0) + 0x1C)) = temp_fv0f;
  temp_fv1 = *((f32 *) (((s8 *) arg0) + 0x4C));
  *((f32 *) (((s8 *) arg0) + 0x34)) = (*((f32 *) (((s8 *) arg0) + 0x34))) + (dt * (*((f32 *) 0x215AB4)));
  if (temp_fv1 > 0.0f)
  {
    *((f32 *) (((s8 *) arg0) + 0x4C)) = temp_fv1 - (dt * (*((f32 *) 0x215AB8)));
  }
  temp_fv0 = (*((f32 *) (((s8 *) arg0) + 0x54))) - dt;
  *((f32 *) (((s8 *) arg0) + 0x54)) = temp_fv0;
  if (temp_fv0 <= 0.0f)
  {
    *((f32 *) (((s8 *) arg0) + 0x54)) = 0.0f;
  }
  temp_v0 = func_802968C0(3, 0);
  if (temp_v0 != 0)
  {
    *((s32 *) (((s8 *) sp) + 0x34)) = *((s32 *) (((s8 *) arg0) + 0));
    *((f32 *) (((s8 *) sp) + 0x38)) = *((f32 *) (((s8 *) arg0) + 4));
    *((s32 *) (((s8 *) sp) + 0x3C)) = *((s32 *) (((s8 *) arg0) + 8));
    *((s32 *) (((s8 *) sp) + 0x74)) = temp_v0;
    *((s32 *) (((s8 *) sp) + 0x28)) = *((s32 *) (((s8 *) arg0) + 0x24));
    *((f32 *) (((s8 *) sp) + 0x2C)) = *((f32 *) (((s8 *) arg0) + 0x28));
    do
    {
      do
      {
        *((s32 *) (((s8 *) sp) + 0x30)) = *((s32 *) (((s8 *) arg0) + 0x2C));
      }
      while (0);
    }
    while (0);
    *((s32 *) (((s8 *) sp) + 0x7C)) = 0;
    *((s32 *) (((s8 *) sp) + 0x78)) = 0;
    do
    {
      do
      {
        *((f32 *) (((s8 *) sp) + 0x40)) = *((f32 *) (((s8 *) arg0) + 0x4C));
      }
      while (0);
    }
    while (0);
    temp_fv0_2 = ((f32) (*((f64 *) (((s8 *) arg0) + 0x50)))) * (*((f32 *) 0x215ABC));
    temp_fv0f_2 = *((f32 *) 0x215AC0);
    if (!(temp_fv0f_2 <= temp_fv0_2))
    {
      do
      {
        *((s32 *) (((s8 *) sp) + 0xA0)) = (s32) temp_fv0_2;
      }
      while (0);
    }
    else
    {
      do
      {
        do
        {
          do
          {
            *((s32 *) (((s8 *) sp) + 0xA0)) = ((s32) (temp_fv0_2 - temp_fv0f_2)) | 0x80000000;
          }
          while (0);
        }
        while (0);
      }
      while (0);
    }
    *((u8 *) (((s8 *) sp) + 0x80)) = *((u8 *) (((s8 *) sp) + 0xA3));
    *((s32 *) (((s8 *) sp) + 0x90)) = func_80296738(8) + 0x10;
    func_8025DD7C(sp + 0x10, 0, 6, 0);
  }
}

