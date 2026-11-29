s32 func_80113AD0();
s32 func_8011BA20();
f32 func_8022EBE8();
f32 func_8022EC3C(f32);
s32 func_8023E724();
s32 func_8029ACC8(s32, s32, s32 *, f32 *, f32 *, f32 *, f32, f32);
s32 func_8029CFA0(s32 *, f32 *, f32, f32);
s32 func_802A6548();
s32 func_802B7394();
s32 func_802BA2B0();
extern s32 D_212078;
extern void *D_8007AFF8;
extern s32 D_8007DB88;
void func_802B7A44(void *arg0, void *arg1, s32 *arg2)
{
  s32 __repair_entry_j;
  f32 sp20[3];
  char sp30[0x10];
  char sp40[0x10];
  f32 sp50[3];
  f32 sp60[3];
  void *temp_v0;
  void *temp_s5;
  f32 fs0;
  f32 fs1;
  s32 i;
  s32 j;
  s32 j_b3;
  s32 n;
  s32 __repair_phase_n;
  temp_v0 = *((void **) (((u8 *) arg0) + 0x20));
  if (temp_v0 != NULL)
  {
    if ((*((s32 *) temp_v0)) == 0)
    {
      func_8011BA20(sp30, 0, 0xC);
      func_8011BA20(sp50, 0, 0xC);
      func_8011BA20(sp60, 0, 0xC);
      temp_s5 = *((void **) (((u8 *) arg1) + 0x10C));
      if (temp_s5 == NULL)
      {
        f32 lim = *((f32 *) 0x217D10);
        unsigned short cnt = (*((u16 *) ((((u8 *) D_212078) + ((*((u8 *) (((u8 *) arg1) + 0x40))) * 0x6C)) + 0x46))) / 12;
        n = 0;
        if (cnt < 13)
        {
          lim = (f32) cnt;
        }
        do {
        loop_goto_1:
        if (((f32) n) < lim)
        {
          sp20[0] = func_8022EBE8();
          sp20[1] = func_8022EC3C(*((f32 *) 0x217D28)) + (*((f32 *) 0x217D2C));
          sp20[2] = func_8022EBE8();
          sp50[0] = func_8022EC3C(*((f32 *) 0x217D18));
          sp50[1] = func_8022EC3C(*((f32 *) 0x217D18));
          sp50[2] = func_8022EC3C(*((f32 *) 0x217D18));
          sp60[0] = func_8022EBE8();
          sp60[1] = func_8022EBE8();
          sp60[2] = func_8022EBE8();
          i = func_80113AD0() % 3;
          n += 1;
          fs0 = func_8022EC3C(*((f32 *) 0x217D30)) + (*((f32 *) 0x217D34));
          func_8029ACC8(0xD, i, arg2, sp20, sp50, sp60, fs0, (f32) ((func_80113AD0() % 50) + 0x64));
          goto loop_goto_1;
        }
        } while (0);

      }
      else
      {
        f32 v = ((f32) (*((u16 *) ((((u8 *) D_212078) + ((*((u8 *) (((u8 *) arg1) + 0x40))) * 0x6C)) + 0x46)))) * (*((f32 *) 0x217D38));
        if (v < (*((f32 *) 0x217D3C)))
        {
          v = *((f32 *) 0x217D3C);
        }
        if ((*((f32 *) 0x217D40)) <= v)
        {
          j = (s32) (v - (*((f32 *) 0x217D40)));
        }
        else
        {
          j = (s32) v;
        }
        __repair_phase_n = *((s16 *) (((u8 *) temp_s5) + 0x3E));
        if (__repair_phase_n != 0)
        {
          j = (s32) (((u32) j) / ((u32) __repair_phase_n));
        }
        if (j == 0)
        {
          j = 1;
        }
        i = 2;
        if (((u32) j) < 3U)
        {
          i = j;
        }
        /*__repair_loop_weight*/do { j_b3 = 0; } while (0);
        do {
        loop_goto_2:
        if (j_b3 < (*((s16 *) (((u8 *) temp_s5) + 0x3E))))
        {
          __repair_entry_j = j_b3;
          for (n = 0; n < i; n++)
          {
            func_8023E724(temp_s5, __repair_entry_j, sp30, sp40);
            sp20[0] = func_8022EBE8();
            sp20[1] = func_8022EC3C(*((f32 *) 0x217D4C)) + (*((f32 *) 0x217D50));
            sp20[2] = func_8022EBE8();
            sp50[0] = (f32) (func_80113AD0() % 360);
            sp50[1] = (f32) (func_80113AD0() % 360);
            sp50[2] = (f32) (func_80113AD0() % 360);
            sp60[0] = func_8022EBE8();
            sp60[1] = func_8022EBE8();
            sp60[2] = func_8022EBE8();
            i = func_80113AD0() % 3;
            fs0 = func_8022EC3C(*((f32 *) 0x217D54)) + (*((f32 *) 0x217D58));
            func_8029ACC8(0xD, i, sp40, sp20, sp50, sp60, fs0, (f32) ((func_80113AD0() % 50) + 0x64));
          }

          sp20[2] = 0.0f;
          sp20[1] = 0.0f;
          sp20[0] = 0.0f;
          sp20[1] = func_8022EC3C(*((f32 *) 0x217D5C)) + (*((f32 *) 0x217D60));
          fs1 = func_8022EC3C(*((f32 *) 0x217D64)) + (*((f32 *) 0x217D68));
          func_8029CFA0(sp40, sp20, fs1, func_8022EC3C(*((f32 *) 0x217D6C)) + (*((f32 *) 0x217D70)));
          j_b3++;
          goto loop_goto_2;
        }
        } while (0);

      }
      func_802A6548(((u8 *) arg2) + 0x24, 0x28);
      *((s32 *) temp_v0) = (*((s32 *) temp_v0)) + 1;
    }
    if (((*((s32 *) temp_v0)) == 1) && ((*((f32 *) (((u8 *) temp_v0) + 4))) < (*((f32 *) 0x217D84))))
    {
      D_8007AFF8 = arg1;
      *((s32 *) (((u8 *) arg1) + 0x44)) |= 0x10;
      *((s32 *) temp_v0) = (*((s32 *) temp_v0)) + 1;
    }
    do
    {
      if ((*((f32 *) (((u8 *) temp_v0) + 4))) <= 0.0f)
      {
        func_802B7394(arg0, 0);
      }
      if ((*((f32 *) (((u8 *) temp_v0) + 4))) > 0.0f)
      {
        *((f32 *) (((u8 *) temp_v0) + 4)) = (*((f32 *) (((u8 *) temp_v0) + 4))) - ((f32) D_8007DB88);
      }
    }
    while (0);
  }
  else
  {
    func_802BA2B0(4, *((s32 *) (((u8 *) arg0) + 0)), *((s32 *) (((u8 *) arg0) + 8)));
  }
}

