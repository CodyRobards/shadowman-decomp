extern u16 D_8002C110;
extern u16 D_8002C112;
extern s32 D_8002C114;
extern s32 D_8002C11C;
extern s32 D_800597B0;
extern s32 D_800597B4;
inline static int inline_fn(u16 arg0)
{
  return D_8002C110 * arg0;
}

void func_8022D538(void)
{
  char *var_a1;
  s32 temp_lo;
  s32 var_a2;
  var_a2 = 0;
  var_a1 = &D_8002C114;
  do
  {
    temp_lo = (var_a2 * 2) * inline_fn(D_8002C112);
    var_a2 += 1;
    *((s32 *) var_a1) = temp_lo + D_800597B0;
    var_a1 = var_a1 + 4;
  }
  while (var_a2 < 2);
  D_8002C11C = D_800597B4;
}

