typedef struct { f32 x, y, z; } Vec3A4D64;
typedef struct {
    u8 pad0[0x18];
    Vec3A4D64 vel;
} Puff;
typedef struct {
    u8 pad0[0x50];
    u8 flags;
    Vec3A4D64 pos;
    Vec3A4D64 origin;
    Vec3A4D64 vel;
} Debris;
typedef struct {
    u8 pad0[0xC];
    f32 delay;
    u8 pad10[0x40];
    f32 field_50;
    f32 time;
    u8 pad58[0x1B];
    s8 state;
} Emitter;
typedef struct { s32 field_0; f32 dt; } FrameTime;
s32 random_next(void);
void start_screen_fade(s32, s32, s32, s32, s32);
f32 random_offset(f32);
f32 random_scaled(f32);
Puff *spawn_swirl_particle(void *, s32);
Debris *spawn_effect_at(void *, s32 *, s32 *, s32, s32, s32);
extern s32 D_21782C;
extern s32 gParticleVelBase;
extern Vec3A4D64 *D_80045AA0;
extern FrameTime gEffectFrameTimes;

/**
 * Each frame, counts down the emitter particle's delay; when it expires it bursts out puff particles
 * and debris effect nodes with randomized velocities, resetting the delay (longer for large bursts).
 * If no burst origin is available it switches to state 2, which triggers a white screen fade and
 * resets its timers.
 */
void update_burst_emitter(Emitter *emitter) {
    Vec3A4D64 vel;
    Vec3A4D64 *origin;
    Puff *puff;
    Debris *debris;
    u32 count;
    u32 i;

    count = emitter->time * 0.005f + 1.0f;
    if (emitter->delay <= 0.0f) {
        origin = D_80045AA0;
        if (origin == NULL) {
            emitter->state = 2;
            emitter->field_50 = 0.0f;
            emitter->time = 0.0f;
        } else {
            for (i = 0; i < count; i++) {
                vel.x = random_offset(30.0f);
                vel.y = random_scaled(20.0f);
                vel.z = random_offset(30.0f);
                puff = spawn_swirl_particle(emitter, random_next() % 2);
                if (puff != NULL) {
                    puff->vel = vel;
                }
                debris = spawn_effect_at(emitter, &gParticleVelBase, &D_21782C, 0, 1, 0);
                if (debris != NULL) {
                    if (count >= 5) {
                        debris->vel.x = random_offset(4.0f);
                        if (debris->vel.x < 0.0f) {
                            debris->vel.x -= 3.25f;
                        } else {
                            debris->vel.x += 3.25f;
                        }
                        debris->vel.y = 3.0f;
                        debris->vel.z = random_offset(4.0f);
                        if (debris->vel.z < 0.0f) {
                            debris->vel.z -= 3.25f;
                        } else {
                            debris->vel.z += 3.25f;
                        }
                        debris->pos.x += random_offset(60.0f);
                        debris->pos.z += random_offset(60.0f);
                    } else {
                        debris->vel.x = random_offset(1.0f);
                        if (debris->vel.x < 0.0f) {
                            debris->vel.x -= 1.25f;
                        } else {
                            debris->vel.x += 1.25f;
                        }
                        debris->vel.y = 6.0f;
                        debris->vel.z = random_offset(1.0f);
                        if (debris->vel.z < 0.0f) {
                            debris->vel.z -= 1.25f;
                        } else {
                            debris->vel.z += 1.25f;
                        }
                        debris->pos.x += random_offset(30.0f);
                        debris->pos.z += random_offset(30.0f);
                    }
                    debris->pos.y += random_scaled(40.0f) + 20.0f;
                    debris->origin = *origin;
                    debris->flags |= 4;
                }
            }
        }
        if (count >= 5) {
            emitter->delay = 25.0f;
        } else {
            emitter->delay = 20.0f;
        }
    } else {
        emitter->delay -= gEffectFrameTimes.dt;
    }
    emitter->time += gEffectFrameTimes.dt;
    if (emitter->state == 2) {
        start_screen_fade(1, 5, 0xFF, 0xFF, 0xFF);
        emitter->field_50 = emitter->time = 0.0f;
    }
}
