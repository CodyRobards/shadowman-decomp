typedef struct { f32 x, y, z; } ChainVec3;
typedef struct {
    u8 pad0[0x30];
    f32 lifeRemaining;
    u8 pad34[0x1D];
    s8 mode;
    u8 pad52[2];
    ChainVec3 position;
    u8 pad60[8];
    f32 phase;
    ChainVec3 direction;
    u8 pad78[0x14];
    f32 rotationAngle;
    u8 pad90[8];
    f32 rotationSpeed;
} ChainEffectSource;
typedef struct { u8 pad0[0x14]; f32 delta; } ChainClock;
typedef struct { u8 pad0[4]; f32 delta; u8 pad8[0xC]; } ChainDelta;
s32 random_next(void);
f32 random_offset(f32);
f32 random_scaled(f32);
void spawn_effect_particle_full(ChainVec3 *, void *, f32, f32, f32, s32, f32, s32, s32, s32, s32);
void finish_expired_effect(void *);
void update_effect(void *);
extern u8 gParticleVelBase[];
extern ChainClock gEffectState;
extern ChainDelta gEffectFrameTimes;

/**
 * Ticks one chained-copy effect source for a frame: counts down its
 * remaining life, runs the usual contact/motion update, and in mode 0
 * spawns eight trailing effects stepping backwards along its direction
 * with random sizes, lifetimes and texture-coordinate pairs. It then
 * advances its phase and rotation, and finishes the effect once expired.
 */
void update_chained_effect_source(ChainEffectSource *source) {
    ChainVec3 trailStep;
    ChainVec3 trailPos;
    u32 copyIndex;
    s32 texU;
    s32 texV;
    f32 size;
    f32 life;
    f32 sizeBase;

    source->lifeRemaining -= gEffectFrameTimes.delta;
    if (source->lifeRemaining <= 0.0f) {
        source->lifeRemaining = 0.0f;
    }
    if (source->mode == 0) {
        update_effect(source);
        trailStep = source->direction;
        trailStep.x *= *(f32 *)0x216A18;
        trailStep.y *= *(f32 *)0x216A18;
        trailStep.z *= *(f32 *)0x216A18;
        trailPos.x = source->position.x - source->direction.x;
        trailPos.y = source->position.y - source->direction.y;
        trailPos.z = source->position.z - source->direction.z;
        sizeBase = *(f32 *)0x216A1C;
        for (copyIndex = 0; copyIndex < 8; copyIndex++) {
            switch (random_next() % 3) {
            default:
                texU = 0xDC;
                texV = 0xBE;
                break;
            case 0:
                texU = 0xA0;
                texV = 0x14;
                break;
            case 1:
                texU = 0xBE;
                texV = 0x32;
                break;
            }
            size = random_scaled(sizeBase) + sizeBase;
            life = random_offset(*(f32 *)0x216A20) + *(f32 *)0x216A24;
            spawn_effect_particle_full(&trailPos, gParticleVelBase, 0.95f, size, life, 0x1C, (f32)(random_next() % 3), texU, texV, 0xFF, 1);
            trailPos.x += trailStep.x;
            trailPos.y += trailStep.y;
            trailPos.z += trailStep.z;
        }
    }
    source->rotationAngle += source->rotationSpeed * gEffectState.delta;
    source->phase += 2.0f * gEffectState.delta;
    if (source->lifeRemaining <= 0.0f) {
        finish_expired_effect(source);
    }
}
