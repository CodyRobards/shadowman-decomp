typedef struct { f32 x; f32 y; f32 z; } Vec3_DA00;
typedef struct {
  Vec3_DA00 head;
  u8 pad[0x300 - 24];
  Vec3_DA00 tail;
} TrailEntryDA00;
typedef struct {
  s32 pad00;
  f32 cachedScale;
  u8 pad08[0x2FC - 8];
  TrailEntryDA00 ent[10];
} TrailSetHeadDA00;
extern TrailSetHeadDA00 *gTrailSet;
f32 random_offset(f32);

/**
 * Refreshes the ten trail entries' random offset vectors when the particle
 * scale changes. If scale differs from the cached scale, it derives a random
 * range (scale times the ROM float at 0x215CF4) and a bias base (range times
 * the ROM float at 0x215CF8), then for each entry fills the previous entry's
 * tail vector with random_offset(range) components pushed away from zero by
 * the base, and copies that vector into the current entry's head vector.
 * Called by spawn_particle_with_base_velocity after setting up a particle.
 */
void update_trail_random_offsets(void *particle, f32 scale)
{
  TrailSetHeadDA00 *h;
  TrailEntryDA00 *e;
  s32 i;
  f32 range;
  f32 base;
  h = gTrailSet;
  if (scale != h->cachedScale)
  {
    range = scale * *(f32 *)0x215CF4;
    e = &h->ent[0];
    h->cachedScale = scale;
    base = range * *(f32 *)0x215CF8;
    for (i = 0; i < 10; i++)
    {
      TrailEntryDA00 *v = &e[i];
      do { v[-1].tail.x = random_offset(range);
      v[-1].tail.y = random_offset(range);
      v[-1].tail.z = random_offset(range);
      if (v[-1].tail.x < 0.0f) v[-1].tail.x -= base; else v[-1].tail.x += base;
      if (v[-1].tail.y < 0.0f) v[-1].tail.y -= base; else v[-1].tail.y += base;
      if (v[-1].tail.z < 0.0f) v[-1].tail.z -= base; else v[-1].tail.z += base; } while (0);
      v->head = v[-1].tail;
    }
  }
}
