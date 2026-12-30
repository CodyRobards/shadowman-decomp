/* Particle spawned at one of an actor's joints: spawn_particle fills in
 * the parts not touched here (definition pointer at +0x48, zeroes at
 * +0x4C..0x58); this function sets the joint, the life floats and the
 * actor reference, then writes the world position from the joint's
 * motion transform into the particle position at +0. */
typedef struct {
    f32 pos[3];
    f32 delay;
    u8 pad10[0x34];
    s32 actorRef;
    u8 pad48[8];
    f32 totalLife;
    f32 lifeLeft;
    u8 pad58[0x14];
    s32 jointIndex;
    u8 pad70[4];
} ActorEffectParticle;

extern void *spawn_particle(void *, s32, void *);
extern s32 transform_motion_point(s32, s32, void *, void *);
extern u8 gParticleVelBase[];
extern u8 gActorEffectParticleDef[];

/**
 * Spawns a particle of the actor-effect type at the actor's joint
 * jointIndex, when actor is non-NULL. lifeSpan is stored to both life
 * floats (+0x50/+0x54); delayTicks is stored as a float at +0xC through
 * the unsigned conversion below (the 2^32 double at 0x215FC0 corrects
 * negative values); the particle position is then set by transforming
 * gParticleVelBase through the joint's motion matrix. Returns the
 * particle, or NULL when actor is NULL.
 */
void *spawn_effect_actor(f32 lifeSpan, s32 actor, s32 jointIndex, s32 delayTicks)
{
  f64 delayValue;
  ActorEffectParticle *particle;
  void *result;
 do { result = NULL; } while (0);
  if (actor != 0)
  {
    particle = spawn_particle(gParticleVelBase, 0, gActorEffectParticleDef);
    if (particle != NULL)
    {
      delayValue = (f64) delayTicks;
      particle->jointIndex = jointIndex;
      particle->totalLife = lifeSpan;
      particle->lifeLeft = lifeSpan;
      particle->actorRef = actor;
      if (delayTicks < 0)
      {
        delayValue = delayValue + (*((f64 *) 0x215FC0));
      }
      particle->delay = (f32) delayValue;
      transform_motion_point(actor, jointIndex, gParticleVelBase, particle);
    }
    result = particle;
  }
  return result;
}
