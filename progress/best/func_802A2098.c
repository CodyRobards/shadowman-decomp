s32 func_80113AD0();
f32 func_8022EBE8(f32);
f32 func_8022EC3C();
s32 func_8023E724();
s32 func_80299D50(s32, f32 *, f32 *, f32, f32, s32);
s32 func_8029B14C(f32 *, f32 *, s32, f32, s32);
extern char D_80036B1C[];
extern char D_8007DB88[];
void func_802A2098(void *arg0)
{
  f32 __repair_fzero = 0.0f;
  f32 sp18[3];
  f32 sp28[3];
  s32 var_a0;
  s32 var_a0_2;
  s32 __repair_phase_var_a0_2;
  f32 *var_v0;
  f32 temp_fs0f;
  f32 temp_fv0;
  f32 temp_fv0f;
  f32 var_fs0;
  f32 var_fs0f;
  f32 var_fv0;
  f32 var_fv0_2;
  s32 temp_a0;
  temp_fs0f = *((f32 *) 0x215FC8);
  func_8023E724(*((s32 *) (((char *) arg0) + 0x44)), *((s32 *) (((char *) arg0) + 0x6C)), D_80036B1C, arg0);
  sp28[0] = (*((f32 *) (((char *) arg0) + 0))) + func_8022EBE8(temp_fs0f);
  sp28[1] = (*((f32 *) (((char *) arg0) + 4))) + func_8022EBE8(temp_fs0f);
  temp_fv0f = (*((f32 *) (((char *) arg0) + 8))) + func_8022EBE8(temp_fs0f);
  sp18[2] = __repair_fzero;
  sp18[0] = __repair_fzero;
  sp28[2] = temp_fv0f;
  sp18[1] = func_8022EC3C(*((f32 *) 0x215FCC)) + (*((f32 *) 0x215FD0));
  if ((func_80113AD0() % 10) >= 5)
  {
    func_8029B14C(sp28, sp18, 0x3F666666, temp_fs0f, 2);
  }
  else
  {
    s32 var_a0_a1;
    if ((*((f32 *) (((char *) arg0) + 0xC))) == 0.0f)
    {
      var_fs0f = *((f32 *) 0x215FD8);
      var_fs0 = func_8022EC3C(*((f32 *) 0x215FD4), sp28) + var_fs0f;
 do { var_fv0 = func_8022EC3C(*((f32 *) 0x215FDC)); } while (0);
      var_a0_a1 = 0xF;
    }
    else
    {
      var_fs0f = *((f32 *) 0x215FE4);
      var_fs0 = func_8022EC3C(*((f32 *) 0x215FE0), sp28) + var_fs0f;
      var_fv0 = func_8022EC3C(*((f32 *) 0x215FE8));
      var_a0_a1 = 0x2C;
    }
    func_80299D50(var_a0_a1, sp28, sp18, var_fs0, var_fv0 + var_fs0f, 1);
  }
  var_a0 = func_80113AD0();
  temp_a0 = var_a0 / 10;
  if ((var_a0 % 10) >= 9)
  {
    if ((*((f32 *) (((char *) arg0) + 0xC))) == 0.0f)
    {
      var_fs0 = func_8022EC3C(*((f32 *) 0x215FEC), (f32 *) temp_a0) + (*((f32 *) 0x215FF0));
      var_fv0_2 = func_8022EC3C(*((f32 *) 0x215FF4));
      var_a0_2 = 3;
      func_80299D50(var_a0_2, sp28, sp18, var_fs0, var_fv0_2 + (*((f32 *) 0x216004)), 1);
    }
    else
    {
      var_fs0 = func_8022EC3C(*((f32 *) 0x215FF8), (f32 *) temp_a0) + (*((f32 *) 0x215FFC));
      var_fv0_2 = func_8022EC3C(*((f32 *) 0x216000));
      __repair_phase_var_a0_2 = 0x2B;
      func_80299D50(__repair_phase_var_a0_2, sp28, sp18, var_fs0, var_fv0_2 + (*((f32 *) 0x216004)), 1);
    }
  }
  var_v0 = D_8007DB88 + 4;
  temp_fv0 = (*((f32 *) (((char *) arg0) + 0x54))) - (*var_v0);
  *((f32 *) (((char *) arg0) + 0x54)) = temp_fv0;
  if (temp_fv0 <= 0.0f)
  {
    *((f32 *) (((char *) arg0) + 0x54)) = __repair_fzero;
  }
}
