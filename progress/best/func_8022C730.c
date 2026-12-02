void *func_80103878(s32, s32, s32);
void *func_801043F8(s32, s32, s32);
s32 func_80104E4C(s32, s32, s32);
s32 func_80104EC4(s32 *, s32, s32, s32);
s32 func_80104F44(s32);
s32 func_8011BA20();
s32 func_8022C2A0(u8);
s32 func_8022FE7C(s32);
s32 func_802304E0(s32);
extern u32 D_8002C1B4;
extern s32 D_8002D1F0;
extern s32 D_8002D1F4;
extern s32 D_8002D1F8;
extern s32 D_80059790;
extern s32 D_80059794;
extern s32 D_80059798;
extern s32 D_8005979C;
extern s32 D_800597A0;
extern s32 jtbl_201E70;
extern s32 jtbl_201EF0;
inline static char *inline_fn(void *arg0)
{
  return (char *) arg0;
}

void *func_8022C730(s32 arg0, void *arg1, char arg2)
{
  s32 sp10[3];
  s32 *sp24;
  s32 sp28[2];
  s32 *temp_t1;
  s32 *var_s0_2;
  s32 temp_a1;
  s32 temp_s0;
  s32 temp_s2;
  s32 temp_s3;
  s32 temp_v0;
  u32 temp_v1;
  u32 temp_v1_2;
  u32 var_fp;
  u32 var_s5;
  u32 var_s5_3;
  void *var_s0;
  void *var_s1;
  void *var_s7;
  temp_s3 = D_8002D1F8;
  sp10[2] = 0;
  func_80104E4C(temp_s3, 0, 0);
  func_80104EC4(&sp10[0], 4, 1, temp_s3);
  func_80104E4C(temp_s3, (arg0 + 1) * 0xA, 0);
  func_80104EC4(&sp10[1], 4, 1, temp_s3);
  var_fp = func_80104F44(temp_s3) & 0xFF;
  if (var_fp == 0)
  {
    var_fp = 0x100;
  }
  temp_s0 = func_80104F44(temp_s3) & 0xFF;
  func_80104EC4(&sp10[2], 4, 1, temp_s3);
  if (arg1 != NULL)
  {
    var_s7 = arg1;
  }
  else
  {
    if ((arg2 & 0xFF) == 1)
    {
      var_s7 = func_80103878((var_fp * 0x10) + sp10[2], 3, 0);
    }
    else
    {
      var_s7 = func_801043F8((var_fp * 0x10) + sp10[2], 3, 0);
    }
  }
  temp_v0 = func_802304E0(0x4E20);
  temp_t1 = temp_v0 + 0x4000;
  temp_s2 = var_fp * 4;
  temp_a1 = temp_v0;
  D_8005979C = temp_a1;
  D_80059794 = temp_v0;
  D_80059798 = temp_v0 + 0x2000;
  D_80059790 = temp_v0;
  sp24 = temp_t1;
  D_800597A0 = temp_v0 + 0x3D00;
  sp28[0] = temp_v0 + 0x4800;
  func_8011BA20(temp_t1, 0, temp_s2, &D_800597A0);
  func_8011BA20(temp_v0 + 0x4400, 0, temp_s2);
  var_s5_3 = 0;
  D_8002D1F0 += 1;
  D_8002D1F4 += (8 * (var_fp * 2)) + sp10[2];
  if (var_fp != 0)
  {
    sp28[1] = 0xFFFF7FFF;
    loop_8:
    func_80104E4C(temp_s3, sp10[1], 0);

    temp_v1_2 = func_80104F44(temp_s3) & 0xFF;
    if (temp_v1_2 < 0x1FU)
    {
      return *((s32 *) ((temp_v1_2 * 4) + (&jtbl_201E70)));
    }
    var_s5_3 += 1;
    if (var_s5_3 >= var_fp)
    {
      goto block_30;
    }
    goto loop_8;
  }
  block_30:
  temp_v1_2 = 0;

  if (var_fp != 0)
  {
    var_s0 = var_s7;
    loop_32:
    temp_v1 = (*((u8 *) (((char *) var_s0) + 0))) - 5;

    if (temp_v1 < 0x19U)
    {
      return *((s32 *) ((temp_v1 * 4) + (&jtbl_201EF0)));
    }
    *((s16 *) (inline_fn(var_s0) + 2)) = -1;
    *((u8 *) (inline_fn(var_s0) + 0)) = (s32) (((s32) (*((u8 *) (inline_fn(var_s0) + 0)))) & 0xFF80FFFF);
    *((u8 *) (inline_fn(var_s0) + 4)) = (s32) ((((s32) (*((u8 *) (inline_fn(var_s0) + 4)))) & (~0x7F00)) | (((func_8022C2A0(*((u8 *) (((char *) var_s0) + 4))) & 0x7F) << 1) << 7));/*__repair_loop_weight*/__repair_rows: {do {do {
    temp_v1_2 += 1;} while (0);} while (0);}
if (0) goto __repair_rows;
    *((u8 *) (((char *) var_s0) + 4)) = (s32) ((func_8022C2A0(*((u8 *) (inline_fn(var_s0) + 5))) & 0x7F) | (((s32) (*((u8 *) (inline_fn(var_s0) + 4)))) & (~0x7F)));
    var_s0 += 0x10;
    if (temp_v1_2 >= var_fp)
    {
      goto block_65;
    }
    goto loop_32;
  }
  block_65:
  for (var_s5_3 = 0; var_s5_3 < var_fp; var_s5_3 += 1)
  {
    temp_a1 = *(((char *) sp24) + (var_s5_3 * 4));
    if (temp_a1 != 0)
    {
      func_80104E4C(temp_s3, temp_a1, 0);
      func_80104EC4(*((s32 **) (inline_fn(inline_fn(var_s7) + (var_s5_3 * 0x10)) + 8)), 0x20, 1, temp_s3);
    }
  }


  func_8022FE7C(D_8005979C);
  D_8002C1B4 = var_fp;
  return var_s7;
}

