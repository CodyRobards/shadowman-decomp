inline static int __repair_inline(s32 a, s32 b)
{
  return a > b;
}

extern float screenScaleY;
extern char gDisplayEntries[];
extern s32 gDisplayEntryCount;
void func_8021F16C(s32 arg0)
{
  s32 var_a1;
  char *var_a0;
  u16 *var_v1;
  s32 delta;
  s32 n;
  s32 key;
  f32 temp;
  temp = (f32) (((s32) (arg0 << 0x10)) >> 0xF);
  delta = (s32) (temp * screenScaleY);
  n = gDisplayEntryCount;
  var_a0 = gDisplayEntries;
  var_a1 = 0;
  if (__repair_inline(n, 0))
  {
    key = n;
    var_v1 = (u16 *) (gDisplayEntries + 6);
    do
    {
      {
        s32 __repair_value;
        __repair_value = var_a1 + 1; var_a1 = __repair_value;
      }
      if ((*var_a0) == 0)
      {
        *var_v1 = (u16) ((*var_v1) - delta);
      }
      var_v1 = (u16 *) (((char *) var_v1) + 0x18);
      var_a0 += 0x18;
    }
    while (var_a1 < key);
  }
}


