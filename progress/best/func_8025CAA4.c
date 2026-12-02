s32 func_8025BF90(s32);
s32 func_8025C8FC();
s32 func_8026E2F4(s32);
s32 func_802D0850(s32 *);
s32 func_802D0B28(s32, s8, s32);
extern u8 D_209890[];
extern s32 D_20A0B0;
extern void *D_8005E9EC;
extern void *D_8005E9F0;
extern s32 D_8005EA14;
extern s32 D_80074BB0;
extern s32 D_80074F70;
extern s32 D_80075568;
extern s32 D_80075F20;
extern s8 D_8007DB78;
extern s32 jtbl_20A0D0;
struct __rows_D_209890_34
{
  struct 
  {
    char p0[0x7];
    u8 m7;
    char p8[0x2c];
  } e[1];
};
inline static s8 *inline_fn()
{
  return (s8 *) (&D_80075568);
}

inline static s8 *inline_fn2()
{
  return (s8 *) (&D_80075F20);
}

inline static s8 *inline_fn23(void *arg0)
{
  return (s8 *) arg0;
}

s32 *func_8025CAA4(void)
{
  void *p8005E9EC;
  s32 *var_v0;
  s32 temp_v1;
  u8 temp_v0;
  s8 *temp2;
  func_802D0850(&D_20A0B0);
  D_80074BB0 = (s32) D_8007DB78;
  if (func_8026E2F4(0x20) != 0)
  {
    if (D_80074BB0 != 1)
    {
      if (D_80074BB0 < 2)
      {
        var_v0 = (s32 *) 0x80070000;
        if (D_80074BB0 != 0)
        {
          temp_v1 = *var_v0;
        }
        else
        {
          s32 var_v0_2_a1;
          var_v0_2_a1 = 0x10;
          D_80074BB0 = var_v0_2_a1;
          goto block_12;
        }
      }
      else
        if (D_80074BB0 != 2)
      {
        var_v0 = (s32 *) 0x80070000;
        if (D_80074BB0 != 3)
        {
          temp_v1 = *var_v0;
        }
        else
        {
          s32 var_v0_2_a2;
          var_v0_2_a2 = 0x13;
          D_80074BB0 = var_v0_2_a2;
          goto block_12;
        }
      }
      else
      {
        s32 var_v0_2_a3;
        var_v0_2_a3 = 0x12;
        D_80074BB0 = var_v0_2_a3;
        goto block_12;
      }
    }
    else
    {
      s32 var_v0_2_a4;
      var_v0_2_a4 = 0x11;
      D_80074BB0 = var_v0_2_a4;
      block_12:
      goto block_13;

    }
  }
  else
  {
    block_13:
    temp_v1 = *(&D_80074BB0);

  }
  if (((u32) temp_v1) < 0x15U)
  {
    return *((s32 *) ((temp_v1 * 4) + (&jtbl_20A0D0)));
  }
  func_8025BF90(D_80074BB0);
  temp2 = inline_fn23(&D_80075F20);
  if ((*((u8 *) (temp2 + 2))) == 0)
  {
    s8 *temp;
    temp = inline_fn();
    temp_v0 = ((struct __rows_D_209890_34 *) D_209890)->e[D_80074BB0].m7;
    *((u8 *) (temp + 0x71)) = temp_v0;
    func_802D0B28(D_8005EA14, (s8) temp_v0, 1);
    *((f32 *) (inline_fn() + 0x24)) = (f32) (*((f32 *) (inline_fn23(D_8005E9F0) + 0x24)));
    *((f32 *) (inline_fn() + 0x28)) = (f32) (*((f32 *) (inline_fn23(D_8005E9F0) + 0x28)));
    *((f32 *) (inline_fn() + 0x20)) = 0.0f;
    *((f32 *) (inline_fn() + 0x2C)) = (f32) (*((f32 *) (inline_fn23(D_8005E9F0) + 0x2C)));
    *((f32 *) (inline_fn() + 0x18)) = 0.0f;
    *((f32 *) (inline_fn() + 0x1C)) = (f32) (*((f32 *) (inline_fn23(D_8005E9F0) + 0x30)));
  }
  else
  {
    *((u8 *) (inline_fn() + 0x71)) = (u8) (*((u8 *) (inline_fn2() + 3)));
    func_802D0B28(D_8005EA14, (s8) (*((u8 *) (inline_fn2() + 3))), 1);
    p8005E9EC = D_8005E9EC;
    *((f32 *) (inline_fn() + 0x24)) = (f32) (((f32) (*((s16 *) (inline_fn2() + 4)))) + (*((f32 *) (inline_fn23(p8005E9EC) + 0x24))));
    do
    {
      p8005E9EC = D_8005E9EC;
      *((f32 *) (inline_fn() + 0x28)) = (f32) (((f32) (*((s16 *) (inline_fn23(&D_80075F20) + 6)))) + (*((f32 *) (inline_fn23(p8005E9EC) + 0x28))));
    }
    while (0);
    *((f32 *) (inline_fn() + 0x20)) = 0.0f;
    *((f32 *) (inline_fn() + 0x1C)) = (f32) (*((f32 *) (inline_fn23(&D_80075F20) + 0xC)));
    *((f32 *) (inline_fn() + 0x18)) = 0.0f;
    p8005E9EC = D_8005E9EC;
    *((f32 *) (inline_fn() + 0x2C)) = (f32) (((f32) (*((s16 *) (inline_fn23(&D_80075F20) + 8)))) + (*((f32 *) (inline_fn23(p8005E9EC) + 0x2C))));
  }
  func_8025C8FC();
  *((f32 *) (inline_fn23(&D_80074F70) + 0)) = (f32) (*((f32 *) (inline_fn() + 0x24)));
  *((f32 *) (inline_fn23(&D_80074F70) + 4)) = (f32) (*((f32 *) (inline_fn() + 0x28)));
  *((f32 *) (inline_fn23(&D_80074F70) + 8)) = (f32) (*((f32 *) (inline_fn() + 0x2C)));
  return &D_80075568;
}

