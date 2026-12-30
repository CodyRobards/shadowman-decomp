s32 project_and_draw_model(void *, s32);
s32 build_instance_vertex_lights(void *);
s32 push_view_matrix(s32);
s32 pop_view_matrix(s32);
s32 multiply_3x4_matrices(f32 *, f32 *, f32 *);
s32 anglesToMatrix(void *, f32 *);
extern s32 gLoadedObject;
extern s32 gView;
extern s32 gUpdateFlags;
extern s32 gAltViewActive;
extern s32 gCameraTargets;
typedef struct
{
  unsigned char pad_0[24];
  int field_18;
  float field_1C;
  float field_20;
  float field_24;
  float field_28;
  float field_2C;
  float field_30;
  unsigned char pad_34[48];
  void *field_64;
  unsigned char pad_68[24];
  int field_80;
} __repair_record_temp_s1;
void draw_camera_space_object(void *arg0)
{
  f32 sp10[4];
  f32 sp20[4];
  f32 sp30[4];
  f32 *temp_s2;
  void *temp_s1;
  if ((gAltViewActive == 0) && (gUpdateFlags & 2))
  {
    temp_s1 = *((void **) (((char *) arg0) + 8));
    ((__repair_record_temp_s1 *) temp_s1)->field_18 = 0;
    ((__repair_record_temp_s1 *) temp_s1)->field_1C = *((f32 *) 0x218388);
    ((__repair_record_temp_s1 *) temp_s1)->field_20 = *((f32 *) 0x21838C);
    anglesToMatrix(temp_s1 + 0x18, sp10);
    ((__repair_record_temp_s1 *) temp_s1)->field_24 = 0;
    ((__repair_record_temp_s1 *) temp_s1)->field_28 = *((f32 *) 0x218390);
    ((__repair_record_temp_s1 *) temp_s1)->field_2C = *((f32 *) 0x218394);
    sp30[1] = ((__repair_record_temp_s1 *) temp_s1)->field_24;
    sp30[2] = ((__repair_record_temp_s1 *) temp_s1)->field_28;
    sp30[3] = ((__repair_record_temp_s1 *) temp_s1)->field_2C;
    if (((__repair_record_temp_s1 *) temp_s1)->field_30 != (*((f32 *) 0x218398)))
    {
      sp10[0] *= ((__repair_record_temp_s1 *) temp_s1)->field_30;
      sp20[0] *= ((__repair_record_temp_s1 *) temp_s1)->field_30;
      sp30[0] *= ((__repair_record_temp_s1 *) temp_s1)->field_30;
    }
    temp_s2 = (f32 *) (temp_s1 + 0x34);
    multiply_3x4_matrices((f32 *) (gCameraTargets + 0x80), sp10, (f32 *) (temp_s1 + 0x34));
    if ((*((u16 *) (((char *) ((__repair_record_temp_s1 *) temp_s1)->field_64) + 0x3C))) & 8)
    {
      build_instance_vertex_lights(temp_s1);
    }
    push_view_matrix(gView + 0x3C);
    multiply_3x4_matrices((f32 *) (gView + 0x3C), (f32 *) (temp_s1 + 0x34), (f32 *) (gView + 0x3C));
    {
      s32 v80 = ((__repair_record_temp_s1 *) temp_s1)->field_80;
      gLoadedObject = v80;
      project_and_draw_model(temp_s1, 1);
    }
    pop_view_matrix(gView + 0x3C);
  }
}
