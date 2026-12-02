inline static int __repair_inline(s32 a, s32 b)
{
  return a < b;
}

void *func_80233CD8();
extern s32 D_80031110;
extern s32 D_8005EA14;
extern s32 D_80074BB0;
extern s16 D_80075F80;
inline static int inline_fn(s32 arg0)
{
  return arg0 == 1;
}

s8 func_8026E698(void *arg0)
{
  s32 sp10[3];
  s16 *var_s0;
  s32 temp_s3;
  s32 var_s1;
  s32 var_s2;
  s32 var_v0;
  void *temp_v0;
  var_s2 = D_80074BB0;
  sp10[0] = (s32) (*((f32 *) (((char *) arg0) + 0)));
  sp10[1] = (s32) (*((f32 *) (((char *) arg0) + 4)));
  temp_s3 = D_80075F80;
  sp10[2] = (s32) (*((f32 *) (((char *) arg0) + 8)));
  if (var_s2 != 2)
  {
    if (var_s2 < 3)
    {
      var_s1 = 1;
      if (inline_fn(var_s2))
      {
        var_s2 = 0x11;
        goto block_12;
      }
      else
      {
        do { var_v0 = __repair_inline(1, temp_s3); } while (0);
      }
    }
    else
      if (var_s2 != 3)
    {
      var_s1 = 1;
      if (var_s2 != 0x10)
      {
        var_v0 = __repair_inline(1, temp_s3);
      }
      else
      {
        var_s2 = 0;
        goto block_12;
      }
    }
    else
    {
      var_s2 = 0x13;
      goto block_12;
    }
  }
  else
  {
    var_s2 = 0x12;
    block_12:
    var_v0 = __repair_inline(1, temp_s3);

    var_s1 = 1;
  }
  if (var_v0 != 0)
  {
    var_s0 = D_80075F80 + 0xA;
    loop_15:
    D_80031110 = var_s1;

    if ((*((u8 *) (((char *) var_s0) + 6))) != var_s2)
    {
      var_s1 += 1;
      goto block_21;
    }
    temp_v0 = func_80233CD8(D_8005EA14, *((u8 *) (((char *) var_s0) + 8)));
    var_s1 += 1;
    if (!(((sp10[0] != ((*((s16 *) (((char *) var_s0) + 0))) + ((s32) (*((f32 *) (((char *) temp_v0) + 0x24)))))) || (sp10[1] != ((*((s16 *) (((char *) var_s0) + 2))) + ((s32) (*((f32 *) (((char *) temp_v0) + 0x28))))))) || (sp10[2] != ((*((s16 *) (((char *) var_s0) + 4))) + ((s32) (*((f32 *) (((char *) temp_v0) + 0x2C))))))))
    {
      return *((s8 *) (((char *) var_s0) + 7));
    }
    else
    {
      block_21:
      var_s0 += 5;

      if ((var_s1 + 1) >= (temp_s3 + 1))
      {
        goto block_22;
      }
      goto loop_15;
    }
  }
  block_22:
  return -1;

}

