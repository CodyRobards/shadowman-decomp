s32 memBlockAllocAligned(s32, s32, s32, s32);
s32 setMem(s32, s32, s32);
s32 memBlockAllocZeroed(s32 arg0, s32 arg1, s32 arg2)
{
  s32 t;
  if (arg0 == 0)
  {
    return 0;
  }
  t = memBlockAllocAligned(arg0, arg1, arg2, 8);
  setMem(t, 0, arg0);
  return t;
}

