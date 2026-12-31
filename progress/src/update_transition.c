extern char gCameraMatrix[];
typedef struct 
{
  f32 x;
  f32 y;
  f32 z;
} TransitionVector;
typedef struct 
{
  u8 pad00[0x24];
  TransitionVector origin;
  u8 pad30[0x28];
  TransitionVector offset;
  u8 pad64[0xD];
  s8 field71;
} TransitionData;
typedef struct 
{
  u8 pad00[8];
  TransitionData *data;
  u8 pad0C[8];
  s16 type;
  s16 state;
} Transition;
extern void send_audio_sound_request(s32, s16, s32, s32);
extern void queue_sound(s16, s32, s32);
extern void func_80109DB4();
extern void send_channel_stop_message(void);
extern void receive_reply_is_zero(void *);
extern void transformVector(f32, f32, f32, void *, void *);
extern f32 distance_sq_between_points(void *, void *);
extern void start_motion(void *, void *, s32, s32, s32, s32);
extern void finish_transition_actor_replacement(void *);
extern void set_menu_cursor_to_entry_id(s16);
extern void set_mode2_camera_position_and_target(void *, void *, void *);
extern void call_effect_channel_handler(s32, s32);
extern void set_flag(s32);
extern void register_actor_spawn(void *, unsigned short);
extern void trace_line_mode1(void *, void *, f32);
extern void update_camera_texture(s32);
extern s8 D_8001FDF2;
extern s8 gCurrentViewChanged;
extern s8 gSceneObjectId;
extern u8 D_8007335C;
extern u8 gFreezeUpdates;
extern s32 gActiveModelId;
typedef struct { s32 value; } __repair_global_s32;
extern __repair_global_s32 gInputPressed;
extern s32 D_8002DC60;
extern s32 gCameraSnapFrames;
extern s32 D_80045C40;
extern u16 D_8004DF18;
extern s32 gFrameCounters[];
extern u8 gMainView;
extern u8 *gCurrentView;
extern s32 gTraceResult;
extern s32 D_80073368;
extern s32 gLevelId;
extern s32 gCameraModeIndex;
extern Transition *D_80075510;
extern u8 gMode2Camera[];
extern u8 gCameraMotion[];
extern u8 gCamera[];
extern u8 gCameraTransform[];
extern u8 gSaveMenuState[];
extern TransitionVector gCameraPos;
inline static u8 *inline_fn()
{
  return &gMainView;
}

/**
 * Updates a level transition trigger. In state 0 it checks the player is near the transition origin
 * with clear line-of-sight, plays a level-specific sound, positions the transition, starts camera
 * motion and advances to state 1. In later states it counts a timer down (or waits for input) to
 * finish the transition, restoring the spawn type and notifying the linked transition object.
 */
void update_transition(Transition *transition)
{
  TransitionVector position;
  TransitionVector nearOrigin;
  TransitionData *data;
  s32 timer;
  TransitionVector *reference;
  f32 angle;
  s32 on;
  data = transition->data;
  if (transition->state == 0x10)
  {
    return;
  }
  on = 1;
  if (gFreezeUpdates == on)
  {
    return;
  }
  if (transition->state == 0)
  {
    reference = &gCameraPos;
    if (!(distance_sq_between_points(reference, &data->origin) < (*((f32 *) 0x202EEC))))
    {
      return;
    }
    nearOrigin = data->origin;
    nearOrigin.y += *((f32 *) 0x202EF0);
    trace_line_mode1(&nearOrigin, reference, 1.0f);
    if (gTraceResult != 0)
    {
      return;
    }
    D_8007335C = 0;
    D_80073368 = (s16) (*((volatile u16 *) (&D_8004DF18)));
    switch (gLevelId)
    {
      case 1: case 17:
        send_audio_sound_request(0x14, 0xA, 1, 0x7F);
        break;

      case 6: case 7: case 8: case 10: case 11: case 13: case 15:
        send_audio_sound_request(0x14, 0x3D, 1, 0x7F);
        break;

      case 2: case 18: goto skipSound;
      default:
        send_audio_sound_request(0x14, 0x1A, 1, 0x7F);
        break;

    }

    D_8007335C = 1;
  skipSound:
    do
    {
      receive_reply_is_zero(gSaveMenuState);
    }
    while (0);
    send_channel_stop_message();
    if (transition->type == 0x15)
    {
      position.x = *((f32 *) 0x202F40);
      position.z = (position.y = *((f32 *) 0x202F44));
    }
    else
    {
      angle = *((f32 *) 0x202F48);
      transformVector(angle, angle, 20.0f, &position, ((u8 *)&gCameraMatrix));
    }
    position.x += data->offset.x;
    position.y += data->offset.y;
    gCameraModeIndex = 3;
    position.z += data->offset.z;
    gActiveModelId = data->field71;
    set_mode2_camera_position_and_target(gMode2Camera, &position, &data->origin);
    transition->state = 1;
    D_8002DC60 = -0x1CC;
    switch ((s16) (transition->type - 0xC))
    {
      case 7:
        set_flag(0x43);
        update_camera_texture(0);
        goto defaultAction;

      case 14:
        call_effect_channel_handler(6, 0xC);
        goto defaultAction;

      case 18:
        call_effect_channel_handler(7, 0x14);
        break;

      case 0: case 1:
        call_effect_channel_handler(9, 0x28);
        goto defaultAction;

      case 10:
        queue_sound(0x35, 0x3F, 0x7FFF);
        break;

      case 11: break;
      default:
        defaultAction:
      func_80109DB4(4);

        break;

      case 8:
        func_80109DB4(4);
        if (gLevelId == 0x12)
      {
        set_flag(0x82);
      }
        if (gLevelId == 0x11)
      {
        set_flag(0x81);
      }
        if (gLevelId == 0x13)
      {
        set_flag(0x80);
      }
        break;

    }

    start_motion(gCamera, gCameraMotion, 0, 0xA, 0, 2);
    D_80045C40 = 0;
    D_80075510->state = 1;
    gInputPressed.value = 0;
    return;
  }
  timer = D_8002DC60 + gFrameCounters[1];
  D_8002DC60 = timer;
  if (timer >= (-0x1D))
  {
    gCameraModeIndex = 0;
    gCameraSnapFrames = 1;
    gActiveModelId = gSceneObjectId;
    D_80075510->state = 2;
    register_actor_spawn(data, 0);
    if (D_8007335C != 0)
    {
      D_8001FDF2 = on;
      D_8007335C = 0;
    }
  }
  else
  {
    if ((timer < (-0x167)) || (gInputPressed.value == 0))
    {
      return;
    }
    gCameraModeIndex = 0;
    gCameraSnapFrames = 1;
    gInputPressed.value = 0;
    gActiveModelId = gSceneObjectId;
    D_80075510->state = 2;
    if (D_8007335C != 0)
    {
      D_8001FDF2 = on;
      D_8007335C = 0;
    }
    register_actor_spawn(data, 0);
  }
  finish_transition_actor_replacement(transition);
  if (transition->type != 0x13)
  {
    set_menu_cursor_to_entry_id(transition->type);
    gCurrentViewChanged = on;
    gCurrentView = &gMainView;
  }
}


