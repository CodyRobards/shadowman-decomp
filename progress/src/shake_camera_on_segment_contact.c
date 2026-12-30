extern s32 segment_point_within_radius(s32, s32, f32, void *, f32);
extern void add_camera_shake(f32, s32, s32, s32);
extern char gWeaponInfo[];
extern s32 gBody;
extern u8 gCameraMotion[];
extern char gCameraPos[];
extern u8 *gActor;
/**
 * Tests a swept segment (segmentStart to segmentEnd with startRadius) against the camera position and
 * then each valued focus point (the point at +0x24 of each 0x40-byte record counted at
 * gCameraMotion+0x3E and linked at +0x40), using the point-radius constant at 0x1020DC. On the first
 * hit it shakes the camera with strength 100x the byte at +0x24 of the current weapon's gWeaponInfo
 * record (kind 7, focus index remainingPoints+0x16) and returns 1; otherwise it returns 0. Callers use
 * the result to flag the contact.
 */
s32 shake_camera_on_segment_contact(s32 segmentStart, s32 segmentEnd, f32 startRadius)
{
  f32 radius;
  f32 pointRadius;
  u8 *motionState;
  u8 *pointRecord;
  s32 remainingPoints;
  u8 pad[16];

  radius = startRadius;
  pointRadius = *((f32 *) 0x1020DC);
  if (0)
  {
    pad[0] = 0;
  }
  if (segment_point_within_radius(segmentStart, segmentEnd, radius, gCameraPos, pointRadius) != 0)
  {
    motionState = gCameraMotion;
    remainingPoints = *((s16 *) (motionState + 0x3E));
    pointRecord = *((u8 **) (motionState + 0x40));
    if ((remainingPoints--) != 0)
    {
      f32 innerRadius = pointRadius;
      do {
      char *weaponInfo = gWeaponInfo;
      if (segment_point_within_radius(segmentStart, segmentEnd, radius, pointRecord + 0x24, innerRadius) != 0)
      {
        s32 weaponIndex = gActor[0x40];
        s32 weaponShakeAmount = weaponInfo[(weaponIndex * 0x6C) + 0x24];
        add_camera_shake((f32) (weaponShakeAmount * 100), gBody + 0x24, 7, remainingPoints + 0x16);
        return 1;
      }
      pointRecord += 0x40;
      } while ((remainingPoints--) != 0);
    }
  }
  return 0;
}


