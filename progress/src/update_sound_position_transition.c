typedef struct
{
  s32 state;
  s32 savedX;
  f32 targetY;
  s32 savedZ;
  s32 soundHandle;
} SoundTransitionState;
typedef struct
{
  s32 x;
  s32 y;
  s32 z;
} Words3;
extern s32 gGlobalStage;
extern f32 gFrameDelta;
void play_sound(s32, void *, s32);
s32 play_sound_at(void *, s32, s32);
void stop_sound(s32);
void send_audio_sound_request(s32, s32, s32, s32);

/**
 * Four-state transition driven by the global stage counter gGlobalStage (0..6)
 * and this node's required stage (s16 at node+0x7C). State 0 saves the
 * position at node+0x24 and computes a target Y (saved Y plus
 * (6 - requiredStage) times a ROM constant); if the stage is already
 * reached it jumps straight to state 3. State 1 waits for the stage,
 * plays a sound and starts a looping sound at node+0x24. State 2 raises
 * the position Y by gFrameDelta per frame until it reaches the target,
 * then restores the saved position, stops the looping sound and plays
 * sound 0x1B4 there. State 3 pins the position Y to the target.
 * owner points at a word whose value is the node pointer.
 */
void update_sound_position_transition(void *owner)
{
  u8 *node;
  SoundTransitionState *transition;
  f32 targetY;
 do { node = *((u8 **) (((u8 *) owner) + 8)); transition = *((SoundTransitionState **) (((u8 *) node) + 0x6C)); } while (0);
  switch ((u32) transition->state)
  {
    case 0:
      *((Words3 *) (&transition->savedX)) = *((Words3 *) (node + 0x24));
      targetY = transition->targetY + (((f32) (6 - (*((s16 *) (node + 0x7C))))) * (*((f32 *) 0x203278)));
      transition->state = 1;
      transition->targetY = targetY;
      if (gGlobalStage >= (*((s16 *) (node + 0x7C))))
    {
      transition->state = 3;
      *((f32 *) (node + 0x5C)) = transition->targetY;
    }
      return;

    case 1:
      if (gGlobalStage >= (*((s16 *) (node + 0x7C))))
    {
      send_audio_sound_request(0xA, 0x36, 1, 0x7F);
      transition->state = 2;
      transition->soundHandle = play_sound_at(node + 0x24, 0x7F, -1);
      return;
    }
      break;

    case 2:
      *((f32 *) (node + 0x28)) = (*((f32 *) (node + 0x28))) + (gFrameDelta * (*((f32 *) 0x20327C)));
      if (transition->targetY <= (*((f32 *) (node + 0x28))))
    {
      *((Words3 *) (node + 0x24)) = *((Words3 *) (&transition->savedX));
      transition->state = 3;
      stop_sound(transition->soundHandle);
      transition->soundHandle = 0;
      play_sound(0x1B4, node + 0x24, 0);
      return;
    }
      break;

    case 3:
      *((f32 *) (node + 0x28)) = transition->targetY;
      break;

  }

}
