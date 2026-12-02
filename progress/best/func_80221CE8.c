s32 func_80221788();
s32 func_802217EC(u8 *, s16, s16, s32, f32, f32, f32, f32, s32, s32, s32, s32);
inline static u8 inline_fn(u8 *arg0)
{
  return arg0[0];
}

inline static int inline_fn2(s32 arg0)
{
  return arg0 & 1;
}

void func_80221CE8(u8 *arg0, u8 *arg1, u32 arg2, s16 arg3, char flags, u32 packed, f32 fa, f32 fb)
{
  u8 *pk = (u8 *) (&packed);
  u8 *s1;
  u32 s0;
  u32 s4;
  s16 s3;
  u8 c;
  f32 g0;
  f32 g1;
  s0 = arg2;
  s3 = arg3;
  __repair_rows: {
    s4 = arg2;
    if (flags & 1)
    {
      s0 = ((u32) (0x140 - ((s16) func_80221788()))) >> 1;
    }
    else
      if (flags & 2)
    {
      s0 -= func_80221788(arg0, arg1);
    }
  }
if (0) goto __repair_rows;
  c = inline_fn(arg1);
  do
  {
    g0 = *((f32 *) 0x200140);
    g1 = *((f32 *) 0x200144);
    s1 = arg1 + 1;
    while (c != 0)
    {
      if (c == 0xA)
      {
        if (inline_fn2(flags))
        {
          s0 = ((u32) (0x140 - ((s16) func_80221788(arg0, s1)))) >> 1;
        }
        else
          if (flags & 2)
        {
          do { s0 = s4 - func_80221788(arg0, s1); } while (0);
        }
        else
        {
          s0 = s4;
        }
        s3 += arg0[0] & 0x7F;
      }
      else
      {
 do { s0 += func_802217EC(arg0, (s16) s0, s3, (u8) (c - 0x20), fa, fb, g0, g1, inline_fn(pk), pk[1], pk[2], pk[3]); } while (0);
      }
      c = *s1;
      s1++;
    }

  }
  while (0);
}
