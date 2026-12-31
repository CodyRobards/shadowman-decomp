typedef struct 
{
  f32 x;
  f32 y;
  f32 z;
} Vec3f;
typedef struct 
{
  s16 m0;
  s16 moveSfx;
  s16 m4;
  s16 arriveSfx;
} SfxPair;
typedef struct 
{
  u32 state;
  Vec3f pos;
  f32 target;
  s32 handle;
} LiftState;
typedef struct 
{
  u8 pad0[0x24];
  Vec3f pos;
  u8 pad30[0x6C - 0x30];
  LiftState *state;
  u8 pad70[0x7A - 0x70];
  s16 mode;
} LiftObj;
typedef struct 
{
  u8 pad0[0x8];
  LiftObj *obj;
} LiftArg;
s32 play_sound(s32, Vec3f *, s32);
s32 play_sound_at(Vec3f *, s32, s32);
void stop_sound(s32);
void stop_sound_voice(s32);
void init_burst_effect(void);
extern s32 gLiftDropSteps9;
extern s32 gLiftDropStepsOther;
extern SfxPair gLiftSfxPairs[];
extern s32 gLiftMoveHandle;
extern s32 gLevelId;
extern f32 gFrameDelta;

/**
 * Updates a vertically moving lift platform. Mode 0 lowers the lift to
 * dropSteps * step below its base height (starting its travel sound),
 * mode 1 raises it back (state 2 up, state 4 down again as a fall);
 * mode 100 arms the raised trip and switches to mode 1, mode 200 snaps
 * the lift back to its base height. Level 9 uses its own step count and
 * sound pair. Arrival plays the arrival sound and stops the loop.
 */
void update_lift_platform(LiftArg *liftArg)
{
  LiftObj *lift;
  LiftState *liftState;
  s32 pairIdx;
  s32 *stepCount;
  lift = liftArg->obj;
  liftState = lift->state;
  if (gLevelId == 9)
  {
    pairIdx = 0;
    stepCount = &gLiftDropSteps9;
  }
  else
  {
    pairIdx = 1;
    stepCount = &gLiftDropStepsOther;
  }
  switch (lift->mode)
  {
    case 0:
      switch (liftState->state)
    {
      case 0:
        liftState->pos = lift->pos;
        if ((*stepCount) != 0)
      {
        lift->pos.y = liftState->pos.y - (((f32) (*stepCount)) * (*((f32 *) 0x20331C)));
      }
        liftState->target = lift->pos.y;
        liftState->state = 1;
        break;

      case 1:
        liftState->target = liftState->pos.y - (((f32) (*stepCount)) * (*((f32 *) 0x203320)));
        if (lift->pos.y != liftState->target)
      {
        liftState->state = 2;
        gLiftMoveHandle = play_sound(gLiftSfxPairs[pairIdx].moveSfx, &lift->pos, 1);
      }
        break;

      case 2:
        lift->pos.y -= gFrameDelta * (*((f32 *) 0x203324));
        if (lift->pos.y < liftState->target)
      {
        lift->pos.y = liftState->target;
        liftState->state = 1;
        stop_sound_voice(gLiftMoveHandle);
        play_sound(gLiftSfxPairs[pairIdx].arriveSfx, &lift->pos, 0);
      }
        break;

    }

      break;

    case 1:
      switch (liftState->state)
    {
      case 1:
        liftState->target = liftState->pos.y;
        if (lift->pos.y != liftState->target)
      {
        liftState->state = 2;
        liftState->handle = play_sound_at(&lift->pos, 0x7F, -1);
      }
        break;

      case 2:
        lift->pos.y += gFrameDelta * (*((f32 *) 0x203328));
        if (liftState->target < lift->pos.y)
      {
        lift->pos.y = liftState->target;
        liftState->state = 1;
        init_burst_effect();
        play_sound(0x1B4, &lift->pos, 0);
        stop_sound(liftState->handle);
      }
        break;

      case 4:
        lift->pos.y -= gFrameDelta * (*((f32 *) 0x20332C));
        if (lift->pos.y < liftState->target)
      {
        lift->pos.y = liftState->target;
        liftState->state = 3;
      }
        break;

    }

      break;

    case 100:
      liftState->target = liftState->pos.y - (((f32) (*stepCount)) * (*((f32 *) 0x203330)));
      liftState->state = 4;
      lift->mode = 1;
      break;

    case 200:
 do { liftState->target = liftState->pos.y; } while (0);
      lift->pos.y = liftState->pos.y;
      liftState->state = 3;
      break;

  }

}
