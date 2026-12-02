extern int D_8002D200;
extern int D_8002D204;
extern int D_80052774;
extern unsigned short D_8006A4E0;
extern unsigned short D_8006A4E2;
extern unsigned short D_8006A4DC;
s32 func_801186D0();
s32 func_8011BFB0();
s32 func_8021F8CC();
s32 func_80221CE8(s32 *, s32 *, s32, s32, s32, s32, f32, f32);
s32 func_802DB2C4();
extern char D_100F80[];
extern char D_20B078[];
extern char D_20B210[];
extern char D_20B280[];
extern s32 D_8002C11C;
extern char D_80030630[];
extern char D_80030BD4[];
extern char D_80030BEC[];
extern char D_80030C04[];
extern char D_80030C1C[];
extern char D_80052770[];
extern s32 D_800590B0;
extern char D_8006A4D0[];
extern s32 D_80074C20;
extern u8 D_80074C32;
extern u8 D_80074C33;
extern u8 D_80074C34;
extern u8 D_80074C35;
extern u8 D_80074C36;
extern s32 D_80074C40;
extern char D_8007DB78[];
extern u8 D_8007DC06;
inline static char *inline_fn(u8 arg0, char *arg1)
{
  return arg0 + arg1;
}

void func_8025E214(void)
{
  s32 __repair_entry_var_t0;
  u8 sp40[4];
  char sp48[0x100];
  s32 *var_a0;
  s32 *var_a0_2;
  u8 inline_fn_arg0;
  u8 inline_fn_arg0_;
  u8 inline_fn_arg0__;
  s32 var_a3;
  f32 temp_fv0;
  f32 temp_fv0_2;
  f32 temp_fv0f;
  f32 temp_fv1;
  f64 var_fv0f;
  f64 var_fv0f_2;
  s32 temp_a3;
  s16 temp_a3_byte;
  s16 temp_v0_2;
  s32 *temp_v1;
  s32 temp_a0_3;
  s32 temp_a0_4;
  s32 temp_a1;
  s32 temp_a2;
  s32 temp_s0;
  s32 temp_s0_2;
  s32 temp_s1;
  s32 temp_s1_2;
  s32 var_a1;
  s32 var_a1_2;
  s32 var_s2;
  s32 var_s3;
  s32 var_s4;
  s32 var_s6;
  s32 var_s7;
  s32 var_t0;
  u8 temp_a0;
  u8 temp_v0;
  u8 temp_v1_2;
  u8 temp_v1_4;
  void *temp_a0_2;
  void *temp_v1_3;
  void *var_s1;
  func_8021F8CC((f32) 0, (f32) 0, &D_8002C11C, 0, 0, *((f32 *) (&D_8002D200)), D_8002D204, 0x140, 0xF0, D_8002C11C + 0x200, D_8002C11C, 0, 1, 0xFF, 0xFF, 0xFF, 0xFF);
  temp_v0 = D_80074C33 + 1;
  D_80074C33 = temp_v0;
  if (((u32) (temp_v0 & 0xFF)) >= 0xCU)
  {
    D_80074C33 = 0;
  }
  temp_a0 = *((u8 *) (((char *) inline_fn(D_80074C36 << 5, D_80030630)) + 3));
  var_a3 = D_80074C35 * 0x1B; temp_a1 = var_a3 + 0x1A;
  if (temp_a0 & 8)
  {
    if (temp_a0 & D_80074C32)
    {
      sp40[2] = 0xFF;
      sp40[1] = 0xFF;
      sp40[0] = 0xFF;
    }
    else
    {
      goto block_6;
    }
  }
  else
  {
    block_6:
    sp40[0] = 0xFF;

    sp40[2] = 0;
    sp40[1] = 0;
  }
  temp_v1 = (((((u8) D_80074C33) >> 2) + 0x1A) * 4) + D_80074C20;
  func_8021F8CC((f32) ((D_80074C34 * 0x1F) + 0x56), (f32) temp_a1, (s32 *) temp_a0, temp_a1, 0, 0, D_8002D200, D_8002D204, 0x20, 0x18, (*temp_v1) + 0x20, *temp_v1, 0, 0, (s32) sp40[0], (s32) sp40[1], (s32) sp40[2], 0xFF);
  inline_fn_arg0 = D_80074C36 << 5;
  temp_a0_2 = inline_fn_arg0 + D_80030630;
  temp_a0 = *((u8 *) (((char *) temp_a0_2) + 3));
  if ((temp_a0 & 8) && (temp_a0 & D_80074C32))
  {
    var_a3 = 0;
    sp40[3] = 0xFF;
    sp40[2] = 0xFF;
    sp40[1] = 0xFF;
    sp40[0] = 0xFF;
    if ((D_800590B0 == 0) && ((*((s16 *) (((char *) temp_a0_2) + 4))) != 2))
    {
      temp_a0_3 = D_80074C40 + D_80052774;
      var_fv0f = (f64) temp_a0_3;
      D_80074C40 = temp_a0_3;
      if (temp_a0_3 < 0)
      {
        var_fv0f = ((f64) temp_a0_3) + (*((f64 *) 0x20B290));
      }
      temp_fv1 = *((f32 *) 0x20B298);
      if (temp_fv1 <= ((f32) var_fv0f))
      {
        var_fv0f_2 = (f64) temp_a0_3;
        if (temp_a0_3 < 0)
        {
          var_fv0f_2 = ((f64) temp_a0_3) + (*((f64 *) 0x20B2A0));
        }
        temp_fv0 = ((f32) var_fv0f_2) - temp_fv1;
        temp_fv0f = *((f32 *) 0x20B2A8);
        if (temp_fv0f > temp_fv0)
        {
          D_80074C40 = (s32) temp_fv0;
        }
        else
        {
          D_80074C40 = ((s32) (temp_fv0 - temp_fv0f)) | 0x80000000;
        }
      }
    }
    else
    {
      D_80074C40 = 0;
    }
    temp_a0_4 = D_80074C40 / 180;
    if (temp_a0_4 == 0)
    {
      temp_a2 = D_80074C36 << 5;
      inline_fn_arg0_ = temp_a2;
      temp_v1_3 = inline_fn_arg0_ + D_80030630;
      temp_a3 = *((s16 *) (((char *) temp_v1_3) + 6));
      temp_a3_byte = temp_a3;
      if (temp_a3 != (-1))
      {
        func_801186D0(sp48, D_20B078, *((s32 *) (((char *) inline_fn((D_8007DC06 * 4) + temp_a2, D_80030630)) + 8)), (s32) temp_a3);
        var_a3 = 0xCD;
      }
      else
      {
        if (((*((s16 *) (((char *) temp_v1_3) + 0))) == 7) && (D_80074C32 == 2))
        {
          var_a1 = *((s32 *) (((u8 *) D_80030BD4) + (D_8007DC06 * 4)));
        }
        else
        {
          var_a1 = *((s32 *) (((char *) inline_fn((D_8007DC06 * 4) + temp_a2, D_80030630)) + 8));
        }
        func_8011BFB0(sp48, var_a1, temp_a2, temp_a3_byte);
        var_a3 = 0xCD;
      }
      block_37:
      var_a0 = D_100F80;

      block_38:
      var_a0_2 = var_a0;

    }
    else
    {
      if (temp_a0_4 != 1)
      {
        var_a0 = (s32 *) 0x100000;
        goto block_38;
      }
      temp_v0_2 = *((s16 *) (((char *) inline_fn(D_80074C36 << 5, D_80030630)) + 4));
      if (temp_v0_2 == 0)
      {
        temp_s1 = func_802DB2C4(D_8006A4E0);
        temp_s0_2 = func_802DB2C4(D_8006A4E2);
        func_801186D0(sp48, D_20B210, temp_s1, temp_s0_2, *((s32 *) (((u8 *) D_80030BEC) + ((*((u8 *) (((u8 *) D_8007DB78) + 0x8E))) * 4))), func_802DB2C4(D_8006A4DC), *((s32 *) (((u8 *) D_80030C04) + ((*((u8 *) (((u8 *) D_8007DB78) + 0x8E))) * 4))));
        var_a3 = 0xC8;
        goto block_37;
      }
      else
        if (temp_v0_2 != temp_a0_4)
      {
        var_a0_2 = D_100F80;
      }
      else
      {
        temp_s1 = func_802DB2C4(D_8006A4E0);
        temp_s0 = func_802DB2C4(D_8006A4E2);
        func_801186D0(sp48, D_20B280, temp_s1, temp_s0, func_802DB2C4(D_8006A4DC), *((s32 *) (((u8 *) D_80030C1C) + (D_8007DC06 * 4))));
        var_a3 = 0xCD;
        goto block_37;
      }
    }
    temp_fv0_2 = *((f32 *) 0x20B2AC);
    func_80221CE8(var_a0_2, sp48, 0, var_a3, 1, *((s32 *) ((u8 *) sp40)), temp_fv0_2, temp_fv0_2);
  }
  var_s6 = 0;
  var_s4 = 0;
  var_s7 = 0;
  for (;;)
  {
  var_s3 = 0;

  inline_fn_arg0__ = var_s4 << 5;
  var_s1 = inline_fn_arg0__ + D_80030630;
  var_s2 = 0;
  loop_42:
  if (var_s4 < 0x1E)
  {
    if ((*((s16 *) (((char *) var_s1) + 0))) != (-1))
    {
      temp_v1_4 = *((u8 *) (((char *) var_s1) + 3));
      if (temp_v1_4 & 0x38)
      {
        __repair_entry_var_t0 = var_t0;
        var_t0 = 0x28;
        if (temp_v1_4 & 0x10)
        {
          var_a1_2 = 0x5F;
          goto block_50;
        }
        var_t0 = 0x101;
        if (temp_v1_4 & 0x20)
        {
          var_a1_2 = 0x5F;
          goto block_50;
        }
        var_t0 = var_s2 + 0x56;
        var_a1_2 = var_s6 + 0x1A;
        if (temp_v1_4 & D_80074C32)
        {
          block_50:
          sp40[2] = 0xFF;

          sp40[3] = 0xFF;
          sp40[1] = 0xFF;
          sp40[0] = 0xFF;
        }
        else
        {
          sp40[2] = 0x96;
          sp40[1] = 0x96;
          sp40[0] = 0x96;
          sp40[3] = 0x80;
        }
        do
        {
          func_8021F8CC((f32) __repair_entry_var_t0, (f32) var_a1_2, (s32 *) var_a1_2, 0, 0, D_8002D200, D_8002D204, 0x20, 0x18, (*((s32 *) (((u8 *) D_80074C20) + ((*((u8 *) (((char *) var_s1) + 2))) * 4)))) + 0x20, *((s32 *) (((u8 *) D_80074C20) + ((*((u8 *) (((char *) var_s1) + 2))) * 4))), 0, 0, (s32) sp40[0], (s32) sp40[1], (s32) sp40[2], (s32) sp40[3]);
        }
        while (0);
      }
    }
    var_s2 += 0x1F;
    var_s3 += 1;
    var_s1 += 0x20;
    var_s4 += 1;
    if (var_s3 >= 5)
    {
      var_s7 += 1;
      var_s6 += 0x1B;
      if (var_s7 < 6)
      {
        continue;
      }
    }
    else
    {
      goto loop_42;
    }
  }
  break;
  }

}

