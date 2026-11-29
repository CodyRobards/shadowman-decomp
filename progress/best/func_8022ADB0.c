s32 func_80104980(s16, s32, s32, s32 *);
s32 func_80104BC0(s32, s16);
s32 func_802304E0(s32);
extern s32 D_8004AE18;
extern s32 D_800596A0;
extern s32 D_800596A4;
extern s32 D_800596A8;
inline static int inline_fn(s32 arg0, int arg1, s32 arg2)
{
  return arg2 + ((arg0 << 5) - arg1);
}

inline static int inline_fn2(s32 arg0, s32 arg1)
{
  return arg0 + arg1;
}

void *func_8022ADB0(s32 arg0, s16 arg1, void *arg2)
{
  s32 temp_v0_2;
  s32 temp_v0_3;
  s32 temp_v0_4;
  s32 temp_v0_5;
  s32 temp_v0_6;
  s32 temp_v0_7;
  s32 temp_v0_8;
  s32 temp_v0_9;
  s32 temp_v0_10;
  s32 temp_v0_11;
  s32 temp_v0_12;
  s32 temp_v0_13;
  s32 temp_v1;
  s32 temp_v1_2;
  s32 temp_v1_3;
  s32 temp_v1_4;
  s32 temp_v1_5;
  s32 temp_v1_6;
  s32 temp_v1_7;
  s32 var_a0;
  s32 var_a0_2;
  s32 var_a4;
  s32 var_a5;
  s32 var_a6;
  s32 var_t1;
  s8 *temp_v0;
  s8 *var_t0;
  s8 *var_a0_3;
  s8 *var_a1;
  s8 *var_a1_2;
  s8 *var_a2;
  s8 *var_a3;
  s8 *var_v1;
  s8 *var_v1_2;
  if ((arg0 == 0) || (arg1 == (-1)))
  {
    return NULL;
  }
  temp_v0 = (s8 *) func_802304E0(func_80104BC0(arg0, arg1));
  func_80104980(arg1, (s32) temp_v0, arg0, &D_8004AE18);
  var_t0 = temp_v0;
  var_a3 = var_t0 + 0xC;
  var_a4 = *((s32 *) (((char *) arg2) + 0xC));
  var_a5 = *((s32 *) (((char *) arg2) + 0x10));
  var_a6 = *((s32 *) (((char *) arg2) + 8));
  *((s32 *) (((char *) var_t0) + 8)) = (s32) var_a3;
  D_800596A4 = var_a4;
  temp_v1 = *((s32 *) (((char *) var_t0) + 4));
  D_800596A0 = var_a5;
  D_800596A8 = var_a6;
  if (temp_v1 != 0)
  {
    *((s32 *) (((char *) var_t0) + 4)) = inline_fn2((s32) var_t0, temp_v1);
  }
  var_t1 = 0;
  if ((*((s32 *) (((char *) var_t0) + 0))) > 0)
  {
    var_a2 = var_t0 + 0x18;
    if (1)
    {
      do
      {
        temp_v0_2 = *((s32 *) (((char *) var_a3) + 0));
        if (temp_v0_2 != 0)
        {
          *((s32 *) (((char *) var_a3) + 0)) = inline_fn2((s32) temp_v0, temp_v0_2);
        }
        temp_v0_3 = *((s32 *) ((((char *) var_a2) + (var_t1 * 0x28)) - 8));
        if (temp_v0_3 != 0)
        {
          *((s32 *) ((((char *) var_a2) + (var_t1 * 0x28)) - 8)) = inline_fn2((s32) temp_v0, temp_v0_3);
        }
        temp_v0_4 = *((s32 *) ((((char *) var_a2) + (var_t1 * 0x28)) - 4));
        if (temp_v0_4 != 0)
        {
          *((s32 *) ((((char *) var_a2) + (var_t1 * 0x28)) - 4)) = inline_fn2((s32) temp_v0, temp_v0_4);
        }
        temp_v0_5 = *((s32 *) ((((char *) var_a2) + (var_t1 * 0x28))));
        if (temp_v0_5 != 0)
        {
          *((s32 *) ((((char *) var_a2) + (var_t1 * 0x28)))) = inline_fn2((s32) temp_v0, temp_v0_5);
        }
        temp_v1_2 = *((s32 *) ((((char *) var_a2) + (var_t1 * 0x28)) + 0xC));
        if (temp_v1_2 != 0)
        {
          *((s32 *) ((((char *) var_a2) + (var_t1 * 0x28)) + 0xC)) = *((s32 *) (((char *) ((s8 *) ((temp_v1_2 * 4) + (*((s32 *) (((char *) arg2) + 4)))))) + (-4)));
        }
        temp_v1_3 = *((s32 *) ((((char *) var_a2) + (var_t1 * 0x28)) + 0x10));
        if (temp_v1_3 != 0)
        {
          *((s32 *) ((((char *) var_a2) + (var_t1 * 0x28)) + 0x10)) = *((s32 *) (((char *) ((s8 *) ((temp_v1_3 * 4) + (*((s32 *) (((char *) arg2) + 4)))))) + (-4)));
        }
        temp_v1_4 = *((s32 *) ((((char *) var_a2) + (var_t1 * 0x28)) + 0x14));
        if (temp_v1_4 != 0)
        {
          *((s32 *) ((((char *) var_a2) + (var_t1 * 0x28)) + 0x14)) = *((s32 *) (((char *) ((s8 *) inline_fn2(temp_v1_4 * 4, *((s32 *) (((char *) arg2) + 4))))) + (-4)));
        }
        temp_v1_5 = *((s32 *) ((((char *) var_a2) + (var_t1 * 0x28)) + 0x18));
        if (temp_v1_5 != 0)
        {
          *((s32 *) ((((char *) var_a2) + (var_t1 * 0x28)) + 0x18)) = *((s32 *) (((char *) ((s8 *) ((temp_v1_5 * 4) + (*((s32 *) (((char *) arg2) + 4)))))) + (-4)));
        }
        var_a1 = (s8 *) (*((s32 *) (((char *) var_a3) + 0)));
        var_a0 = 0;
        if (var_a1 != NULL)
        {
          do
          {
            var_v1 = var_a1;
            do
            {
              temp_v0_6 = *((s32 *) (((char *) var_v1) + 0));
              var_a0 += 1;
              if (temp_v0_6 != 0)
              {
                *((s32 *) (((char *) var_v1) + 0)) = ((s32) temp_v0) + temp_v0_6;
              }
              var_v1 += 4;
            }
            while (var_a0 < 6);
            temp_v0_7 = *((s32 *) (((char *) var_a1) + 0x24));
            if (temp_v0_7 != 0)
            {
              *((s32 *) (((char *) var_a1) + 0x24)) = inline_fn2((s32) temp_v0, temp_v0_7);
            }
            var_a1 = (s8 *) (*((s32 *) (((char *) var_a1) + 0x24)));
            var_a0 = 0;
          }
          while (var_a1 != NULL);
        }
        var_a1_2 = (s8 *) (*((s32 *) ((((char *) var_a2) + (var_t1 * 0x28)) - 8)));
        var_a0_2 = 0;
        if (var_a1_2 != NULL)
        {
          do
          {
            var_v1_2 = var_a1_2;
            do
            {
              temp_v0_8 = *((s32 *) (((char *) var_v1_2) + 0));
 do { var_a0_2 += 1; if (temp_v0_8 != 0) { *((s32 *) (((char *) var_v1_2) + 0)) = ((s32) temp_v0) + temp_v0_8; } } while (0);
              var_v1_2 += 4;
            }
            while (var_a0_2 < 6);
            temp_v0_9 = *((s32 *) (((char *) var_a1_2) + 0x28));
            if (temp_v0_9 != 0)
            {
              *((s32 *) (((char *) var_a1_2) + 0x28)) = inline_fn(temp_v0_9, 0x20, *((s32 *) (((char *) arg2) + 0)));
            }
            temp_v1_6 = *((s32 *) (((char *) var_a1_2) + 0x2C));
            if (temp_v1_6 != 0)
            {
              *((s32 *) (((char *) var_a1_2) + 0x2C)) = *((s32 *) (((char *) ((s8 *) ((temp_v1_6 * 4) + (*((s32 *) (((char *) arg2) + 4)))))) + (-4)));
            }
            temp_v0_10 = *((s32 *) (((char *) var_a1_2) + 0x30));
            if (temp_v0_10 != 0)
            {
              *((s32 *) (((char *) var_a1_2) + 0x30)) = ((s32) temp_v0) + temp_v0_10;
            }
            temp_v0_11 = *((s32 *) (((char *) var_a1_2) + 0x34));
            if (temp_v0_11 != 0)
            {
              *((s32 *) (((char *) var_a1_2) + 0x34)) = ((s32) temp_v0) + temp_v0_11;
            }
            temp_v0_12 = *((s32 *) (((char *) var_a1_2) + 0x38));
            if (temp_v0_12 != 0)
            {
              *((s32 *) (((char *) var_a1_2) + 0x38)) = inline_fn2((s32) temp_v0, temp_v0_12);
            }
            var_a1_2 = (s8 *) (*((s32 *) (((char *) var_a1_2) + 0x34)));
            var_a0_2 = 0;
          }
          while (var_a1_2 != NULL);
        }
        var_a0_3 = (s8 *) (*((s32 *) (((char *) var_a2) + (var_t1 * 0x28))));
        if (var_a0_3 != NULL)
        {
          do
          {
            temp_v1_7 = *((s32 *) (((char *) var_a0_3) + 0xC));
            if (temp_v1_7 != 0)
            {
              *((s32 *) (((char *) var_a0_3) + 0xC)) = inline_fn2(*((s32 *) (((char *) arg2) + 8)), (temp_v1_7 * 0x18) - 0x18);
            }
            temp_v0_13 = *((s32 *) (((char *) var_a0_3) + 0x10));
            if (temp_v0_13 != 0)
            {
              *((s32 *) (((char *) var_a0_3) + 0x10)) = ((s32) temp_v0) + temp_v0_13;
            }
            var_a0_3 = (s8 *) (*((s32 *) (((char *) var_a0_3) + 0x10)));
          }
          while (var_a0_3 != NULL);
        }
        var_t1 += 1;
        var_a3 += 0x28;
      }
      while (var_t1 < (*((s32 *) (((char *) var_t0) + 0))));
    }
  }
  return var_t0;
}
