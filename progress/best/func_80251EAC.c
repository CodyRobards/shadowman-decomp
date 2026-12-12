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
extern Object51EAC **D_80030C58;
extern Vec51EAC D_8002DCF8[];
extern Vec51EAC D_8002DD28[];
extern Vec51EAC D_8002DD70[];
extern s8 D_80075F21;
extern u8 D_8007DC04;
extern f32 D_80074BC0;
extern void *jtbl_2032D8[];
extern void *jtbl_2032F0[];
extern Light51EAC *func_8029F644(Vec51EAC *, f32, u8, u8, u8, s32);
extern void func_802D2B40(s32);
extern s32 func_80113AD0(void);
extern void func_802A1140(Vec51EAC *, Vec51EAC *, f32, f32, f32, s32, f32, s32, s32, s32, s32);

void func_80251EAC(Object51EAC *object)
{
  s32 groups[2];
  Vec51EAC pos;
  Actor51EAC *actor;
  State51EAC *state;
  Object51EAC *node;
  s32 i;
  s32 sound;
  s32 sound_1;
  Object51EAC **heads;
  Light51EAC *light;
  static void *refs[] = {&&case0, &&case1, &&case2, &&case3, &&case4};
  static void *refs2[] = {&&ev0, &&ev1, &&ev2, &&ev3, &&ev4, &&ev5, &&ev6};
  (void)refs;
  (void)refs2;

  actor = object->actor;
  groups[0] = 1;
  groups[1] = 4;
  state = actor->state;
  if ((u32)state->state < 5U)
  {
    goto *jtbl_2032D8[state->state];
  }
  goto end;

case0:
case3:
  state->origin = actor->pos;
  heads = D_80030C58;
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
    else if ((D_80075F21 == 3) || (D_80075F21 < 0))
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
    if ((u32)(D_8007DC04 - 4) < 2U)
    {
      for (i = 0; i < 4; i++)
      {
        pos.x = actor->pos.x + D_8002DCF8[i].x;
        pos.y = actor->pos.y + D_8002DCF8[i].y;
        pos.z = actor->pos.z + D_8002DCF8[i].z;
        light = func_8029F644(&pos, 750.0f, 255, 255, 255, 0);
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
  goto end;

case4:
  for (i = 0; i < 4; i++)
  {
    pos.x = actor->pos.x + D_8002DCF8[i].x;
    pos.y = actor->pos.y + D_8002DCF8[i].y;
    pos.z = actor->pos.z + D_8002DCF8[i].z;
    light = func_8029F644(&pos, 750.0f, 255, 255, 255, 0);
    state->lights[i] = light;
    if (light != NULL)
    {
      light->layer = actor->layer;
    }
  }
  state->state = 1;
  goto end;

case1:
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
  goto end;

case2:
  sound = (s16)(actor->event - 1);
  if ((u32)sound < 7U)
  {
    goto *jtbl_2032F0[sound];
  }
  goto after;

ev0:
  actor->pos = state->origin;
  actor->event = 2;
  goto after;

ev1:
  actor->pos.z += D_80074BC0 * (*(f32 *)0x20330C);
  goto after;

ev2:
  actor->event = 0;
  state->state = 1;
  goto after;

ev3:
  actor->pos = state->origin;
  actor->event = 3;
  goto after;

ev4:
  actor->pos = state->origin;
  actor->event = 7;
  goto after;

ev5:
ev6:
  actor->pos.z += D_80074BC0 * (*(f32 *)0x203310);

after:
  for (i = 0; i < 4; i++)
  {
    if (state->lights[i] != NULL)
    {
      state->lights[i]->pos.x = actor->pos.x + D_8002DCF8[i].x;
      state->lights[i]->pos.y = actor->pos.y + D_8002DCF8[i].y;
      state->lights[i]->pos.z = actor->pos.z + D_8002DCF8[i].z;
    }
  }
  for (i = 0; i < 6; i++)
  {
    pos.x = actor->pos.x + D_8002DD28[i].x;
    pos.y = actor->pos.y + D_8002DD28[i].y;
    pos.z = actor->pos.z + D_8002DD28[i].z;
    func_802A1140(&pos, &D_8002DD70[i >> 1], 0.98f, 16.0f, *(f32 *)0x203314, 28, (f32)(func_80113AD0() % 3), 128, 128, 128, 2);
  }

end:;
}
