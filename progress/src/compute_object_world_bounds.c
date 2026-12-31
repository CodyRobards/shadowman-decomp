void transform_vector(f32, f32, f32, void *, void *);
/**
 * Computes the world axis-aligned bounds of an actor's collision object: scans the mesh's s16 vertex
 * triples for per-axis minima/maxima, then adds the object position (at +0x58) to each, writing
 * min/max X, Y and Z into outBounds. The minimum corner is also passed through transform_vector with
 * the object's rotation matrix, as in the original.
 */
void compute_object_world_bounds(void *actor, void *outBounds)
{
  int one;
  s32 transformedMin[3];
  f32 x;
  f32 y;
  f32 z;
  f32 minX;
  f32 minY;
  f32 maxX;
  f32 minZ;
  f32 maxY;
  f32 maxZ;
  s16 *vertexData;
  s32 vertexIndex;
  s32 count;
  u16 vertexCount;
  void *object;
  void *mesh;
  void *yPtr;
  object = *((void **) (((char *) actor) + 8));
  mesh = *((void **) (((char *) object) + 0x64));
  vertexData = *((s16 **) (((char *) mesh) + 0x18));
  vertexIndex = 1;
  vertexCount = *((u16 *) (((char *) mesh) + 0x32));
  maxX = (f32) (*((s16 *) (((char *) vertexData) + 0)));
  minX = maxX;
  maxY = (f32) (*((s16 *) (((char *) vertexData) + 2)));
  minY = maxY;
  maxZ = (f32) (*((s16 *) (((char *) vertexData) + 4)));
  minZ = maxZ;
  one = 1;
  if (((s32) vertexCount) > one)
  {
    count = (s32) vertexCount;
    yPtr = (void *) (4 + ((s32) vertexData));
    vertexData += 3;
    do
    {
      x = (f32) (*vertexData);
      yPtr += 6;
      if (x < minX) minX = x;
      if (maxX < x) maxX = x;
      y = (f32) (*((s16 *) (((char *) yPtr) + (-2))));
      if (y < minY) minY = y;
      if (maxY < y) maxY = y;
      z = (f32) (*((s16 *) (((char *) yPtr) + 0)));
      if (z < minZ) minZ = z;
      if (maxZ < z) maxZ = z;
      vertexIndex += 1;
      vertexData += 3;
    }
    while (vertexIndex < count);
  }
  transform_vector(minX, minY, minZ, &transformedMin, (char *)object + 0x34);
  *((f32 *) (((char *) outBounds) + 0)) = minX + *((f32 *) (((char *) object) + 0x58));
  *((f32 *) (((char *) outBounds) + 4)) = maxX + *((f32 *) (((char *) object) + 0x58));
  *((f32 *) (((char *) outBounds) + 8)) = minY + *((f32 *) (((char *) object) + 0x5C));
  *((f32 *) (((char *) outBounds) + 0xC)) = maxY + *((f32 *) (((char *) object) + 0x5C));
  *((f32 *) (((char *) outBounds) + 0x10)) = minZ + *((f32 *) (((char *) object) + 0x60));
  *((f32 *) (((char *) outBounds) + 0x14)) = maxZ + *((f32 *) (((char *) object) + 0x60));
}

