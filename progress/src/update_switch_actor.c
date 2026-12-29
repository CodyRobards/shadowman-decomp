typedef struct
{
  f32 x;
  f32 y;
  f32 z;
} Vec51EAC;
typedef struct
{
  s32 state;
  u8 pad04[0x10];
  u8 enabled;
} Switch51EAC;
typedef struct
{
  Vec51EAC pos;
  u8 pad0C[0x64];
  s16 layer;
} Light51EAC;
typedef struct
{
  s32 state;
  s32 selected;
  Switch51EAC *switches[2];
  Vec51EAC origin;
  Light51EAC *lights[4];
} State51EAC;
typedef struct
{
  u8 pad00[0x24];
  Vec51EAC pos;
  u8 pad30[0x3C];
  State51EAC *state;
  u8 pad70;
  s8 layer;
  u8 pad72[8];
  s16 event;
} Actor51EAC;
typedef struct Object51EAC
{
  struct Object51EAC *next;
  u8 pad04[4];
  Actor51EAC *actor;
  u8 pad0C[8];
  s16 id;
  u8 pad16[2];
  s32 type;
} Object51EAC;
extern Object51EAC **gObjectListHeads;
extern Vec51EAC lightOffsets[];
extern Vec51EAC effectOffsets[];
extern Vec51EAC effectDirections[];
extern s8 gAreaId;
extern u8 gGameMode;
extern f32 gFrameDelta;
extern Light51EAC *spawnLight(Vec51EAC *, f32, u8, u8, u8, s32);
extern void func_802D2B40(s32);
extern s32 randomNext(void);
extern void spawnEffect(Vec51EAC *, Vec51EAC *, f32, f32, f32, s32, f32, s32, s32, s32, s32);

void update_switch_actor(Object51EAC *object)
{
  s32 groups[2] = {1, 4};
  Vec51EAC pos;
  Actor51EAC *actor;
  State51EAC *state;
  Object51EAC *node;
  s32 i;
  s32 sound_1;
  Object51EAC **heads;
  Light51EAC *light;

  actor = object->actor;
  state = actor->state;
  switch (state->state)
  {

  case 0:
  case 3:
  state->origin = actor->pos;
  heads = gObjectListHeads;
  for (i = 0; i < 2; i++)
  {
    node = heads[groups[i]]->next;
    state->switches[i] = NULL;
    while (node != NULL)
    {
      if ((node->type == 2) && (node->id == 0x145))
      {
        state->switches[i] = (Switch51EAC *)node->actor->state;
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
        light = spawnLight(&pos, 750.0f, 255, 255, 255, 0);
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
    light = spawnLight(&pos, 750.0f, 255, 255, 255, 0);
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
    sound_1 = 7;
    if (state->selected != 0)
    {
      sound_1 = 5;
    }
    func_802D2B40(sound_1);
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
    spawnEffect(&pos, &effectDirections[i >> 1], 0.98f, 16.0f, 60.0f, 28, (f32)(randomNext() % 3), 128, 128, 128, 2);
  }

  }
}

