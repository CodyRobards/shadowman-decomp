typedef struct 
{
  f32 x;
  f32 y;
  f32 z;
} Vec3f;
typedef struct 
{
  f32 nx;
  f32 ny;
  f32 nz;
  f32 d;
} FacePlane;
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
  FacePlane *planes;
  FaceVtxRef *refs;
} FaceMesh;
typedef struct 
{
  f32 x;
  f32 y;
  f32 z;
  s32 flags;
} ClipVtx;
typedef struct 
{
  u8 pad00[0x30];
  Vec3f pos;
} FaceCam;
extern FaceCam *gView;
extern ClipVtx *gTransitionPoints;
void transform_point_to_local(void *, Vec3f *, void *);
inline static s32 facing(FacePlane *p, Vec3f *v)
{
  if (((((p->nx * v->x) + (p->ny * v->y)) + (p->nz * v->z)) + p->d) < 0.0f)
  {
    return 0;
  }
  return 1;
}

inline static FacePlane *face_plane(FaceMesh *mesh, FaceRec *face)
{
  return &mesh->planes[face->planeIndex];
}

/* Sets header bit 0x80 on faces failing the camera plane/vertex tests; returns their total vertex count. */
s32 update_mesh_face_visibility(u8 *owner, FaceMesh *mesh, FaceRec *face, s32 faceCount, s32 cullFlags, u8 checkVerts)
{
  Vec3f eye;
  s32 culledVerts = 0;
  if (cullFlags & 1)
  {
    if (cullFlags & 2)
    {
      transform_point_to_local(gView, &eye, owner + 0x34);
    }
    else
    {
      eye = gView->pos;
    }
    if (checkVerts)
    {
      for (; faceCount != 0; faceCount--, face++)
      {
        s32 vertexFlagsAnd;
        s32 index;
        FaceVtxRef *vertexRef;
        if (face->h.b.flags & 4)
        {
          continue;
        }
        if (facing(face_plane(mesh, face), &eye))
        {
          face->h.word &= ~0x80;
        }
        else
        {
          vertexFlagsAnd = 0xFF;
          vertexRef = &mesh->refs[face->vtxStart];
          for (index = 0; index < face->h.b.count; vertexRef++)
          {
            vertexFlagsAnd &= gTransitionPoints[vertexRef->vtx].flags;
            index++;
          }

          if (vertexFlagsAnd)
          {
            face->h.word &= ~0x80;
          }
          else
          {
            culledVerts += face->h.b.count;
            face->h.word |= 0x80;
          }
        }
      }

      return culledVerts;
    }
    for (; faceCount != 0; faceCount--, face++)
    {
      if (face->h.b.flags & 4)
      {
        continue;
      }
      if (facing(face_plane(mesh, face), &eye))
      {
        face->h.word &= ~0x80;
      }
      else
      {
        culledVerts += face->h.b.count;
        face->h.word |= 0x80;
      }
    }

    return culledVerts;
  }
  if (checkVerts)
  {
    for (; faceCount != 0; faceCount--, face++)
    {
      s32 vertexFlagsAnd;
      s32 index;
      FaceVtxRef *vertexRef;
      if (face->h.b.flags & 4)
      {
        continue;
      }
      vertexFlagsAnd = 0xFF;
      vertexRef = &mesh->refs[face->vtxStart];
      for (index = 0; index < face->h.b.count; vertexRef++)
      {
        vertexFlagsAnd &= gTransitionPoints[vertexRef->vtx].flags;
        index++;
      }

      if (vertexFlagsAnd)
      {
        face->h.word &= ~0x80;
      }
      else
      {
        culledVerts += face->h.b.count;
        face->h.word |= 0x80;
      }
    }

    return culledVerts;
  }
  for (; faceCount != 0; faceCount--, face++)
  {
    culledVerts += face->h.b.count;
    face->h.word |= 0x80;
  }

  return culledVerts;
}
