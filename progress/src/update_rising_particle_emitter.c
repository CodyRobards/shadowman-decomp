typedef struct { f32 x; f32 y; f32 z; } PVec;
typedef struct {
  PVec pos;
  f32 unk0C;
  f32 unk10;
  f32 unk14;
  u8 pad18[0xC];
  f32 unk24;
  u8 pad28[8];
  f32 unk30;
  u8 pad34[0x18];
  f32 unk4C;
  f32 unk50;
  f32 unk54;
} PObj;
typedef struct { f32 unk0; f32 unk4; } PTime;
f32 random_offset(f32);
f32 random_scaled(f32);
PObj *spawn_particle(PVec *, PVec *, void *);
s32 random_next(void);
extern u8 D_80036D90[];
extern PTime gEffectFrameTimes;

static inline u32 ftou(f32 f) { return f; }
static inline f32 rnd(f32 s) { return random_offset(s); }
/**
 * Count down this effect emitter's remaining life; during the first four seconds of its life, spawn a
 * burst of particles above it with random sideways and upward velocity, each given an 8-second life
 * and a random heading.
 */
void update_rising_particle_emitter(PObj *emitter)
{
  PVec vel;
  PVec pos;
  u32 count;
  u32 i;
  PObj *p;

  emitter->unk54 -= gEffectFrameTimes.unk4;
  if (emitter->unk54 <= 0.0f) {
    emitter->unk54 = 0.0f;
  }
  if (emitter->unk50 - 4.0f < emitter->unk54) {
    count = ftou(emitter->unk14);
    pos = emitter->pos;
    pos.x += random_offset(5.0f);
    pos.z += random_offset(5.0f);
    pos.y += 10.0f;
    for (i = 0; i < count; i++) {
      vel.x = rnd(emitter->unk0C);
      vel.z = rnd(emitter->unk0C);
      vel.y = random_scaled(emitter->unk10) + 5.0f;
      p = spawn_particle(&pos, &vel, D_80036D90);
      if (p != NULL) {
        p->unk50 = p->unk54 = 8.0f;
        p->unk4C = 1.0f;
        p->unk24 = random_next() % 360;
        p->unk30 = random_offset(4.0f);
      }
    }
  }
}
