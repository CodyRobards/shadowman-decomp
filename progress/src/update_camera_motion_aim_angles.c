typedef struct {
  f32 x;
  f32 y;
  f32 z;
} MotionVec3;
typedef struct {
  u8 pad0[0x20];
  MotionVec3 rot;
  f32 smoothed;
} CameraMotionEntryCB;
typedef struct {
  u8 pad0[0x44];
  CameraMotionEntryCB *ents;
} CameraMotionCB;
typedef struct {
  u8 pad0[0x24];
  MotionVec3 pos;
} CameraPosCB;
f32 func_8011B7E0(f32, f32);
s32 set_mem(void *, s32, s32);
extern s32 D_800458F0;
extern s32 gFrameCounters[];
/* Alias kept as its own symbol on purpose: gCameraMotionEntriesPtr is the ents field of
 * gCameraMotion (+0x44) read through its own address, which is how the ROM
 * loads it; folding it into gCameraMotion.ents changes the match. */
extern CameraMotionEntryCB *gCameraMotionEntriesPtr;
extern CameraMotionCB gCameraMotion;
extern CameraPosCB gCamera;
extern MotionVec3 *gAimTargetPos;
extern MotionVec3 *gPrevAimTargetPos;
inline static CameraMotionEntryCB *inline_fn(CameraMotionEntryCB *arg0)
{
  return arg0;
}

/**
 * Updates camera-motion entry 5 from the aim target (the caller,
 * update_camera_main, runs this right after the aim search, before the
 * entry-4 update that copies entry 5's vector). While the aim target is
 * unchanged it computes pitch/yaw angles from the camera to the target,
 * wraps the yaw, lerps entry 5's smoothed scalar toward its target over
 * gFrameTicks (gFrameCounters[1]) steps, and stores the angles into entry 5.
 * When the target is lost or changed, the scalar decays toward zero and,
 * once tiny, the angles are zeroed and the previous-target pointer is
 * refreshed.
 */
void update_camera_motion_aim_angles(void)
{
    float zeroLimit;
  MotionVec3 aimAngles;
  MotionVec3 delta;
  f32 horizDist;
  f32 angleScale;
  s32 entryIndex;
  s32 tickCount;
  s32 tick;
  CameraMotionEntryCB *entry;
  MotionVec3 *aimTarget;
  set_mem(&aimAngles, 0, 0xC);
  entryIndex = 5;
  if (((gAimTargetPos == 0) || (gAimTargetPos != gPrevAimTargetPos)) || (D_800458F0 != 0))
  {
    entry = inline_fn(&gCameraMotion.ents[entryIndex]);
    if (entry->smoothed != 0.0f)
    {
      entry->smoothed = entry->smoothed - (entry->smoothed * (*((f32 *) 0x218084)));
      entry = inline_fn(&gCameraMotion.ents[entryIndex]);
      if (__builtin_fabsf(entry->smoothed) < (*((f32 *) 0x218088)))
      {
        entry->smoothed = 0.0f;
        gCameraMotion.ents[entryIndex].rot.x = 0.0f;
        gCameraMotion.ents[entryIndex].rot.y = 0.0f;
        do
        {
          gCameraMotion.ents[entryIndex].rot.z = 0.0f;
        }
        while (0);
        aimTarget = gAimTargetPos;
        goto set;
      }
    }
    else
    {
      aimTarget = gAimTargetPos;
      if (aimTarget != 0)
      {
        set:
        gPrevAimTargetPos = aimTarget;

      }
    }
  }
  else
  {
    do { do { delta.x = gAimTargetPos->x - gCamera.pos.x;
    delta.y = gAimTargetPos->y - gCamera.pos.y;
    delta.z = gAimTargetPos->z - gCamera.pos.z;
    horizDist = __builtin_sqrtf((delta.x * delta.x) + (delta.z * delta.z));
    zeroLimit = 0.0f; } while (0); } while (0);
    if (horizDist != zeroLimit)
    {
      angleScale = *((f32 *) 0x21808C);
      aimAngles.x = func_8011B7E0(-delta.y, horizDist) * angleScale;
      if (delta.z != 0.0f)
      {
        aimAngles.y = func_8011B7E0(delta.x, delta.z) * angleScale;
      }
      else
      {
        aimAngles.y = (f32) ((((f64) (delta.x * (*((f32 *) 0x218090)))) / __builtin_fabs((f64) delta.x)) * (*((f64 *) 0x218098)));
      }
      if (aimAngles.y < (*((f32 *) 0x2180A0)))
      {
        aimAngles.y += *((f32 *) 0x2180A4);
      }
      if (aimAngles.y > (*((f32 *) 0x2180A8)))
      {
        aimAngles.y -= *((f32 *) 0x2180AC);
      }
      tickCount = gFrameCounters[1];
      tick = 0;
      if (tickCount > 0)
      {
        f32 target = *(const f32 *)0x2180B0;
        f32 factor = *(const f32 *)0x2180B4;
        do
        {
          f32 current = gCameraMotion.ents[entryIndex].smoothed;
          gCameraMotion.ents[entryIndex].smoothed = current + ((target - current) * factor);
          tick++;
        }
        while (tick < tickCount);
      }
      gCameraMotionEntriesPtr[entryIndex].rot = aimAngles;
    }
  }
}
