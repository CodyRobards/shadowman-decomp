#include "decompdecomp_sync_bb8914b4f8c379155ec2.h"
#line 1 "func.c"
typedef struct 
{
  u8 count;
  u8 pad1[5];
  u16 first;
  u8 pad8[2];
  s16 cx;
  s16 cy;
  s16 cz;
  u16 radius;
} Grp316D4;
typedef struct 
{
  s16 x;
  s16 y;
  s16 z;
} Vtx316D4;
typedef struct 
{
  u16 a;
  u16 b;
  u16 c;
} Tri316D4;
typedef struct 
{
  u8 pad0[0x14];
  Grp316D4 *groups;
  Vtx316D4 *verts;
  u8 pad1C[4];
  Tri316D4 *tris;
  u8 pad24[0xC];
  u16 numGroups;
} Mdl316D4;
inline static int inline_fn(int arg0)
{
  return arg0;
}

void func_802316D4(Mdl316D4 *m)
{
  s32 i;
  s32 j;
  Grp316D4 *g = m->groups;
  for (i = 0; i < m->numGroups; g++, i++)
  {
    s32 count = g->count;
    Tri316D4 *t = &m->tris[g->first];
    Vtx316D4 *verts = m->verts;
    Vtx316D4 *v = &verts[t[0].a];
    f32 minX;
    f32 minY;
    f32 minZ;
    f32 maxX;
    f32 maxY;
    f32 maxZ;
    f32 cx;
    f32 cy;
    f32 cz;
    f32 best;
    f32 r;
    f32 halfC;
    f32 threshC;
    u32 tmp;
    halfC = *((f32 *) 0x202288);
    threshC = *((f32 *) 0x20228C);
    minX = (maxX = v->x);
    minY = (maxY = v->y);
    minZ = (maxZ = v->z);
    for (j = 1; j < count; j++)
    {
      v = &verts[t[j].a];
      if (v->x < minX)
      {
        minX = v->x;
      }
      if (v->x > maxX)
      {
        maxX = v->x;
      }
      if (v->y < minY)
      {
        minY = v->y;
      }
      if (v->y > maxY)
      {
        maxY = v->y;
      }
      if (v->z < minZ)
      {
        minZ = v->z;
      }
      if (v->z > maxZ)
      {
        maxZ = v->z;
      }
    }

    cx = minX + ((maxX - minX) * halfC);
    cy = minY + ((maxY - minY) * halfC);
    cz = minZ + ((maxZ - minZ) * halfC);
    best = 0.0f;
    for (j = (float) 0; j < count; j++)
    {
      f32 dx;
      f32 dy;
      f32 dz;
      f32 d;
      v = &verts[t[j].a];
      dx = v->x - cx;
      dy = v->y - cy;
      dz = v->z - cz;
      d = ((dx * dx) + (dy * dy)) + (dz * dz);
      if (best < d)
      {
        best = d;
      }
    }

    r = sqrtf(best);
    g->cx = cx;
    g->cy = cy;
    g->cz = cz;
    if (!(threshC <= r))
    {
      tmp = (s32) r;
    }
    else
    {
      r -= threshC;
      tmp = (s32) r;
      tmp |= inline_fn(0x80000000);
    }
    g->radius = tmp;
  }

}
