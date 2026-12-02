s32 func_802214F8();
u8 *func_80228CA0();
s32 func_8022DDD0();
s32 func_8022DEA0();
s32 func_8022F360();
s32 func_8022FE7C();
extern s32 D_2286E8;
extern u16 D_8002C112;
extern s8 D_8002C1BC;
extern u8 D_8002D180[];
extern s32 *D_80052778;
extern u8 D_80059670[];
extern f32 D_80074BC0;
extern s32 D_8007BF58;
inline static u8 *inline_fn(u8 **arg0)
{
  return *arg0;
}

void func_80228CE0(void)
{
  u8 *base_D_80059670 = D_80059670;
  char sp20[0x108];
  f32 temp_fv0;
  f32 var_fs0;
  s32 var_s0;
  u8 **temp_s0;
  char *var_s1;
  var_s1 = inline_fn((u8 **) (base_D_80059670 + 4));
  temp_fv0 = (*((f32 *) (base_D_80059670 + 8))) - (D_80074BC0 * (*((f32 *) 0x201440)));
  *((f32 *) (base_D_80059670 + 8)) = temp_fv0;
  var_fs0 = temp_fv0 + (*((f32 *) (base_D_80059670 + 0xC)));
  if ((*((u8 *) var_s1)) == 0)
  {
    if ((*((u8 *) (base_D_80059670 + 0x10))) != 0)
    {
      if (!(func_8022DEA0(0) & 0xFF))
      {
        func_8022F360();
        if (D_8007BF58 != 0)
        {
          func_8022FE7C(D_8007BF58);
          D_8007BF58 = 0;
        }
        D_8002C1BC = 1;
        D_80052778 = &D_2286E8;
      }
    }
    else
    {
      func_8022DDD0(0, 0xF0, 0, 0, 0);
      *((u8 *) (base_D_80059670 + 0x10)) = 1U;
    }
  }
  loop_0:
  {
    {
      if ((*((u8 *) (((s8 *) var_s1) + 0))) == 0x2F)
      {
        if ((*((u8 *) (((s8 *) var_s1) + 1))) == 0x66)
        {
          var_s0 = 3;
          var_s1 += 2;
        }
      }
      else
      {
        var_s0 = 0;
      }
      var_s1 = func_80228CA0(sp20, var_s1);
      temp_s0 = (var_s0 * 4) + D_8002D180;
      func_802214F8(inline_fn(temp_s0), sp20, (s16) ((s32) var_fs0), 0xFF, 0xFF, 0xFF, 0xFF);
      var_fs0 += (f32) ((*((s32 *) inline_fn(temp_s0))) & 0x7F);
      if (var_fs0 <= 0.0f)
      {
        *((u8 **) (base_D_80059670 + 4)) = var_s1;
        *((f32 *) (base_D_80059670 + 0xC)) = (f32) ((*((f32 *) (base_D_80059670 + 0xC))) + ((f32) ((*((s32 *) (*temp_s0))) & 0x7F)));
      }
    }
  }

  if (var_fs0 < ((f32) D_8002C112))
  {
    goto loop_0;
  }
}

