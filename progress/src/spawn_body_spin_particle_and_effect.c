u32 random_next(void);
void transform_vector(f32, f32, f32, f32 *, void *);
f32 clamp_f32_symmetric(f32);
void spawn_spin_particle(f32 *, f32 *, f32 *, s32, f32, f32, s32);
void spawn_effect_at(f32 *, f32 *, void *, s32, s32, s32);
extern u8 D_217AAC[];
extern u8 *gBody;
extern u8 *gActor;

#define BODY_TILT_BASE (*(f32 *)0x215050)
#define SPAWN_Y_BONUS (*(f32 *)0x215054)
#define SPIN_PARTICLE_SCALE (*(f32 *)0x215058)
#define JITTER_CENTER (*(f32 *)0x21505C)
#define EFFECT_Y_BIAS (*(f32 *)0x215060)

typedef struct { f32 x, y, z; } BodyVec3;
typedef struct { u8 pad[0x24]; BodyVec3 pos; } BodyPosHolder;
extern BodyPosHolder gCamera;

static inline s32 random1ToN(u16 n)
{
    return (s32)random_next() % n + 1;
}

/**
 * Spawns a spin particle at a body-local point (transformed 110 units out,
 * then offset by the body's position and a height bonus) with zero initial
 * velocity, plus an effect at the same point directed from the body back
 * toward the camera, with random jitter on Y (clamped symmetric) and on
 * X/Z. One of several near-identical body-particle/effect spawners that
 * differ only in their constant tables and effect definition.
 */
void spawn_body_spin_particle_and_effect(void)
{
    BodyVec3 spawnPos;
    BodyVec3 zeroVelocity;
    BodyVec3 spawnOffset;
    BodyVec3 effectDir;
    f32 zeroValue;
    f32 jitterX;
    f32 jitterY;

    spawnOffset.x = 0.0f;
    zeroValue = spawnOffset.x;
    spawnOffset.y = *(f32 *)(gBody + 0x1C) - BODY_TILT_BASE;
    *(s32 *)&spawnOffset.z = 0;
    transform_vector(zeroValue, zeroValue, 110.0f, &spawnPos.x, gBody + 0x34);
    spawnPos.x += *(f32 *)(gBody + 0x24);
    spawnPos.y += *(f32 *)(gBody + 0x28) + SPAWN_Y_BONUS;
    spawnPos.z += *(f32 *)(gBody + 0x2C);
    zeroVelocity.x = zeroValue;
    zeroVelocity.y = zeroValue;
    zeroVelocity.z = zeroValue;
    spawn_spin_particle(&spawnPos.x, &zeroVelocity.x, &spawnOffset.x, 0x14, SPIN_PARTICLE_SCALE, SPIN_PARTICLE_SCALE, 0);
    jitterX = random1ToN(60);
    jitterY = random1ToN(60);
    jitterX -= JITTER_CENTER;
    jitterY -= JITTER_CENTER;
    effectDir.x = (gCamera.pos.x - ((BodyPosHolder *)gBody)->pos.x) + jitterX;
    effectDir.y = (gCamera.pos.y - ((BodyPosHolder *)gBody)->pos.y - EFFECT_Y_BIAS) + jitterY;
    effectDir.z = (gCamera.pos.z - ((BodyPosHolder *)gBody)->pos.z) - jitterX;
    effectDir.y = clamp_f32_symmetric(effectDir.y);
    spawn_effect_at(&spawnPos.x, &effectDir.x, D_217AAC, 0, 1, gActor[0x40]);
}
