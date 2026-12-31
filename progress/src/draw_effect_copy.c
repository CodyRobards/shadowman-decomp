typedef struct { f32 x, y, z; } Vec3_AE290;
typedef struct {
  u8 pad0[0x18];
  Vec3_AE290 rot;
  Vec3_AE290 pos;
  f32 scale;
  f32 mtx[3][3];
  u8 pad58[0xC];
  s32 unk64;
  s32 unk68;
  s32 unk6C;
  u8 alphaByte;
  u8 pad71[0xF];
  s32 acquiredObject;
  u8 pad84[0xC];
} Draw_AE290;
typedef struct { u32 count; s32 pad4; Vec3_AE290 pts[1]; } Path_AE290;
typedef struct {
  u8 pad0[0xC];
  Path_AE290 *path;
  u8 pad10[0x1C];
  f32 lifeTotal;
  f32 lifeRemaining;
  u8 pad34[0x1D];
  s8 state;
  u8 pad52[2];
  Vec3_AE290 pos;
  u8 pad60[0x24];
  Vec3_AE290 rot;
} Obj_AE290;
extern s32 gLoadedObject;
extern s32 gEffectModelObjectId;
extern u8 gEffectColor[];
s32 acquire_object(s32);
s32 get_model(s32, f32);
void draw_line(void *, void *, f32, s32, s32, s32, s32, void *);
void build_euler_matrix(f32 *, f32 (*)[3]);
void set_model_color(s32, s32, s32, s32);
void draw_object(void *, s32, s32, s32);

/**
 * Draws one fading effect copy. Unless state is 2, it draws the segments
 * of the copy's path as lines whose alpha (0x20 - segment*0x20/count)
 * fades along the path (types 0/1/3 for first/middle/last segment).
 * In state 2 it instead draws model 0x11 at the copy's position and
 * rotation, scaled by 1.5 * (1 - remaining/total life) and tinted with
 * the remaining-life ratio. Acquires the line/object resources first;
 * returns early if acquisition or (in path mode) the path is missing.
 */
void draw_effect_copy(Obj_AE290 *effectCopy)
{
  Draw_AE290 draw;
  Path_AE290 *path;
  u32 segmentIndex;
  s32 segmentType;
  f32 w;
  u8 fadeByte;

  path = effectCopy->path;
  gLoadedObject = acquire_object(0x26);
  if (gLoadedObject == 0) {
    return;
  }
  if (effectCopy->state != 2) {
    if (path == NULL || path->count == 0) {
      return;
    }
    for (segmentIndex = 0; segmentIndex < path->count - 1; segmentIndex++) {
      if (segmentIndex == 0) {
        segmentType = 0;
      } else if (segmentIndex != path->count - 2) {
        segmentType = 1;
      } else {
        segmentType = 3;
      }
      fadeByte = effectCopy->lifeRemaining / effectCopy->lifeTotal;
      draw_line(&path->pts[segmentIndex], &path->pts[segmentIndex + 1], 0x20 - ((segmentIndex << 5) / path->count), segmentType, 0xFF, 0x46, 0, gEffectColor);
    }
  } else {
    draw.acquiredObject = acquire_object(gEffectModelObjectId);
    if (draw.acquiredObject == 0) {
      return;
    }
    draw.pos = effectCopy->pos;
    draw.rot = effectCopy->rot;
    draw.unk64 = get_model(0x11, 0.0f);
    draw.unk6C = 0;
    draw.unk68 = 0;
    draw.alphaByte = 0xFF;
    draw.scale = 1.5f - ((effectCopy->lifeRemaining / effectCopy->lifeTotal) * 1.5f);
    build_euler_matrix(&draw.rot.x, draw.mtx);
    fadeByte = ((effectCopy->lifeRemaining / effectCopy->lifeTotal) * 255.0f);
    set_model_color(draw.alphaByte, (u8)fadeByte, (u8)fadeByte, (u8)fadeByte);
    draw_object(&draw, 6, 0x46, -1);
  }
}
