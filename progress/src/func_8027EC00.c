typedef struct 
{
  f32 x;
  f32 y;
  f32 z;
} Vec3;
typedef struct 
{
  u8 pad[0x38];
  f32 f38;
  u8 pad2[0x6C - 0x3C];
} Ent;
extern Ent gWeaponInfo[];
extern u8 *gBody;
extern u8 *gActor;
extern struct 
{
  u8 p[0x78];
  s32 f78;
  f32 f7C;
  f32 f80;
  f32 f84;
  u8 p2[4];
  u8 *f8C;
  u8 *f90;
} gSweepState;
s32 trace_collision(Vec3 *, Vec3 *, f32);
inline static Ent *inline_fn(u8 arg0)
{
  return &gWeaponInfo[arg0];
}

s32 func_8027EC00(void)
{
  Vec3 a;
  Vec3 b;
  Vec3 *p = (Vec3 *) (gBody + 0x24);
  a = *p; a.y += gWeaponInfo[gActor[0x40]].f38;
  b.x = a.x; b.y = (*((f32 *) (gBody + 0x28))) - (*((f32 *) 0x214858)); b.z = a.z;
  trace_collision(&a, &b, 1.0f);
  if (gSweepState.f78)
  {
    f32 t;
    t = gSweepState.f84 - (*((f32 *) (((u8 *) inline_fn(gActor[0x40])) + 0x30)));
    if ((*((f32 *) (gBody + 0x28))) < t)
    {
      *((f32 *) (gBody + 0x28)) = t;
      return 1;
    }
    return 0;
  }
  return 0;
}


