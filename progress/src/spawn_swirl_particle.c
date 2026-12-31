typedef struct {
    s32 firstWord;
    u8 pad04[0x94];
    s32 lastWord;
} SwirlAuxData;

/* Swirl particle record (0x74 bytes) in the shared particle pool:
 *   0x00 position, 0x0C previousPosition (last frame's position)
 *   0x18 velocity (seeded from gParticleVelBase, then nudged below)
 *   0x24 rotationX / 0x28 rotationY / 0x2C rotationZ (X and Z start at 0;
 *        Y is the swirl angle: a random heading at spawn, then stepped
 *        by the frame delta in the direction selected by flags)
 *   0x44 auxData    pointer to a 0x9C-byte zeroed auxiliary block
 *   0x4C scale      swirl speed constant, also used to offset the velocity
 *   0x50 duration / 0x54 life (both seeded with the same constant)
 *   0x58 frame      starting frame constant
 *   0x72 flags      random 0/1 spin-direction selector
 *   0x73 state      0 when spawned
 */
typedef struct {
    EffectVec position;
    EffectVec previousPosition;
    EffectVec velocity;
    f32 rotationX;
    f32 rotationY;
    f32 rotationZ;
    u8 pad30[0x14];
    SwirlAuxData *auxData;
    u8 pad48[4];
    f32 scale;
    f32 duration;
    f32 life;
    f32 frame;
    u8 pad5C[0x16];
    u8 flags;
    s8 state;
} SwirlParticle;

extern EffectVec gParticleVelBase;
extern char gSwirlParticleType[];
extern f32 gEffectFrameTimes[];

SwirlParticle *spawn_particle(void *, s32, void *);
SwirlAuxData *alloc_zeroed_block(s32, s32, s32);
f32 math_cos(f32);
s32 random_next(void);
f32 math_sin(f32);

/**
 * Spawns one swirl particle at the given position (the camera position,
 * via update_swirl_particle) and returns it, or NULL if the particle
 * pool is empty. Seeds its lifetime/frame constants and base velocity,
 * attaches a small zeroed auxiliary block, offsets the velocity around
 * a circle using its rotation angle, steps the position by the velocity
 * once, and picks a random spin direction and angle (then nudged by the
 * frame delta) that update_swirl_particle continues from each frame.
 */
SwirlParticle *spawn_swirl_particle(void *position)
{
    SwirlParticle *particle;
    SwirlAuxData *auxData;
    f32 angleFactor, swirlSpeed, zero, sineValue, swirlAngle;

    particle = spawn_particle(position, 0, gSwirlParticleType);
    if (particle != NULL) {
        particle->frame = *(f32 *)0x2160F8;
        particle->duration = *(f32 *)0x2160FC;
        particle->life = *(f32 *)0x2160FC;
        particle->state = 0;
        zero = 0.0f;
        particle->rotationZ = zero;
        particle->rotationX = zero;
        particle->velocity = gParticleVelBase;
        auxData = alloc_zeroed_block(0x9C, 2, 0);
        particle->auxData = auxData;
        if (auxData != NULL) {
            auxData->firstWord = 0;
            auxData->lastWord = 0;
        }
        particle->position.y -= *(f32 *)0x216100;
        angleFactor = *(f32 *)0x216104;
        particle->previousPosition = particle->position;
        sineValue = math_sin(particle->rotationY * angleFactor);
        swirlAngle = particle->rotationY * angleFactor;
        swirlSpeed = *(f32 *)0x216108;
        particle->velocity.x += sineValue * swirlSpeed;
        particle->velocity.y = zero;
        particle->velocity.z -= -math_cos(swirlAngle) * swirlSpeed;
        particle->position.x += particle->velocity.x;
        particle->position.y += particle->velocity.y;
        particle->position.z += particle->velocity.z;
        particle->scale = swirlSpeed;
        particle->flags = random_next() % 2;
        particle->rotationY = random_next() % 360;
        if (particle->flags == 1) {
            particle->rotationY -= gEffectFrameTimes[1] * *(f32 *)0x21610C;
        } else {
            particle->rotationY += gEffectFrameTimes[1] * *(f32 *)0x216110;
        }
    }
    return particle;
}
