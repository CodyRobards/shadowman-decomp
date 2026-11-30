s32 func_80109318();
s32 func_80109A78(s32);
s32 func_8023B094(void *, s32 *);
s32 func_8025D79C(s32);
extern s32 D_2038E4;
extern s32 D_2038FC;
extern u32 D_8002D4B4;
extern s32 D_80052770;
extern void *D_8005EA2C;
extern s32 D_80072C3C;
extern void *D_80075558;
extern s32 D_80075568;
extern s32 D_8007558C;
extern s32 D_8007BDB8;
inline static s8 *inline_fn(void *arg0)
{
  return (s8 *) arg0;
}

void func_80259AB8(void *arg0)
{
  typeof(D_8002D4B4) mode;
  s32 sp10;
  s32 sp14;
  s32 sp18;
  s32 sp1C;
  s32 sp20;
  s32 sp24;
  s32 sp28;
  s32 sp2C;
  s32 sp30;
  s32 sp34;
  s32 sp38;
  s32 sp3C;
  s32 *temp_s0;
  s32 var_a0;
  f32 temp_fv0;
  f32 temp_fv0_2;
  f32 temp_fv0_3;
  f32 temp_fv0f;
  f32 temp_fv0f_2;
  s16 temp_a0;
  s32 temp_v0;
  s32 *temp_a1;
  s32 temp_a0_2;
  s32 temp_t0;
  s32 temp_v0_2;
  s32 temp_v1;
  s32 temp_v1_2;
  s32 temp_v1_3;
  void *temp_a3;
  void *temp_s1;
  sp10 = *((s32 *) (inline_fn(&D_2038E4) + 0));
  sp14 = *((s32 *) (inline_fn(&D_2038E4) + 4));
  sp18 = *((s32 *) (inline_fn(&D_2038E4) + 8));
  sp1C = *((s32 *) (((s8 *) (&D_2038E4)) + 0xC));
  sp20 = *((s32 *) (inline_fn(&D_2038E4) + 0x10));
  sp24 = *((s32 *) (((s8 *) (&D_2038E4)) + 0x14));
  sp28 = *((s32 *) (((s8 *) (&D_2038FC)) + 0));
  sp2C = *((s32 *) (((s8 *) (&D_2038FC)) + 4));
  sp30 = *((s32 *) (((s8 *) (&D_2038FC)) + 8));
  sp34 = *((s32 *) (((s8 *) (&D_2038FC)) + 0xC));
  sp38 = *((s32 *) (inline_fn(&D_2038FC) + 0x10));
  sp3C = *((s32 *) (((s8 *) (&D_2038FC)) + 0x14));
  temp_s1 = *((void **) (((s8 *) arg0) + 8));
  temp_a3 = *((void **) (inline_fn(temp_s1) + 0x6C));
  temp_t0 = *((s32 *) (inline_fn(temp_a3) + 0));
  temp_a1 = *((s32 **) (inline_fn(temp_s1) + 0x68));
  switch (temp_t0)
  {
    case 0x64:
      *((s32 *) (inline_fn(temp_a3) + 0)) = (s32) (*((s32 *) (inline_fn(temp_a3) + 0x10)));
      temp_fv0 = *((&sp10) + (((*((s32 *) (inline_fn(temp_a3) + 0xC))) * 4) + ((*((s32 *) (inline_fn(temp_a3) + 4))) << 3)));
      *((f32 *) (inline_fn(temp_s1) + 0x28)) = temp_fv0;
      *((f32 *) (inline_fn(temp_s1) + 0x5C)) = temp_fv0;
      *((u8 *) (inline_fn(temp_s1) + 0x71)) = (u8) (*((u8 *) (inline_fn((&sp28) + (((*((s32 *) (inline_fn(temp_a3) + 0xC))) * 4) + ((*((s32 *) (inline_fn(temp_a3) + 4))) * 8))) + 3)));
      temp_v1 = *((s32 *) (inline_fn(temp_a3) + 0));
      switch (temp_v1)
    {
      case 1:
        *temp_a1 = 4;
        break;

      case 3:
        D_80072C3C = 0;
        *temp_a1 = 0;
        break;

    }

      func_8023B094(temp_s1, temp_a1);
      return;

    case 0x0:
      temp_v0 = *((s16 *) (inline_fn(temp_s1) + 0x7A));
      *((s32 *) (inline_fn(temp_a3) + 0)) = 1;
      *((s32 *) (inline_fn(temp_a3) + 0xC)) = 0;
      *((s32 *) (inline_fn(temp_a3) + 4)) = (s32) temp_v0;
      *((s16 *) (inline_fn(temp_s1) + 0x7A)) = 0;
      *((f32 *) (inline_fn(temp_s1) + 0x28)) = *((f32 *) ((&sp10) + (temp_v0 * 8)));
      return;

    case 0x1:
      temp_a0 = *((s16 *) (inline_fn(temp_s1) + 0x7A));
      if (temp_a0 == 3)
    {
      do
      {
        do
        {
          mode = D_8002D4B4;
        }
        while (0);
      }
      while (0);
      if (mode != 2)
      {
        if (((u32) D_8002D4B4) < 3U)
        {
          if (D_8002D4B4 != temp_t0)
          {
            *((s16 *) (inline_fn(temp_s1) + 0x7A)) = 0;
            return;
          }
          *((s32 *) (inline_fn(temp_a3) + 0xC)) = 0;
          *((f32 *) (inline_fn(temp_s1) + 0x28)) = *((f32 *) ((&sp10) + ((*((s32 *) (inline_fn(temp_a3) + 4))) * 8)));
          goto block_27;
        }
        if (D_8002D4B4 != temp_a0)
        {
          if (D_8002D4B4 != 4)
          {
            *((s16 *) (inline_fn(temp_s1) + 0x7A)) = 0;
            return;
          }
          *((s32 *) (inline_fn(temp_a3) + 0xC)) = 0;
          goto block_30;
        }
        *((s32 *) (inline_fn(temp_a3) + 0xC)) = temp_t0;
        block_30:
        *((s32 *) (inline_fn(temp_a3) + 0)) = 2;

        func_80109318(0x15D, &D_8007558C, 0, temp_a3);
        goto block_31;
      }
      *((s32 *) (inline_fn(temp_a3) + 0xC)) = temp_t0;
      *((f32 *) (inline_fn(temp_s1) + 0x28)) = (f32) (*((f32 *) (inline_fn((&sp10) + ((*((s32 *) (inline_fn(temp_a3) + 4))) * 8)) + 4)));
      block_27:
      *((u8 *) (inline_fn(temp_s1) + 0x71)) = (u8) (*((u8 *) (inline_fn((&sp28) + (((*((s32 *) (inline_fn(temp_a3) + 0xC))) * 4) + ((*((s32 *) (inline_fn(temp_a3) + 4))) * 8))) + 3)));

      *temp_a1 = 4;
      block_31:
      *((s16 *) (inline_fn(temp_s1) + 0x7A)) = 0;

      return;
    }
      return;

    case 0x2:
      temp_v0_2 = *temp_a1;
      if (temp_v0_2 > 0)
    {
      *temp_a1 = temp_v0_2 - 1;
      return;
    }
      temp_fv0_2 = *((f32 *) (inline_fn(temp_s1) + 0x28));
      temp_fv0f = *((&sp10) + (((*((s32 *) (inline_fn(temp_a3) + 0xC))) * 4) + ((*((s32 *) (inline_fn(temp_a3) + 4))) * 8)));
      *((f32 *) (inline_fn(temp_s1) + 0x28)) = temp_fv0f;
      temp_fv0f_2 = temp_fv0f - temp_fv0_2;
      *((f32 *) (inline_fn(&D_80075568) + 0x28)) = (f32) ((*((f32 *) (inline_fn(&D_80075568) + 0x28))) + temp_fv0f_2);
      *((s32 *) (inline_fn(&D_8007BDB8) + 0)) = (s32) (*((s32 *) (inline_fn(&D_80075568) + 0x24)));
      *((f32 *) (inline_fn(&D_8007BDB8) + 4)) = (f32) (*((f32 *) (inline_fn(&D_80075568) + 0x28)));
      *((s32 *) (inline_fn(&D_8007BDB8) + 8)) = (s32) (*((s32 *) (inline_fn(&D_80075568) + 0x2C)));
      temp_fv0_3 = (*((f32 *) (inline_fn(D_8005EA2C) + 0x10))) + temp_fv0f_2;
      *((f32 *) (inline_fn(D_8005EA2C) + 0x10)) = temp_fv0_3;
      *((f32 *) (inline_fn(D_8005EA2C) + 4)) = temp_fv0_3;
      *((f32 *) (inline_fn(D_80075558) + 0xE8)) = (f32) ((*((f32 *) (inline_fn(D_80075558) + 0xE8))) + temp_fv0f_2);
      *((s32 *) (inline_fn(temp_a3) + 0)) = 3;
      *((s32 *) (inline_fn(temp_a3) + 8)) = 0x15E;
      *((u8 *) (inline_fn(&D_80075568) + 0x71)) = (u8) (*((u8 *) (inline_fn((&sp28) + (((*((s32 *) (inline_fn(temp_a3) + 0xC))) * 4) + ((*((s32 *) (inline_fn(temp_a3) + 4))) * 8))) + 3)));
      *((u8 *) (inline_fn(temp_s1) + 0x71)) = (u8) (*((u8 *) (inline_fn((&sp28) + (((*((s32 *) (inline_fn(temp_a3) + 0xC))) * 4) + ((*((s32 *) (inline_fn(temp_a3) + 4))) * 8))) + 3)));
      temp_s0 = (&D_80075568) + 0x24;
      func_8025D79C(*((&sp28) + (((*((s32 *) (inline_fn(temp_a3) + 0xC))) * 4) + ((*((s32 *) (inline_fn(temp_a3) + 4))) * 8))));
      func_80109318(0x162, temp_s0, 0);
      D_80072C3C = func_80109318(0x160, temp_s0, 1);
      return;

    case 0x3:
      temp_v1_2 = *((s32 *) (inline_fn(temp_a3) + 8));
      if (temp_v1_2 > 0)
    {
      temp_a0_2 = temp_v1_2 - (*((s32 *) (inline_fn(&D_80052770) + 4)));
      *((s32 *) (inline_fn(temp_a3) + 8)) = temp_a0_2;
      if ((temp_v1_2 >= 0x15) && (temp_a0_2 < 0x15))
      {
        func_80109A78(D_80072C3C);
        var_a0 = 0x163;
        block_45:
        func_80109318(var_a0, &D_8007558C, 0);

      }
      else
        if (D_80072C3C == 0)
      {
        D_80072C3C = func_80109318(0x160, &D_8007558C, 1, temp_a3);
        return;
      }
    }
    else
    {
      *((s32 *) (inline_fn(temp_a3) + 0)) = 4;
      return;
    }
      break;

    case 0x4:
      temp_v1_3 = *temp_a1;
      if (temp_v1_3 < 4)
    {
      *temp_a1 = temp_v1_3 + 1;
      return;
    }
      var_a0 = 0x161;
      *((s16 *) (inline_fn(temp_s1) + 0x7A)) = 0;
      *((s32 *) (inline_fn(temp_a3) + 0)) = 1;
      goto block_45;

  }

}

