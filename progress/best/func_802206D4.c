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
  s16 temp_s6_b1;
  f32 stride;
  s16 temp_s7;
  s16 temp_ft0;
  s16 temp_ft0_2;
  s16 temp_s4;
  s16 temp_s5;
  s32 temp_t0;
  
  s32 var_s3;
  u16 var_s1;
  u16 var_s2;
  f32 temp;
  s32 __repair_narrow_temp_ft0;
  s32 temp2;
  temp_s6 = *((s32 *) (((char *) arg1) + 0x10));
  if (temp_s6 != 0)
  {
    do
    {
      f32 width = ((f32) (*((s16 *) (((char *) arg1) + 8))));
      f32 scale = D_800569E0[*((u8 *) (((char *) arg1) + 0x15))];

      scale = width * scale;
      var_fv0 = (*((f32 *) 0x200104)) / scale;
    }
    while (0);
  }
  else
  {
 do { f32 width = ((f32) (*((s16 *) (((char *) arg1) + 8))));
      f32 scale = D_800569E0[*((u8 *) (((char *) arg1) + 0x15))];

      scale = width * scale;
      var_fv0 = (*((f32 *) 0x200108)) / scale; } while (0);
  }
  var_s2 = *((u16 *) (((char *) arg1) + 2));
  var_s3 = *((s32 *) (((char *) arg1) + 0xC));
  temp_a1 = *((s16 *) (((char *) arg1) + 8));
  temp_fv1f = *((f32 *) 0x20010C);
  temp_fv0f = (f32) (*((s16 *) (((char *) arg1) + 0xA)));
  var_fs0 = temp_fv0f / ((f32) ((s16) ((s32) var_fv0)));
  var_fs0f = (f32)temp_a1 / (((f32) (*((s16 *) (((char *) arg1) + 4)))));
  temp_fv1 = (f32) (*((s16 *) (((char *) arg1) + 6)));
  var_fs1 = temp_fv0f / temp_fv1;
  temp_ft0 = (s32) (temp_fv0f / var_fs0);
  temp_s5 = temp_ft0;
    __repair_narrow_temp_ft0 = (s16) temp_ft0;
    stride = (((f32) (temp_a1 * __repair_narrow_temp_ft0)) * D_800569E0[*((u8 *) (((char *) arg1) + 0x15))]);
  temp_ft0_2 = (s32) (temp_fv1 / var_fs0);
  temp_s4 = temp_ft0_2;
  temp_s6_b1 = (s16)(s32)stride;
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
    f32 one;
    s32 tile_rows;
    do { one = temp_fv0_2; } while (0);
    tile_rows = (s16)temp_ft0_2;
    temp_s7 = __repair_narrow_temp_ft0;
    do {
      if ((s16)var_s2 >= D_8002C112) {
        return arg0;
      }
      temp_t0 = (s16)var_s2 + tile_rows;
      if (temp_t0 > 0)
      {
        arg0 = func_80220028(arg0, *((u8 *) (((char *) arg1) + 0x15)), *((u8 *) (((char *) arg1) + 0x14)), var_s3, (s32) (*((s16 *) (((char *) arg1) + 8))), (s32) temp_s7, (f32) (*((s16 *) (((char *) arg1) + 0))), (f32) ((s16) var_s2), (f32) ((*((s16 *) (((char *) arg1) + 0))) + (*((s16 *) (((char *) arg1) + 4)))), (f32) temp_t0, var_fs0f, var_fs1);
      }
      /*__repair_loop_weight*/loop_goto_1:
      {
 /*__repair_update_run*/do { var_s1 -= temp_s5; } while (0);
      }
      if (0)
      {
          goto loop_goto_1;
      }
      do { var_fs0 -= one; } while (0);
      var_s3 += temp_s6_b1;
      do { var_s2 += temp_s4; } while (0);
    } while (one <= var_fs0);
  }
  if ((s16)var_s1 > 0 && (s16)var_s2 < D_8002C112)
  {
        arg0 = func_80220028(arg0, *((u8 *) (((char *) arg1) + 0x15)), *((u8 *) (((char *) arg1) + 0x14)), var_s3, (s32) (*((s16 *) (((char *) arg1) + 8))), (s32) ((s16) var_s1), (f32) (*((s16 *) (((char *) arg1) + 0))), (f32) ((s16) var_s2), (f32) ((*((s16 *) (((char *) arg1) + 0))) + (*((s16 *) (((char *) arg1) + 4)))), (f32) (((s16) var_s2) + ((s16) ((s32) ((((f32) ((s16) temp_s4)) / ((f32) ((s16) temp_s5))) * ((f32) ((s16) var_s1)))))), var_fs0f, var_fs1);
  }
  return arg0;
}
