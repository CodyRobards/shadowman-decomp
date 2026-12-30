typedef struct 
{
  unsigned char pad_0[68];
  int flags;
  unsigned char pad_48[88];
  short f_A0;
  unsigned char pad_A2[4];
  short f_A6;
  unsigned char pad_A8[28];
  int f_C4;
  unsigned char pad_C8[8];
  float f_D0;
  float f_D4;
  unsigned char pad_D8[48];
  int f_108;
} Rec;
extern void *gBody;
extern Rec *gActor;
s32 play_sound_at(void *, s32, s32);
void set_current_actor(void);
void restore_current_actor(void);
void set_actor_state(s32);
void func_8027AA00(void)
{
  s32 fl;
  volatile Rec *p;
  s32 t;
  set_current_actor();
  gActor->flags &= ~2; gActor->f_D4 = *((f32 *) (((char *) gBody) + 0x28));
  set_actor_state(0x14);
  gActor->f_D0 = *((f32 *) 0x2144B8); t = play_sound_at(((char *) gBody) + 0x24, 0x7F, 0x51); p = gActor; p->f_108 = t; fl = p->flags; p->f_A0 = 6; p->f_C4 = 0; p->f_A6 = 0x96; fl |= 4;
 do { p->flags = fl; (*((Rec *) p)).flags = fl | 0x4000; } while (0);
  restore_current_actor();
}

