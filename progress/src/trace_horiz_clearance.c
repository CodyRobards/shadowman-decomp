s32 build_yaw_matrix(f32);
f32 trace_sweep(f32 *, f32 *, s32);
extern s32 gYawMatrix;
extern s32 gSweepState;
extern s32 gTraceMode;
extern s32 gCamera;
typedef struct 
{
  float field_0;
  float field_4;
  float field_8;
} __repair_record_arg0;
inline static s8 *inline_fn(s32 *arg0)
{
  return (s8 *) arg0;
}

/**
 * Horizontal camera clearance probe used by update_camera_clearance(gCameraPos): builds the camera yaw
 * matrix, rotates two hardcoded horizontal offset vectors by it, adds the caller origin, and sweeps
 * downward from each (trace mode 3, radii 5 and 15). Returns a blocked constant if either sweep hits
 * (sweep state +0x78 set), otherwise the second sweep's hit distance fraction.
 */
f32 trace_horiz_clearance(void *origin)
{
  void *arg0;
  s32 *__base_D_80075568;
  s32 *__base_D_8006A510;
  f32 offsetVec[3];
  f32 sweepStart[3];
  f32 sweepEnd[3];
  f32 temp_fs0f;
  f32 temp_ft1;
  f32 temp_ft1_2;
  f32 temp_ft1f;
  f32 temp_ft1f_2;
  f32 temp_ft2f;
  f32 temp_ft3;
  f32 temp_fv0f_1;
  f32 temp_fv0f_2_;
  f32 temp_fv0f_2;
  f32 temp_fv0f_3;
  f32 temp_fv0f_4;
  f32 temp_fv1;
  f32 temp_fv1_2;
  f32 temp_fv1_3;
  f32 temp_fv1_4;
  f32 temp_fv1f;
  f32 temp_fv1f_2;
  f32 temp_fv1f_3;
  f32 temp_fv1f_4;
  f32 var_fv0;
  s8 *temp2;

  __base_D_80075568 = &gCamera;
  arg0 = origin;
  build_yaw_matrix(*((f32 *) (((s8 *) __base_D_80075568) + 0x1C)));
  temp_fs0f = *((f32 *) 0x2185DC);
  offsetVec[1] = temp_fs0f;
  temp_ft3 = *((f32 *) 0x2185E0);
  offsetVec[0] = temp_ft3;
  offsetVec[2] = *((f32 *) 0x2185E4);
  {
    s8 *temp;
    temp = (s8 *) offsetVec;
    {
      temp_ft1f = *((f32 *) (temp + 4));
    }
  }
  temp2 = (s8 *) offsetVec;
  temp_ft1 = *((f32 *) (temp2 + 8));
  temp_fv1f = (((*((f32 *) (((s8 *) (&gYawMatrix)) + 0))) * temp_ft3) + (temp_ft1f * (*((f32 *) (((s8 *) (&gYawMatrix)) + 4))))) + (temp_ft1 * (*((f32 *) (((s8 *) (&gYawMatrix)) + 8))));
  temp_fv0f_1 = (((*((f32 *) (((s8 *) (&gYawMatrix)) + 0xC))) * temp_ft3) + (temp_ft1f * (*((f32 *) (((s8 *) (&gYawMatrix)) + 0x10))))) + (temp_ft1 * (*((f32 *) (((s8 *) (&gYawMatrix)) + 0x14))));
  temp_fv1 = (((*((f32 *) (((s8 *) (&gYawMatrix)) + 0x18))) * temp_ft3) + (temp_ft1f * (*((f32 *) (((s8 *) (&gYawMatrix)) + 0x1C))))) + (temp_ft1 * (*((f32 *) (((s8 *) (&gYawMatrix)) + 0x20))));
  sweepStart[0] = temp_fv1f;
  sweepStart[1] = temp_fv0f_1;
  sweepStart[2] = temp_fv1;
  temp_fv1f_2 = temp_fv1f + ((__repair_record_arg0 *) arg0)->field_0;
  sweepStart[0] = temp_fv1f_2;
  temp_fv0f_2 = temp_fv0f_1 + ((__repair_record_arg0 *) arg0)->field_4;
  temp_fv0f_2_ = *((f32 *) 0x2185E8);
  sweepStart[1] = temp_fv0f_2;
  gTraceMode = 3;
  temp_fv1_2 = temp_fv1 + ((__repair_record_arg0 *) arg0)->field_8;
  sweepEnd[0] = temp_fv1f_2;
  sweepEnd[1] = temp_fv0f_2 - temp_fv0f_2_;
  sweepStart[2] = temp_fv1_2;
  sweepEnd[2] = temp_fv1_2;
  trace_sweep(sweepStart, sweepEnd, 0x40A00000);
  __base_D_8006A510 = &gSweepState;
  if (((*((s32 *) (((s8 *) __base_D_8006A510) + 0x78))) != 0) || ((build_yaw_matrix(*((f32 *) (inline_fn(__base_D_80075568) + 0x1C))), temp_ft2f = *((f32 *) 0x2185EC), offsetVec[1] = temp_fs0f, offsetVec[0] = temp_ft2f, offsetVec[2] = *((f32 *) 0x2185F0), temp_ft1f_2 = *((f32 *) (inline_fn(offsetVec) + 4)), temp_ft1_2 = *((f32 *) (inline_fn(offsetVec) + 8)), temp_fv1f_3 = (((*((f32 *) (inline_fn(&gYawMatrix) + 0))) * temp_ft2f) + (temp_ft1f_2 * (*((f32 *) (inline_fn(&gYawMatrix) + 4))))) + (temp_ft1_2 * (*((f32 *) (inline_fn(&gYawMatrix) + 8)))), temp_fv0f_3 = (((*((f32 *) (inline_fn(&gYawMatrix) + 0xC))) * temp_ft2f) + (temp_ft1f_2 * (*((f32 *) (inline_fn(&gYawMatrix) + 0x10))))) + (temp_ft1_2 * (*((f32 *) (inline_fn(&gYawMatrix) + 0x14)))), temp_fv1_3 = (((*((f32 *) (inline_fn(&gYawMatrix) + 0x18))) * temp_ft2f) + (temp_ft1f_2 * (*((f32 *) (inline_fn(&gYawMatrix) + 0x1C))))) + (temp_ft1_2 * (*((f32 *) (inline_fn(&gYawMatrix) + 0x20)))), sweepStart[0] = temp_fv1f_3, sweepStart[1] = temp_fv0f_3, sweepStart[2] = temp_fv1_3, temp_fv1f_4 = temp_fv1f_3 + ((__repair_record_arg0 *) arg0)->field_0, sweepStart[0] = temp_fv1f_4, temp_fv0f_4 = temp_fv0f_3 + ((__repair_record_arg0 *) arg0)->field_4, sweepStart[1] = temp_fv0f_4, temp_fv1_4 = temp_fv1_3 + ((__repair_record_arg0 *) arg0)->field_8, sweepEnd[0] = temp_fv1f_4, sweepEnd[1] = temp_fv0f_4 - temp_fv0f_2_, sweepStart[2] = temp_fv1_4, sweepEnd[2] = temp_fv1_4, var_fv0 = trace_sweep(sweepStart, sweepEnd, 0x41700000), (*((s32 *) (inline_fn(__base_D_8006A510) + 0x78))) != 0)))
  {
    var_fv0 = *((f32 *) 0x2185F4);
  }
  return var_fv0;
}


