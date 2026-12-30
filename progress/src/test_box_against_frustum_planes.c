extern f32 gTestBoundsMinX;
extern f32 gTestBoundsMinY;
extern f32 gTestBoundsMinZ;
extern f32 gTestBoundsMaxX;
extern f32 gTestBoundsMaxY;
extern f32 gTestBoundsMaxZ;
extern s32 gFrustumPlanes;
/**
 * Tests an axis-aligned box against the four frustum planes enabled by the mask argument. The box
 * (min/max X, Y and Z) is copied into the gTestBounds globals that the plane records point at; returns
 * -1 if the box lies entirely outside any enabled plane, otherwise a bitmask of the enabled planes the
 * box straddles. The caller keeps an object active when the result is not -1.
 */
s32 test_box_against_frustum_planes(void *boundsBox, s32 enabledPlaneMask)
{
  s32 *plane;
  f32 normalZ;
  f32 normalY;
  f32 normalX;
  f32 planeConstant;
  s32 planeIndex;
  s32 straddledPlaneMask;
  s32 planeBit;
  f32 zero;
  straddledPlaneMask = 0;
 do { planeIndex = 0; planeBit = 1; plane = &gFrustumPlanes; zero = 0.0f; gTestBoundsMinX = *((f32 *) (((char *) boundsBox) + 0)); gTestBoundsMaxX = *((f32 *) (((char *) boundsBox) + 4)); gTestBoundsMinY = *((f32 *) (((char *) boundsBox) + 8)); gTestBoundsMaxY = *((f32 *) (((char *) boundsBox) + 0xC)); gTestBoundsMinZ = *((f32 *) (((char *) boundsBox) + 0x10)); gTestBoundsMaxZ = *((f32 *) (((char *) boundsBox) + 0x14)); loop_1: if ((enabledPlaneMask >> planeIndex) & 1) { normalX = *((f32 *) (((char *) plane) + 0)); normalY = *((f32 *) (((char *) plane) + 4)); normalZ = *((f32 *) (((char *) plane) + 8)); planeConstant = *((f32 *) (((char *) plane) + 0xC)); if (!((((((*(*((f32 **) (((char *) plane) + 0x10)))) * normalX) + ((*(*((f32 **) (((char *) plane) + 0x14)))) * normalY)) + ((*(*((f32 **) (((char *) plane) + 0x18)))) * normalZ)) - planeConstant) > zero)) { if ((((((*(*((f32 **) (((char *) plane) + 0x1C)))) * normalX) + ((*(*((f32 **) (((char *) plane) + 0x20)))) * normalY)) + ((*(*((f32 **) (((char *) plane) + 0x24)))) * normalZ)) - planeConstant) > zero) { straddledPlaneMask |= planeBit << planeIndex; } goto block_5; } return -1; } block_5: planeIndex += 1; } while (0);
  plane += 10;
  if (planeIndex >= 4)
  {
    return straddledPlaneMask;
  }
  goto loop_1;
}

