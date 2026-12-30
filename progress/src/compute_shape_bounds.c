void compute_group_bounds(void *);

/**
 * Computes a model's bounding sphere from its s16 vertex array: finds the per-axis min/max, takes the
 * centre part-way from min to max, then the radius as the farthest vertex distance from that centre.
 * Stores centre and radius as s16s in bounds, then computes each vertex group's bounds. Does nothing
 * when the shape's low flag bits at +0x3C are set.
 */
void compute_shape_bounds(void *shape, void *bounds)
{
  f32 centerY;
  f32 centerX;
  f32 temp_fv0;
  f32 temp_fv0_2;
  f32 temp_fv0_3;
  f32 temp_fv0_4;
  f32 temp_fv0_5;
  f32 boundingRadius;
  f32 temp_fv0f;
  f32 temp_fv0f_2;
  f32 radiusThreshold;
  f32 temp_fv1;
  f32 centerZ;
  f32 minX;
  f32 maxDistSq;
  f32 minY;
  f32 minZ;
  f32 maxX;
  f32 maxY;
  f32 maxZ;
  s16 *firstVertex;
  char *vertexX;
  char *vertexCursor;
  s32 vertexIndex;
  s32 encodedRadius;
  u16 vertexCount2;
  u16 vertexCount;
  void *vertexY;
  void *vertexScan;
  s32 shapeFlags;
  s32 distIndex;
  s32 shapeFlagsMasked;

  vertexIndex = 1;
  shapeFlagsMasked = (*((s32 *) (((char *) shape) + 0x3C))) & 0x7F;
  shapeFlags = shapeFlagsMasked;
  if (!shapeFlags)
  {
    firstVertex = *((s16 **) (((char *) shape) + 0x18));
    vertexCount = *((u16 *) (((char *) shape) + 0x32));
    minX = (f32) (*((s16 *) (((char *) firstVertex) + 0)));
    maxX = minX;
    minY = (f32) (*((s16 *) (((char *) firstVertex) + 2)));
    maxY = minY;
    minZ = (f32) (*((s16 *) (((char *) firstVertex) + 4)));
    maxZ = minZ;
    if (vertexIndex < (s32) vertexCount)
    {
      s32 bound1 = (s32) vertexCount;
      vertexY = (void *) (4 + ((s32) firstVertex));
      vertexX = (void *) (6 + ((s32) firstVertex));
      do
      {
        temp_fv0 = (f32) (*((s16 *) vertexX));
        vertexY += 6;
        if (temp_fv0 < minX)
        {
          minX = temp_fv0;
        }
        if (maxX < temp_fv0)
        {
          maxX = temp_fv0;
        }
        temp_fv0_2 = (f32) (*((s16 *) (((char *) vertexY) + (-2))));
        if (temp_fv0_2 < minY)
        {
          minY = temp_fv0_2;
        }
        if (maxY < temp_fv0_2)
        {
          maxY = temp_fv0_2;
        }
        temp_fv0_3 = (f32) (*((s16 *) (((char *) vertexY) + 0)));
        if (temp_fv0_3 < minZ)
        {
          minZ = temp_fv0_3;
        }
        if (maxZ < temp_fv0_3)
        {
          maxZ = temp_fv0_3;
        }
        vertexIndex += 1;
        vertexX += 6;
      }
      while (vertexIndex < bound1);
    }
    temp_fv0_4 = *((f32 *) 0x202280);
    centerX = minX + ((maxX - minX) * temp_fv0_4);
    distIndex = 0;
    vertexCursor = *((s16 **) (((char *) shape) + 0x18));
    centerY = minY + ((maxY - minY) * temp_fv0_4);
    vertexCount2 = *((u16 *) (((char *) shape) + 0x32));
    maxDistSq = 0.0f;
    centerZ = minZ + ((maxZ - minZ) * temp_fv0_4);
    if (vertexCount2 != 0)
    {
      s32 bound2 = (s32) vertexCount2;
      vertexScan = (void *) (4 + ((s32) vertexCursor));
      do
      {
        temp_fv0f = ((f32) (*((s16 *) vertexCursor))) - centerX;
        temp_fv1 = ((f32) (*((s16 *) ((((char *) vertexScan) + (distIndex * 6)) - 2)))) - centerY;
        temp_fv0_5 = ((f32) (*((s16 *) (((char *) vertexScan) + (distIndex * 6))))) - centerZ;
        temp_fv0f_2 = ((temp_fv0f * temp_fv0f) + (temp_fv1 * temp_fv1)) + (temp_fv0_5 * temp_fv0_5);
        if (maxDistSq < temp_fv0f_2)
        {
          maxDistSq = temp_fv0f_2;
        }
        distIndex += 1;
        vertexCursor += 6;
      }
      while (distIndex < bound2);
    }
    *((s16 *) (((char *) bounds) + 0)) = (s16) ((s32) centerX);
    *((s16 *) (((char *) bounds) + 2)) = (s16) ((s32) centerY);
    radiusThreshold = *((f32 *) 0x202284);
    boundingRadius = sqrtf(maxDistSq);
    *((s16 *) (((char *) bounds) + 4)) = (s16) ((s32) centerZ);
    if (!(radiusThreshold <= boundingRadius))
    {
      encodedRadius = (s32) boundingRadius;
    }
    else
    {
      encodedRadius = ((s32) (boundingRadius - radiusThreshold)) | 0x80000000;
    }
    *((s16 *) (((char *) bounds) + 6)) = (s16) encodedRadius;
    compute_group_bounds(shape);
  }
}

