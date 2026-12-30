typedef struct
{
  f32 x;
  f32 y;
  f32 z;
  f32 r;
} Sphere;

typedef struct
{
  f32 a;
  f32 b;
  f32 c;
  f32 d;
} CollisionPlane;

typedef struct
{
  u16 unk0[4];
  u16 plane;
  s16 x;
  s16 y;
  s16 z;
  u16 r;
} MeshFace;

typedef struct
{
  char pad0[0x14];
  MeshFace *faces;
  char pad18[4];
  CollisionPlane *planes;
  char pad20[0x10];
  u16 count;
} Mesh;

extern f32 fabsf(f32);
extern void *gActiveModel;

/**
 * Tests whether a sphere comes near any face of a mesh. The mesh is
 * published to gActiveModel, then for each face: the sphere centre must
 * be closer than the sphere radius to the face's plane (a*x + b*y + c*z
 * + d), and the squared distance from the sphere centre to the face
 * centre (face->x/y/z) must be less than faceRadius^2 + 4*sphereRadius^2.
 * Returns 1 on the first such face, otherwise 0.
 */
s32 sphere_near_mesh_faces(Sphere *sphere, Mesh *mesh)
{
  f32 sphereRadiusSq4;
  CollisionPlane *planes;
  MeshFace *face;
  f32 centreX;
  f32 centreY;
  f32 centreZ;
  s32 faceIndex;
  f32 centreOffsetX, centreOffsetY, planeDistance, faceRadius;
  gActiveModel = mesh;
  sphereRadiusSq4 = (sphere->r * sphere->r) * 4.0f;
  planes = mesh->planes;
  face = mesh->faces;
  centreX = sphere->x;
  centreY = sphere->y;
  centreZ = sphere->z;
  for (faceIndex = 0; faceIndex < mesh->count; faceIndex++, face++)
  {
    CollisionPlane *plane = &planes[face->plane];
    planeDistance = ((plane->a * centreX + plane->b * centreY) + plane->c * centreZ) + plane->d;
    if (fabsf(planeDistance) < sphere->r)
    {
      centreOffsetX = centreX - face->x;
      centreOffsetY = centreY - face->y;
      planeDistance = centreZ - face->z;
      faceRadius = face->r;
      if (((faceRadius * faceRadius) + sphereRadiusSq4) > (planeDistance = (((centreOffsetX * centreOffsetX) + (centreOffsetY * centreOffsetY)) + (planeDistance * planeDistance))))
      {
        return 1;
      }
    }
  }

  return 0;
}
