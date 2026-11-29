typedef struct 
{
  s32 f0;
  s32 f4;
  void *f8;
  s32 fC;
  s32 f10;
  void *f14;
} CtrlBlk;
extern CtrlBlk D_800512D8;
extern s16 D_80028828;
extern s16 D_8002882A;
extern s16 D_8002882C;
extern s16 D_8002882E;
extern s16 D_80028830;
u64 func_8011D5C0(s32, s32, s32, s32);
u32 func_8011B460(s32 *arg0, s32 arg1, s32 *arg2)
{
  s32 temp;
  unsigned char t2;
  s32 k_0x0F424000;
  D_800512D8.f14 = arg0 + 1; D_800512D8.f8 = arg0; D_800512D8.f10 = arg0[1];
  temp = arg0[0]; D_800512D8.f14 = arg0 + 2; D_800512D8.fC = arg0[1]; D_800512D8.f14 = arg0 + 3;
  D_8002882E = 0; D_80028830 = 0; D_80028828 = 0; D_8002882A = 0; D_800512D8.f0 = temp;
  D_8002882C = 0; D_800512D8.f4 = arg0[2];
  *arg2 = temp;
  k_0x0F424000 = 0x0F424000;
  t2 = D_800512D8.f10 * k_0x0F424000;
  return (u32) func_8011D5C0((s32) ((((s64) D_800512D8.f10) * k_0x0F424000) >> 32), t2, 0, arg1);
}

