/* A mesh vertex position (s16 x/y/z), as stored in gTransitionPositions. */
typedef struct { s16 x, y, z; } V3s;
/* One gTransitionPoints entry: an f32 position plus a per-point flags word. */
typedef struct { f32 x, y, z; s32 flags; } XVtx;
/* One face of the mesh: a 16-bit header (big-endian, so byte 0 is count and
 * byte 1 is flags), then padding, the vertex-list start, plane and extents. */
typedef struct
{
  union
  {
    u16 word;
    struct
    {
      u8 count;   /* number of vertices in the face */
      u8 flags;   /* bit 2 (4): face skipped; bit 7 (0x80): draw mark */
    } b;
  } h;
  u8 pad2[4];
  u16 vtxStart;   /* index of the face's first entry in mesh->refs */
  u16 planeIndex; /* index into mesh->planes */
  s16 x;
  s16 y;
  s16 z;
  u16 radius;     /* bounding data for the face, read elsewhere */
} FaceRec;
/* One entry of a face's vertex list: the vertex index it points at. */
typedef struct
{
  u16 vtx;        /* indexes gTransitionPositions and gTransitionPoints */
  u16 pad[2];
} FaceVtxRef;
typedef struct
{
  u8 pad00[0x1C];
  void *planes;
  FaceVtxRef *refs;
} FaceMesh;
/* Base positions of the transition mesh's vertices. */
extern V3s *gTransitionPositions;
extern XVtx *gTransitionPoints;

/* Returns nonzero when the face's three vertices have a non-negative XY winding;
 * the caller skips such faces when flags bit 0 enables the facing test. */
inline static s32 face_winding_xy(FaceMesh *mesh, FaceRec *rec)
{
  FaceVtxRef *ref;
  u16 i, j, k;
  f32 ax, ay, bx, by, cx, cy;
  ref = &mesh->refs[rec->vtxStart];
  i = ref->vtx;
  ref++;
  j = ref->vtx;
  ref++;
  k = ref->vtx;
  ax = gTransitionPositions[i].x;
  ay = gTransitionPositions[i].y;
  bx = gTransitionPositions[j].x;
  by = gTransitionPositions[j].y;
  cx = gTransitionPositions[k].x;
  cy = gTransitionPositions[k].y;
  return (bx - ax) * (cy - by) - (cx - bx) * (by - ay) >= 0.0f;
}

/**
 * Walks count face records starting at rec and chooses which ones get drawn:
 * selected faces get bit 7 of their header flags byte set, unselected ones get
 * it cleared, and faces already marked with flag 4 are skipped untouched. The
 * choice applies the gTransitionPoints vertex-flags test when checkVertexFlags
 * is set (the flags word of every face vertex is ANDed; a nonzero result drops
 * the face) and the XY winding test when flags bit 0 is set. Returns the total
 * vertex count of the selected faces so the caller can allocate draw vertices.
 */
s32 select_transition_faces(FaceMesh *mesh, FaceRec *rec, s32 count, s32 flags, u8 checkVertexFlags)
{
  s32 vertexTotal = 0;
  if (flags & 1)
  {
    if (checkVertexFlags)
    {
      for (; count != 0; count--, rec++)
      {
        s32 vertexFlags;
        s32 i;
        FaceVtxRef *ref;
        if (rec->h.b.flags & 4)
        {
          continue;
        }
        if (face_winding_xy(mesh, rec))
        {
          rec->h.word &= ~0x80;
        }
        else
        {
          ref = &mesh->refs[rec->vtxStart];
          vertexFlags = 0xFF;
          for (i = 0; i < rec->h.b.count; ref++)
          {
            vertexFlags &= gTransitionPoints[ref->vtx].flags;
            i++;
          }
          if (vertexFlags)
          {
            rec->h.word &= ~0x80;
          }
          else
          {
            vertexTotal += rec->h.b.count;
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
        if (face_winding_xy(mesh, rec))
        {
          rec->h.word &= ~0x80;
        }
        else
        {
          vertexTotal += rec->h.b.count;
          rec->h.word |= 0x80;
        }
      }
    }
  }
  else
  {
    if (checkVertexFlags)
    {
      for (; count != 0; count--, rec++)
      {
        s32 vertexFlags;
        s32 i;
        FaceVtxRef *ref;
        if (rec->h.b.flags & 4)
        {
          continue;
        }
        vertexFlags = 0xFF;
        ref = &mesh->refs[rec->vtxStart];
        for (i = 0; i < rec->h.b.count; ref++)
        {
          vertexFlags &= gTransitionPoints[ref->vtx].flags;
          i++;
        }
        if (vertexFlags)
        {
          rec->h.word &= ~0x80;
        }
        else
        {
          vertexTotal += rec->h.b.count;
          rec->h.word |= 0x80;
        }
      }
    }
    else
    {
      for (; count != 0; count--, rec++)
      {
        vertexTotal += rec->h.b.count;
        rec->h.word |= 0x80;
      }
    }
  }
  return vertexTotal;
}
