s32 play_sound(s32, void *, s32);
s32 stop_sound_voice(s32);
s32 register_actor_spawn(void *, s32);
extern s32 gFrameCounters;

/**
 * Lower an actor once, then leave it parked. The entry's actor node keeps
 * its world position at +0x24; lowering changes position.y (the height).
 * State 0 copies the spawn position into the lowering state and arms
 * state 1 (behaviour 0x7F actors also drop by a fixed amount and finish
 * at once). State 1, while the actor's behaviour id is 1, computes the
 * target height below the saved spawn height, starts looping sound
 * 0x1C9 there and moves to state 2. State 2 steps the height down by
 * twice a frame counter each tick until it passes the target, then snaps
 * back to the target, stops the voice, plays sound 0x1D2 and finishes.
 */
void update_actor_lowering_sequence(ActorLoweringEntry *entry)
{
  f32 loweredHeight;
  f32 targetHeight;
  f32 newHeight;
  f32 savedTargetHeight;
  f32 heightCopy;
  s32 state;
  ActorLoweringNode *actor;
  ActorLoweringState *loweringState;

  actor = entry->actor;
  loweringState = actor->loweringState;
  state = loweringState->state;
  switch ((u32) state)
  {
    case 0:
      loweringState->savedPosition = actor->position;
      heightCopy = actor->position.y;
      loweringState->state = 1;
      loweringState->targetHeight = heightCopy;
      if (actor->behaviourId != 0x7F)
    {
      return;
    }
      loweredHeight = actor->position.y - (*((f32 *) 0x203398));
      actor->flags &= 0xFFFE;
      loweringState->targetHeight = loweredHeight;
      actor->position.y = loweredHeight;
      loweringState->state = 3;
      return;

    case 1:
      if (actor->behaviourId == state)
    {
      targetHeight = loweringState->savedPosition.y - (*((f32 *) 0x20339C));
      loweringState->targetHeight = targetHeight;
      if (actor->position.y != targetHeight)
      {
        loweringState->state = 2;
        loweringState->soundVoice = play_sound(0x1C9, &actor->position, 1);
        actor->flags &= 0xFFFE;
        register_actor_spawn(actor, 0x7F);
        return;
      }
    }
      break;

    case 2:
      newHeight = actor->position.y - ((f32) ((*((s32 *) (((char *) (&gFrameCounters)) + 4))) * 2));
      actor->position.y = newHeight;
      savedTargetHeight = loweringState->targetHeight;
      if (newHeight < savedTargetHeight)
    {
      actor->position.y = savedTargetHeight;
      loweringState->state = 3;
      actor->behaviourId = 0;
      stop_sound_voice(loweringState->soundVoice);
      play_sound(0x1D2, &actor->position, 0);
    }
      break;

  }

}
