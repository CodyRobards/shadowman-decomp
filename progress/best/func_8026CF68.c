f32 func_801132A0(f32);
f32 func_80113BE0(f32);
void func_8026CF68(void *arg0, f32 arg1, s32 arg2)
{
  s32 key;
  s32 sp10;
  s32 sp14;
  f32 temp_fa0;
  f32 temp_fs0;
  f32 temp_fs0_2;
  f32 temp_fs0_3;
  f32 temp_fs0f;
  f32 temp_fs0f_1;
  f32 temp_fs0f_2;
  f32 temp_fs0f_3;
  f32 temp_fs1;
  f32 temp_fs1f;
  f32 temp_fs2;
  f32 temp_fs2f;
  f32 temp_fs3;
  f32 temp_fs3f;
  f32 temp_fs4;
  f32 temp_fs4f;
  f32 temp_fs5;
  f32 temp_fv0;
  f32 temp_fv0_2;
  f32 temp_fv0_3_1;
  f32 temp_fv0_3_2;
  s16 temp_a0_2;
  s32 temp_s6;
  s32 var_v0;
  s32 var_v1;
  char *var_s3;
  u32 temp_fp;
  s32 temp_s1;
  s32 temp_s5;
  u32 var_s4;
  void *temp_a0;
  void *temp_v0;
  void *copy; void *temp_v1;
  void *temp_v1_2;
  void *temp_v1_3;
  void *var_s2;
  f32 temp_fs6;
  temp_v0 = *((void **) (((s8 *) arg0) + 0x64));
  temp_fv0 = *((f32 *) 0x20E4EC);
  var_s3 = *((u16 **) (((s8 *) temp_v0) + 0x20));
  temp_fp = *((u16 *) (((s8 *) temp_v0) + 0x36));
  temp_s6 = *((s32 *) (((s8 *) temp_v0) + 0x28));
  var_s4 = 0;
  sp14 = *((s32 *) (((s8 *) temp_v0) + 0x24));
  temp_fs2 = arg1 * temp_fv0;
  sp10 = *((s32 *) (((s8 *) temp_v0) + 0x18));
  if (var_s4 < temp_fp)
  {
    temp_fs3f = temp_fv0;
    var_s2 = var_s3 + 2;
    temp_fs3 = *((f32 *) 0x20E4F0);
    temp_fs2f = *((f32 *) 0x20E4F4);
    temp_fs4f = *((f32 *) 0x20E4F8);
    temp_fs4 = *((f32 *) 0x20E500);
    temp_fs5 = temp_fs2 * (*((f32 *) 0x20E4FC));
    do
    {
      temp_a0 = ((*((u16 *) var_s3)) * 6) + sp10;
      temp_fs1 = (f32) (*((s16 *) (((s8 *) temp_a0) + 4)));
      temp_fs6 = (f32) (*((s16 *) (((s8 *) temp_a0) + 0)));
      temp_s5 = *((u16 *) (((s8 *) var_s2) + 0));
      temp_s1 = *((u16 *) (((s8 *) var_s2) + 2));
      temp_fs0f = -__builtin_sqrtf((temp_fs6 * temp_fs6) + (temp_fs1 * temp_fs1));
      temp_v1 = (temp_s1 * 8) + temp_s6; 
      temp_fa0 = (temp_fs5 + temp_fs0f) * temp_fs3;
      temp_a0_2 = *((s16 *) (((s8 *) temp_a0) + 2));
      temp_fs1f = (f32) temp_a0_2;
      *((s8 *) (((s8 *) temp_v1) + 4)) = 0x14;
      copy = temp_v1;
      temp_fv0_2 = (((func_80113BE0(temp_fa0) * temp_fs3f) + temp_fs3f) * ((f32) (*((f32 *) 0x20E504)))) + ((f32) (*((f32 *) 0x20E504)));
      if (!(temp_fs2f <= temp_fv0_2)) {
do {
          var_v1 = (s32) temp_fv0_2;
          var_v0 = arg2 & 0xFF;
} while (0);
} else {
          temp_fv0_2 -= temp_fs2f;
          var_v1 = (s32) temp_fv0_2;
          do { var_v1 |= 0x80000000; } while (0);
          var_v0 = arg2 & 0xFF;
      }
      do { *((s8 *) (((s8 *) copy) + 5)) = (s8) var_v1;
      temp_fv0_3_1 = temp_fs1f * ((f32) var_v0);
      temp_fv0_3_2 = temp_fv0_3_1 * (*((f32 *) 0x20E508));
      temp_v1_2 = (temp_s1 * 8);
      temp_v1_2 += temp_s6;
      *((u8 *) (((s8 *) temp_v1_2) + 6)) = 0xFF; } while (0);
      loop_goto_1:
      {
 if (!(temp_fs2f <= temp_fv0_3_2))
      {
        do
        {
          var_v0 = (s32) temp_fv0_3_2;
          temp_fv0_3_1 = temp_fs0f + temp_fs2;
        }
        while (0);
      }
      else
      {
        var_v0 = ((s32) (temp_fv0_3_2 - temp_fs2f)) | 0x80000000;
 do { temp_fv0_3_1 = temp_fs0f + temp_fs2; } while (0);
      }
      }
      if (0)
      {
          goto loop_goto_1;
      }
      temp_fs0f = (*((f32 *) 0x20E50C));
      temp_fs0f *= temp_fs6;
      *((s8 *) (((s8 *) temp_v1_2) + 7)) = (s8) (arg2 - var_v0);
      temp_fv0_2 = func_80113BE0(temp_fv0_3_1 * temp_fs3) * temp_fs4f;
      temp_fs0 = temp_fs1f * (*((f32 *) 0x20E510));
      temp_fs0f_1 = temp_fs0f + temp_fv0_2;
      var_s2 += 6;
      var_s4 += 1;
      temp_fs0_3 = (temp_fs0 + ((-func_801132A0(((temp_fs1 * temp_fs3f) + temp_fs2) * temp_fs3)) * temp_fs4f)) * temp_fs4;
      temp_v1_3 = (temp_s5 * 4) + sp14;
      *((s16 *) (((s8 *) temp_v1_3) + 0)) = (s16) ((s32) (temp_fs0f_1 * temp_fs4));
      do { *((s16 *) (((s8 *) temp_v1_3) + 2)) = (s16) ((s32) temp_fs0_3); } while (0);
      var_s3 += 6;
    }
    while (var_s4 < temp_fp);
  }
}



