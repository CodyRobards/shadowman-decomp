s32 func_8011BA20(f32 *, s32, s32);
s32 func_802244AC(s32 *, s32);
s32 func_802383C0(s32 *);
s32 func_802397D0(s32);
s32 func_8023981C(s32);
s32 func_802398C8(f32 *, f32 *, f32 *);
s32 func_80239AEC(s32 *, f32 *);
s32 func_8026CB44(s32 *, s32);
s32 func_8026CB74(s32 *, s32, s32, s32, f32);
s32 func_80296738(s32);
s32 func_802968C0(s32, f32);
extern s32 D_8002C1B0;
extern s32 D_8005EA2C;
extern s32 D_80075558;
void func_8026C95C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, void *arg5, void *arg6, u8 arg7, s32 arg9, s32 arg10, f32 arg11)
{
  char sp18[0x18];
  s32 sp30[7];
  char sp4C[0x24];
  s32 sp70;
  s32 sp74;
  s32 sp78;
  volatile unsigned long sp7C;
  s32 sp80[2];
  s8 sp88;
  s32 sp98;
  f32 spA8;
  f32 spD8;
  f32 spE8;
  f32 spF8;
  f32 *temp_a0;
  f64 var_f4;
  f32 temp;
  func_8011BA20(&spD8, 0, 0x30);
  __repair_rows:
  {
    sp30[0] = *((s32 *) (((char *) arg5) + 0));
    sp30[1] = *((s32 *) (((char *) arg5) + 4));
    sp30[2] = *((s32 *) (((char *) arg5) + 8));
    sp30[3] = 0;
    __repair_rows_:
    {
      sp30[4] = 0;
    }

    if (0)
    {
      goto __repair_rows_;
    }
    sp30[5] = 0;
    sp80[0] = 0;
    sp80[1] = 0;
    sp30[6] = *((f32 *) 0x20E490);
    do
    {
      sp88 = (s8) arg7;
    }
    while (0);
    var_f4 = (f64) arg1;
  }

  if (0)
  {
    goto __repair_rows;
  }
  sp98 = func_80296738(arg2);
  if (arg1 < 0)
  {
    var_f4 += *((f64 *) 0x20E498);
  }
  sp7C = func_802968C0(arg0, (f32) var_f4);
  func_8026CB74(sp18, arg7 & 0xFF, arg9, arg10, arg11);
  func_8026CB44(sp18, arg3 & 0xFFFF);
  temp = *((volatile f32 *) (((char *) arg6) + 4));
  spD8 = *((volatile f32 *) (((char *) arg6) + 0));
  spE8 = temp;
  spF8 = *((f32 *) (((char *) arg6) + 8));
  func_802397D0(D_8005EA2C + 0x3C);
  func_80239AEC(sp30, sp4C);
  sp70 = sp30[3];
  sp74 = sp30[4];
  sp78 = sp30[5];
  func_802398C8(D_80075558 + (arg4 << 6), sp4C, &spA8);
  func_802398C8(&spA8, &spD8, &spA8);
  temp_a0 = D_8005EA2C + 0x3C;
  func_802398C8(temp_a0, &spA8, temp_a0);
  func_802383C0(sp18);
  func_802244AC(sp18, 1);
  D_8002C1B0 = sp98;
  func_8023981C(D_8005EA2C + 0x3C);
}

