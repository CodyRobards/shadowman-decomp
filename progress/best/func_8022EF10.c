s32 func_8021F8CC(f32, f32, u32, u32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void *D_8002C1B0;
inline static f32 inline_fn(s32 arg0)
{
  return (f32) arg0;
}

inline static s32 *inline_fn2()
{
  return (s32 *) (((u8 *) D_8002C1B0) + 0xC);
}

inline static f32 inline_fn23(u8 arg0)
{
  return inline_fn(arg0);
}

void func_8022EF10(f32 arg0, f32 arg1, f32 arg2, f32 arg3, u8 arg4, void *arg6)
{
  u8 *t;
  s32 w;
  s32 h;
  if (D_8002C1B0 != NULL)
  {
    {
      t = ((u8 *) D_8002C1B0) + (arg4 * 0x10);
      w = t[4] >> 1;
    }
    h = t[5] >> 1;
    func_8021F8CC(arg0 - inline_fn23(w), arg1 - inline_fn23(h), w, h, arg0, arg1, arg2 / inline_fn23(t[4]), arg3 / inline_fn23(t[5]), ((u8 *) D_8002C1B0)[4], ((u8 *) D_8002C1B0)[5], *inline_fn2(), 0, 0, 3, ((u8 *) arg6)[0], ((u8 *) arg6)[1], ((u8 *) arg6)[2], ((u8 *) arg6)[3]);
  }
}

