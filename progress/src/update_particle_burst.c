extern ParticleEffectState *gBurstEffect2;
extern S_D_80075568_Layout gCamera;
extern u8 gBurstColor[4];
extern EffectVec gBurstLines2[4];
extern s32 gFrameCounters[];
extern s32 loadedObject;
void *play_sound_at(uintptr_t, s32, u16);
void stop_sound(void *);
u32 random_next(void);
void spawn_sprite(f32, f32, f32, f32, f32, f32, s32, s32, s32, s32, s32);
void angles_to_matrix(f32 *, f32 *);
void spawn_camera_motion_sparkles(void);
void update_effect_particles(ParticleEffectState *, EffectVec *, s32, s32);
s32 acquire_object(s32);
static inline void mul(EffectVec *out, EffectVec *in, f32 *m) {
    f32 x = in->x;
    f32 y = in->y;
    f32 z = in->z;
    out->x = x * m[0] + y * m[1] + z * m[2];
    out->y = x * m[3] + y * m[4] + z * m[5];
    out->z = x * m[6] + y * m[7] + z * m[8];
}

/**
 * Runs the camera's particle-burst effect for one frame: while stage is 0 it starts the first sound,
 * keeps drawing the four particle lines and ages the effect up to 0xA0, then swaps to the second sound
 * and moves to stage 1, which pops the remaining sparks as age-scaled sprites rotated around the
 * camera while count ticks down by two. Any later stage returns without drawing.
 */
void update_particle_burst(void)
{
  s32 i;
  EffectVec point;
  f32 m[12];
  loadedObject = acquire_object(0x17);
  if (gBurstEffect2 == NULL)
  {
    return;
  }
  switch (gBurstEffect2->stage)
  {
    case 0:
      if (gBurstEffect2->sound == NULL)
    {
      gBurstEffect2->sound = play_sound_at((uintptr_t) (&gCamera.pos), 0x7F, 0x1AE);
    }
      update_effect_particles(gBurstEffect2, gBurstLines2, 0x46, 0x40);
      if (gBurstEffect2->age < 0xA0)
    {
      gBurstEffect2->age += gFrameCounters[1];
    }
    else
    {
      stop_sound(gBurstEffect2->sound);
      gBurstEffect2->sound = play_sound_at((uintptr_t) (&gCamera.pos), 0x7F, 0x1AD);
      gBurstEffect2->stage++;
    }
      break;

    case 1:
      update_effect_particles(gBurstEffect2, gBurstLines2, 0x46, 0x40);
      i = gBurstEffect2->count;
      if (i < 0x100)
    {
            do {
                gBurstEffect2->velocity[i].x -= gBurstEffect2->velocity[i].x / (f32)((s32)random_next() % 32 + 48);
                gBurstEffect2->velocity[i].y -= gBurstEffect2->velocity[i].y / (f32)((s32)random_next() % 32 + 48);
                gBurstEffect2->velocity[i].z -= gBurstEffect2->velocity[i].z / (f32)((s32)random_next() % 32 + 48);
                point = gBurstEffect2->velocity[i];
                angles_to_matrix(&gBurstEffect2->rotation[i].x, m);
                gBurstEffect2->rotation[i].x += 4.0f;
                gBurstEffect2->rotation[i].y += 16.0f;
                gBurstEffect2->rotation[i].z += 8.0f;
                point.x *= (f32)gBurstEffect2->age;
                point.y *= (f32)gBurstEffect2->age;
                point.z *= (f32)gBurstEffect2->age;
                mul(&point, &point, m);
                point.x += gCamera.pos.x;
                point.y += gCamera.pos.y + 48.0f;
                point.z += gCamera.pos.z;
                if (loadedObject != 0) {
                    spawn_sprite(point.x, point.y, point.z, 8.0f, 8.0f, 1.0f,
                                  gBurstColor[0], gBurstColor[1], gBurstColor[2], gBurstColor[3],
                                  loadedObject);
                }
                i++;
            } while (i < 0x100);
        }
      if (gBurstEffect2->count > 0)
    {
      gBurstEffect2->count -= 2;
    }
      break;

    default:
      return;

  }

  spawn_camera_motion_sparkles();
}
