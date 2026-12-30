typedef struct 
{
  u8 pad0[0x24];
  f32 x;
  f32 y;
  f32 z;
} A;
typedef struct 
{
  u8 pad0[0x3B];
  u8 x3b;
  u8 p3c[8];
  s32 flags;
  u8 p48[0x48];
  s16 s90;
  s16 s92;
  u8 p94[8];
  s16 s9c;
  u8 p9e[4];
  s16 sa2;
  u8 pa4[2];
  s16 sa6;
  u8 pa8[8];
  f32 b0;
  f32 b4;
  f32 b8;
  f32 fbc;
} B;
extern A *gBody;
extern B *gActor;
extern void set_current_actor(char *);
extern void restore_current_actor(void);
extern u32 randomNext(void);
extern s32 force_play_actor_anim(s32, s32);

void func_80280FE4(char *arg0)
{
  s32 r;
  s32 q;
  s32 temp2;
  s32 temp3;
  f32 temp;
  f32 temp4;
  s32 temp5;
  set_current_actor(arg0);
  gActor->s90 = 0; temp4 = *((f32 *) 0x214AD4); temp = temp4; gActor->x3b = 1; gActor->fbc = temp;
 if (1) { } if (1) { } if (1) { } if (1) { } if (1) { } if (1) { }
  gActor->sa2 = 0x32;
  gActor->b0 = gBody->x; gActor->b4 = gBody->y; gActor->b8 = gBody->z; gActor->s92 = 3;
  r = randomNext(); temp5 = r % 10; gActor->flags |= 0x20000; gActor->flags |= 0x20000080;
  gActor->s9c = r % 10;
  gActor->sa6 = randomNext() & 0x7e;
  force_play_actor_anim(4, 0x4b);
  restore_current_actor();
}

