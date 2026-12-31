typedef struct 
{
  f32 x;
  f32 y;
  f32 z;
} Vec3F;
typedef struct 
{
  s16 x;
  s16 y;
  s16 z;
  s16 flags;
  s16 s;
  s16 t;
  s32 c;
} VtxS;
typedef struct 
{
  Vec3F pos;
  f32 growthStep;
  u8 pad10[0x18];
  f32 yawAngle;
  u8 pad2C[0x20];
  f32 halfSize;
  f32 lifeTotal;
  f32 lifeRemaining;
} ExpandingQuadSource;
typedef struct 
{
  Vec3F corner[4];
  s32 shadeCount;
} LocalQuad;
VtxS *alloc_vertices(s32);
s32 queue_primitive(void *, s32, s32, s32, s32, void *);
s32 build_yaw_matrix(f32);
u8 *acquire_object(s32);
extern u8 *gLoadedObject;
extern f32 gYawMatrix[3][3];
extern Vec3F *gView;
extern f32 gEffectFrameTimes[];
inline static void mtxVec(f32 m00, f32 (*m)[3], Vec3F *out, Vec3F *in)
{
  f32 x = in->x;
  f32 y = in->y;
  f32 z = in->z;
  out->x = ((x * m00) + (y * m[0][1])) + (z * m[0][2]);
  out->y = ((x * m[1][0]) + (y * m[1][1])) + (z * m[1][2]);
  out->z = ((x * m[2][0]) + (y * m[2][1])) + (z * m[2][2]);
}

inline static ExpandingQuadSource *inline_fn(ExpandingQuadSource *obj)
{
  return obj;
}

/**
 * Effect drawer for an expanding ground quad (reached through the effect
 * dispatch table). Each call grows the quad: halfSize increases by
 * growthStep, which itself is scaled, and lifeRemaining ticks down by the
 * effect clock delta (gEffectFrameTimes[1]), clamped at 0. If four vertices can
 * be allocated and texture object 0x15 acquired, the four y=0 corners at
 * +/-halfSize are rotated by yawAngle, moved to pos relative to the view,
 * given UVs from the object's texel size, and queued as one primitive.
 * The vertex color fades with the remaining-life fraction
 * (lifeRemaining/lifeTotal). Does nothing if allocation/acquisition
 * fails or the shade count computes to 0.
 */
void draw_expanding_effect_quad(ExpandingQuadSource *obj)
{
  Vec3F rotated;
  LocalQuad quad;
  VtxS *vertices;
  u8 *textureObject;
  s32 cornerIndex;
  s32 color;
  f32 m00;
  obj->halfSize = obj->halfSize + obj->growthStep;
  obj->growthStep = obj->growthStep * (*((f32 *) 0x215940));
  obj->lifeRemaining = inline_fn(obj)->lifeRemaining - gEffectFrameTimes[1];
  if (obj->lifeRemaining <= 0.0f)
  {
    obj->lifeRemaining = 0.0f;
  }
  vertices = alloc_vertices(4);
  if (vertices == NULL)
  {
    return;
  }
  gLoadedObject = acquire_object(0x15);
  if (gLoadedObject == NULL)
  {
    return;
  }
  build_yaw_matrix(obj->yawAngle);
  quad.shadeCount = (s32) ((obj->lifeRemaining / obj->lifeTotal) * (*((f32 *) 0x215944)));
  if (quad.shadeCount == 0)
  {
    return;
  }
  quad.corner[0].x = -obj->halfSize;
  quad.corner[0].y = 0.0f;
  quad.corner[0].z = -obj->halfSize;
  quad.corner[1].x = obj->halfSize;
  quad.corner[1].y = 0.0f;
  quad.corner[1].z = -obj->halfSize;
  quad.corner[2].x = obj->halfSize;
  quad.corner[2].y = 0.0f;
  quad.corner[2].z = obj->halfSize;
  quad.corner[3].x = -obj->halfSize;
  quad.corner[3].y = 0.0f;
  quad.corner[3].z = obj->halfSize;
  color = ((u8) quad.shadeCount) - 0x100;
  m00 = gYawMatrix[0][0];
  for (cornerIndex = 3; cornerIndex != (-1); cornerIndex--)
  {
    mtxVec(m00, gYawMatrix, &rotated, &quad.corner[cornerIndex]);
    vertices[cornerIndex].x = (rotated.x + obj->pos.x) - gView->x;
    vertices[cornerIndex].y = (rotated.y + obj->pos.y) - gView->y;
    vertices[cornerIndex].z = (rotated.z + obj->pos.z) - gView->z;
  }

  textureObject = gLoadedObject;
  vertices[0].flags = 0;
  vertices[0].t = 0;
  vertices[0].s = 0;
  vertices[0].c = color;
  vertices[1].flags = 0;
  vertices[1].s = textureObject[4] << 6;
  vertices[1].t = 0;
  vertices[1].c = color;
  vertices[2].flags = 0;
  vertices[2].s = textureObject[4] << 6;
  vertices[2].t = textureObject[5] << 6;
  vertices[2].c = color;
  vertices[3].flags = 0;
  vertices[3].s = 0;
  vertices[3].t = textureObject[5] << 6;
  vertices[3].c = color;
  if (textureObject != NULL)
  {
    queue_primitive(vertices, 0, 0, 4, 0, textureObject);
  }
}
