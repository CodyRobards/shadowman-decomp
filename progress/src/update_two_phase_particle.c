extern float gEffectDelta;
s32 play_sound();
s32 random_next();
f32 random_scaled(f32);
s32 point_hits_box_list(s32, f32, s32);
f32 distance_sq_between_points();
s32 add_camera_shake(f32, void *, s32, s32);
s32 spawn_effect_particle_full(void *, void *, f32, f32, f32, s32, f32, s32, s32, s32, s32);
extern char gCameraPos[];
extern char gEffectFrameTimes[];
inline static float inline_fn(f32 arg0, f32 arg1)
{
  return ((*((f32 *) 0x215ED8)) - arg0) * arg1;
}

/**
 * Updates one pulsing particle (called through a table): decrements its timer at +0x54 by gEffectDelta
 * (clamped at 0). In phase 0 (+0x73), when the timer falls below a threshold it plays sound 0x190 at
 * the particle, switches to phase 1 and resets the timer from the duration at +0xC. In phase 1, while
 * the timer is still high it randomly spawns a child effect at the particle position and, when the
 * camera is close and the shake cooldown at +0x10 has expired, adds camera shake and reloads that
 * cooldown; when the timer falls below its threshold it returns to phase 0 with a new timer scaled by
 * (consta
 */
void update_two_phase_particle(void *arg0)
{
  f32 timerScaleBase;
  f32 remainingTime;
  f32 newTimer;
  f32 temp_5c;
  s8 phase;
  remainingTime = (*((f32 *) (((s8 *) arg0) + 0x54))) - gEffectDelta;
  *((f32 *) (((s8 *) arg0) + 0x54)) = remainingTime;
  if (remainingTime <= 0.0f)
  {
    *((f32 *) (((s8 *) arg0) + 0x54)) = 0.0f;
  }
  phase = *((s8 *) (((s8 *) arg0) + 0x73));
  if (phase == 0)
  {
    if ((*((f32 *) (((s8 *) arg0) + 0x54))) <= (*((f32 *) 0x215ECC)))
    {
      play_sound(0x190, arg0, 0);
      *((s8 *) (((s8 *) arg0) + 0x73)) = 1;
      *((f32 *) (((s8 *) arg0) + 0x54)) = (f32) (*((f32 *) (((s8 *) arg0) + 0xC)));
    }
  }
  else
    if (phase == 1)
  {
    if ((*((f32 *) (((s8 *) arg0) + 0x54))) <= (*((f32 *) 0x215ED0)))
    {
      timerScaleBase = *((f32 *) 0x215ED4);
      newTimer = random_scaled(timerScaleBase) + timerScaleBase;
      temp_5c = *((f32 *) (((s8 *) arg0) + 0x5C));
      newTimer = inline_fn(temp_5c, newTimer);
      *((s8 *) (((s8 *) arg0) + 0x73)) = 0;
      *((f32 *) (((s8 *) arg0) + 0x54)) = newTimer;
    }
    else
    {
      if ((!(random_next() & 1)) && (point_hits_box_list(arg0, 100.0f, 0) != 0))
      {
        spawn_effect_particle_full(arg0, ((s8 *) arg0) + 0x18, 0.98f, 16.0f, *((f32 *) 0x215EDC), 0x1C, (f32) (random_next() % 3), 0xFF, 0xFF, 0xFF, 2);
      }
      if (distance_sq_between_points(gCameraPos, arg0) < (*((f32 *) 0x215EE0)))
      {
        if ((*((f32 *) (((s8 *) arg0) + 0x10))) <= 0.0f)
        {
          add_camera_shake(*((f32 *) 0x215EE4), arg0, 0, -1);
          *((f32 *) (((s8 *) arg0) + 0x10)) = *((f32 *) 0x215EE8);
        }
      }
    }
  }
  if ((*((f32 *) (((s8 *) arg0) + 0x10))) > 0.0f)
  {
    *((f32 *) (((s8 *) arg0) + 0x10)) -= gEffectDelta;
  }
}


