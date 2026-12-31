typedef struct
{
  f32 x;
  f32 y;
  f32 z;
} ParticleVec;
typedef struct
{
  s32 index;
  u32 count;
  ParticleVec points[15];
} ParticleTrail;
typedef struct
{
  ParticleVec position;
  ParticleVec local;
  ParticleVec velocity;
  ParticleVec angles;
  ParticleVec angularVelocity;
  u8 pad3C[8];
  ParticleTrail *trail;
  u8 pad48[8];
  f32 lifetime;
  f32 remaining;
  u8 pad58[0x1B];
  s8 state;
} Particle;
typedef struct
{
  s16 x;
  s16 y;
  s16 z;
  u16 flag;
  s16 s;
  s16 t;
  u32 rgba;
} TrailVertex;
typedef struct
{
  u8 pad[4];
  u8 width;
  u8 height;
} ParticleTexture;
typedef struct
{
  u8 r;
  u8 g;
  u8 b;
  u8 a;
} ParticleColor;
typedef struct
{
  u8 pad[0x14];
  f32 dt;
} ParticleClock;
typedef struct
{
  u8 pad[0x24];
  ParticleVec position;
} ParticleTarget;
extern ParticleTexture *gLoadedObject;
extern ParticleTarget gCamera;
extern ParticleClock gEffectState;
void *alloc_zeroed_block(s32, s32, s32);
TrailVertex *alloc_vertices(s32);
void spawn_sprite(f32, f32, f32, f32, f32, f32, s32, s32, s32, s32, ParticleTexture *);
void emit_textured_strip(TrailVertex *, u32, s32, ParticleTexture *, void *);
f32 random_offset(f32);
f32 random_scaled(f32);
void build_euler_rotation_matrix(void *, void *);
ParticleTexture *acquire_object(s32);
void spawn_jittered_particle(void *, void *);

/**
 * Updates and draws a child particle of a parent effect particle. While the parent is in state 0 the
 * child orbits it (its local offset rotated by its spinning angles); when the parent detaches (state
 * 1) the child inherits the parent position, gains velocity away from it, allocates a 15-point trail,
 * then homes toward the camera position with random jitter while recording its trail. Each frame it
 * may spawn a jittered particle opposite its velocity, draws itself as a fading sprite scaled by its
 * remaining lifetime, and draws the widening, fading trail strip behind it.
 */
void update_effect_child_particle(Particle *particle, Particle *parent)
{
  ParticleColor colors[4];
  ParticleVec position;
  ParticleVec direction;
  ParticleVec upper;
  ParticleVec lower;
  ParticleVec matrix[4];
  u32 alpha;
  ParticleTrail *trail;
  ParticleColor *color;
  ParticleTexture *texture;
  TrailVertex *vertices;
  f32 scale;
  f32 brightness;
  f32 spread;
  f32 spreadStep;
  f32 trailFade;
  f32 fadeStep;
  f32 range;
  f32 accel;
  f32 jitter;
  s32 index;
  u32 i;
  u32 vertexCount;
  u32 alphaLevel;

  trail = particle->trail;
  switch (parent->state)
  {
    case 0:
      particle->angles.x += particle->angularVelocity.x;
      particle->angles.y += particle->angularVelocity.y;
      particle->angles.z += particle->angularVelocity.z;
      build_euler_rotation_matrix(&particle->angles, matrix);
      {
        ParticleVec *local = &particle->local;
        f32 x = local->x;
        f32 y = local->y;
        f32 z = local->z;
        particle->position.x = x * matrix[0].x + y * matrix[0].y + z * matrix[0].z;
        particle->position.y = x * matrix[1].x + y * matrix[1].y + z * matrix[1].z;
        particle->position.z = x * matrix[2].x + y * matrix[2].y + z * matrix[2].z;
      }
      break;

    case 1:
      switch (particle->state)
      {
        case 0:
          particle->position.x += parent->position.x;
          particle->position.y += parent->position.y;
          particle->position.z += parent->position.z;
          particle->velocity.x = (particle->position.x - parent->position.x) * 1.5f;
          particle->velocity.y = (particle->position.y - parent->position.y) * 1.5f;
          particle->velocity.z = (particle->position.z - parent->position.z) * 1.5f;
          particle->trail = trail = alloc_zeroed_block(sizeof(ParticleTrail), 2, 0);
          if (trail != NULL)
          {
            trail->index = 0;
            trail->count = 0;
          }
          particle->state++;
          break;

        case 1:
          range = 10.0f;
          jitter = random_offset(range);
                    particle->velocity.x += (gCamera.position.x + jitter - particle->position.x) * (gEffectState.dt * 0.012f);
          jitter = random_offset(range);
          particle->velocity.y += (gCamera.position.y + 50.0f + jitter - particle->position.y) * (gEffectState.dt * 0.012f);
          jitter = random_offset(range);
          particle->velocity.z += (gCamera.position.z + jitter - particle->position.z) * (gEffectState.dt * 0.012f);
          particle->position.x += particle->velocity.x * gEffectState.dt;
          particle->position.y += particle->velocity.y * gEffectState.dt;
          particle->position.z += particle->velocity.z * gEffectState.dt;
          particle->remaining -= gEffectState.dt;
          if (particle->remaining <= 0.0f)
          {
            particle->remaining = 0.0f;
          }
          particle->velocity.x *= 0.85f / gEffectState.dt;
          particle->velocity.y *= 0.85f / gEffectState.dt;
          particle->velocity.z *= 0.85f / gEffectState.dt;
          if (trail != NULL)
          {
            if (trail->index-- == 0)
            {
              trail->index = 14;
            }
            trail->points[trail->index] = particle->position;
            if (trail->count != 15)
            {
              trail->count++;
            }
          }
          break;
      }
      break;
  }

  if (random_scaled(10.0f) > 7.0f)
  {
    direction.x = -particle->velocity.x;
    direction.y = -particle->velocity.y;
    direction.z = -particle->velocity.z;
    position.x = particle->position.x + parent->position.x;
    position.y = particle->position.y + parent->position.y;
    position.z = particle->position.z + parent->position.z;
    spawn_jittered_particle(&position, &direction);
  }
  position = particle->position;
  if (particle->state == 0)
  {
    position.x += parent->position.x;
    position.y += parent->position.y;
    position.z += parent->position.z;
    scale = 16.0f;
    brightness = parent->remaining / parent->lifetime * 255.0f;
  }
  else
  {
    f32 fraction = particle->remaining / particle->lifetime;
    brightness = fraction * 255.0f;
    scale = fraction * 16.0f;
  }
  alphaLevel = brightness;
  alpha = alphaLevel;
  for (i = 0; i < 4; i++)
  {
    colors[i].r = colors[i].g = colors[i].b = (u32) (particle->remaining / particle->lifetime * 255.0f);
    colors[i].a = ((u8 *) &alpha)[3];
  }

  texture = acquire_object(0x17);
  gLoadedObject = texture;
  if (texture != NULL)
  {
    spawn_sprite(position.x, position.y, position.z, scale, scale, 1.0f,
                  colors[0].r, colors[0].g, colors[0].b, colors[0].a, texture);
  }
  if (trail != NULL && trail->count >= 2)
  {
    vertices = alloc_vertices((trail->count - 1) * 4);
    if (vertices != NULL)
    {
      spread = 6.0f;
      spreadStep = spread / trail->count * 2;
      alpha = particle->remaining / particle->lifetime * 255.0f;
      index = trail->index;
      upper.x = lower.x = trail->points[index].x - particle->position.x;
      upper.y = lower.y = trail->points[index].y - particle->position.y;
      upper.z = lower.z = trail->points[index].z - particle->position.z;
      upper.x += spread;
      upper.y += spread;
      upper.z += spread;
      lower.x -= spread;
      lower.y -= spread;
      lower.z -= spread;
      gLoadedObject = acquire_object(0x18);
      if (gLoadedObject != NULL)
      {
        vertexCount = 0;
        for (i = 0; i < trail->count - 1; i++, vertexCount += 4)
        {
          vertices[i * 4].x = upper.x;
          vertices[i * 4].y = upper.y;
          vertices[i * 4].z = upper.z;
          vertices[i * 4 + 1].x = lower.x;
          vertices[i * 4 + 1].y = lower.y;
          vertices[i * 4 + 1].z = lower.z;
          index++;
          if (index == 15)
          {
            index = 0;
          }
          spread += spreadStep;
          lower.x = upper.x = trail->points[index].x - particle->position.x;
          lower.y = upper.y = trail->points[index].y - particle->position.y;
          lower.z = upper.z = trail->points[index].z - particle->position.z;
          lower.x -= spread;
          upper.x += spread;
          lower.y -= spread;
          upper.y += spread;
          lower.z -= spread;
          upper.z += spread;
          vertices[i * 4 + 2].x = lower.x;
          vertices[i * 4 + 2].y = lower.y;
          vertices[i * 4 + 2].z = lower.z;
          vertices[i * 4 + 3].x = upper.x;
          vertices[i * 4 + 3].y = upper.y;
          vertices[i * 4 + 3].z = upper.z;
        }

        fadeStep = alpha / trail->count;
        trailFade = alpha;
        alphaLevel = 0;
        for (i = 0; i < vertexCount; i += 4)
        {
          u32 rgba = (alphaLevel & 0xFF) + 0xE3969300;
          vertices[i].flag = 0;
          vertices[i].t = 0;
          vertices[i].s = 0;
          vertices[i].rgba = rgba;
          vertices[i + 1].flag = 0;
          vertices[i + 1].s = gLoadedObject->width << 6;
          vertices[i + 1].t = 0;
          vertices[i + 1].rgba = rgba;
          vertices[i + 2].flag = 0;
          vertices[i + 2].s = gLoadedObject->width << 6;
          vertices[i + 2].t = gLoadedObject->height << 6;
          vertices[i + 2].rgba = rgba;
          vertices[i + 3].flag = 0;
          vertices[i + 3].s = 0;
          vertices[i + 3].t = gLoadedObject->height << 6;
          vertices[i + 3].rgba = rgba;
          alphaLevel = (u32) trailFade;
          trailFade -= fadeStep;
        }

        emit_textured_strip(vertices, vertexCount, 4, gLoadedObject, particle);
      }
    }
  }
}
