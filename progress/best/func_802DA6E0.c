s32 func_80116D80(s32 *, s32 *, s32);
s32 func_80116EB0(s32 *, s32 *, s32);
s32 func_8011BA20(void *, s32, s32);
s32 func_802D9EC4(s32);
s32 func_802DA198(void *, void *);
s8 func_802DA654();
extern s32 D_2D70A8;
extern s32 D_80046380;
extern s32 D_8005901C;
extern s32 D_8007DC10;
extern s32 D_8007DC30;
inline static char *inline_fn(void *arg0)
{
  return (char *) arg0;
}

s32 func_802DA6E0(void)
{
  s32 sp10;
  s32 temp_s2;
  s32 temp_v1;
  unsigned char __repair_phase_temp_v1;
  s32 __repair_phase_var_v0;
  u8 temp_v1_2;
  void *temp_s0;
  void *temp_s0_2;
  func_80116D80(&D_8007DC30, &sp10, 1);
  __repair_phase_temp_v1 = func_802D9EC4(sp10);
  temp_s2 = *((s32 *) (inline_fn(&D_8007DC30) + 0x3E0));
  switch ((u32) temp_s2)
  {
    case 1:
      if (__repair_phase_temp_v1 == 6)
    {
      do
      {
        temp_s0 = ((*((u8 *) (inline_fn(&D_8007DC30) + 0x3EB))) * 0x3C) + (((u8 *) (&D_8007DC30)) + 0x20);
        func_8011BA20(temp_s0, 0, 0x3C);
        *((s32 *) (inline_fn(temp_s0) + 0)) = (s32) (*((s32 *) (inline_fn(&D_2D70A8) + 0)));
        *((s16 *) (inline_fn(temp_s0) + 4)) = (s16) (*((s16 *) (inline_fn(&D_2D70A8) + 4)));
        *((s16 *) (inline_fn(temp_s0) + 0x38)) = 0;
        *((s8 *) (inline_fn(temp_s0) + 0x3B)) = 0;
      }
      while (0);
      *((s8 *) (inline_fn(temp_s0) + 0x3A)) = (s8) temp_s2;
      *((u16 *) (inline_fn(&D_8007DC30) + 0x3F6)) = (u16) ((*((u16 *) (inline_fn(&D_8007DC30) + 0x3F6))) + 1);
      goto block_17;
    }
      __repair_phase_var_v0 = __repair_phase_temp_v1;
      if (__repair_phase_temp_v1 == 0)
    {
      temp_s0_2 = ((*((u8 *) (inline_fn(&D_8007DC30) + 0x3EB))) * 0x3C) + (((u8 *) (&D_8007DC30)) + 0x20);
      func_802DA198(temp_s0_2 + 0x18, temp_s0_2);
      *((s8 *) (inline_fn(temp_s0_2) + 0x3A)) = 0;
      *((s8 *) (inline_fn(temp_s0_2) + 0x3B)) = 0;
      *((u16 *) (inline_fn(temp_s0_2) + 0x38)) = (u16) (((u32) ((*((s32 *) (inline_fn(temp_s0_2) + 0x18))) + 0xFF)) >> 8);
      *((u16 *) (inline_fn(&D_8007DC30) + 0x3FA)) = (u16) ((*((u16 *) (inline_fn(&D_8007DC30) + 0x3FA))) + (*((u16 *) (inline_fn(temp_s0_2) + 0x38))));
      *((u16 *) (inline_fn(&D_8007DC30) + 0x3F8)) = (u16) ((*((u16 *) (inline_fn(&D_8007DC30) + 0x3F8))) + 1);
      if (((*((u16 *) (inline_fn(temp_s0_2) + 0x20))) == 0x3531) && ((*((s32 *) (inline_fn(temp_s0_2) + 0x1C))) == 0x4E534445))
      {
        *((s8 *) (inline_fn(temp_s0_2) + 0x3B)) = (s8) temp_s2;
        *((u8 *) (inline_fn(&D_8007DC30) + 0x3E8)) = (u8) ((*((u8 *) (inline_fn(&D_8007DC30) + 0x3E8))) + 1);
        block_17:
        ;

        ;
        ;
      }
      temp_v1_2 = (*((u8 *) (inline_fn(&D_8007DC30) + 0x3EB))) + 1;
      *((u8 *) (inline_fn(&D_8007DC30) + 0x3EB)) = temp_v1_2;
      *((u8 *) (inline_fn(&D_8007DC10) + 5)) = temp_v1_2;
      do { *((void **) (inline_fn(&D_8007DC10) + 0x14)) = (void *) (((temp_v1_2 & 0xFF) * 0x3C) + (((u8 *) (&D_8007DC30)) + 0x38));
      if (((u32) (temp_v1_2 & 0xFF)) >= 0x10U)
      {
        *((s32 *) (inline_fn(&D_8007DC30) + 0x3E0)) = 2;
        *((s32 *) (inline_fn(&D_8007DC10) + 0)) = 2;
        *((void **) (inline_fn(&D_8007DC10) + 0x10)) = (void *) (((u8 *) (&D_8007DC30)) + 0x400);
      } } while (0);
      func_80116EB0(&D_8005901C, &D_80046380, 1);
      return 1;
    }
      return __repair_phase_var_v0;

    case 0:
      if (__repair_phase_temp_v1 != 0)
    {
      return __repair_phase_temp_v1;
    }
      *((s32 *) (inline_fn(&D_8007DC30) + 0x3E0)) = 0;
      *((s32 *) (inline_fn(&D_8007DC10) + 0)) = 0;
      *((u8 *) (inline_fn(&D_8007DC10) + 5)) = (u8) (*((u8 *) (inline_fn(&D_8007DC30) + 0x3EB)));
      *((void **) (inline_fn(&D_8007DC10) + 0x14)) = (void *) ((((*((u8 *) (inline_fn(&D_8007DC30) + 0x3EB))) & 0xFF) * 0x3C) + (((u8 *) (&D_8007DC30)) + 0x38));
      func_80116EB0(&D_8005901C, &D_80046380, 1);
      return 1;

    case 2:
      temp_v1 = __repair_phase_temp_v1;
      if (__repair_phase_temp_v1 == 0)
    {
      temp_v1 = *((s32 *) (inline_fn(&D_8007DC30) + 0x400));
      *((s32 *) (inline_fn(&D_8007DC30) + 0x3E0)) = 3;
      if (temp_v1 < 0)
      {
        temp_v1 += 0xFF;
      }
      *((s16 *) (inline_fn(&D_8007DC30) + 0x3FC)) = (s16) (temp_v1 >> 8);
      *((s8 *) (inline_fn(&D_8007DC30) + 0x3EA)) = func_802DA654();
      case 3:
        temp_v1 = 0;

    }
      return temp_v1;

    default:
      return 1;

  }

}

