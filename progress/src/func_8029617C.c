typedef struct 
{
  f32 x;
  f32 y;
  f32 z;
} Vec9617C;
typedef struct 
{
  u8 pad0000[0x800];
  Vec9617C points[256];
  Vec9617C angles[256];
  u8 pad2000[0xC];
  void *sound;
  s32 scale;
  s32 start;
  s32 phase;
} ParticleState9617C;
typedef struct 
{
  u8 pad[0x24];
  Vec9617C origin;
} ParticleOrigin9617C;
extern ParticleState9617C *gBurstEffect2;
extern ParticleOrigin9617C gCamera;
extern u8 gBurstColor[4];
extern u8 gBurstLines2[];
extern s32 D_80052770[];
extern s32 gLoadedObject;
void *play_sound_at(s32, s32, u16);
void stop_sound(void *);
u32 randomNext(void);
void spawnSprite(f32, f32, f32, f32, f32, f32, s32, s32, s32, s32, s32);
void anglesToMatrix(f32 *, f32 *);
void spawn_camera_motion_sparkles(void);
void updateEffectParticles(ParticleState9617C *, u8 *, s32, s32);
s32 acquireObject(s32);
static inline void mul(Vec9617C *out, Vec9617C *in, f32 *m) {
    f32 x = in->x;
    f32 y = in->y;
    f32 z = in->z;
    out->x = x * m[0] + y * m[1] + z * m[2];
    out->y = x * m[3] + y * m[4] + z * m[5];
    out->z = x * m[6] + y * m[7] + z * m[8];
}

void func_8029617C(void)
{
  s32 i;
  Vec9617C point;
  f32 m[12];
  gLoadedObject = acquireObject(0x17);
  if (gBurstEffect2 == NULL)
  {
    return;
  }
  switch (gBurstEffect2->phase)
  {
    case 0:
      if (gBurstEffect2->sound == NULL)
    {
      gBurstEffect2->sound = play_sound_at((s32) (&gCamera.origin), 0x7F, 0x1AE);
    }
      updateEffectParticles(gBurstEffect2, gBurstLines2, 0x46, 0x40);
      if (gBurstEffect2->scale < 0xA0)
    {
      gBurstEffect2->scale += D_80052770[1];
    }
    else
    {
      stop_sound(gBurstEffect2->sound);
      gBurstEffect2->sound = play_sound_at((s32) (&gCamera.origin), 0x7F, 0x1AD);
      gBurstEffect2->phase++;
    }
      break;

    case 1:
      updateEffectParticles(gBurstEffect2, gBurstLines2, 0x46, 0x40);
      i = gBurstEffect2->start;
      if (i < 0x100)
    {
            do {
                gBurstEffect2->points[i].x -= gBurstEffect2->points[i].x / (f32)((s32)randomNext() % 32 + 48);
                gBurstEffect2->points[i].y -= gBurstEffect2->points[i].y / (f32)((s32)randomNext() % 32 + 48);
                gBurstEffect2->points[i].z -= gBurstEffect2->points[i].z / (f32)((s32)randomNext() % 32 + 48);
                point = gBurstEffect2->points[i];
                anglesToMatrix(&gBurstEffect2->angles[i].x, m);
                gBurstEffect2->angles[i].x += 4.0f;
                gBurstEffect2->angles[i].y += 16.0f;
                gBurstEffect2->angles[i].z += 8.0f;
                point.x *= (f32)gBurstEffect2->scale;
                point.y *= (f32)gBurstEffect2->scale;
                point.z *= (f32)gBurstEffect2->scale;
                mul(&point, &point, m);
                point.x += gCamera.origin.x;
                point.y += gCamera.origin.y + 48.0f;
                point.z += gCamera.origin.z;
                if (gLoadedObject != 0) {
                    spawnSprite(point.x, point.y, point.z, 8.0f, 8.0f, 1.0f,
                                  gBurstColor[0], gBurstColor[1], gBurstColor[2], gBurstColor[3],
                                  gLoadedObject);
                }
                i++;
            } while (i < 0x100);
        }
      if (gBurstEffect2->start > 0)
    {
      gBurstEffect2->start -= 2;
    }
      break;

    default:
      return;

  }

  spawn_camera_motion_sparkles();
}

