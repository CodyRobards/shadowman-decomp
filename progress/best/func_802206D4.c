s32 func_80220028(s32, u8, u8, s32, s32, s32, f32, f32, f32, f32, f32, f32);
extern u16 D_8002C112;
extern f32 D_800569E0[];
s32 func_802206D4(s32 arg0, void *arg1)
{
  f32 temp_fv0_1;
  f32 temp_fv0_2;
  f32 temp_fv0f;
  f32 temp_fv1;
  f32 temp_fv1f;
  f32 var_fs0;
  f32 var_fs0f;
  f32 var_fs1;
  f32 var_fv0;
  s16 temp_a1;
  s32 temp_s6;
  s16 temp_s7;
  s16 temp_ft0;
  s16 temp_ft0_2;
  s16 temp_s4;
  s16 temp_s5;
  s32 temp_t0;
  s32 var_a2;
  s32 var_s3;
  u16 var_s1;
  u16 var_s2;
  f32 temp;
  s32 __repair_narrow_temp_ft0;
  s32 temp2;
  var_a2 = arg0;
  temp_s6 = *((s32 *) (((char *) arg1) + 0x10));
  if (temp_s6 != 0)
  {
    do
    {
      var_fv0 = (*((f32 *) 0x200104)) / (D_800569E0[*((u8 *) (((char *) arg1) + 0x15))] * ((f32) (*((s16 *) (((char *) arg1) + 8)))));
    }
    while (0);
  }
  else
  {
 do { var_fv0 = (*((f32 *) 0x200108)) / (D_800569E0[*((u8 *) (((char *) arg1) + 0x15))] * ((f32) (*((s16 *) (((char *) arg1) + 8))))); } while (0);
  }
  var_s2 = *((u16 *) (((char *) arg1) + 2));
  var_s3 = *((s32 *) (((char *) arg1) + 0xC));
  temp_a1 = *((s16 *) (((char *) arg1) + 8));
  temp = *((f32 *) 0x20010C);
  temp_fv1f = temp;
  temp_fv0f = (f32) (*((s16 *) (((char *) arg1) + 0xA)));
  var_fs0 = temp_fv0f / ((f32) ((s16) ((s32) var_fv0)));
  var_fs0f = ((f32) temp_a1);
  var_fs0f /= (((f32) (*((s16 *) (((char *) arg1) + 4)))));
  temp_fv1 = (f32) (*((s16 *) (((char *) arg1) + 6)));
  var_fs1 = temp_fv0f / temp_fv1;
  temp_ft0 = (s32) (temp_fv0f / var_fs0);
  temp_s5 = temp_ft0;
  temp_ft0_2 = (s32) (temp_fv1 / var_fs0);
  temp_s4 = temp_ft0_2;
  if (temp_fv1f < var_fs0f)
  {
    var_fs0f = temp_fv1f;
  }
  do { if (temp_fv1f < var_fs1)
  {
    var_fs1 = temp_fv1f;
  } } while (0);
  temp_fv0_1 = *((f32 *) 0x200110);
  if (var_fs0f < temp_fv0_1)
  {
    var_fs0f = temp_fv0_1;
  }
  if (var_fs1 < temp_fv0_1)
  {
    var_fs1 = temp_fv0_1;
  }
  temp_fv0_2 = *((f32 *) 0x200114);
  var_s1 = (u16) (*((s16 *) (((char *) arg1) + 0xA)));
  if (temp_fv0_2 <= var_fs0)
  {
    s32 tile_rows = (s16)temp_ft0_2;
    f32 one = temp_fv0_2;
    __repair_narrow_temp_ft0 = (s16) temp_ft0;
    temp_s7 = __repair_narrow_temp_ft0;
    temp_s6 = (s16) ((s32) (((f32) (temp_a1 * __repair_narrow_temp_ft0)) * D_800569E0[*((u8 *) (((char *) arg1) + 0x15))]));
    do {
      if ((s16)var_s2 >= D_8002C112) {
        return var_a2;
      }
      temp_t0 = (s16)var_s2 + tile_rows;
      if (temp_t0 > 0)
      {
        var_a2 = func_80220028(var_a2, *((u8 *) (((char *) arg1) + 0x15)), *((u8 *) (((char *) arg1) + 0x14)), var_s3, (s32) (*((s16 *) (((char *) arg1) + 8))), (s32) temp_s7, (f32) (*((s16 *) (((char *) arg1) + 0))), (f32) ((s16) var_s2), (f32) ((*((s16 *) (((char *) arg1) + 0))) + (*((s16 *) (((char *) arg1) + 4)))), (f32) temp_t0, var_fs0f, var_fs1);
      }
      var_s1 -= temp_s5;
      var_fs0 -= one;
      var_s3 += temp_s6;
      var_s2 += temp_s4;
    } while (one <= var_fs0);
  }
  if ((s16)var_s1 > 0 && (s16)var_s2 < D_8002C112)
  {
        var_a2 = func_80220028(var_a2, *((u8 *) (((char *) arg1) + 0x15)), *((u8 *) (((char *) arg1) + 0x14)), var_s3, (s32) (*((s16 *) (((char *) arg1) + 8))), (s32) ((s16) var_s1), (f32) (*((s16 *) (((char *) arg1) + 0))), (f32) ((s16) var_s2), (f32) ((*((s16 *) (((char *) arg1) + 0))) + (*((s16 *) (((char *) arg1) + 4)))), (f32) (((s16) var_s2) + ((s16) ((s32) ((((f32) ((s16) temp_s4)) / ((f32) ((s16) temp_s5))) * ((f32) ((s16) var_s1)))))), var_fs0f, var_fs1);
  }
  return var_a2;
}
