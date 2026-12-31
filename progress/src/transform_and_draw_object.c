extern s32 project_and_draw_model(void *, s32);
extern s32 build_instance_vertex_lights(void *);
extern void push_view_matrix(f32 *);
extern void pop_view_matrix(f32 *);
extern void multiply_3x4_matrices(f32 *, f32 *, f32 *);
extern void angles_to_matrix(void *, f32 *);
extern void build_rotation_matrix(void *, void *, void *);
extern s32 gLoadedObject;
extern s32 gActorSlots[];
extern u8 *gView;
extern u8 *gCameraTargets;

typedef struct {
    u8 pad00[0x18];
    f32 rx, ry, rz;
    f32 pos[3];
    f32 scale;
    f32 matrix[12];
    void *model;
    u8 pad68[0x18];
    s32 tex;
} EffectDrawObject;

typedef struct {
    u8 pad00[0x3C];
    u16 flags;
} EffectModelFlags;

inline static u8 *inline_fn(void *arg0)
{
  return (u8 *) arg0;
}

/* Builds the object's rotation/translation matrix, premultiplies it by the camera
 * target matrix and the view matrix, and draws the model with instance lighting
 * if the model's flags ask for it. Slot 1 uses the +0x340 camera target, others +0x240. */
void transform_and_draw_object(EffectDrawObject *object, s32 slot) {
  f32 row0[4];
  f32 row1[4];
  f32 row2[4];
  s32 *slotEntry = (s32 *) (inline_fn(gActorSlots) + (slot * 0x10));

  if (slotEntry[1] == 8) {
    object->rx = *((f32 *) 0x202C68);
    object->rz = 0;
    object->ry = *((f32 *) 0x202C68);
    angles_to_matrix(&object->rx, &row0[0]);
    row2[1] = object->pos[0];
    row2[2] = object->pos[1];
    row2[3] = object->pos[2];
  } else {
    build_rotation_matrix(&object->rx, &row0[0], object->pos);
  }
  if (object->scale != (*((f32 *) 0x202C6C))) {
    row0[0] *= object->scale;
    row1[0] *= object->scale;
    row2[0] *= object->scale;
  }
  {
    f32 *matrix;
    matrix = &row0[0];
    if (slot == 1) {
      multiply_3x4_matrices((f32 *) (gCameraTargets + 0x340), matrix, object->matrix);
    } else {
      multiply_3x4_matrices((f32 *) (gCameraTargets + 0x240), matrix, object->matrix);
    }
  }
  if (((EffectModelFlags *) object->model)->flags & 8) {
    build_instance_vertex_lights(object);
  }
  push_view_matrix((f32 *) (gView + 0x3C));
  multiply_3x4_matrices((f32 *) (gView + 0x3C), object->matrix, (f32 *) (gView + 0x3C));
  gLoadedObject = object->tex;
  project_and_draw_model(object, 1);
  pop_view_matrix((f32 *) (gView + 0x3C));
}
