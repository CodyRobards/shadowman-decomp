s32 func_80103480();
extern const s32 D_8005979C;
inline static int inline_fn(u8 *arg0)
{
  return (*arg0) * 4;
}

void func_8022BE9C(void *arg0)
{
    s32 row;
  u8 var_lo;
  s32 var_t2;
  u32 var_a2;
  u32 var_a3;
  u32 key;
  u8 temp_v1_2;
  var_a3 = 0;
  if ((*((u8 *) (((char *) arg0) + 5))) != 0)
  {
    row = 0;
    do
    {
      var_t2 = row * 4 + 4;
      var_lo = *((u8 *) (((char *) arg0) + 4));
      if (var_lo != 0)
      {
        var_a2 = 0;
        var_lo = var_a3 * var_lo;
        key = var_a3;
        do
        {
          *((s32 *) ((var_a2 * 4) + ((var_lo * 4) + D_8005979C))) = *((s32 *) ((((*((s32 *) (((char *) arg0) + 0xC))) + ((var_a2 * (*((u8 *) (((char *) arg0) + 4)))) * 4)) + inline_fn((u8 *) (((char *) arg0) + 4))) - var_t2));
          temp_v1_2 = *((u8 *) (((char *) arg0) + 4));
          var_a2 += 1;
          var_lo = key * temp_v1_2;
        }
        while (var_a2 < temp_v1_2);
      }
      row++;
      var_a3 += 1;
    }
    while (var_a3 < ((u8) (*((u8 *) (((char *) arg0) + 5)))));
  }
  func_80103480(*((s32 *) (((char *) arg0) + 0xC)), D_8005979C, ((*((u8 *) (((char *) arg0) + 4))) * (*((u8 *) (((char *) arg0) + 5)))) * 4, var_a3);
}

