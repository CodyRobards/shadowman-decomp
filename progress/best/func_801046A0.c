s32 func_801048F8(s32, s32);
u32 func_801049E4(u8 *, u32);
void func_80105350(s32, u8 *, s32);
s32 func_801046A0(s32 arg0, s32 arg1, u8 *arg2, s32 arg3)
{
  s32 result;
  s32 value;
  s32 expected;
  u32 count;
  count = 1;
  loop:
  result = func_801048F8(arg0, arg1);

  expected = *((s32 *) (((u8 *) arg1) + 0xC));
  value = *((s32 *) (((u8 *) arg1) + 4));
  func_80105350(arg1, arg2, arg3);
  if (func_801049E4(arg2, value) != ((u32) expected))
  {
    count++;
 do { if (count < 0x1E) { goto loop; } return 0; } while (0);
  }
  do
  {
    return arg0 + result;
  }
  while (0);
}
