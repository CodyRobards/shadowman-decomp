s32 func_8021E990(f32, f32, u8, u8, f32, f32, f32, f32, s32, s32, s32, s32, s32);
s32 func_80296698(s32);
s32 func_80296738(s32);
s32 func_80297174(void *arg0, s32);
extern s32 D_8002C1B0;
extern s32 D_800619F0;
extern s32 D_8007DB78;
inline static f32 inline_fn(s8 *arg0)
{
  return *((f32 *) arg0);
}

inline static f32 inline_fn2(void *arg0, int arg1)
{
  return inline_fn(((s8 *) arg0) + arg1);
}

void func_8029B880(void *arg0)
{
  f32 temp_f0;
  s32 temp_s0;
  s32 temp_v0;
  *((f32 *) (((s8 *) arg0) + 0)) = (f32) (inline_fn2(arg0, 0) + (inline_fn2(arg0, 0x18) * inline_fn2(&D_8007DB78, 0x14)));
  {
    s8 *temp;
    if (1)
    {
      temp = (s8 *) (&D_8007DB78);
    }
    do
    {
      *((f32 *) (((s8 *) arg0) + 4)) = (f32) (inline_fn2(arg0, 4) + (inline_fn2(arg0, 0x1C) * inline_fn(temp + 0x14)));
    }
    while (0);
  }
  *((f32 *) (((s8 *) arg0) + 8)) = (f32) (inline_fn2(arg0, 8) + (inline_fn2(arg0, 0x20) * inline_fn2(&D_8007DB78, 0x14)));
  func_80297174(arg0, *((s32 *) (((s8 *) arg0) + 0x5C)));
  *((f32 *) (((s8 *) arg0) + 0x4C)) = (f32) ((inline_fn2(arg0, 0x54) / inline_fn2(arg0, 0x50)) * inline_fn2(arg0, 0xC));
  temp_f0 = inline_fn2(arg0, 0x54) - inline_fn2(&D_8007DB78, 0x14);
  *((f32 *) (((s8 *) arg0) + 0x54)) = temp_f0;
  if (temp_f0 <= 0.0f)
  {
    *((f32 *) (((s8 *) arg0) + 0x54)) = 0.0f;
  }
  temp_v0 = func_80296738(*((s32 *) (((s8 *) arg0) + 0x6C)));
  D_8002C1B0 = temp_v0;
  if (temp_v0 != 0)
  {
    (void) (&temp_s0);
    temp_s0 = (s32) inline_fn2(arg0, 0x58);
    if (temp_s0 >= func_80296698(*((s32 *) (((s8 *) arg0) + 0x6C))))
    {
      *((f32 *) (((s8 *) arg0) + 0x54)) = 0.0f;
      return;
    }
    if (D_8002C1B0 != 0)
    {
      __repair_rows: {
        do { do { func_8021E990(inline_fn2(arg0, 0), inline_fn2(arg0, 4), *((u8 *) (((s8 *) (&D_800619F0)) + 0)), *((u8 *) (((s8 *) (&D_800619F0)) + 1)), inline_fn2(arg0, 8), inline_fn2(arg0, 0x4C), inline_fn2(arg0, 0x4C), *((f32 *) 0x215BAC), (s32) (*((u8 *) (((s8 *) (&D_800619F0)) + 0))), (s32) (*((u8 *) (((s8 *) (&D_800619F0)) + 1))), (s32) (*((u8 *) (((s8 *) (&D_800619F0)) + 2))), (s32) (*((u8 *) (((s8 *) (&D_800619F0)) + 3))), D_8002C1B0 + (temp_s0 * 0x10)); } while (0); } while (0);
      }
if (0) goto __repair_rows;
    }
  }
}

