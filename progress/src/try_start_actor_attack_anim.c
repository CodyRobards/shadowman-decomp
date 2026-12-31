extern u8 gWeaponInfo[];
extern u8 *gActor;
u32 random_next(void);
s32 attempt_actor_attack(s32);
void set_actor_state(s32);
void force_play_actor_anim(s16, s16);
inline static int inline_fn(u8 arg0, int arg1)
{
  return (arg0 & arg1) * 100;
}

inline static u8 *inline_fn2(u8 *arg0, int arg1)
{
  return arg0 + arg1;
}

inline static f32 *inline_fn23(u8 *arg0)
{
  return (f32 *) arg0;
}

/**
 * If the actor is not already attacking and the target's squared distance is within the weapon's range
 * limits, plays a randomly chosen attack animation pair from animPairs and enters state 10; otherwise
 * enters state 2. Does nothing if the actor's 0x400 flag is set.
 */
void try_start_actor_attack_anim(s32 arg0, short arg1)
{
  u8 *__base_D_212078;
  u8 *weapon;
  f32 targetDistanceSq;
  u16 nextState;
  if ((attempt_actor_attack(2) & 0xFF) != 1)
  {
    __base_D_212078 = gWeaponInfo;
    weapon = inline_fn2(__base_D_212078, gActor[0x40] * 0x6C);
    targetDistanceSq = *((f32 *) (gActor + 0x80));
    nextState = 2;
    if ((!(targetDistanceSq < ((*((f32 *) (weapon + 0x14))) * (*((f32 *) (weapon + 0x14)))))) && (!(((*((f32 *) (weapon + 0x18))) * (*inline_fn23(weapon + 0x18))) < targetDistanceSq)))
    {
      if (!((*((u32 *) (gActor + 0x44))) & 0x400))
      {
        u16 var_a1;
        s32 divisor;
        void *temp_v0;
        var_a1 = 0;
        if (((u8) arg1) >= 2U)
        {
          u16 m;
          divisor = inline_fn(arg1, 0xFF);
          m = (u16) (((s32) random_next()) % (divisor - 1));
          var_a1 = m / 100;
        }
        temp_v0 = (void *) (((var_a1 & 0xFFFF) * 4) + arg0);
        force_play_actor_anim(*((s16 *) ((s8 *) ((void *) (((var_a1 & 0xFFFF) * 4) + arg0)))), *((s16 *) (((s8 *) temp_v0) + 2)));
        nextState = 10;
        goto block_7;
      }
    }
    else
    {
      block_7:
      set_actor_state(nextState);

    }
  }
}


