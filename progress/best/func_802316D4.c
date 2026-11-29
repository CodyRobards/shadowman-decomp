inline static int __repair_inline(s32 a, s32 b)
{
  return a > b;
}

void func_802316D4(void *arg0)
{
  f32 temp_ft0;
  f32 temp_ft1;
  f32 temp_ft1f;
  f32 temp_ft2;
  f32 temp_ft2f;
  f32 temp_fv0;
  f32 temp_fv0_2;
  f32 temp_fv0f;
  f32 temp_fv1;
  f32 temp_fv1_2;
  f32 temp_fv1f;
  f32 temp_fv1f_2;
  f32 temp_fv1f_3;
  f32 var_ft0;
  f32 var_ft0f;
  f32 var_ft1;
  f32 var_fv0;
  f32 var_fv0f;
  f32 var_fv1;
  f32 var_fv1f;
  s32 temp_t2;
  s32 var_a1;
  s32 var_t4;
  u32 signMask = 0x80000000;
  u16 *temp_t1;
  char *var_a2;
  char *var_a2_2;
  char *var_t3;
  s32 temp_a3;
  void *temp_v1;
  void *temp_v1_2;
  void *temp_v1_3;
  void *var_t0;
  var_t3 = *((u8 **) (((char *) arg0) + 0x14));
  var_t4 = 0;
  if ((*((u16 *) (((char *) arg0) + 0x30))) != 0)
  {
    var_t0 = var_t3 + 0x10;
    temp_ft2 = *((f32 *) 0x202288);
    temp_ft2f = *((f32 *) 0x20228C);
    __repair_rows:
    {
      do
      {
        {
          var_a1 = 1; var_a2_2 = (*((s32 *) (((char *) arg0) + 0x20))) + ((*((u16 *) (((char *) var_t0) - 0xA))) * 6); temp_t2 = *((s32 *) (((char *) arg0) + 0x18)); temp_v1 = temp_t2 + ((*((u16 *) var_a2_2)) * 6); temp_a3 = *((u8 *) var_t3); var_ft1 = (f32) (*((s16 *) (((char *) temp_v1) + 0))); var_fv0 = var_ft1; var_ft0 = (f32) (*((s16 *) (((char *) temp_v1) + 2)));
          do
          {
            var_fv0f = var_ft0;
          }
          while (0);
          var_ft0f = (f32) (*((s16 *) (((char *) temp_v1) + 4))); var_fv1 = var_ft0f;
          if ((s32) __repair_inline(temp_a3, 1))
          {
            var_a2 = var_a2_2 + 6;
            do
            {
              temp_v1_2 = temp_t2 + ((*((u16 *) var_a2)) * 6); temp_fv1f = (f32) (*((s16 *) (((char *) temp_v1_2) + 0)));
              if (temp_fv1f < var_ft1)
              {
                var_ft1 = temp_fv1f;
              }
              if (var_fv0 < temp_fv1f)
              {
                var_fv0 = temp_fv1f;
              }
              temp_fv1f_2 = (f32) (*((s16 *) (((char *) temp_v1_2) + 2)));
              if (temp_fv1f_2 < var_ft0)
              {
                var_ft0 = temp_fv1f_2;
              }
              if (var_fv0f < temp_fv1f_2)
              {
                do
                {
                  var_fv0f = temp_fv1f_2;
                }
                while (0);
              }
              temp_fv1f_3 = (f32) (*((s16 *) (((char *) temp_v1_2) + 4)));
              if (temp_fv1f_3 < var_ft0f)
              {
                var_ft0f = temp_fv1f_3;
              }
              if (var_fv1 < temp_fv1f_3)
              {
                var_fv1 = temp_fv1f_3;
              }
              var_a1 += 1; var_a2 += 6;
            }
            while (var_a1 < ((s32) temp_a3));
          }
          temp_ft1 = var_ft1 + ((var_fv0 - var_ft1) * temp_ft2); temp_ft1f = var_ft0 + ((var_fv0f - var_ft0) * temp_ft2); var_fv1f = 0.0f; var_a1 = 0; temp_ft0 = var_ft0f + ((var_fv1 - var_ft0f) * temp_ft2);
          if (temp_a3 != 0)
          {
            do
            {
 do { temp_v1_3 = temp_t2 + ((*((u16 *) var_a2_2)) * 6); temp_fv1 = ((f32) (*((s16 *) (((char *) temp_v1_3) + 0)))) - temp_ft1; temp_fv0f = ((f32) (*((s16 *) (((char *) temp_v1_3) + 2)))) - temp_ft1f; temp_fv0 = ((f32) (*((s16 *) (((char *) temp_v1_3) + 4)))) - temp_ft0; temp_fv1_2 = ((temp_fv1 * temp_fv1) + (temp_fv0f * temp_fv0f)) + (temp_fv0 * temp_fv0); if (var_fv1f < temp_fv1_2) { var_fv1f = temp_fv1_2; } } while (0);
              var_a1 += 1; var_a2_2 += 6;
            }
            while (var_a1 < ((s32) temp_a3));
          }
          temp_fv0_2 = sqrtf(var_fv1f);
          *((s16 *) (((char *) var_t0) + (-6))) = (s16) ((s32) temp_ft1);
          *((s16 *) (((char *) var_t0) + (-4))) = (s16) ((s32) temp_ft1f);
          *((s16 *) (((char *) var_t0) + (-2))) = (s16) ((s32) temp_ft0);
          if (!(temp_ft2f <= temp_fv0_2))
          {
            *((s16 *) (((char *) var_t0) + 0)) = (s16) ((s32) temp_fv0_2);
          }
          else
          {
            *((s16 *) (((char *) var_t0) + 0)) = (s16) (((s32) (temp_fv0_2 - temp_ft2f)) | 0x80000000);
          }
          var_t0 += 0x12; var_t4 += 1; var_t3 += 0x12;
        }
      }
      while (0);
    }

    if (var_t4 < ((s32) (*((u16 *) (((char *) arg0) + 0x30)))))
    {
      goto __repair_rows;
    }
  }
}
