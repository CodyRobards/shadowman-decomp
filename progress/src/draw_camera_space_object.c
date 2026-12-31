s32 project_and_draw_model(void *, s32);
s32 build_instance_vertex_lights(void *);
s32 push_view_matrix(s32);
s32 pop_view_matrix(s32);
s32 multiply_3x4_matrices(f32 *, f32 *, f32 *);
s32 angles_to_matrix(void *, f32 *);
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
/**
 * Draw callback for an object fixed in camera space: when drawing is enabled and no alternate view is
 * active, it overwrites the linked object's rotation and position with constants, premultiplies the
 * camera-target matrix, optionally builds its vertex lights, and draws its model.
 */
void draw_camera_space_object(void *holder)
{
  f32 rotationMatrix[4];
  f32 rotationMatrixRow2[4];
  f32 rotationMatrixRow3[4];
  f32 *objMatrix;
  void *obj;
  if ((gAltViewActive == 0) && (gUpdateFlags & 2))
  {
    obj = *((void **) (((char *) holder) + 8));
    ((__repair_record_temp_s1 *) obj)->field_18 = 0;
    ((__repair_record_temp_s1 *) obj)->field_1C = *((f32 *) 0x218388);
    ((__repair_record_temp_s1 *) obj)->field_20 = *((f32 *) 0x21838C);
    angles_to_matrix(obj + 0x18, rotationMatrix);
    ((__repair_record_temp_s1 *) obj)->field_24 = 0;
    ((__repair_record_temp_s1 *) obj)->field_28 = *((f32 *) 0x218390);
    ((__repair_record_temp_s1 *) obj)->field_2C = *((f32 *) 0x218394);
    rotationMatrixRow3[1] = ((__repair_record_temp_s1 *) obj)->field_24;
    rotationMatrixRow3[2] = ((__repair_record_temp_s1 *) obj)->field_28;
    rotationMatrixRow3[3] = ((__repair_record_temp_s1 *) obj)->field_2C;
    if (((__repair_record_temp_s1 *) obj)->field_30 != (*((f32 *) 0x218398)))
    {
      rotationMatrix[0] *= ((__repair_record_temp_s1 *) obj)->field_30;
      rotationMatrixRow2[0] *= ((__repair_record_temp_s1 *) obj)->field_30;
      rotationMatrixRow3[0] *= ((__repair_record_temp_s1 *) obj)->field_30;
    }
    objMatrix = (f32 *) (obj + 0x34);
    multiply_3x4_matrices((f32 *) (gCameraTargets + 0x80), rotationMatrix, (f32 *) (obj + 0x34));
    if ((*((u16 *) (((char *) ((__repair_record_temp_s1 *) obj)->field_64) + 0x3C))) & 8)
    {
      build_instance_vertex_lights(obj);
    }
    push_view_matrix(gView + 0x3C);
    multiply_3x4_matrices((f32 *) (gView + 0x3C), (f32 *) (obj + 0x34), (f32 *) (gView + 0x3C));
    {
      s32 modelList = ((__repair_record_temp_s1 *) obj)->field_80;
      gLoadedObject = modelList;
      project_and_draw_model(obj, 1);
    }
    pop_view_matrix(gView + 0x3C);
  }
}
