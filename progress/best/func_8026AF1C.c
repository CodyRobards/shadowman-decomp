s32 func_8026B618();
s32 func_8026B718();
s8 func_8026B72C();
s32 func_8026B744();
extern char D_200E6C[];
extern char D_8007DB78[];
struct __rows___base_D_8007DB78_4
{
  char pad[0x40];
  struct 
  {
    union 
    {
      f32 f32;
      s32 s32;
    } u0;
  } e[1];
};
inline static s8 *inline_fn(void *arg0, int arg1)
{
  return ((s8 *) arg0) + arg1;
}

void func_8026AF1C(s32 arg0)
{
  f32 temp_fv0;
  f32 temp_fv0f_3;
  s32 temp_a0;
  s8 var_a1;
  void *temp_a2;
  void *temp_s0;
  void *temp_v1;
  void *temp_v1_2;
  void *temp_v1_3;
  s32 temp;
  temp = (s32) D_8007DB78;
  temp_a2 = (void *) ((arg0 + (arg0 * 3)) + temp);
  temp_a0 = *((s32 *) inline_fn(temp_a2, 0x30));
  if (temp_a0 != (-1))
  {
    temp_s0 = D_200E6C[temp_a0] + ((*((u8 *) inline_fn((arg0 * 4) + D_8007DB78, 0x48))) * 0x38);
    *((f32 *) inline_fn(temp_a2, 0x40)) += (*((f32 *) inline_fn(temp_s0, 0x2C))) * (*((f32 *) inline_fn(D_8007DB78, 0x14)));
    if ((*((u8 *) inline_fn(temp_s0, 0x33))) != 0)
    {
      *((f32 *) inline_fn(temp_a2, 0x4C)) += *((f32 *) inline_fn(temp_s0, 0xC));
    }
    if ((*((u8 *) inline_fn(temp_s0, 0x34))) != 0)
    {
      if ((*((f32 *) inline_fn(temp_a2, 0x4C))) > (*((f32 *) inline_fn(temp_s0, 0x10))))
      {
        *((f32 *) inline_fn(temp_a2, 0x4C)) = *((f32 *) inline_fn(temp_s0, 0x10));
      }
    }
    if ((*((u8 *) inline_fn(temp_s0, 0x36))) != 0)
    {
      temp_v1 = (void *) ((arg0 * 4) + ((s32) D_8007DB78));
      *((f32 *) inline_fn(temp_v1, 0x54)) += *((f32 *) inline_fn(temp_s0, 0x20));
    }
    if ((*((u8 *) inline_fn(temp_s0, 0x37))) != 0)
    {
      temp_v1_2 = (void *) ((arg0 * 4) + ((s32) D_8007DB78));
      if ((*((f32 *) inline_fn(temp_v1_2, 0x54))) > (*((f32 *) inline_fn(temp_s0, 0x24))))
      {
        do
        {
          *((f32 *) inline_fn(temp_v1_2, 0x54)) = *((f32 *) inline_fn(temp_s0, 0x24));
        }
        while (0);
      }
    }
    temp_v1_3 = (void *) ((arg0 * 4) + ((s32) D_8007DB78));
    if ((*((f32 *) inline_fn(temp_v1_3, 0x54))) < 0.0f)
    {
      *((f32 *) inline_fn(temp_v1_3, 0x54)) = 0.0f;
    }
    if ((*((f32 *) inline_fn(temp_v1_3, 0x4C))) < 0.0f)
    {
      *((f32 *) inline_fn(temp_v1_3, 0x4C)) = 0.0f;
    }
    temp_fv0 = *((f32 *) inline_fn(temp_v1_3, 0x40));
    temp_fv0f_3 = *((f32 *) 0x20E310);
    if (temp_fv0f_3 > temp_fv0)
    {
      temp_a0 = (s32) temp_fv0;
    }
    else
    {
      temp_a0 = (s32) (temp_fv0 - temp_fv0f_3); temp_a0 = temp_a0 | 0x80000000;
    }
    if (((u32) (temp_a0 & 0xFF)) >= ((u8) (*((u8 *) inline_fn(temp_s0, 0)))))
    {
      if (((*((u8 *) inline_fn(temp_s0, 0x30))) != 1) && ((*((u8 *) inline_fn(temp_s0, 0x31))) != 1))
      {
        if (func_8026B744(arg0) == (-1))
        {
          var_a1 = func_8026B72C(arg0);
        }
        else
        {
          goto block_26;
        }
        func_8026B618(arg0, var_a1);
        func_8026B718(arg0, -1);
      }
      else
        if (func_8026B744(arg0) != (-1))
      {
        block_26:
        var_a1 = *((s8 *) inline_fn(arg0 + D_8007DB78, 0x4A));

        func_8026B618(arg0, var_a1);
        func_8026B718(arg0, -1);
      }
      if ((*((u8 *) inline_fn(temp_s0, 0x31))) == 1)
      {
        ((struct __rows___base_D_8007DB78_4 *) D_8007DB78)->e[arg0].u0.f32 = (f32) (*((f32 *) inline_fn(temp_s0, 0x28)));
        return;
      }
      ((struct __rows___base_D_8007DB78_4 *) D_8007DB78)->e[arg0].u0.s32 = 0;
    }
  }
}

