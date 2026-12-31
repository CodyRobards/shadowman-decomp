s32 play_sound(s32, void *, s32);
f32 distance_between_points(void *, void *);
void send_nearby_actors_to_node(void *, f32);
extern s32 gFrameCounters[];
extern s32 gLevelId;
extern s32 gCameraPos;

typedef struct { s32 state; f32 target; s32 rising; s32 timer; } TripLiftState;
typedef struct { u8 pad0[0x1C]; f32 y; u8 pad20[4]; u8 pos[0x48]; TripLiftState *state; u8 pad70[0xA]; s16 mode; } TripLiftObj;
typedef struct { u8 pad0[0x28]; u8 kind; } TripLiftInfo;
typedef struct { u8 pad0[8]; TripLiftObj *obj; TripLiftInfo *info; u8 pad10[4]; s16 actorId; } TripLiftArg;

#define KF(a) (*(f32 *)(a))

/**
 * Update a trip lift platform's height state machine.
 *
 * State 2 waits (counting its timer down and creeping the height
 * toward the target) until the timer expires and the camera is far
 * enough away, then starts travel (state 3) with a travel sound —
 * except for actor 0x1D1 in a nonzero mode, which goes to state 5
 * instead. State 3 moves the height to the target at travel speed;
 * on arrival it returns to state 0 and, on levels 1, 3, 0x11 and
 * 0x13 only, plays the arrival sound for the lift's kind. While the
 * lift is not idle, nearby actors are sent to its node.
 */
void update_lift_trip_platform(TripLiftArg *arg0)
{
  TripLiftObj *obj = arg0->obj;
  u8 *pos = obj->pos;
  TripLiftState *state = obj->state;
  f32 dist = distance_between_points(&gCameraPos, pos);
  TripLiftInfo *info = arg0->info;

  switch (state->state) {
  case 0:
    break;
  case 2:
    if (state->timer <= 0 && KF(0x2030C8) < dist) {
      if (obj->mode == 0 || arg0->actorId != 0x1D1) {
        state->timer = 0;
        state->state = 3;
        if (info->kind == 3) {
          play_sound(0x14C, pos, 0);
        } else {
          switch (gLevelId) {
          case 1:
          case 3:
          case 0x11:
          case 0x13:
            break;
          default:
            play_sound(0x154, obj->pos, 0);
            break;
          }
        }
        break;
      }
      state->state = 5;
    }
    state->timer -= gFrameCounters[1];
    if (state->rising != 0) {
      if (obj->y - state->target < KF(0x2030CC)) {
        obj->y += gFrameDelta * KF(0x2030D0);
      }
    } else {
      if (KF(0x2030D4) < obj->y - state->target) {
        obj->y -= gFrameDelta * KF(0x2030D8);
      }
    }
    break;
  case 3:
    if (state->timer > 0) {
      state->state = 2;
    }
    if (obj->y > state->target) {
      obj->y -= gFrameDelta * KF(0x2030DC);
      if (obj->y <= state->target) {
        obj->y = state->target;
        state->state = 0;
        switch (gLevelId) {
        case 1:
        case 3:
        case 0x11:
        case 0x13:
          play_sound(info->kind != 2 ? 0x167 : 0x1C3, obj->pos, 0);
          break;
        }
      }
    } else if (obj->y <= state->target) {
      obj->y += gFrameDelta * KF(0x2030E0);
      if (state->target <= obj->y) {
        obj->y = state->target;
        state->state = 0;
        switch (gLevelId) {
        case 1:
        case 3:
        case 0x11:
        case 0x13:
          play_sound(info->kind != 2 ? 0x167 : 0x1C3, obj->pos, 0);
          break;
        }
      }
    }
    break;
  }
  if (state->state != 0) {
    send_nearby_actors_to_node(obj, 40000.0f);
  }
}
