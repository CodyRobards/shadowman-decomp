typedef struct {
    f32 x;
    f32 y;
    f32 z;
} FloatVec3ForQuat;

typedef struct {
    f32 w;
    f32 x;
    f32 y;
    f32 z;
} FloatQuatForVectors;

/**
 * Build the quaternion that rotates vector `from` onto vector `to`.
 * In the general case the result is (sqrt(|from|^2|to|^2) + dot, from x to)
 * normalised. For opposite vectors it picks the largest component of
 * `from` and returns a 180-degree rotation about a perpendicular axis;
 * for parallel vectors it returns the identity quaternion.
 */
void quat_from_vectors(FloatVec3ForQuat *from, FloatVec3ForQuat *to, FloatQuatForVectors *out)
{
  f32 ax;
  f32 ay;
  f32 az;
  f32 bx;
  f32 by;
  f32 bz;
  f32 ax2;
  f32 ay2;
  f32 az2;
  f32 aLenSq;
  f32 lenProduct;
  f32 dot;
  f32 rootPlusDot;
  f32 crossX;
  f32 crossY;
  f32 crossZ;
  f32 scale;
  f32 invLength;
  f32 largestSq;
  s32 largestIndex;
  do
  {
    ax = from->x;
    ay = from->y;
    az = from->z;
    ax2 = ax * ax;
    ay2 = ay * ay;
    az2 = az * az;
    bx = to->x;
    by = to->y;
    bz = to->z;
    aLenSq = (ax2 + ay2) + az2;
    lenProduct = aLenSq * (((bx * bx) + (by * by)) + (bz * bz));
    dot = ((ax * bx) + (ay * by)) + (az * bz);
  }
  while (0);
  if ((dot * dot) < lenProduct)
  {
    rootPlusDot = sqrtf(lenProduct) + dot;
    crossX = (ay * bz) - (by * az);
    crossY = (az * bx) - (bz * ax);
    crossZ = (ax * by) - (bx * ay);
    ;
    scale = (*(f32 *)(uintptr_t)0x2026C8) / sqrtf((((rootPlusDot * rootPlusDot) + (crossX * crossX)) + (crossY * crossY)) + (crossZ * crossZ));
    out->w = (f32) (rootPlusDot * scale);
    out->x = (f32) (crossX * scale);
    out->y = (f32) (crossY * scale);
    out->z = (f32) (crossZ * scale);
    return;
  }
  if (dot < 0.0f)
  {
    by = ay2;
    bz = az2;
    largestSq = ax2;
    largestIndex = 0;
    if (by < largestSq)
    {
      largestSq = by;
      largestIndex = 1;
    }
    do { do { if (bz < largestSq)
    {
      largestIndex = 2;
    } } while (0); } while (0);
    invLength = (*(f32 *)(uintptr_t)0x2026CC) / sqrtf(aLenSq);
    ax = ax * invLength;
    ay = ay * invLength;
    az = az * invLength;
    out->w = 0.0f;
    switch (largestIndex)
    {
      case 0:
        out->x = ax;
        out->y = -az;
        out->z = ay;
        return;

      case 1:
        out->x = az;
        out->y = ay;
        out->z = -ax;
        return;

      case 2:
        out->x = -ay;
        out->y = ax;
        out->z = az;
        return;

      default:
        return;

    }

    if (largestIndex != 1)
    {
      if (largestIndex >= 2)
      {
        if (largestIndex == 2)
        {
          out->x = (f32) (-ay);
          out->y = ax;
          out->z = az;
          return;
        }
        return;
      }
      if (largestIndex == 0)
      {
        out->x = ax;
        out->y = (f32) (-az);
        out->z = ay;
        return;
      }
      return;
    }
    out->x = az;
    out->y = ay;
    out->z = (f32) (-ax);
    return;
  }
  out->x = 0.0f;
  out->y = 0.0f;
  out->z = 0.0f;
  out->w = *(f32 *)((f32 *)(uintptr_t)0x2026D0);
}
