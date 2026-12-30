extern s32 *gHeapBlockHead;
extern s32 *D_8004AD7C;
void func_80104060(void)
{
  s32 *p;
  s32 *last;
  s32 x;
  for (p = gHeapBlockHead; p != NULL; p = (s32 *)*p) {}
  last = NULL;
  for (p = D_8004AD7C; p != NULL; p = (s32 *)*p) last = p;
  if (last != NULL) {
    x = *last;
    if ((x ^ (s32)p) != (s32)last) p = last;
  }
}


