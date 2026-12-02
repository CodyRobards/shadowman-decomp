f32 func_8022EBE8(f32);
s32 func_80240418(s32 *, s32 *, volatile unsigned char);
void *func_802A5EC4(void *, f32 *, s32 *, s32, s32, s32);
extern s32 D_217A0C;
extern s32 D_8006A5B4;
extern void *D_8007AFF8;
extern void *D_8007BD4C;
extern u32 D_8007BD68;
void func_802ADCB4(s32 arg0, void *arg1)
{
  u32 *__base_D_8007BD68;
  void **__base_D_8007BD4C;
  f32 sp18[3];
  s32 sp28;
  f32 sp2C;
  s32 sp30;
  s32 sp38;
  s32 sp3C;
  s32 sp40;
  f32 temp_fs0;
  f32 temp_fs0f;
  void *temp_a0;
  void *temp_v0;
  void *temp_v0_2;
  __base_D_8007BD68 = &D_8007BD68;
  if (((u32) (*__base_D_8007BD68)) < 5U)
  {
    temp_a0 = *((void **) (((s8 *) arg1) + 0x6C));
    D_8007AFF8 = temp_a0;
    if (((*((s32 *) (((s8 *) temp_a0) + 0x44))) & 0x08000000) && ((*((f32 *) (((s8 *) temp_a0) + 0x80))) < (*((f32 *) 0x2166B0))))
    {
      temp_fs0f = *((f32 *) 0x2166B4);
      __base_D_8007BD4C = &D_8007BD4C;
      sp28 = *((s32 *) (((s8 *) (*__base_D_8007BD4C)) + 0x54));
      sp2C = *((f32 *) (((s8 *) (*__base_D_8007BD4C)) + 0x58));
      sp30 = *((s32 *) (((s8 *) (*__base_D_8007BD4C)) + 0x5C));
      D_8006A5B4 = 3;
      sp2C += temp_fs0f;
      sp38 = *((volatile s32 *) (((s8 *) arg1) + 0));
      sp3C = *((volatile s32 *) (((s8 *) arg1) + 4));
      sp40 = *((s32 *) (((s8 *) arg1) + 8));
      if (func_80240418(&sp28, &sp38, 0x3F800000) == 0)
      {
        temp_fs0 = *((f32 *) 0x2166B8);
        sp18[0] = func_8022EBE8(temp_fs0);
        sp18[2] = func_8022EBE8(temp_fs0);
        sp18[1] = temp_fs0f;
        temp_v0 = func_802A5EC4((*__base_D_8007BD4C) + 0x54, sp18, &D_217A0C, 0, 0, 0);
        if (temp_v0 != NULL)
        {
          temp_v0_2 = *((void **) (((s8 *) temp_v0) + 0xC));
          if (temp_v0_2 != NULL)
          {
            *((s32 *) (((s8 *) temp_v0_2) + 0x98)) = arg0;
          }
          *__base_D_8007BD68 += 1;
        }
      }
    }
  }
}

