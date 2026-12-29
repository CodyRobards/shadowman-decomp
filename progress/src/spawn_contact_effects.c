f32 randomOffset(f32);
f32 randomScaled(f32);
s32 spawn_effect(s32, f32 *, s32 *, f32, f32, s32);
s32 spawn_scaled_particle(f32 *, s32 *, f32, f32);
s32 play_effect_sound(void *, s32);
s32 run_contact_callback(void *, void *);
s32 play_contact_sound(void *);
s32 lookup_effect_kind(u8);
s32 record_contact_hit(void *, void *, void *);
extern s32 D_80036B1C;
extern s32 D_80036DE4;
extern s32 gSweepState;
typedef struct 
{
  f32 x;
  f32 y;
  f32 z;
} ParticlePosition;
extern ParticlePosition gEffectContactPos;
inline static char *inline_fn(void *arg0)
{
  return (char *) arg0;
}

void spawn_contact_effects(void *arg0, s32 arg1, void *arg2)
{
  f32 sp18[3];
  ParticlePosition sp28;
  f32 temp_fs0;
  f32 temp_fs0_10;
  f32 temp_fs0_2;
  f32 temp_fs0_3;
  f32 temp_fs0_4;
  f32 temp_fs0_5;
  f32 temp_fs0_6;
  f32 temp_fs0_7;
  f32 temp_fs0_8;
  f32 temp_fs0_9;
  f32 temp_fs0f;
  f32 temp_fs0f_2;
  f32 temp_fs0f_3;
  f32 temp_fs1;
  f32 temp_fs1_2;
  f32 temp_fs1f;
  f32 temp_fs1f_2;
  f32 temp_fs2;
  f32 temp_fs2_2;
  void *temp_a1;
  void *temp_s0;
  if (arg1 == 1)
  {
    temp_a1 = *((s32 **) (((char *) arg2) + 8));
    temp_s0 = *((s32 **) (inline_fn(temp_a1) + 0x6C));
    record_contact_hit(temp_s0, temp_a1, arg0);
    if (lookup_effect_kind(*((u8 *) (((char *) temp_s0) + 0x40))) != 2)
    {
      do
      {
        do
        {
          do
          {
            {
              temp_fs0 = *((f32 *) 0x216868);
            }
          }
          while (0);
        }
        while (0);
      }
      while (0);
      sp28 = gEffectContactPos;
      sp28.x += randomOffset(temp_fs0);
      sp28.y += randomOffset(temp_fs0);
      sp28.z += randomOffset(temp_fs0);
      temp_fs0f = randomScaled(*((f32 *) 0x21686C)) + (*((f32 *) 0x216870));
      temp_fs0_2 = *((f32 *) 0x216874);
      spawn_scaled_particle(&sp28, &D_80036B1C, temp_fs0f, randomScaled(temp_fs0_2) + temp_fs0_2);
    }
    else
    {
      do
      {
        temp_fs0_3 = *((f32 *) 0x216878); sp28 = gEffectContactPos;
      }
      while (0);
      sp28.x += randomOffset(temp_fs0_3);
      sp28.y += randomOffset(temp_fs0_3);
      sp28.z += randomOffset(temp_fs0_3);
      temp_fs0_4 = randomScaled(*((f32 *) 0x21687C)) + (*((f32 *) 0x216880));
      spawn_effect(0x2D, &sp28, &D_80036B1C, temp_fs0_4, randomScaled(*((f32 *) 0x216884)) + (*((f32 *) 0x216888)), 1);
    }
    play_effect_sound(arg0, 5);
    *((s32 *) (inline_fn(arg0) + 0x30)) = 0;
    return;
  }
  if (arg1 == 2)
  {
    temp_fs0_5 = *((f32 *) 0x21688C);
    run_contact_callback(arg0, arg2);
    temp_fs0f = randomOffset(temp_fs0_5);
    sp18[0] = (*((f32 *) (inline_fn(&gSweepState) + 0x80))) + temp_fs0f;
    sp18[1] = (*((f32 *) (inline_fn(&gSweepState) + 0x84))) + randomOffset(temp_fs0_5);
    sp18[2] = (*((f32 *) (inline_fn(&gSweepState) + 0x88))) + randomOffset(temp_fs0_5);
    temp_fs2 = *((f32 *) 0x216890);
    temp_fs0_6 = randomScaled(temp_fs2) + (temp_fs1f = *((f32 *) 0x216898));
    temp_fs1 = *((f32 *) 0x216894);
    spawn_effect(3, sp18, &D_80036DE4, temp_fs0_6, randomScaled(temp_fs1) + (temp_fs0f_2 = *((f32 *) 0x21689C)), 1);
    temp_fs0_7 = randomScaled(temp_fs2) + temp_fs1f;
    {
      spawn_effect(0x34, sp18, &D_80036DE4, temp_fs0_7, randomScaled(temp_fs1) + temp_fs0f_2, 3);
    }
    *((s32 *) (((char *) arg0) + 0x30)) = 0;
    return;
  }
  if (arg1 == 0)
  {
    temp_fs0_8 = *((f32 *) 0x2168A0);
    temp_fs0f = randomOffset(temp_fs0_8);
    sp18[0] = (*((f32 *) (inline_fn(&gSweepState) + 0x80))) + temp_fs0f;
    sp18[1] = (*((f32 *) (inline_fn(&gSweepState) + 0x84))) + randomOffset(temp_fs0_8);
    sp18[2] = (*((f32 *) (inline_fn(&gSweepState) + 0x88))) + randomOffset(temp_fs0_8);
    temp_fs2_2 = *((f32 *) 0x2168A4);
    temp_fs0_9 = randomScaled(temp_fs2_2) + (temp_fs1f_2 = *((f32 *) 0x2168AC));
    temp_fs1_2 = *((f32 *) 0x2168A8);
    spawn_effect(3, sp18, &D_80036DE4, temp_fs0_9, randomScaled(temp_fs1_2) + (temp_fs0f_3 = *((f32 *) 0x2168B0)), 1);
    temp_fs0_10 = randomScaled(temp_fs2_2) + temp_fs1f_2;
    {
      spawn_effect(0x34, sp18, &D_80036DE4, temp_fs0_10, randomScaled(temp_fs1_2) + temp_fs0f_3, 3);
    }
    if (!((*((u8 *) (inline_fn(arg0) + 0x50))) & 4))
    {
      play_contact_sound(arg0);
      *((u8 *) (((char *) arg0) + 0x50)) = (u8) ((*((u8 *) (((char *) arg0) + 0x50))) | 4);
    }
    *((s32 *) (inline_fn(arg0) + 0x30)) = 0;
  }
}

