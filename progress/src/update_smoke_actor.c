typedef struct {
    f32 x, y, z;
} SmokeVec;

typedef struct SmokeActor SmokeActor;

typedef struct {
    u8 pad[0x33];
    u8 flags;
    u8 tail[0x1C];
} SmokeFrame;

typedef struct {
    u8 pad0[8];
    SmokeFrame *frames;
    u8 padC[0xC];
    void (*onExpire)(SmokeActor *);
} SmokeInfo;

struct SmokeActor {
    u8 pad0[8];
    SmokeInfo *info;
    u8 padC[0x20];
    f32 delay;
    f32 timer;
    u8 pad34[0x10];
    s32 frame;
    u8 pad48[9];
    s8 started;
    u8 pad52[2];
    SmokeVec position;
    f32 emissionTime;
    u8 pad64[0xC];
    f32 verticalSpeed;
    u8 pad74[0x10];
    SmokeVec rotation;
    SmokeVec angularSpeed;
};

typedef struct {
    u8 pad0[0x14];
    f32 delta;
} SmokeClock;

extern SmokeClock gEffectState;
extern s32 gParticleVelBase;
extern s32 random_next(void);
extern f32 random_offset(f32);
extern f32 random_scaled(f32);
extern void *spawn_effect(s32, SmokeVec *, SmokeVec *, f32, f32, s32);
extern void spawn_configured_particle(SmokeVec *, SmokeVec *, f32, f32, f32, s32, f32, f32, s32);
extern void play_sound_by_index(SmokeActor *, s32);
extern void update_effect(SmokeActor *);
extern void spawn_child_effect_with_fields(SmokeVec *, s32 *, f32, s32, s32, s32, s32);

#define F(addr) (*(f32 *)(addr))

/**
 * Updates a smoke emitter actor each frame: it ticks the timer down, runs the shared effect update,
 * applies gravity and damped rotation when the current frame asks for it, and spawns the effect's
 * particles. Before it has started it lays down a first puff plus three scattered particles while
 * emission time remains; afterwards it puffs again at random and calls the info's expire callback once
 * the timer runs out.
 */
void update_smoke_actor(SmokeActor *actor) {
    SmokeVec position;
    SmokeVec velocity;
    SmokeVec *origin;
    SmokeVec *point;
    SmokeClock *clock = &gEffectState;
    SmokeInfo *info = actor->info;
    f32 scale;
    f32 puffDelay;
    f32 scatterRadius;
f32 __repair_phase_spread;
    f32 randomA;
f32 __repair_phase_randomA;
    f32 randomB;
    f32 sizeRand;
    s32 random;
    u32 i;

    actor->timer -= clock->delta;
    if (actor->timer <= 0.0f) {
        actor->timer = 0.0f;
    }
    update_effect(actor);
    if (actor->info->frames[actor->frame].flags & 1) {
        actor->verticalSpeed -= clock->delta * F(0x216478);
    }
    actor->rotation.x += actor->angularSpeed.x;
    actor->rotation.y += actor->angularSpeed.y;
    actor->rotation.z += actor->angularSpeed.z;
    actor->angularSpeed.x *= F(0x21647C);
    actor->angularSpeed.y *= F(0x21647C);
    actor->angularSpeed.z *= F(0x21647C);

    if (!actor->started) {
        if (actor->timer <= 0.0f) {
            origin = &actor->position;
            do { do { do { do { position = actor->position; } while (0); } while (0); } while (0); } while (0);
            position.y += F(0x216480);
            puffDelay = F(0x216480);
            velocity.x = velocity.z = 0.0f;
            velocity.y = random_scaled(F(0x216484)) + F(0x216488);
            sizeRand = F(0x21648C);
            actor->started = 1;
            actor->delay = puffDelay;
            actor->timer = puffDelay;
            spawn_effect(0x2D, &position, &velocity, random_scaled(sizeRand) + F(0x216490), F(0x216494), 1);
            spawn_child_effect_with_fields(origin, &gParticleVelBase, 150.0f, 0x14, 1, 0x13, 0);
            play_sound_by_index(actor, 0x41);
        }
        i = 0;
        if (actor->emissionTime > 0.0f) {
            scatterRadius = F(0x216498);
            point = &position;
            velocity.x = velocity.z = 0.0f;
            do {
                position = actor->position;
                position.x += random_offset(scatterRadius);
                position.y += random_offset(scatterRadius);
                position.z += random_offset(scatterRadius);
                velocity.y = random_scaled(F(0x21649C)) + F(0x2164A0);
                randomA = random_scaled(F(0x2164A4)) + F(0x2164A8);
                randomB = random_scaled(F(0x2164AC)) + F(0x2164B0);
                ++i;
                spawn_configured_particle(point, &velocity, 0.96f, randomA, randomB, 0x1C, (f32)(random_next() % 3), F(0x2164B4), 3);
            } while (i < 3);
            actor->emissionTime -= gEffectState.delta;
        }
    } else {
        random = random_next();
        if (random % 10 >= 6) {
            __repair_phase_spread = F(0x2164B8);
            position = actor->position;
            position.x += random_offset(__repair_phase_spread);
            position.y += random_scaled(F(0x2164BC)) + F(0x2164C0);
            position.z += random_offset(__repair_phase_spread);
            velocity.x = velocity.z = 0.0f;
            velocity.y = random_scaled(F(0x2164C4)) + F(0x2164C8);
            __repair_phase_randomA = random_scaled(F(0x2164CC)) + F(0x2164D0);
            spawn_effect(0x2D, &position, &velocity, __repair_phase_randomA, random_scaled(F(0x2164D4)) + F(0x2164D8), 1);
        }
        if (actor->timer <= 0.0f && info->onExpire != NULL) {
            info->onExpire(actor);
        }
    }
}

