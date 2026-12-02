typedef struct 
{
  void *ptr;
  s32 type;
} Val;
extern s32 func_8011E050(s32, s32);
extern f32 func_8011E0A0(s32, s32);
extern double D_00201DD8;
f32 func_802296C4(Val *arg0)
{
  switch (arg0->type)
  {
    case 0:
      return (f32) (*(*((u8 **) arg0)));

    case 1:
      return (f32) (*(*((s8 **) arg0)));

    case 2:
      return (f32) (*(*((u16 **) arg0)));

    case 3:
      return (f32) (*(*((s16 **) arg0)));

    case 4:
      return (f32) (*(*((u32 **) arg0)));

    case 5:
      return (f32) (*(*((s32 **) arg0)));

    case 6:
    {
      s32 *p = *((s32 **) arg0);
      s32 hi = p[0];
      s32 lo = p[1];
      f32 value;
      if (func_8011E050(hi, lo) > 0)
      {
        return func_8011E0A0(hi, lo);
      }
      value = func_8011E0A0((s32) (((u32) hi) >> 1), (s32) ((((u32) hi) << 31) | (((u32) lo) >> 1)));
      return value + value;
    }

    case 7:
    {
      s32 *p = *((s32 **) arg0);
      return func_8011E0A0(p[0], p[1]);
    }

    case 8:
      return *(*((f32 **) arg0));

  }

}

