typedef struct 
{
  f32 x;
  f32 y;
  f32 z;
} Vec3;
typedef struct 
{
  f32 m[3][3];
  Vec3 t;
} Mtx34;
typedef struct 
{
  u8 data[0x18];
} Handle;
typedef struct 
{
  Vec3 pos;
  Vec3 rot;
  f32 scale;
  Mtx34 mtx;
  s32 model;
  s32 zero50;
  s32 zero54;
  u8 alpha;
  u8 pad59[0xF];
  s32 savedObject;
  u8 pad6C[0xC];
} Work;
s8 *set_mem(s8 *, s8, s32);
s32 acquire_object(s32);
s32 get_model(s32, f32);
void update_model_ripple(Handle *, u8, s32, s32, f32);
void stamp_per_vertex_byte(Handle *, u16);
void push_view_matrix(void *);
void angles_to_matrix(Work *, Mtx34 *);
void multiply_3x4_matrices(void *, void *, void *);
void build_instance_vertex_lights(Handle *);
void project_and_draw_model(Handle *, s32);
void pop_view_matrix(void *);
extern s32 gLoadedObject;
extern u8 *gView;
extern u8 *gCameraTargets;
/**
 * Draws one effect model instance (called by draw_mirrored_effect_models,
 * which draws model 9 twice, mirrored, for an effect slot). Saves the
 * previously loaded object, resolves the model for (modelId, frame) — the
 * frame goes through the unsigned-to-double conversion against the 2^32
 * constant at 0x20E498 — ripples the model with the given alpha/rotation/
 * phase/t, stamps the per-vertex byte, then projects it with the slot's
 * camera-target matrix (slot * 0x40) multiplied by the diagonal scale factors
 * into the view matrix, builds its vertex lights and draws it. The work scale
 * is a fixed ROM float (0x20E490). The goto/volatile scaffolding around the
 * conversion and the ripple call is kept as in the matching original.
 */
void draw_model_instance(s32 modelId, u32 frame, s32 objectId, s32 vertexByte, s32 cameraMatrixSlot, Vec3 *position, f32 *scaleFactors, unsigned char alpha, s32 model, volatile s32 rippleRotation, volatile s32 ripplePhase, volatile f32 rippleT)
{
  Handle instance;
  Work work;
  Mtx34 combined;
  Mtx34 scaleMatrix;
  u8 *viewMatrix;
  set_mem((s8 *)&scaleMatrix, 0, 0x30);
  work.pos = *position;
  work.rot.x = 0;
  work.rot.y = 0;
  work.rot.z = 0;
  work.zero50 = 0;
  work.zero54 = 0;
  work.scale = *((f32 *) 0x20E490);
  work.alpha = alpha;
  work.savedObject = acquire_object(objectId);
  {
    f64 d = (s32) frame;
    loop_goto_1:
    {
      if (((s32) frame) < 0)
      {
        d += *((f64 *) 0x20E498);
      }
    }
    if (0)
    {
        goto loop_goto_1;
    }
    model = get_model(modelId, (f32) d);
  }
  { s32 a = rippleRotation; s32 b = ripplePhase; f32 f = rippleT; work.model = model; update_model_ripple(&instance, alpha, a, b, f); }
  stamp_per_vertex_byte(&instance, vertexByte);
  scaleMatrix.m[0][0] = scaleFactors[0];
  scaleMatrix.m[1][1] = scaleFactors[1];
  scaleMatrix.m[2][2] = scaleFactors[2];
  push_view_matrix(gView + 0x3C);
  angles_to_matrix(&work, &work.mtx);
  work.mtx.t.x = work.rot.x;
  work.mtx.t.y = work.rot.y;
  work.mtx.t.z = work.rot.z;
  multiply_3x4_matrices(gCameraTargets + (cameraMatrixSlot << 6), &work.mtx, &combined);
  multiply_3x4_matrices(&combined, &scaleMatrix, &combined);
  viewMatrix = gView + 0x3C;
  multiply_3x4_matrices(viewMatrix, &combined, viewMatrix);
  build_instance_vertex_lights(&instance);
  gLoadedObject = work.savedObject;
  project_and_draw_model(&instance, 1);
  pop_view_matrix(gView + 0x3C);
}
