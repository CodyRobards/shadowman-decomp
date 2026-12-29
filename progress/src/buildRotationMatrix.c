f32 math_cos(f32);
f32 math_sin(f32);
void buildRotationMatrix(void *arg0, void *arg1)
{
  f32 temp_fs0;
  f32 temp_fs0_2;
  f32 temp_fs0f;
  f32 temp_fs0f_2;
  f32 temp_fs1;
  f32 temp_fs1f;
  f32 temp_fs2;
  f32 temp_fs2f;
  f32 temp_fs2f_2;
  f32 temp_ft0;
  f32 temp_ft1f;
  f32 temp_ft2f;
  f32 temp_fv0;
  f32 temp_fv0_2;
  f32 temp_fv0f;
  f32 temp_fv1;
  f32 temp_fv1f;
  temp_fv0 = *((f32 *) 0x2024A4);
  temp_fs0 = (*((f32 *) (((char *) arg0) + 0))) * (*((f32 *) 0x2024A4));
  temp_fs0f = (*((f32 *) (((char *) arg0) + 4))) * (*((f32 *) 0x2024A4));
  temp_fs1 = (*((f32 *) (((char *) arg0) + 8))) * (*((f32 *) 0x2024A4));
  temp_fs2f = math_sin(temp_fs0);
  temp_fs2 = math_cos(temp_fs0);
  temp_fs1f = math_sin(temp_fs0f);
  temp_fs0f_2 = math_cos(temp_fs0f);
  temp_fs0_2 = math_sin(temp_fs1);
  temp_fv0_2 = math_cos(temp_fs1);
  temp_ft2f = temp_fs0f_2 * temp_fv0_2;
  temp_fv1 = temp_fs2f * temp_fs1f;
  ;
  ;
  ;
  ;
  ;
  *((f32 *) (((char *) arg1) + 0x18)) = (f32) (-temp_fs1f);
  *((s32 *) (((char *) arg1) + 0x24)) = 0;
  *((s32 *) (((char *) arg1) + 0x28)) = 0;
  *((s32 *) (((char *) arg1) + 0x2C)) = 0;
  *((f32 *) (((char *) arg1) + 0)) = temp_ft2f;
  *((f32 *) (((char *) arg1) + 0xC)) = (f32) (temp_fs0f_2 * temp_fs0_2);
  *((f32 *) (((char *) arg1) + 4)) = (f32) ((temp_fv1 * temp_fv0_2) - (temp_fs2 * temp_fs0_2));
  *((f32 *) (((char *) arg1) + 0x10)) = (f32) ((temp_fv1 * temp_fs0_2) + (temp_fs2 * temp_fv0_2));
  *((f32 *) (((char *) arg1) + 0x1C)) = (f32) (temp_fs2f * temp_fs0f_2);
  *((f32 *) (((char *) arg1) + 8)) = (f32) (((temp_fs2 * temp_fs1f) * temp_fv0_2) + (temp_fs2f * temp_fs0_2));
  *((f32 *) (((char *) arg1) + 0x14)) = (f32) (((temp_fs2 * temp_fs1f) * temp_fs0_2) - (temp_fs2f * temp_fv0_2));
  *((f32 *) (((char *) arg1) + 0x20)) = (f32) (temp_fs2 * temp_fs0f_2);
}


