extern void *D_8007AFF8;
s32 func_80270E0C(f32);
inline static int inline_fn(u32 *arg0, int arg1, u32 arg2, int arg3, u32 arg4, u32 arg5)
{
  return (((((*arg0) | arg1) & arg2) & arg3) | arg4) & arg5;
}

void func_8028ABE0(void)
{
  u32 m3 = 0xFFFBFFFF;
  u32 m2 = 0x08000002;
  u32 m1 = 0xFFFEFFFF;
  u32 m4 = 0xFEFFFFFF;
  u32 v;
  u32 __repair_v_1;
  u8 *p = (u8 *) D_8007AFF8;
  f32 k = *((f32 *) 0x215278);
  {
    f32 z = *((f32 *) 0x215274);
    *((s8 *) (p + 0x54)) = 0;
    *((s32 *) (((u8 *) D_8007AFF8) + 0xB4)) = 0;
    *((s32 *) (p + 0xB8)) = 0;
    *((s32 *) (p + 0xC0)) = 0;
    *((s32 *) (p + 0xC8)) = 0;
    *((f32 *) (p + 0x6C)) = z;
  }
  v = (*((u32 *) (p + 0x44))) & 0xFFFFFBFF;
  *((u32 *) (p + 0x44)) = v;
  __repair_v_1 = inline_fn((u32 *) (p + 0x44), 0x80, m1, 0xFFFFFFEF, m2, m3);
  *((u32 *) (p + 0x44)) = __repair_v_1;
  __repair_v_1 = __repair_v_1 & m4;
  *((u32 *) (p + 0x44)) = __repair_v_1;
  *((u32 *) (p + 0x48)) = (*((u32 *) (p + 0x48))) | 0x1000;
  func_80270E0C(k);
}

