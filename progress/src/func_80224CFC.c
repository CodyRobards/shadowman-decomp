typedef struct { s16 x, y, z; } V3s;
typedef struct { f32 x, y, z; s32 flags; } XVtx;
typedef struct
{
  union
  {
    u16 word;
    struct
    {
      u8 count;
      u8 flags;
    } b;
  } h;
  u8 pad2[4];
  u16 vtxStart;
  u16 planeIndex;
  s16 x;
  s16 y;
  s16 z;
  u16 radius;
} FaceRec;
typedef struct
{
  u16 vtx;
  u16 pad[2];
} FaceVtxRef;
typedef struct
{
  u8 pad00[0x1C];
  void *planes;
  FaceVtxRef *refs;
} FaceMesh;
extern V3s *D_800619D4;
extern XVtx *gTransitionPoints;

inline static s32 facing2(FaceMesh *mesh, FaceRec *rec)
{
  FaceVtxRef *p;
  u16 i, j, k;
  f32 ax, ay, bx, by, cx, cy;
  p = &mesh->refs[rec->vtxStart];
  i = p->vtx;
  p++;
  j = p->vtx;
  p++;
  k = p->vtx;
  ax = D_800619D4[i].x;
  ay = D_800619D4[i].y;
  bx = D_800619D4[j].x;
  by = D_800619D4[j].y;
  cx = D_800619D4[k].x;
  cy = D_800619D4[k].y;
  return (bx - ax) * (cy - by) - (cx - bx) * (by - ay) >= 0.0f;
}

s32 func_80224CFC(FaceMesh *mesh, FaceRec *rec, s32 count, s32 flags, u8 checkVerts)
{
  s32 total = 0;
  if (flags & 1)
  {
    if (checkVerts)
    {
      for (; count != 0; count--, rec++)
      {
        s32 andFlags;
        s32 i;
        FaceVtxRef *ref;
        if (rec->h.b.flags & 4)
        {
          continue;
        }
        if (facing2(mesh, rec))
        {
          rec->h.word &= ~0x80;
        }
        else
        {
          ref = &mesh->refs[rec->vtxStart];
          andFlags = 0xFF;
          for (i = 0; i < rec->h.b.count; ref++)
          {
            andFlags &= gTransitionPoints[ref->vtx].flags;
            i++;
          }
          if (andFlags)
          {
            rec->h.word &= ~0x80;
          }
          else
          {
            total += rec->h.b.count;
            rec->h.word |= 0x80;
          }
        }
      }
    }
    else
    {
      for (; count != 0; count--, rec++)
      {
        if (rec->h.b.flags & 4)
        {
          continue;
        }
        if (facing2(mesh, rec))
        {
          rec->h.word &= ~0x80;
        }
        else
        {
          total += rec->h.b.count;
          rec->h.word |= 0x80;
        }
      }
    }
  }
  else
  {
    if (checkVerts)
    {
      for (; count != 0; count--, rec++)
      {
        s32 andFlags;
        s32 i;
        FaceVtxRef *ref;
        if (rec->h.b.flags & 4)
        {
          continue;
        }
        andFlags = 0xFF;
        ref = &mesh->refs[rec->vtxStart];
        for (i = 0; i < rec->h.b.count; ref++)
        {
          andFlags &= gTransitionPoints[ref->vtx].flags;
          i++;
        }
        if (andFlags)
        {
          rec->h.word &= ~0x80;
        }
        else
        {
          total += rec->h.b.count;
          rec->h.word |= 0x80;
        }
      }
    }
    else
    {
      for (; count != 0; count--, rec++)
      {
        total += rec->h.b.count;
        rec->h.word |= 0x80;
      }
    }
  }
  return total;
}
