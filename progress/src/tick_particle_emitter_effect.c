f32 random_offset(f32);
f32 random_scaled(f32);
void *spawn_effect(s32, EffectVec *, EffectVec *, f32, f32, s32);
void finish_expired_effect(void *);
void update_effect(void);

typedef struct {
    char pad0[0x14];
    f32 delta;
} EffectDeltaClock;

typedef struct {
    char pad0[0x2C];
    f32 lifeTotal;
    f32 lifeRemaining;
    f32 cycleTimer;
    char pad38[0x19];
    s8 state;
    char pad52[0x2];
    EffectVec position;
} ParticleEmitterEffect;

extern EffectDeltaClock gEffectState;
extern f32 gEffectDelta;

/**
 * Per-frame update for a particle-emitter effect record (the same record
 * draw_fading_effect_copies draws: life at +0x2C/+0x30, state at +0x51,
 * origin at +0x54). In state 0 it first runs update_effect, then spawns
 * three particles per frame at the origin jittered in x/z by the tuning
 * float at 0x216678, with a random upward velocity and the two spawn
 * parameters random_scaled(0x216680)+base and random_scaled(0x216684)+base,
 * where base is the tuning float at 0x21667C. Outside state 2 the remaining
 * life counts down by the effect clock's frame delta and the cycle timer
 * advances by that delta times the tuning float at 0x216688, wrapping to
 * zero past the cap at 0x21668C; in study2 life instead drains at
 * gEffectDelta times the tuning float at 0x216690. Once life runs out the
 * record switches to state 2 and is finished via finish_expired_effect.
 */
void tick_particle_emitter_effect(ParticleEmitterEffect *effect) {
    EffectVec particlePos;
    EffectVec particleVel;
    f32 jitterRange;
    f32 spawnBase;
    u32 spawnIndex;

    if (effect->state == 0) {
        update_effect();
        jitterRange = *(f32 *)(uintptr_t)0x216678;
        spawnBase = *(f32 *)(uintptr_t)0x21667C;
        particleVel.x = particleVel.z = 0.0f;
        for (spawnIndex = 0; spawnIndex < 3; spawnIndex++) {
            particlePos = effect->position;
            particlePos.x += random_offset(jitterRange);
            particlePos.z += random_offset(jitterRange);
            particleVel.y = random_scaled(jitterRange);
            spawn_effect(0x2C, &particlePos, &particleVel, random_scaled(*(f32 *)(uintptr_t)0x216680) + spawnBase, random_scaled(*(f32 *)(uintptr_t)0x216684) + spawnBase, 1);
        }
    }
    if (effect->state != 2) {
        effect->lifeRemaining -= gEffectState.delta;
        if (effect->lifeRemaining <= 0.0f) {
            effect->lifeRemaining = 0.0f;
        }
        effect->cycleTimer += gEffectState.delta * *(f32 *)(uintptr_t)0x216688;
        if (*(f32 *)(uintptr_t)0x21668C < effect->cycleTimer) {
            effect->cycleTimer = 0.0f;
        }
    } else {
        effect->lifeRemaining -= gEffectDelta * *(f32 *)(uintptr_t)0x216690;
    }
    if (effect->lifeRemaining <= 0.0f) {
        if (effect->state != 2) {
            effect->state = 2;
        }
    }
    if (effect->lifeRemaining <= 0.0f) {
        finish_expired_effect(effect);
    }
}
