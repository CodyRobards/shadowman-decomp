extern s32 project_and_draw_model(void *, s32);
extern s32 build_instance_vertex_lights(void *);
extern void push_view_matrix(f32 *);
extern void pop_view_matrix(f32 *);
extern void multiply_3x4_matrices(f32 *, f32 *, f32 *);
extern void anglesToMatrix(void *, f32 *);
extern void build_rotation_matrix(void *, void *, void *);
extern s32 gLoadedObject;
extern s32 gActorSlots[];
extern s32 gView;
extern s32 gCameraTargets;
inline static u8 *inline_fn(void *arg0)
{
  return (u8 *) arg0;
}

void transform_and_draw_object(void *arg0, s32 arg1)
{
  f32 sp10[4];
  f32 sp20[4];
  f32 sp30[4];
  s32 *ent = (s32 *) (inline_fn(gActorSlots) + (arg1 * 0x10));
  if (ent[1] == 8)
  {
    *((f32 *) (inline_fn(arg0) + 0x18)) = *((f32 *) 0x202C68);
    *((s32 *) (inline_fn(arg0) + 0x20)) = 0;
    *((f32 *) (inline_fn(arg0) + 0x1C)) = *((f32 *) 0x202C68);
    anglesToMatrix(inline_fn(arg0) + 0x18, &sp10[0]);
    sp30[1] = *((f32 *) (inline_fn(arg0) + 0x24));
    sp30[2] = *((f32 *) (inline_fn(arg0) + 0x28));
    sp30[3] = *((f32 *) (inline_fn(arg0) + 0x2C));
  }
  else
  {
    build_rotation_matrix(inline_fn(arg0) + 0x18, &sp10[0], inline_fn(arg0) + 0x24);
  }
  if ((*((f32 *) (inline_fn(arg0) + 0x30))) != (*((f32 *) 0x202C6C)))
  {
    sp10[0] *= *((f32 *) (inline_fn(arg0) + 0x30));
    sp20[0] *= *((f32 *) (inline_fn(arg0) + 0x30));
    sp30[0] *= *((f32 *) (inline_fn(arg0) + 0x30));
  }
  {
    f32 *p;
    p = &sp10[0];
    if (arg1 == 1)
    {
      multiply_3x4_matrices((f32 *) (gCameraTargets + 0x340), p, (f32 *) (inline_fn(arg0) + 0x34));
    }
    else
    {
      multiply_3x4_matrices((f32 *) (gCameraTargets + 0x240), p, (f32 *) (inline_fn(arg0) + 0x34));
    }
  }
  if ((*((u16 *) ((*((u8 **) (inline_fn(arg0) + 0x64))) + 0x3C))) & 8)
  {
    build_instance_vertex_lights(arg0);
  }
  push_view_matrix((f32 *) (gView + 0x3C));
  multiply_3x4_matrices((f32 *) (gView + 0x3C), (f32 *) (inline_fn(arg0) + 0x34), (f32 *) (gView + 0x3C));
  gLoadedObject = *((s32 *) (inline_fn(arg0) + 0x80));
  project_and_draw_model(arg0, 1);
  pop_view_matrix((f32 *) (gView + 0x3C));
}

