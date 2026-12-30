extern f32 gTestBoundsMinX;
extern f32 gTestBoundsMinY;
extern f32 gTestBoundsMinZ;
extern f32 gTestBoundsMaxX;
extern f32 gTestBoundsMaxY;
extern f32 gTestBoundsMaxZ;
extern s32 gFrustumPlanes;
s32 test_box_against_frustum_planes(void *arg0, s32 arg1)
{
  s32 *var_v1;
  f32 temp_ft0;
  f32 temp_ft0f;
  f32 temp_ft1;
  f32 temp_fv1f;
  s32 var_a2;
  s32 var_a3;
  s32 var_t0;
  f32 var_f7;
  var_a3 = 0;
 do { var_a2 = 0; var_t0 = 1; var_v1 = &gFrustumPlanes; var_f7 = 0.0f; gTestBoundsMinX = *((f32 *) (((char *) arg0) + 0)); gTestBoundsMaxX = *((f32 *) (((char *) arg0) + 4)); gTestBoundsMinY = *((f32 *) (((char *) arg0) + 8)); gTestBoundsMaxY = *((f32 *) (((char *) arg0) + 0xC)); gTestBoundsMinZ = *((f32 *) (((char *) arg0) + 0x10)); gTestBoundsMaxZ = *((f32 *) (((char *) arg0) + 0x14)); loop_1: if ((arg1 >> var_a2) & 1) { temp_ft1 = *((f32 *) (((char *) var_v1) + 0)); temp_ft0f = *((f32 *) (((char *) var_v1) + 4)); temp_ft0 = *((f32 *) (((char *) var_v1) + 8)); temp_fv1f = *((f32 *) (((char *) var_v1) + 0xC)); if (!((((((*(*((f32 **) (((char *) var_v1) + 0x10)))) * temp_ft1) + ((*(*((f32 **) (((char *) var_v1) + 0x14)))) * temp_ft0f)) + ((*(*((f32 **) (((char *) var_v1) + 0x18)))) * temp_ft0)) - temp_fv1f) > var_f7)) { if ((((((*(*((f32 **) (((char *) var_v1) + 0x1C)))) * temp_ft1) + ((*(*((f32 **) (((char *) var_v1) + 0x20)))) * temp_ft0f)) + ((*(*((f32 **) (((char *) var_v1) + 0x24)))) * temp_ft0)) - temp_fv1f) > var_f7) { var_a3 |= var_t0 << var_a2; } goto block_5; } return -1; } block_5: var_a2 += 1; } while (0);
  var_v1 += 10;
  if (var_a2 >= 4)
  {
    return var_a3;
  }
  goto loop_1;
}

