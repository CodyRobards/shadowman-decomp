typedef struct { f32 x, y, z; } Vec3;
typedef struct { u8 pad0[0x54]; f32 unk54; f32 unk58; } Particle;
typedef struct { s32 kind; s32 state; u8 pad8[0x10]; f32 amount; } AmbientFx;
s32 random_next(void);
f32 random_offset(f32);
f32 random_scaled(f32);
void transform_motion_point(void *, u32, void *, Vec3 *);
Particle *spawn_ambient_particle(Vec3 *, Vec3 *, s32);
void spawn_effect(s32, Vec3 *, Vec3 *, f32, f32, s32);
void spawn_scatter_particle(Vec3 *, Vec3 *, f32, f32, s32);
extern u8 gParticleVelBase[];
extern u32 D_80036B2C[];
extern s32 gWaterLevel[];
extern u8 gCameraMotion[];
extern s16 gMotionFrameCount;
extern AmbientFx gAmbientFx;
extern s32 gAmbientMode;
extern f32 gAmbientAmount;
extern f32 gEffectDelta;

/**
 * Advances the ambient particle system: in the modes that scatter ambient
 * particles it drops drifting particles along the camera motion with a random
 * spread (plus the occasional larger burst), and every frame it ramps the
 * ambient intensity gAmbientFx.amount towards 100.
 */
void update_ambient_particles(void)
{
  Vec3 offset;
  Vec3 origin;
  Vec3 velocity;
  u32 count;
  u32 i;
  s32 effect;
  f32 size;
  Particle *part;

  switch (gAmbientMode)
  {
    case 3:
    case 9:
      count = gAmbientAmount * 0.22f;
      for (i = 0; i < count; i++)
      {
        transform_motion_point(gCameraMotion, D_80036B2C[i], gParticleVelBase, &origin);
        offset = origin;
        offset.x += random_offset(15.0f);
        offset.y += random_offset(15.0f);
        offset.z += random_offset(15.0f);
        velocity.x = velocity.z = 0.0f;
        velocity.y = random_scaled(2.0f) + 0.5f;
        if (random_next() % 10 >= 5)
        {
          spawn_scatter_particle(&origin, &velocity, 0.9f, 15.0f, 2);
        }
        else
        {
          effect = 0xF;
          if (gAmbientFx.kind == 1) effect = 0x2C;
          size = random_scaled(4.0f) + 0.2f;
          spawn_effect(effect, &origin, &velocity, size, random_scaled(0.6f) + 0.2f, 1);
        }
        if (random_next() % 10 >= 9)
        {
          if (gAmbientFx.kind == 1)
          {
            size = random_scaled(8.0f) + 1.4f;
            spawn_effect(0x2B, &origin, &velocity, size, random_scaled(0.4f) + 0.1f, 1);
          }
          else
          {
            size = random_scaled(8.0f) + 1.4f;
            spawn_effect(3, &origin, &velocity, size, random_scaled(0.4f) + 0.1f, 1);
          }
        }
      }
      break;
    case 0xA:
      count = gMotionFrameCount;
      for (i = 0; i < count; i++)
      {
        if (random_scaled(10.0f) > 9.0f)
        {
          transform_motion_point(gCameraMotion, i, gParticleVelBase, &origin);
          offset = origin;
          offset.x += random_offset(15.0f);
          offset.y += random_offset(15.0f);
          offset.z += random_offset(15.0f);
          velocity.x = velocity.z = 0.0f;
          velocity.y = random_scaled(2.0f) + 0.5f;
          part = spawn_ambient_particle(&origin, &velocity, gWaterLevel[0]);
          if (part != NULL)
          {
            part->unk58 = 0.0f;
            part->unk54 = 30.0f;
          }
        }
      }
      break;
    default:
      return;
  }
  if (gAmbientFx.amount < 100.0f) gAmbientFx.amount += gEffectDelta;
  if (gAmbientFx.amount > 100.0f) gAmbientFx.amount = 100.0f;
}
