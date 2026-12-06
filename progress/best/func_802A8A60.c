extern float D_8007DB8C;
s32 func_80109A1C();
s32 func_80113AD0();
f32 func_8022EBE8(f32);
f32 func_8022EC3C(f32, f32 *);
s32 func_8029B14C(s32, s32, f32, f32, s32);
s32 func_802A6448();
s32 func_802A6508();
s32 func_802A6808();
extern char D_8007DB88[];
typedef struct { char pad[88]; s32 f; } __repair_rec_88_s32;
void func_802A8A60(void *arg0)
{
  f32 sp18[3];
  f32 *var_a0;
  struct 
  {
    f32 f28;
    s32 f2C;
    f32 f30;
  } __repair_frame;
  f32 *var_v0;
  f32 temp_fs0;
  f32 temp_fs0_2;
  f32 temp_fs0_3;
  f32 temp_fv0;
  s32 temp_a0;
  s32 temp_ret;
  u32 var_s0;
  u32 var_s0_2;
  u32 var_s0_3;
  float temp;
  func_802A6808();
  if (!((*((u8 *) (((char *) arg0) + 0x50))) & 4))
  {
    if ((*((u8 *) (((char *) (((*((s32 *) (((char *) arg0) + 0x44))) * 0x50) + (*((s32 *) (((char *) (*((s32 **) (((char *) arg0) + 8)))) + 8))))) + 0x33))) & 1)
    {
      *((f32 *) (((char *) arg0) + 0x70)) -= D_8007DB8C * (*((f32 *) 0x2163A0));
    }
  }
  var_v0 = D_8007DB88 + 4;
  temp_fv0 = (*((f32 *) (((char *) arg0) + 0x30))) - (*var_v0);
  *((f32 *) (((char *) arg0) + 0x30)) = temp_fv0;
  if (temp_fv0 <= 0.0f)
  {
    *((f32 *) (((char *) arg0) + 0x30)) = 0.0f;
  }
  var_s0 = 0;
  if (!((*((u8 *) (((char *) arg0) + 0x50))) & 4))
  {
    var_a0 = arg0 + 0x54;
    __repair_rows:
    {
      var_s0 += 1;
      func_8029B14C(var_a0, arg0 + 0x6C, 0.2f, 15.0f, 2);
      var_a0 = arg0 + 0x54;
    }

    if (var_s0 < 3U)
    {
      goto __repair_rows;
    }
    var_s0_2 = 0;
    if ((*((f32 *) 0x2163A8)) < func_8022EC3C(*((f32 *) 0x2163A4), var_a0))
    {
      do {
      {
        var_s0_2 += 1;
        func_8029B14C(arg0 + 0x54, arg0 + 0x6C, 0.2f, 60.0f, 2);
      }

      } while (var_s0_2 < 3U);
    }
  }
  else
  {
    temp_fs0 = *((f32 *) 0x2163AC);
    for (; var_s0 < 3U; var_s0++) {
      sp18[0] = func_8022EBE8(temp_fs0);
      sp18[1] = func_8022EBE8(temp_fs0);
      sp18[2] = func_8022EBE8(temp_fs0);
      func_8029B14C(arg0 + 0x54, sp18, 0.9f, 15.0f, 2);
    }
    temp_ret = func_80113AD0();
    if ((temp_ret % 10) >= 8)
    {
      do { temp = 0.0f;
      sp18[2] = temp;
      sp18[0] = 0.0f;
      sp18[1] = func_8022EC3C(*((f32 *) 0x2163B0), (f32 *) (temp_ret / 10)) + (*((f32 *) 0x2163B4));
      (*(f32 *)((char *)&__repair_frame + 0)) = *((f32 *) (((char *) arg0) + 0x54));
      __repair_frame.f2C = ((__repair_rec_88_s32 *) arg0)->f;
      __repair_frame.f30 = *((f32 *) (((char *) arg0) + 0x5C));
      temp_fs0_2 = *((f32 *) 0x2163B8); } while (0);
      __repair_frame.f28 += func_8022EBE8(temp_fs0_2);
      __repair_frame.f30 += func_8022EBE8(temp_fs0_2);
      func_8029B14C(&__repair_frame, sp18, 0.9f, 15.0f, 2);
    }
  }
  var_s0_3 = 0;
  if ((*((f32 *) (((char *) arg0) + 0x30))) <= 0.0f)
  {
    temp_fs0_3 = *((f32 *) 0x2163BC);
    for (; var_s0_3 < 16U; var_s0_3++) {
      sp18[0] = func_8022EBE8(temp_fs0_3);
      sp18[1] = func_8022EBE8(temp_fs0_3);
      sp18[2] = func_8022EBE8(temp_fs0_3);
      func_8029B14C(arg0 + 0x54, sp18, 0.94f, 35.0f, 2);
    }
    temp_a0 = *((s32 *) (((char *) arg0) + 0x1C));
    if (temp_a0 != 0)
    {
      func_80109A1C(temp_a0);
    }
    func_802A6508(arg0, 0xD);
    func_802A6448(arg0);
  }
}

