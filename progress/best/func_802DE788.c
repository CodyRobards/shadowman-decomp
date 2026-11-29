s32 func_80114D60(s32, s32, s32, u16 *);
s32 func_802DE330(void *, u16 *, u16 *);
s32 func_802DE618(void *, u16 *);
s32 func_802DED94(s32);
inline static int inline_fn(s32 arg0)
{
  return arg0 == 0;
}

s32 func_802DE788(void *arg0)
{
  union 
  {
    unsigned char bytes[72];
    struct 
    {
      u16 value;
    } sp10;
    struct 
    {
      unsigned char p[28];
      u16 value;
    } sp2C;
    struct 
    {
      unsigned char p[30];
      u16 value;
    } sp2E;
    struct 
    {
      unsigned char p[32];
      u16 value;
    } sp30;
    struct 
    {
      unsigned char p[56];
      u16 value;
    } sp48;
    struct 
    {
      unsigned char p[64];
      u16 value;
    } sp50;
    struct 
    {
      unsigned char p[66];
      u16 value;
    } sp52;
  } f;
  s32 temp_v0;
  s32 temp_v0_2;
  s32 temp_v0_4;
  s32 var_a0_2;
  s32 var_v0;
  u16 *temp_a1;
  u16 *temp_a1_2;
  u16 *var_s0;
  u16 *var_v0_2;
  u16 temp_v1;
  u32 var_a0;
  u8 temp_v0_3;
  u8 temp_v1_2;
  void *var_v1;
  if ((*((u8 *) (((char *) arg0) + 0x65))) != 0)
  {
    *((u8 *) (((char *) arg0) + 0x65)) = 0; var_v0 = func_802DED94((s32) arg0);
    if (var_v0 != 0)
    {
      return var_v0;
    }
  }
  {
    var_v0 = func_80114D60(*((s32 *) (((char *) arg0) + 4)), *((s32 *) (((char *) arg0) + 8)), 1, &f.sp10.value); var_a0 = 0;
    if (var_v0 == 0)
    {
      {
        u16 *src = (u16 *) (&f.sp10.value);
        u16 *sum = &f.sp50.value;
        u16 *inv = &f.sp52.value;
        *inv = 0;
        *sum = 0;
        do
        {
          temp_v1 = *((u16 *) (((char *) src) + var_a0)); var_a0 += 2;
          *sum += temp_v1;
          *inv += ~temp_v1;
        }
        while (var_a0 < 0x1c);
      }
      var_s0 = &f.sp10.value;
      if ((f.sp2C.value != f.sp50.value) || (f.sp2E.value != f.sp52.value))
      {
        temp_v0_2 = func_802DE618(arg0, var_s0);
        if (temp_v0_2 == 0xa)
        {
          temp_a1 = var_s0; temp_v0 = func_802DE330(arg0, temp_a1, &f.sp30.value); var_s0 = &f.sp30.value; temp_v0_2 = temp_v0;
          if (temp_v0_2 == 0)
          {
            goto block_11;
          }
          else
          {
            return temp_v0;
          }
        }
        var_v0 = temp_v0_2;
        if (temp_v0_2 == 0)
        {
          goto block_11;
        }
        return var_v0;
      }
      block_11:
      var_a0_2 = 0;

      if (!((*((u16 *) (((char *) var_s0) + 0x18))) & 1))
      {
        temp_a1_2 = var_s0; var_v0 = func_802DE330(arg0, temp_a1_2, &f.sp30.value); var_s0 = &f.sp30.value;
        if (var_v0 == 0)
        {
          var_a0_2 = 0;
          if (!(f.sp48.value & 1))
          {
            return 0xb;
          }
          goto block_15;
        }
        return var_v0;
      }
      block_15:
      do
      {
        *((u8 *) ((((char *) arg0) + var_a0_2) + 0xc)) = *((u8 *) (((char *) var_s0) + var_a0_2));
        var_a0_2++;
      }
      while (var_a0_2 < 0x20);

      *((s32 *) (((char *) arg0) + 0x4c)) = *((u8 *) (((char *) var_s0) + 0x1b)); temp_v1_2 = *((u8 *) (((char *) var_s0) + 0x1a));
      *((s32 *) (((char *) arg0) + 0x50)) = 0x10;
      *((s32 *) (((char *) arg0) + 0x54)) = 8;
      *((u8 *) (((char *) arg0) + 0x64)) = temp_v1_2;
      *((s32 *) (((char *) arg0) + 0x60)) = (temp_v1_2 * 2) + 3; temp_v0_4 = ((*((u8 *) (((char *) arg0) + 0x64))) + 1) * 8;
      *((s32 *) (((char *) arg0) + 0x58)) = temp_v0_4;
      *((s32 *) (((char *) arg0) + 0x5c)) = temp_v0_4 + ((*((u8 *) (((char *) arg0) + 0x64))) * 8); var_v0 = func_80114D60(*((s32 *) (((char *) arg0) + 4)), *((s32 *) (((char *) arg0) + 8)), 7, (u16 *) (((char *) arg0) + 0x2c));
      if (inline_fn(var_v0))
      {
        var_v0 = 0;
      }
      return var_v0;
    }
  }
  return var_v0;
}

