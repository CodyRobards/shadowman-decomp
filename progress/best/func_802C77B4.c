s32 func_8023A0DC(f32, f32, s32, f32 *, void *);
s32 func_8023DF7C(s32 *, s32 *, s32, s32, s32, s32);
s32 func_802401D0(f32 *, f32 *, f32);
extern s32 D_218548;
extern s32 D_80044EB0;
extern s32 D_8006A510;
extern void *D_8006A5A0;
extern s32 D_8006A5B4;
extern s32 D_80075518;
extern s32 D_80075568;
extern s32 D_80075598;
inline static f32 inline_fn(f32 *arg0)
{
  return arg0[2];
}

inline static float inline_fn2(f32 *arg0, void *arg1)
{
  return arg0[1] * (*((f32 *) (((char *) arg1) + 4)));
}

void func_802C77B4(void)
{
  s32 *__base_D_8006A510;
  s32 *__base_D_80044EB0;
  f32 sp18[3];
  f32 sp28[3];
  f32 sp38[3];
  f32 sp48[3];
  s32 *temp_s2;
  f32 temp_fs0;
  f32 temp_ft0;
  f32 temp_fv0f;
  f32 temp_fv1;
  void *temp_s7;
  u8 *temp;
  temp = ((u8 *) (&D_80075598)) + 4;
  temp_s7 = temp;
  __base_D_80044EB0 = &D_80044EB0;
  func_8023A0DC(*((f32 *) (((char *) __base_D_80044EB0) + 0x10C)), *((f32 *) (((char *) __base_D_80044EB0) + 0x110)), *((s32 *) (((char *) __base_D_80044EB0) + 0x114)), sp18, temp_s7);
  {
    void *__fence_temp_s7;
    {
      __fence_temp_s7 = temp_s7;
    }
    temp_s2 = __fence_temp_s7 - 0x34;
  }
  sp18[0] += *((f32 *) (((char *) temp_s2) + 0x24));
  sp18[1] += *((f32 *) (((char *) temp_s2) + 0x28));
  sp18[2] += *((f32 *) (((char *) temp_s2) + 0x2C));
  sp28[1] = sp18[1];
  sp28[0] = sp18[0];
  sp28[2] = inline_fn(sp18);
  D_8006A5B4 = 0x13;
  sp28[1] -= (*((f32 *) (((char *) __base_D_80044EB0) + 0x118))) + (*((f32 *) 0x218554));
  temp_fs0 = *((f32 *) 0x218558);
  func_802401D0(sp18, sp28, temp_fs0);
  __base_D_8006A510 = &D_8006A510;
  do
  {
    do
    {
      if (((((*((s32 *) (((char *) __base_D_8006A510) + 0x78))) != 0) || ((sp38[0] = *((f32 *) (((char *) (&D_218548)) + 0)), sp38[1] = *((f32 *) (((char *) (&D_218548)) + 4)), sp38[2] = *((f32 *) (((char *) (&D_218548)) + 8)), temp_fv0f = ((sp38[0] * (*((f32 *) (((char *) (&D_80075598)) + 4)))) + inline_fn2(sp38, temp_s7)) + (sp38[2] * (*((f32 *) (((char *) temp_s7) + 8)))), temp_fv1 = ((sp38[0] * (*((f32 *) (((char *) temp_s7) + 0xC)))) + (sp38[1] * (*((f32 *) (((char *) temp_s7) + 0x10))))) + (inline_fn(sp38) * (*((f32 *) (((char *) temp_s7) + 0x14)))), D_8006A5B4 = 0x13, temp_ft0 = ((sp38[0] * (*((f32 *) (((char *) temp_s7) + 0x18)))) + (sp38[1] * (*((f32 *) (((char *) temp_s7) + 0x1C))))) + (inline_fn(sp38) * (*((f32 *) (((char *) temp_s7) + 0x20)))), sp48[0] = temp_fv0f, sp48[1] = temp_fv1, sp48[2] = temp_ft0, sp18[0] += temp_fv0f, sp18[1] += temp_fv1, sp28[0] += temp_fv0f, sp18[2] += temp_ft0, sp28[2] += temp_ft0, sp28[1] += temp_fv1, func_802401D0(sp18, sp28, temp_fs0), (*((s32 *) (((char *) __base_D_8006A510) + 0x78))) != 0))) || ((func_8023DF7C(temp_s2, &D_80075518, 0x12, 0xA, 0x28, 2), (*((s32 *) (((char *) __base_D_8006A510) + 0x78))) != 0))) && (!((*((u8 *) (((char *) D_8006A5A0) + 1))) & 0x22)))
      {
        func_8023DF7C(&D_80075568, &D_80075518, 0x12, 0xA, 0x28, 2);
      }
    }
    while (0);
  }
  while (0);
}

