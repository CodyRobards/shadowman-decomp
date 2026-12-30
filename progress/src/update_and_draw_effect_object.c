s32 advance_object_animation(s32);
s32 transform_and_draw_object(s32, s16);
s32 update_effect_channel(volatile short);
s32 setup_effect_object(void *);
s32 update_effect_channel_visuals(s16, s32);
extern f32 gTransitionRadiusSq;
extern s32 gUpdateFlags;
extern s32 gAltViewActive;
extern s32 gCameraTargets;
extern s32 gTransitionCenter;
extern u8 gEffectState[];

/* Argument handed to the effect-object routines: the draw object plus
 * its effect slot (the same layout setup_effect_object takes). */
typedef struct {
    u8 pad0[8];
    void *object;
    u8 padC[8];
    s16 slot;
} EffectObjectArg;

/* One 64-byte camera-target entry; its position sits at +0x24. */
typedef struct {
    u8 pad0[0x24];
    f32 pos[3];
} CameraTargetEntry;

typedef struct {
    f32 x, y, z;
} TransitionCenterVec;

inline static int inline_fn(s16 channel)
{
  return gEffectState[channel + 0x2C] & 1;
}

/**
 * Update and draw one effect object for its slot. With the alternate view
 * active only the channel visuals are updated. Otherwise, when updates are
 * enabled (gUpdateFlags bit 1) and the object's camera target lies outside
 * the transition radius (or no radius is set), a flagged channel is set up
 * and stepped instead of drawn; an unflagged one gets its channel visuals
 * updated, its animation advanced and the object drawn.
 */
void update_and_draw_effect_object(EffectObjectArg *effectObject)
{
  f32 dz;
  f32 dx;
  f32 dy;
  s16 slot;
  void *object;
  CameraTargetEntry *targetEntry;
  if (gAltViewActive != 0)
  {
    update_effect_channel_visuals(effectObject->slot, 0);
    return;
  }
  if ((gUpdateFlags & 2) && ((!(gTransitionRadiusSq > 0.0f)) || ((targetEntry = (CameraTargetEntry *) ((effectObject->slot << 6) + gCameraTargets), dx = (targetEntry->pos[0]) - (((TransitionCenterVec *) (&gTransitionCenter))->x), dy = (targetEntry->pos[1]) - (((TransitionCenterVec *) (&gTransitionCenter))->y), dz = (targetEntry->pos[2]) - (((TransitionCenterVec *) (&gTransitionCenter))->z), !((((dx * dx) + (dy * dy)) + (dz * dz)) < gTransitionRadiusSq)))))
  {
    slot = effectObject->slot;
    if (inline_fn(slot))
    {
      setup_effect_object(effectObject);
      update_effect_channel(effectObject->slot);
      update_effect_channel_visuals(effectObject->slot, 0);
      return;
    }
    update_effect_channel_visuals(slot, 0);
    object = effectObject->object;
    advance_object_animation((s32) object);
    transform_and_draw_object((s32) object, effectObject->slot);
  }
}
