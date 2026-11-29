typedef struct 
{
  s32 pad0;
  s32 pad4;
  s32 f8;
  s32 fC;
  s32 f10;
} Ctx;
extern Ctx D_80036920;
extern s32 D_8003693C;
extern s32 D_80036940;
extern s32 D_80036948;
extern s32 D_8003694C;
extern s32 D_80036950;
s32 func_8011BA20(s32, s32, s32);
s32 func_80292884(void);
s32 func_80292CDC(s32);
void func_8029215C(s16 a, s32 b)
{
  s32 av = a;
  s32 i = b;
  s32 *tbl;
  do
  {
    if ((av < 0) || (((u32) av) >= ((u32) D_80036920.f8)))
    {
      return;
    }
  }
  while (0);
  func_8011BA20(D_8003694C, -1, D_80036920.f8 * 4);
  func_8011BA20(D_80036940, 0, D_80036920.fC * 4);
  D_80036948 = 0;
  D_8003693C = av;
  tbl = (s32 *) D_8003694C;
  tbl[av] = 0;
  func_80292CDC(av);
  if (D_80036950)
  {
    i = b;
    for (;;)
    {
 do { i--; } while (0);
      if ((i << 16) > 0)
      {
        D_80036948++;
        func_80292884();
        if (!D_80036950)
        {
          break;
        }
        continue;
      }
      break;
    }

  }
}
