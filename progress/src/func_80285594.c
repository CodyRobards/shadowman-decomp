void set_current_actor(void);
void restore_current_actor(void);
s32 randomNext(s32);
s32 point_in_trigger_volume(f32, f32, s32);
void force_play_actor_anim(s32, s32);
extern f32 gTriggerVolumeBound;
extern char *gBody;
extern char *gActor;
void func_80285594(void)
{
  char *p8007AFF8_2;
  char *p8007AFF8;
  char *__repair_gptr1;
  s32 temp;
  s32 q;
  set_current_actor();
  {
    s8 mode = 2;
    char *dst = gActor;
    f32 fa = *((f32 *) 0x214E8C);
    f32 fb = *((f32 *) 0x214E90);
    *((s8 *) (dst + 0x3B)) = mode;
    p8007AFF8 = gActor;
    p8007AFF8_2 = gBody;
    *((s16 *) (dst + 0x90)) = 0;
    *((f32 *) (dst + 0xC0)) = fa;
 do { *((f32 *) (p8007AFF8 + 0xBC)) = fb; } while (0);
  }
  point_in_trigger_volume(*((f32 *) (p8007AFF8_2 + 0x24)), *((f32 *) (p8007AFF8_2 + 0x28)), *((s32 *) (p8007AFF8_2 + 0x2C)));
  __repair_gptr1 = gBody;
  *((f32 *) (gActor + 0xB4)) = gTriggerVolumeBound - (*((f32 *) 0x214E94));
  *((f32 *) (gActor + 0xB0)) = *((f32 *) (__repair_gptr1 + 0x24));
  *((f32 *) (gActor + 0xB8)) = *((f32 *) (__repair_gptr1 + 0x2C));
  *((s32 *) (gActor + 0x44)) |= 0x20000;
  do
  {
    temp = randomNext(0x20000);
    *((s16 *) (gActor + 0xAA)) = (s16) ((temp % 100) + 0x64);
    q = randomNext(temp / 100);
    *((s16 *) (gActor + 0xAA)) = 0x64;
    *((s16 *) (gActor + 0x9C)) = (s16) (q % 10);
    force_play_actor_anim(6, 0);
  }
  while (0);
  restore_current_actor();
}

