extern void func_80254840(void *, f32);
extern f32 func_802369D8(void *, void *);
extern f32 D_80074BC0;
extern u8 D_8007558C[];
inline static float inline_fn(f32 arg0, f32 arg1, float arg2, float arg3)
{
  return ((arg0 * arg1) + arg2) + arg3;
}

void func_80251BD4(u8 *a0)
{
  u8 *s1 = *((u8 **) (a0 + 0x8));
  s32 *s0 = *((s32 **) (s1 + 0x6C));
  f32 *s2 = *((f32 **) (a0 + 0xC));
  f32 v[3];
  f32 out[3];
  f32 t_3;
  f32 t_4_1;
  f32 t_4_2;
  f32 dist;
  f32 *m = (f32 *) (s1 + 0x34);
  f32 temp;
  if (((u32) ((*s0) - 1)) >= 2u)
  {
    func_80254840(s1, 40000.0f);
  }
  switch (*s0)
  {
    case 0:
      *((s16 *) (s1 + 0x7A)) = 0;
      do
    {
      if ((*((s16 *) (s1 + 0x7A))) != 0)
      {
        *s0 = 1;
      }
      else
      {
        *s0 = 2;
      }
    }
    while (0);
      break;

    case 1:
      if ((*((s16 *) (s1 + 0x7A))) == 1)
    {
      *s0 = 2;
    }
      break;

    case 2:
      dist = func_802369D8(D_8007558C, s1 + 0x24);
      if (0.5f < dist)
    {
      *s0 = 4;
    }
      break;

    case 3:
      temp = D_80074BC0 * 1.0f;
      t_3 = (*((f32 *) (s0 + 6))) - temp;
      if (t_3 <= 0.0f)
    {
      do
      {
        *((f32 *) (s0 + 6)) = D_80074BC0 * 1.0f;
        *s0 = 2;
        do
        {
          *((s32 *) (s1 + 0x24)) = s0[3];
          *((s32 *) (s1 + 0x2C)) = s0[5];
          *((s32 *) (s1 + 0x28)) = s0[4];
        }
        while (0);
      }
      while (0);
      return;
    }
      v[0] = t_3 * s2[3];
      goto tail;

    case 4:
      t_4_1 = D_80074BC0 * 1.0f;
      t_4_2 = (*((f32 *) (s0 + 6))) + t_4_1;
      if (1.0f <= t_4_2)
    {
      *((f32 *) (s0 + 6)) = t_4_2;
      *s0 = 5;
      *((f32 *) (s0 + 6)) = 1.0f;
    }
      v[0] = (*((f32 *) (s0 + 6))) * s2[3];
      goto tail;

    case 5:

    default:
      return;

  }

  return;
  tail:
  v[1] = (*((f32 *) (s0 + 6))) * s2[4];

  v[2] = (*((f32 *) (s0 + 6))) * s2[5];
  out[0] = inline_fn(v[1], m[1], v[2] * m[2], v[0] * m[0]);
  out[1] = ((v[0] * m[3]) + (v[1] * m[4])) + (v[2] * m[5]);
  out[2] = inline_fn(v[0], m[6], v[1] * m[7], v[2] * m[8]);
  *((f32 *) (s1 + 0x24)) = s2[3] + out[0];
  *((f32 *) (s1 + 0x28)) = (*((f32 *) (s0 + 4))) + out[1];
  *((f32 *) (s1 + 0x2C)) = (*((f32 *) (s0 + 5))) + out[2];
}

