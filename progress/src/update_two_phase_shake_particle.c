extern char gEffectDelta[];
s32 play_sound(s32, void *, s32);
s32 point_hits_box_list(void *, s32, s32);
f32 distance_sq_between_points(void *, s32 *);
s32 add_camera_shake(f32, void *, s32, s32);
s32 spawn_effect_particle(void *);
extern u8 gCameraPos[];
extern u8 gEffectFrameTimes[];
struct Vec3
{
  s32 x;
  f32 y;
  s32 z;
};
/**
 * Updates one two-phase particle (called through a table): decrements its
 * phase timer at +0x54 by gEffectDelta, clamped at 0. In phase 0 (+0x73),
 * when the timer falls below a threshold it plays sound 0x18B at the
 * particle, switches to phase 1 and reloads the timer from +0xC. In phase 1,
 * when the timer falls below its threshold it returns to phase 0 with the
 * timer from +0x10; while the timer is still high it spawns an effect
 * particle if a box test hits, and when the camera is within range of the
 * particle (checked at two heights) adds camera shake subject to the
 * cooldown at +0x14, which then ticks down by gEffectDelta.
 */
void update_two_phase_shake_particle(u8 *particle)
{
  struct Vec3 nearbyPos;
  f32 remainingTime;
  f32 shakeCooldown;
  s32 cameraNear;
  remainingTime = (*((f32 *) (particle + 0x54))) - (*((f32 *) (((u8 *)&gEffectDelta))));
  *((f32 *) (particle + 0x54)) = remainingTime;
  if (remainingTime <= 0.0f)
  {
    *((f32 *) (particle + 0x54)) = 0.0f;
  }
  if ((*((s8 *) (particle + 0x73))) == 0)
  {
    if ((*((f32 *) (particle + 0x54))) <= (*((f32 *) 0x215EFC)))
    {
      play_sound(0x18B, particle, 0);
      *((s8 *) (particle + 0x73)) = 1;
      *((f32 *) (particle + 0x54)) = (f32) (*((f32 *) (particle + 0xC)));
    }
  }
  else
    if ((*((f32 *) (particle + 0x54))) <= (*((f32 *) 0x215F00)))
  {
    *((s8 *) (particle + 0x73)) = 0;
    *((f32 *) (particle + 0x54)) = (f32) (*((f32 *) (particle + 0x10)));
  }
  else
  {
    if (point_hits_box_list(particle, 0x42C80000, 0) != 0)
    {
      spawn_effect_particle(particle);
    }
    if ((*((f32 *) (particle + 0x14))) <= 0.0f)
    {
      nearbyPos = *((struct Vec3 *) particle);
      nearbyPos.y += *((f32 *) 0x215F04);
      cameraNear = 0;
      if ((distance_sq_between_points(gCameraPos, (s32 *) (&nearbyPos)) < (*((f32 *) 0x215F08))) || ((nearbyPos.y += *((f32 *) 0x215F0C), distance_sq_between_points(gCameraPos, (s32 *) (&nearbyPos)) < (*((f32 *) 0x215F10)))))
      {
        cameraNear = 1;
      }
 do { if (cameraNear != 0) { add_camera_shake(*((f32 *) 0x215F14), particle, 3, -1); *((f32 *) (particle + 0x14)) = *((f32 *) 0x215F18); } } while (0);
    }
  }
  shakeCooldown = *((f32 *) (particle + 0x14));
  if (shakeCooldown > 0.0f)
  {
    *((f32 *) (particle + 0x14)) = (f32) (shakeCooldown - (*((f32 *) (((u8 *)&gEffectDelta)))));
  }
}
