typedef struct
{
  s32 x;
  s32 y;
  s32 z;
} Vec3i802BCA28;
typedef struct
{
  u8 pad0[0x20];
  Vec3i802BCA28 pos;
  f32 alpha;
} Ent802BCA28;
typedef struct
{
  Ent802BCA28 ents[6];
} Obj802BCA28;
typedef struct
{
  u8 pad0[0x44];
  Obj802BCA28 *entries;
} Mgr802BCA28;
extern s32 gAimTargetPos;
extern volatile unsigned int gPrevAimTargetPos;
extern s32 gFrameTicks;
extern Mgr802BCA28 gCameraMotion;
extern Ent802BCA28 *gCameraMotionEntriesPtr;
inline static Ent802BCA28 *inline_fn(Ent802BCA28 *arg0)
{
  return arg0;
}

/**
 * Updates camera-motion entry 4, part of the aim-smoothing chain run by
 * the camera update (after entries 5 and before entry 3). If no aim
 * target is held (gAimTargetPos is null or changed since last frame), it
 * decays entry 4's alpha once, zeroing alpha and its position vector once
 * alpha is smaller than the epsilon at 0x218078. Otherwise it lerps alpha
 * toward the value at 0x21807C over gFrameTicks steps and copies entry 5's
 * position vector into entry 4. gCameraMotionEntriesPtr is the entries
 * pointer stored at gCameraMotion+0x44, kept as its own extern because
 * folding it into gCameraMotion changes the match.
 */
void update_camera_motion_entry4(void)
{
  s32 entryIndex = 4;
  s32 tick;
  Ent802BCA28 *ent;
  if ((gAimTargetPos == 0) || (gAimTargetPos != gPrevAimTargetPos))
  {
    ent = &gCameraMotion.entries->ents[entryIndex];
    if (ent->alpha != 0.0f)
    {
      ent->alpha -= ent->alpha * (*((f32 *) 0x218074));
      ent = &gCameraMotion.entries->ents[entryIndex];
      if (__builtin_fabsf(ent->alpha) < (*((f32 *) 0x218078)))
      {
        ent->alpha = 0.0f;
        *((f32 *) (&gCameraMotion.entries->ents[entryIndex].pos.x)) = 0.0f;
        *((f32 *) (&gCameraMotion.entries->ents[entryIndex].pos.y)) = 0.0f;
        *((f32 *) (&gCameraMotion.entries->ents[entryIndex].pos.z)) = 0.0f;
      }
    }
  }
  else
  {
    for (tick = 0; tick < gFrameTicks; tick++)
    {
      ent = inline_fn(&gCameraMotion.entries->ents[entryIndex]);
      ent->alpha += ((*((f32 *) 0x21807C)) - ent->alpha) * (*((f32 *) 0x218080));
    }

    gCameraMotionEntriesPtr[entryIndex].pos = gCameraMotionEntriesPtr[5].pos;
  }
}
