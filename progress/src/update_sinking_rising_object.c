#define SINK_STEP_SCALE (*(f32 *)0x0020E1A8)
#define CAMERA_FAR_DIST_SQ (*(f32 *)0x0020E1AC)
#define RISE_STEP_SCALE (*(f32 *)0x0020E1B0)
#define SWAY_POS_RATE_A (*(f32 *)0x0020E1B4)
#define SWAY_POS_RATE_B (*(f32 *)0x0020E1B8)
#define SWAY_NEG_RATE_A (*(f32 *)0x0020E1BC)
#define SWAY_NEG_RATE_B (*(f32 *)0x0020E1C0)
typedef struct { s32 x; s32 y; s32 z; } SinkingVec3;
typedef struct {
  s32 framesLeft;
  s32 phase;
  char pad8[4];
  f32 elapsed;
} SinkingState;
typedef struct {
  u8 pad0[0x18];
  f32 swayA;
  u8 pad1C[4];
  f32 swayB;
  SinkingVec3 pos;
  u8 pad30[0x3C];
  SinkingState *state;
} SinkingObject;
typedef struct {
  u8 pad0[8];
  SinkingObject *object;
  u8 pad0C[8];
  s16 kindId;
} SinkingEntry;
typedef struct { u8 pad0[0x24]; SinkingVec3 pos; } CameraPosition;
typedef struct { s32 unk0; s32 frameTicks; } FrameTickPair;
extern CameraPosition gCamera;
extern FrameTickPair gFrameCounters;
extern s32 play_sound(s32, void *, s32);
extern f32 distance_sq_between_points(SinkingVec3 *, SinkingVec3 *);
/**
 * Updates a sinking/rising object. While its countdown (framesLeft) is
 * running, the object sinks by a frame-scaled step, counts down and plays
 * its start sound once (kind 0x211 selects a different sound). Once the
 * countdown is finished, it rises back at a different rate, but only while
 * the camera is horizontally far away and it has sunk some amount. Every
 * frame it also advances two sway fields in the direction of its phase
 * sign, then cycles the phase from -0x20..0x10.
 */
void update_sinking_rising_object(SinkingEntry *entry)
{
  SinkingObject *object;
  SinkingState *state;
  f32 verticalStep;
  s32 phaseBefore;
  SinkingVec3 cameraXZ;
  SinkingVec3 objectXZ;
  object = entry->object;
  state = object->state;
  if (state->framesLeft != 0)
  {
    if (state->elapsed == 0.0f)
    {
      if (entry->kindId == 0x211) {
        play_sound(0x1d1, &object->pos, 0);
      } else {
        play_sound(0x12e, &object->pos, 0);
      }
    }
    verticalStep = gFrameCounters.frameTicks;
    verticalStep *= SINK_STEP_SCALE;
    state->framesLeft--;
    state->elapsed += verticalStep;
    *(f32 *)&object->pos.y -= verticalStep;
  }
  else
  {
    cameraXZ = gCamera.pos;
    objectXZ = object->pos;
    cameraXZ.y = 0;
    objectXZ.y = 0;
    if ((CAMERA_FAR_DIST_SQ < distance_sq_between_points(&cameraXZ, &objectXZ)) && (state->elapsed > 0.0f))
    {
      verticalStep = gFrameCounters.frameTicks;
      verticalStep *= RISE_STEP_SCALE;
      state->elapsed -= verticalStep;
      *(f32 *)&object->pos.y += verticalStep;
    }
  }
  if (state->phase > 0)
  {
    object->swayA += SWAY_POS_RATE_A;
    object->swayB += SWAY_POS_RATE_B;
  }
  else
  {
    object->swayA -= SWAY_NEG_RATE_A;
    object->swayB -= SWAY_NEG_RATE_B;
  }
  phaseBefore = state->phase;
  state->phase = phaseBefore + 1;
  if ((phaseBefore + 1) >= 0x11)
  {
    state->phase = phaseBefore - 0x1f;
  }
}
