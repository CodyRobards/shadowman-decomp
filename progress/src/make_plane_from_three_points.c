#ifdef PORT
extern f32 D_001020E0;
#else
extern volatile f32 D_001020E0;
#endif
/**
 * Writes the plane through pointA, pointB and pointC into plane[4]: the normal is the cross product of
 * edges (pointA-pointB) and (pointC-pointB) normalized by its length (or zero if degenerate), and
 * plane[3] is the dot product of pointB with that normal.
 */
void make_plane_from_three_points(f32 *pointA, f32 *pointB, f32 *pointC, f32 *plane)
{
  f32 edgeA[3];
  f32 edgeB[3];
  f32 length;
  f32 scale;

  edgeA[0] = pointA[0] - pointB[0];
  edgeA[1] = pointA[1] - pointB[1];
  edgeA[2] = pointA[2] - pointB[2];
  edgeB[0] = pointC[0] - pointB[0];
  edgeB[1] = pointC[1] - pointB[1];
  edgeB[2] = pointC[2] - pointB[2];
  plane[0] = (edgeA[1] * edgeB[2]) - (edgeA[2] * edgeB[1]);
  plane[1] = (edgeA[2] * edgeB[0]) - (edgeA[0] * edgeB[2]);
  plane[2] = (edgeA[0] * edgeB[1]) - (edgeA[1] * edgeB[0]);
  length = sqrtf((plane[0] * plane[0]) + (plane[1] * plane[1]) + (plane[2] * plane[2]));
  if (length == 0.0f) {
    plane[0] = 0.0f;
    plane[1] = 0.0f;
    plane[2] = 0.0f;
  } else {
    length = D_001020E0 / length;
    plane[0] = plane[0] * length;
    plane[1] = plane[1] * length;
    plane[2] = plane[2] * length;
  }
  plane[3] = (pointB[0] * plane[0]) + (pointB[1] * plane[1]) + (pointB[2] * plane[2]);
}
