unsigned int randomNext();
s32 try_actor_attack();
s32 set_actor_state();
s32 force_play_actor_anim();
s32 func_802748B4();
extern char gWeaponInfo[];
extern void *gActor;
void decide_actor_attack_or_idle_anim(s32 arg0, s32 arg1)
{
  void **__base_D_8007AFF8 = &gActor;
  u16 var_v1;
  void *temp_v0;
  if ((*((s16 *) (((char *) (*__base_D_8007AFF8)) + 0x20))) != (-1))
  {
    set_actor_state(2);
    return;
  }
  *((s8 *) (((char *) (*__base_D_8007AFF8)) + 0x54)) = 0xA;
  if (((try_actor_attack(2, ((struct { char pad[0x10]; s32 value; char rest[0x58]; } *)gWeaponInfo)[(*(u8 *)((char *)*__base_D_8007AFF8 + 0x40))].value) & 0xFF) != 1) && (!((*((s32 *) (((char *) (*__base_D_8007AFF8)) + 0x44))) & 0x400)))
  {
    var_v1 = 0;
    if ((u32)(arg1 & 0xFF) >= 2U)
    {
      u8 count = arg1 & 0xFF;
      u32 div = count * 100;
      var_v1 = ((u32)(u16)((s32) randomNext() % (s32) (div - 1))) / 100U;
    }
    temp_v0 = ((var_v1 & 0xFFFF) * 4) + arg0;
    force_play_actor_anim(*((s16 *) (((char *) temp_v0) + 0)), *((s16 *) (((char *) temp_v0) + 2)));
    set_actor_state(9);
  }
}

