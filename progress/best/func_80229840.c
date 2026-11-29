typedef struct S_func_80229840_arg0
{
  u8 *unk_00;
  s32 unk_04;
  u16 unk_08;
  s16 unk_0A;
  f32 unk_0C;
  f32 unk_10;
  f32 unk_14;
  void *unk_18;
  void (*unk_1C)(f32);
} S_func_80229840_arg0;
extern f32 D_00201E04;
extern f32 D_00201E08;
extern f32 D_00201E0C;
extern s32 func_8011E150(f32);
extern s32 func_8011E3B0(f32);
void func_80229840(S_func_80229840_arg0 *arg0, f32 value)
{
  if (arg0->unk_1C != NULL)
  {
    arg0->unk_1C(value);
  }
  switch ((u32) arg0->unk_04)
  {
    case 0:
      if (value >= D_00201E04)
    {
      value -= D_00201E04;
    }
      *((u8 *) arg0->unk_00) = (u8) (value);
      break;

    case 1:
      if (value >= D_00201E04)
    {
      value -= D_00201E04;
    }
      *((u8 *) arg0->unk_00) = (u8) (((s32) value) | 0x80000000);
      break;

    case 2:
      *((u8 *) arg0->unk_00) = (u8) ((s32) value);
      break;

    case 3:
      if (value >= D_00201E08)
    {
      value -= D_00201E08;
    }
      *((u16 *) arg0->unk_00) = (u16) ((s32) value);
      break;

    case 4:
      if (value >= D_00201E08)
    {
      value -= D_00201E08;
    }
      *((u16 *) arg0->unk_00) = (u16) (((s32) value) | 0x80000000);
      break;

    case 5:
      *((u16 *) arg0->unk_00) = (u16) ((s32) value);
      break;

    case 6:
      if (value >= D_00201E0C)
    {
      value -= D_00201E0C;
    }
 do { *((s32 *) arg0->unk_00) = (s32) value; break; } while (0);

    case 7:
      if (value >= D_00201E0C)
    {
      value -= D_00201E0C;
    }
      *((s32 *) arg0->unk_00) = ((s32) value) | 0x80000000;
      break;

    case 8:
      *((f32 *) arg0->unk_00) = value;
      break;

  }

}
