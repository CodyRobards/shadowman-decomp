typedef struct 
{
  f32 x;
  f32 y;
  f32 z;
} V17;
typedef struct 
{
  u32 count;
  s32 head;
  V17 pts[12];
} T17;
typedef struct 
{
  V17 pos;
  u8 padC[0xC];
  V17 vel;
  u8 pad24[0x20];
  T17 *trail;
  u8 pad48[0xC];
  f32 timer;
} O17;
typedef struct 
{
  u8 pad0[0x14];
  f32 dt;
} G17;
extern G17 gEffectState;
extern s32 gLoadedObject;
extern char gEffectColor[];
s32 random_next();
s32 acquire_object();
void spawn_scatter_particle(O17 *, V17 *, f32, f32, s32);
void draw_line(V17 *, V17 *, f32, s32, s32, s32, s32, char *);
/**
 * Updates a trail effect for one frame: counts the timer down to zero, moves the emitter along its
 * velocity and spawns a scatter particle behind it, records the new position in the 12-point circular
 * trail, then draws fading line segments between the trail points.
 */
void update_effect_trail(O17 *emitter)
{
  T17 *trailBuf = emitter->trail;
  V17 scatterDir;
  emitter->timer -= gEffectState.dt;
  if (emitter->timer <= 0.0f)
  {
    emitter->timer = 0.0f;
  }
  emitter->pos.x += emitter->vel.x * gEffectState.dt;
  emitter->pos.y += emitter->vel.y * gEffectState.dt;
  emitter->pos.z += emitter->vel.z * gEffectState.dt;
  scatterDir.x = -emitter->vel.x;
  scatterDir.y = -emitter->vel.y;
  scatterDir.z = -emitter->vel.z;
  spawn_scatter_particle(emitter, &scatterDir, 0.8f, 30.0f, 2);
  if (trailBuf != NULL)
  {
    if ((trailBuf->head--) == 0)
    {
      trailBuf->head = 11;
 } do { trailBuf->pts[trailBuf->head] = emitter->pos; if ((++trailBuf->count) > 12) { trailBuf->count = 12; } } while (0); if ((gLoadedObject = acquire_object(0x26)) != 0) { s32 pointIndex = trailBuf->head; u32 segment; segment = 0;
if (segment < (trailBuf->count - 1)) {
do { s32 lineType = 0; V17 *fromPoint; s32 fade; f64 fadeFloat; if (segment != 0) { lineType = 3; if (segment != (trailBuf->count - 1)) { lineType = (random_next() % 2) + 1; } } fromPoint = &trailBuf->pts[pointIndex]; if ((++pointIndex) == 12) { pointIndex = 0; } fade = 0x30 - ((segment * 0x30) / trailBuf->count); fadeFloat = fade; if (fade < 0) { fadeFloat += *((f64 *) 0x215F90);
        }
        draw_line(fromPoint, &trailBuf->pts[pointIndex], (f32) fadeFloat, lineType, 0xFF, 0x46, 0, gEffectColor);
segment++;
} while (segment < (trailBuf->count - 1));
}

    }
  }
}
