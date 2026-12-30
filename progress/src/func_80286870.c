typedef struct 
{
  f32 x;
  f32 y;
  f32 z;
} V_6870;
typedef struct 
{
  u8 pad0[0x1C];
  f32 height;
  u8 pad20[4];
  V_6870 pos;
  u8 pad30[4];
  u8 mtx[0x24];
} O_6870;
typedef struct 
{
  u8 pad0[0x24];
  V_6870 pos;
} G_6870;
typedef struct 
{
  u8 pad0[0x40];
  u8 unk40;
} I_6870;
u32 randomNext(void);
void transformVector(f32, f32, f32, V_6870 *, void *);
f32 clamp_f32_symmetric(f32);
unsigned int spawn_effect_at(V_6870 *, V_6870 *, u8 *, s32, s32, s32);
extern O_6870 *gBody;
extern G_6870 gCamera;
extern I_6870 *gActor;
extern u8 D_00217C0C[];
inline static s32 Rand_6870(s32 n)
{
  return ((s32) randomNext()) % n;
}

inline static f32 inline_fn(f32 arg0)
{
  return clamp_f32_symmetric(arg0);
}

void func_80286870(void)
{
  V_6870 pos;
  V_6870 off;
  V_6870 vel;
  f32 a;
  s32 b;
  f32 temp;
  off.x = 0.0f;
  off.y = gBody->height - (*((f32 *) 0x214F88));
  off.z = 0.0f;
  transformVector(*((f32 *) 0x214F84), (short) ((unsigned int) off.x), 90.0f, &pos, (*gBody).mtx);
  pos.x += gBody->pos.x;
  pos.y += gBody->pos.y;
  pos.z += gBody->pos.z;
  a = Rand_6870(60) + 1;
  b = Rand_6870(60) + 1;
  a -= *((f32 *) 0x214F8C);
  vel.x = (gCamera.pos.x - gBody->pos.x) + a;
  temp = b - (*((f32 *) 0x214F8C));
  vel.y = (gCamera.pos.y - gBody->pos.y) + temp;
  vel.z = (gCamera.pos.z - gBody->pos.z) - a;
  vel.y = inline_fn(vel.y);
  spawn_effect_at(&pos, &vel, D_00217C0C, 0, 1, gActor->unk40);
}


