typedef struct { f32 a,b,c,d; f32 *p[6]; } __repair_item;
extern f32 gTestBoundsMinX,gTestBoundsMinY,gTestBoundsMinZ,gTestBoundsMaxX,gTestBoundsMaxY,gTestBoundsMaxZ;
extern __repair_item gFrustumPlanes[];
/**
 * Tests an axis-aligned s16 bounds record (interleaved min/max per axis:
 * [minX,maxX,minY,maxY,minZ,maxZ], from a BSP leaf region or node) against
 * the enabled frustum planes. The bounds are first converted to f32 globals
 * (gTestBoundsMin/MaxX/Y/Z) that each plane's corner pointers reference.
 * For each enabled plane (normal a,b,c, offset d, corner pointers p[0..5]):
 * if the first corner evaluates positive the box is fully outside and this
 * returns -1; if the opposite corner is positive, that plane's bit is set
 * in the returned mask (0 = fully inside). Called by
 * traverse_bsp_collect_faces during BSP traversal.
 */
s32 test_bounds_against_frustum(s16 *bounds, s32 activePlaneMask) {
  s32 outsideMask=0, planeIndex=0;
  f32 zero=0.0f;
  gTestBoundsMinX=(f32)bounds[0];
  gTestBoundsMaxX=(f32)bounds[1];
  gTestBoundsMinY=(f32)bounds[2];
  gTestBoundsMaxY=(f32)bounds[3];
  gTestBoundsMinZ=(f32)bounds[4];
  gTestBoundsMaxZ=(f32)bounds[5];
  for (; planeIndex<4; planeIndex++) {
    __repair_item *p=&gFrustumPlanes[planeIndex];
    if ((activePlaneMask >> planeIndex)&1) {
      f32 a=p->a,b=p->b,c=p->c,d=p->d;
      f32 v=(*p->p[0])*a + (*p->p[1])*b + (*p->p[2])*c - d;
      if (v>zero) return -1;
      v=(*p->p[3])*a + (*p->p[4])*b + (*p->p[5])*c - d;
      if (v>zero) outsideMask |= 1<<planeIndex;
    }
  }
  return outsideMask;
}
