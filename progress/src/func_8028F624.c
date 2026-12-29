typedef struct 
{
  f32 x;
  f32 y;
  f32 z;
} V3_73A60;
typedef struct 
{
  u8 pad0[0x24];
  V3_73A60 pos;
} P_73A60;
typedef struct 
{
  u8 pad0[0x40];
  u8 type;
  u8 pad41[0x97];
  f32 floorY;
  s32 surf;
  s16 kind;
} G_73A60;
typedef struct 
{
  u8 pad0[0x30];
  f32 f30;
  u8 pad34[4];
  f32 f38;
  u8 pad3C[0x30];
} E_73A60;
typedef struct 
{
  u8 pad0[2];
  u8 kind;
  u8 pad3[5];
  u16 idx;
} T_73A60;
typedef struct 
{
  u8 pad0[0x1C];
  s32 base;
} M_73A60;
typedef struct 
{
  u8 pad0[0x78];
  s32 hit;
  u8 pad7C[8];
  f32 y;
  u8 pad88[4];
  M_73A60 *mesh;
  T_73A60 *tri;
} H_73A60;
extern P_73A60 *gBody;
extern G_73A60 *gActor;
extern E_73A60 gWeaponInfo[];
extern H_73A60 gSweepState;
extern void trace_collision(V3_73A60 *, V3_73A60 *, f32);
inline static f32 inline_fn()
{
  return gSweepState.y;
}

void func_8028F624(V3_73A60 pos)
{
  V3_73A60 start;
  V3_73A60 end;
  start = gBody->pos;
  start.y += gWeaponInfo[gActor->type].f38;
  end.x = start.x;
  end.y = pos.y - (*((f32 *) 0x2155F4));
  end.z = start.z;
  trace_collision(&start, &end, 1.0f);
  if (gSweepState.hit != 0)
  {
    f32 v;
    T_73A60 *tri = gSweepState.tri;
    G_73A60 *state = gActor;
    u16 index = tri->idx;
    M_73A60 *mesh = gSweepState.mesh;
    f32 y = inline_fn();
    state->surf = mesh->base + (index * 16);
    state->floorY = inline_fn();
    v = gWeaponInfo[state->type].f30;
    v = y - v;
    state->kind = gSweepState.tri->kind;
    gBody->pos.y = v;
  }
  else
  {
    gActor->surf = 0;
    gActor->floorY = *((f32 *) 0x2155F8);
  }
}
