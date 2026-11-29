void func_801099B0();
void *func_80239398();
s32 func_80261408();
extern char D_1096B0[];
extern s32 D_8002E0A0;
extern s32 D_8005EA0C;
extern u8 D_8005EA0F;

void func_80109918(s32 arg0, s32 arg1, u16 arg2)
{
  u8 *a1;
  s32 base;

  if ((u32)arg2 < 0x1FF && arg0 != 0)
  {
    if (D_8005EA0C == -1)
    {
      func_801099B0(D_8002E0A0, 0, 0, D_1096B0, 0x10);
      return;
    }
    base = func_80261408();
    a1 = (u8 *)func_80239398(*(s32 *)((D_8005EA0C * 4) + base), 0, 0, D_1096B0, 0x10) + 8;
    *((s32 *)(a1 - 8)) = arg0;
    *(a1 + 4) = 0;
    *((s32 *)(a1 + 4)) &= 0xFF7FFFFF;
    *((u16 *)(a1 + 6)) = arg2;
    *((s32 *)(a1 + 4)) = (*((s32 *)(a1 + 4)) & 0xFF80FFFF) | ((D_8005EA0F & 0x7F) << 16);
    return;
  }
  return;
}
