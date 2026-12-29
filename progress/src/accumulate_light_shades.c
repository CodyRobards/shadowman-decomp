typedef struct 
{
  f32 x;
  f32 y;
  f32 z;
} Vec3f;
typedef struct 
{
  s8 nx;
  s8 ny;
  s8 nz;
  u8 used;
  u8 r;
  u8 g;
  u8 b;
  u8 a;
} LitColor;
typedef struct 
{
  LitColor *color;
  s32 saved;
} LitSave;
typedef struct 
{
  u8 pad0[4];
  Vec3f pos;
  f32 radius;
  f32 range;
  u8 pad18[4];
  u8 r;
  u8 g;
  u8 b;
  u8 pad1F;
  Vec3f lastPos;
} Light;
typedef struct 
{
  u16 vtx;
  u16 pad2;
  u16 color;
} LitPoly;
typedef struct 
{
  u16 area;
  u8 pad2[6];
  u16 polyCount;
  u8 padA[0xE];
  s16 x;
  s16 y;
  s16 z;
  u16 radius;
  u8 pad20[8];
} LitGroup;
typedef struct 
{
  u8 pad0[6];
  u16 firstPoly;
  u8 pad8[0xA];
} LitArea;
typedef struct 
{
  u8 pad0[0x14];
  LitArea *areas;
  s16 *verts;
  u8 pad1C[4];
  LitPoly *polys;
} LitWorld;
typedef struct 
{
  u8 pad0[8];
  LitGroup *groups;
  u8 padC[0x14];
  s16 groupCount;
} LitMap;
extern LitMap *gCurrentLevel;
extern LitColor *gShadeTable;
extern Vec3f gLevelOrigin;
extern LitWorld *gActiveModel;
extern LitSave gSavedShades[];
extern u32 gSavedShadeCount;
/* Kept as helpers so the shade math groups exactly as the target does. */
inline static float fmul(f32 a, f32 b)
{
  return a * b;
}

inline static float fdiv(f32 a, f32 b)
{
  return a / b;
}

/**
 * Bakes one light into the level's vertex shade table. It walks every lit group of the current
 * level, skips groups outside lightRadius + group radius, and for each polygon vertex inside the
 * light's range adds the light's colour (scaled by the diffuse term of the vertex normal times the
 * distance falloff) to gShadeTable[poly->color], clamping each channel to 255. The shade's original
 * RGBA is copied into gSavedShades once per colour - up to 4000 entries, which also ends the pass -
 * so the level lighting can be restored afterwards. The light's position is remembered in
 * light->lastPos and rebased onto gLevelOrigin first.
 */
void accumulate_light_shades(Light *light)
{
  Vec3f pos;
  Vec3f d;
  f32 dot;
  f32 range;
  f32 lightRadius;
  f32 dist;
  f32 f;
  LitGroup *grp;
  s32 r;
  s32 g;
  s32 b;
  s32 i;
  s32 j;
  LitPoly *poly;
  LitColor *c;
  s16 *v;
  range = light->range;
  if (range == 0.0f)
  {
    return;
  }
  lightRadius = light->radius;
  pos.x = light->pos.x;
  light->lastPos.x = pos.x;
  pos.y = light->pos.y;
  light->lastPos.y = pos.y;
  pos.z = light->pos.z;
  light->lastPos.z = pos.z;
  pos.x -= gLevelOrigin.x;
  pos.y -= gLevelOrigin.y;
  pos.z -= gLevelOrigin.z;
  grp = gCurrentLevel->groups;
  for (i = 0; i < gCurrentLevel->groupCount; i++, grp++)
  {
    f32 rad;
    d.x = grp->x - pos.x;
    d.y = grp->y - pos.y;
    d.z = grp->z - pos.z;
    dist = ((d.x * d.x) + (d.y * d.y)) + (d.z * d.z);
    rad = lightRadius + grp->radius;
    rad = rad * rad;
    if (rad <= dist)
    {
      continue;
    }
    {
        LitWorld *world;
        u16 areaIndex;
        LitArea *areaPtr;
        world = gActiveModel;
        areaIndex = grp->area;
        areaPtr = &world->areas[areaIndex];
        poly = &world->polys[areaPtr->firstPoly];
    }
    for (j = 0; j < grp->polyCount; j++, poly++)
    {
      v = &gActiveModel->verts[poly->vtx * 3];
      d.x = v[0] - pos.x;
      d.y = v[1] - pos.y;
      d.z = v[2] - pos.z;
      dist = ((d.x * d.x) + (d.y * d.y)) + (d.z * d.z);
      if (range <= dist)
      {
        continue;
      }
      c = &gShadeTable[poly->color];
      {
        f32 *out = &dot;
        *out = c->nx * d.x;
        *out += c->ny * d.y;
        *out = ((*out) + (c->nz * d.z)) * 0.007874016f;
      }
      if (dot <= 0.0f)
      {
        continue;
      }
      dot = fmul(dot, dot);
      if (dist != 0.0f)
      {
        dot = fdiv(dot, dist);
      }
      f = 1.0f - fdiv(dist, range);
      f = fmul(fmul(f, f), dot);
      r = fmul(f, light->r);
      g = fmul(f, light->g);
      b = fmul(f, light->b);
      if (gSavedShadeCount >= 4000)
      {
        return;
      }
      if (c->used == 0)
      {
        gSavedShades[gSavedShadeCount].color = c;
        gSavedShades[gSavedShadeCount].saved = *((s32 *) (&c->r));
        gSavedShadeCount++;
        c->used = 1;
      }
      r += c->r;
      g += c->g;
      b = b + c->b;
      if (r >= 0x100)
      {
        r = 0xFF;
      }
      if (g >= 0x100)
      {
        g = 0xFF;
      }
      if (b >= 0x100)
      {
        b = 0xFF;
      }
      c->r = r;
      c->g = g;
      c->b = b;
    }

  }

}
