typedef struct {
  u8 r;
  u8 g;
  u8 b;
  u8 a;
} EffectColorRGBA;
void spawn_sprite(f32, f32, f32, f32, f32, f32, s32, s32, s32, s32, EffectFrame *);
s32 get_particle_frame_count(s32);
EffectFrame *acquire_object(s32);
void sweep_effect_particle(void *, f32);
extern EffectFrame *gLoadedObject;
extern EffectColorRGBA gEffectColor;
extern EffectClock gEffectState;
inline static s32 isBefore(s32 frame, s32 count)
{
  return frame < count;
}

/**
 * Step and draw one effect particle for this frame.
 *
 * The particle is first swept along its velocity (bouncing at 0.4 scale).
 * Its vertical velocity is then pulled down by the frame delta times the
 * constant at 0x215B80, its remaining life is aged by the frame delta
 * (clamped at zero), and its scale is set from the remaining/total life
 * ratio times the constant at 0x215B84. Finally, if the particle's
 * texture object can be acquired and its current frame (frame field,
 * truncated to an index) is within the object's frame count, the frame's
 * sprite is spawned at the particle position with the effect colour; a
 * frame past the end zeroes the remaining life instead.
 *
 * The `(void)&frame;` statement is part of the original code and is kept
 * as-is, as is the inline isBefore() comparison.
 */
void update_effect_particle_sprite(EffectParticle *particle)
{
  f32 gravityStep;
  s32 frame;
  sweep_effect_particle(particle, 0.4f);
  gravityStep = gEffectState.delta * (*((f32 *) 0x215B80));
  particle->scale = (particle->life / particle->duration) * (*((f32 *) 0x215B84));
  particle->velY -= gravityStep;
  particle->life -= gEffectState.delta;
  if (particle->life <= 0.0f)
  {
    particle->life = 0.0f;
  }
  gLoadedObject = acquire_object(particle->texture);
  if (gLoadedObject != 0)
  {
    (void)&frame;
    frame = particle->frame;
    if (!isBefore(frame, get_particle_frame_count(particle->texture)))
    {
      particle->life = 0.0f;
      return;
    }
    if (gLoadedObject != 0)
    {
      spawn_sprite(particle->x, particle->y, particle->z, particle->scale, particle->scale, *((f32 *) 0x215B88), gEffectColor.r, gEffectColor.g, gEffectColor.b, gEffectColor.a, &gLoadedObject[frame]);
    }
  }
}
