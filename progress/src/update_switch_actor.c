/**
 * Update for the actor that owns the level's two linked switches (objects of
 * type 2, id 0x145, looked for in object lists 1 and 4).
 *
 * State 0/3 (init): remember the home position, find both switches and enable
 * exactly one of them - the choice comes from the current area (gAreaId), or
 * from the saved `selected` field when re-entering through state 3. In game
 * modes 4 and 5 the actor starts out active (lights on), otherwise it goes to
 * state 4 to light up first and then waits in state 1.
 * State 1 (waiting): on event 1 the actor toggles `selected`, plays the cue
 * for the newly selected switch, returns home and becomes active.
 * State 2 (active): follows the movement events (home, slide along +Z, stop),
 * keeps the four lights attached to the actor and emits six particles around
 * it every frame.
 */
typedef struct
{
  f32 x;
  f32 y;
  f32 z;
} Vec3f;
typedef struct
{
  s32 state;
  u8 pad04[0x10];
  u8 enabled;
} SwitchState;
typedef struct
{
  Vec3f pos;
  u8 pad0C[0x64];
  s16 layer;
} LightObject;
typedef struct
{
  s32 state;
  s32 selected;
  SwitchState *switches[2];
  Vec3f origin;
  LightObject *lights[4];
} SwitchActorState;
typedef struct
{
  u8 pad00[0x24];
  Vec3f pos;
  u8 pad30[0x3C];
  SwitchActorState *state;
  u8 pad70;
  s8 layer;
  u8 pad72[8];
  s16 event;
} Actor;
typedef struct ObjectNode
{
  struct ObjectNode *next;
  u8 pad04[4];
  Actor *actor;
  u8 pad0C[8];
  s16 id;
  u8 pad16[2];
  s32 type;
} ObjectNode;
extern ObjectNode **gObjectListHeads;
extern Vec3f lightOffsets[];
extern Vec3f effectOffsets[];
extern Vec3f effectDirections[];
extern s8 gAreaId;
extern u8 gGameMode;
extern f32 gFrameDelta;
extern LightObject *spawn_light(Vec3f *, f32, u8, u8, u8, s32);
extern void start_level_entry(s32);
extern s32 random_next(void);
extern void spawn_effect_particle_full(Vec3f *, Vec3f *, f32, f32, f32, s32, f32, s32, s32, s32, s32);

void update_switch_actor(ObjectNode *object)
{
  s32 listGroups[2] = {1, 4};
  Vec3f pos;
  Actor *actor;
  SwitchActorState *state;
  ObjectNode *node;
  s32 i;
  s32 cueId;
  ObjectNode **listHeads;
  LightObject *light;

  actor = object->actor;
  state = actor->state;
  switch (state->state)
  {

  case 0:
  case 3:
  state->origin = actor->pos;
  listHeads = gObjectListHeads;
  for (i = 0; i < 2; i++)
  {
    node = listHeads[listGroups[i]]->next;
    state->switches[i] = NULL;
    while (node != NULL)
    {
      if ((node->type == 2) && (node->id == 0x145))
      {
        state->switches[i] = (SwitchState *)node->actor->state;
        break;
      }
      node = node->next;
    }
  }
  if ((state->switches[0] != NULL) && (state->switches[1] != NULL))
  {
    state->switches[0]->state = 1;
    state->switches[1]->state = 1;
    if (state->state == 3)
    {
      if (state->selected == 0)
      {
        state->switches[0]->enabled = 0;
        state->switches[1]->enabled = 1;
      }
      else
      {
        state->switches[0]->enabled = 1;
        state->switches[1]->enabled = 0;
      }
    }
    else if ((gAreaId == 3) || (gAreaId < 0))
    {
      state->switches[0]->enabled = 0;
      state->switches[1]->enabled = 1;
      state->selected = 0;
    }
    else
    {
      state->switches[0]->enabled = 1;
      state->switches[1]->enabled = 0;
      state->selected = 1;
    }
    if ((u32)(gGameMode - 4) < 2U)
    {
      for (i = 0; i < 4; i++)
      {
        pos.x = actor->pos.x + lightOffsets[i].x;
        pos.y = actor->pos.y + lightOffsets[i].y;
        pos.z = actor->pos.z + lightOffsets[i].z;
        light = spawn_light(&pos, 750.0f, 255, 255, 255, 0);
        state->lights[i] = light;
        if (light != NULL)
        {
          light->layer = actor->layer;
        }
      }
      state->state = 2;
    }
    else
    {
      state->state = 4;
    }
  }
  actor->event = 0;
  break;

  case 4:
  for (i = 0; i < 4; i++)
  {
    pos.x = actor->pos.x + lightOffsets[i].x;
    pos.y = actor->pos.y + lightOffsets[i].y;
    pos.z = actor->pos.z + lightOffsets[i].z;
    light = spawn_light(&pos, 750.0f, 255, 255, 255, 0);
    state->lights[i] = light;
    if (light != NULL)
    {
      light->layer = actor->layer;
    }
  }
  state->state = 1;
  break;

  case 1:
  if (actor->event == 1)
  {
    actor->event = 0;
    state->selected ^= 1;
    actor->pos = state->origin;
    cueId = 7;
    if (state->selected != 0)
    {
      cueId = 5;
    }
    start_level_entry(cueId);
    state->state = 2;
  }
  break;

  case 2:
  switch (actor->event)
  {

  case 1:
  actor->pos = state->origin;
  actor->event = 2;
  break;

  case 2:
  actor->pos.z += gFrameDelta * 20.0f;
  break;

  case 4:
  actor->event = 0;
  state->state = 1;
  break;

  case 5:
  actor->pos = state->origin;
  actor->event = 3;
  break;

  case 6:
  actor->pos = state->origin;
  actor->event = 7;
  break;

  case 7:
  actor->pos.z += gFrameDelta * 30.0f;

  }
  for (i = 0; i < 4; i++)
  {
    if (state->lights[i] != NULL)
    {
      state->lights[i]->pos.x = actor->pos.x + lightOffsets[i].x;
      state->lights[i]->pos.y = actor->pos.y + lightOffsets[i].y;
      state->lights[i]->pos.z = actor->pos.z + lightOffsets[i].z;
    }
  }
  for (i = 0; i < 6; i++)
  {
    pos.x = actor->pos.x + effectOffsets[i].x;
    pos.y = actor->pos.y + effectOffsets[i].y;
    pos.z = actor->pos.z + effectOffsets[i].z;
    spawn_effect_particle_full(&pos, &effectDirections[i >> 1], 0.98f, 16.0f, 60.0f, 28, (f32)(random_next() % 3), 128, 128, 128, 2);
  }

  }
}
