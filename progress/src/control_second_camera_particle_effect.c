extern void *gSecondCameraParticleEffect;
extern s32 gSecondCameraParticleEffectType;
extern s32 gCamera;
void *spawn_particle(void *, s32, void *);
/**
 * Control the second camera particle effect from a script command (commands 28-30). Command 0 spawns
 * it at the camera if none is active and gives it its default duration/life, zeroed size word and
 * state 0; command 1 winds it down by setting state 1 while still in state 0; command 2 forces state 2
 * unless it has already advanced past that. Sibling of control_camera_particle_effect.
 */
void control_second_camera_particle_effect(int command)
{
  void *newParticle;
  f32 duration;
  f32 life;
  if (command == 1) goto case1;
  if (command == 0) goto case0;
  if (command == 2) goto case2;
  return;
case0:
  if (gSecondCameraParticleEffect != 0) return;
  newParticle = spawn_particle(&gCamera, 0, &gSecondCameraParticleEffectType);
  duration = *((f32 *)0x2161BC);
  life = *((f32 *)0x2161C0);
  gSecondCameraParticleEffect = newParticle;
  ((EffectParticle *)newParticle)->state = 0;
  ((EffectParticle *)newParticle)->duration = duration;
  ((EffectParticle *)newParticle)->life = life;
  *((s32 *)((char *)gSecondCameraParticleEffect + 0xC)) = 0;
  return;
case1:
  if (gSecondCameraParticleEffect == 0) return;
  if (((EffectParticle *)gSecondCameraParticleEffect)->state != 0) return;
  ((EffectParticle *)gSecondCameraParticleEffect)->state = command;
  return;
case2:
  if (gSecondCameraParticleEffect == 0) return;
  if (((EffectParticle *)gSecondCameraParticleEffect)->state >= 2) return;
  ((EffectParticle *)gSecondCameraParticleEffect)->state = command;
}
