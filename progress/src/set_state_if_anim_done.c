s32 set_actor_state(s32);
extern void *gActor;

/* Current-animation record pointed to at gActor+0x10C: the s16 flags at
 * +0x1C carry bit 1 (value 2) once the animation has finished. */
typedef struct {
    u8 pad00[0x1C];
    s16 flags;
} CurrentAnim72100;

/* Current actor (gActor) as far as this helper reads it: the pointer to
 * the running animation at +0x10C. */
typedef struct {
    u8 pad00[0x10C];
    CurrentAnim72100 *currentAnim;
} AnimDoneActor72100;

inline static s16 current_anim_flags(CurrentAnim72100 *anim)
{
  return anim->flags;
}

/**
 * Advance the current actor to a new state once its animation is done.
 *
 * If there is no running animation (gActor+0x10C is NULL), or its flags
 * at +0x1C have bit 1 set, call set_actor_state(newState & 0xFF) and
 * return 1 (done/advanced); while the animation is still playing,
 * return 0 without touching the actor state. Callers poll this each
 * frame (e.g. play_*_anim_until_done) to chain the next action.
 */
s32 set_state_if_anim_done(s32 newState)
{
  CurrentAnim72100 *currentAnim;
  currentAnim = ((AnimDoneActor72100 *)gActor)->currentAnim;
  if (currentAnim != NULL)
  {
    if (current_anim_flags(currentAnim) & 2)
    {
      set_actor_state(newState & 0xFF);
      goto block_3;
    }
  }
  else
  {
    block_3:
    return 1;

  }
  return 0;
}
