f32 random_offset(f32);
f32 random_scaled(f32);
void *spawn_effect(s32, s32, s32, f32, f32, s32);
s32 spawn_particle_type_2d_with_lifetime();
s32 free_sound_node();
extern char D_217EB8[];
extern char D_2B9FBC[];
extern void *gActor;
typedef struct { s32 w[3]; } Words3;
typedef struct { char pad0[0x24]; f32 m24; f32 m28; f32 m2C; } Rec_arg2;
typedef struct { char pad0[0x44]; s32 m44; } Rec_arg1;
/**
 * One-shot effect burst driven by update_effect_nodes (second dispatch table, case 4): six times it
 * spawns a type-0x2D effect particle at a random offset around the source position (+0x24) with a
 * template velocity, plus a second type-0x2D particle with a random velocity. Afterwards it marks the
 * actor (arg1) with flag 0x10, points gActor at it, and frees the effect node.
 */
void burst_six_particles_and_free_node(s32 node, void *actor, void *source)
{
  f32 spawnPosition[3];
  f32 velocity[3];
  f32 particleScale;
  f32 positionSpread;
  f32 velocitySpread;
  u32 iteration;
  iteration = 0;
  positionSpread = *((f32 *) 0x217EE8);
  velocitySpread = *((f32 *) 0x217EEC);
  *((Words3 *) velocity) = *((Words3 *) D_217EB8);
  do
  {
    velocity[0] = 0.0f;
    velocity[2] = 0.0f;
    velocity[1] = *((f32 *) 0x217EF0);
    spawnPosition[0] = ((Rec_arg2 *) source)->m24 + random_offset(positionSpread);
    spawnPosition[1] = ((Rec_arg2 *) source)->m28 + random_offset(positionSpread);
    spawnPosition[2] = ((Rec_arg2 *) source)->m2C + random_offset(positionSpread);
    particleScale = random_scaled(*((f32 *) 0x217EF4)) + (*((f32 *) 0x217EF8));
    spawn_effect(0x2D, (s32) spawnPosition, (s32) velocity, particleScale, random_scaled(*((f32 *) 0x217EFC)) + (*((f32 *) 0x217F00)), 1);
    velocity[0] = random_offset(velocitySpread);
    iteration += 1;
    velocity[1] = random_scaled(*((f32 *) 0x217F04)) + (*((f32 *) 0x217F08));
    velocity[2] = random_offset(velocitySpread);
    spawn_particle_type_2d_with_lifetime(source + 0x24, velocity, D_2B9FBC);
  }
  while (iteration < 6U);
  gActor = actor;
  ((Rec_arg1 *) actor)->m44 |= 0x10;
  free_sound_node(node, 0);
}
