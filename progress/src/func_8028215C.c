s32 randomNext(void);
void set_current_actor(void);
void restore_current_actor(void);
void force_play_actor_anim(s32, s32, void *, ...);
extern void *gActor;

void func_8028215C(void) {
  set_current_actor();
  *(s16 *)((s8 *)gActor + 0x9E) = 0x60;
  *(s16 *)((s8 *)gActor + 0x90) = 1;
  *(s16 *)((s8 *)gActor + 0x92) = 1;
  *(s16 *)((s8 *)gActor + 0x96) = (s16) ((randomNext() & 3) + 1);
  *(s32 *)((s8 *)gActor + 0x44) = *(s32 *)((s8 *)gActor + 0x44) | 0x22088;
  *(s32 *)((s8 *)gActor + 0x48) = *(s32 *)((s8 *)gActor + 0x48) | 0x10;
  force_play_actor_anim(3, 0x4B, gActor);
  *(s16 *)((s8 *)gActor + 0x96) = (s16) ((randomNext() & 3) + 2);
  if (*(u8 *)((s8 *)gActor + 0x38) == 1)
  {
    *(s32 *)((s8 *)gActor + 0x44) = *(s32 *)((s8 *)gActor + 0x44) & ~0x80;
    force_play_actor_anim(8, 0, gActor);
    *(s16 *)((s8 *)gActor + 0x92) = 0;
  }
  if ((*(u8 *)((s8 *)gActor + 0x38)) == 2)
  {
    *(s32 *)((s8 *)gActor + 0x44) = *(s32 *)((s8 *)gActor + 0x44) & ~0x80;
    force_play_actor_anim(9, 0, gActor);
    *(s16 *)((s8 *)gActor + 0x92) = 0;
  }
  if ((*(u8 *)((s8 *)gActor + 0x38)) == 3)
  {
    *(s32 *)((s8 *)gActor + 0x44) = *(s32 *)((s8 *)gActor + 0x44) & ~0x80;
    force_play_actor_anim(9, 0, gActor);
    *(s16 *)((s8 *)gActor + 0x92) = 0;
  }
  restore_current_actor();
}


