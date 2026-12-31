typedef struct { f32 x, y, z; } Vec3A4940;
typedef struct {
    u8 pad0[0x18];
    Vec3A4940 vel;
} PuffA4940;
typedef struct {
    u8 pad0[0x54];
    Vec3A4940 pos;
    u8 pad60[0xC];
    Vec3A4940 vel;
} DebrisA4940;
typedef struct {
    u8 pad0[0xC];
    f32 delay;
    u8 pad10[0x40];
    f32 field_50;
    f32 time;
    u8 pad58[0x1B];
    s8 state;
} EmitterA4940;
typedef struct { s32 field_0; f32 dt; } FrameTimeA4940;

s32 random_next(void);
void start_screen_fade(s32, s32, s32, s32, s32);
f32 random_offset(f32);
f32 random_scaled(f32);
PuffA4940 *spawn_swirl_particle(Vec3A4940 *, s32);
DebrisA4940 *spawn_effect_at(Vec3A4940 *, Vec3A4940 *, s32 *, s32, s32, s32);
extern s32 D_21782C;
extern Vec3A4940 gParticleVelBase;
extern Vec3A4940 gCamera;
extern FrameTimeA4940 gEffectFrameTimes;

/* Per-frame update of the camera-attached burst emitter. Each frame it
 * derives a burst count from its accumulating time; while the delay is
 * positive it just counts the delay down. When the delay expires it
 * spawns that many swirl particles and debris effects around the camera
 * (large bursts get wider velocity/position spreads and a shorter reset
 * delay), then resets the delay. In state 2 it triggers a white screen
 * fade and zeroes its timers. */
void update_camera_burst_emitter(EmitterA4940 *emitter)
{
    f32 scaledTime;
    f32 twoPow31;
    f32 delayNow;
    f32 smallBias;
    f32 largeBias;
    f32 smallRange;
    f32 largeRange;
    f32 posRange;
    f32 randVel;
    f32 velAdjustBig;
    f32 randVel2;
    f32 velAdjustSmall;
    f32 zero;
    u32 i;
    u32 v;
    s32 count;
    PuffA4940 *puff;
    DebrisA4940 *debris;

    scaledTime = (emitter->time * 0.005f) + 1.0f;
    twoPow31 = 2147483648.0f;
    if (!(twoPow31 <= scaledTime))
    {
        count = (s32) scaledTime;
    }
    else
    {
        count = (s32) (scaledTime - 2147483648.0f);
        count = count | 0x80000000;
    }
    delayNow = emitter->delay;
    if (delayNow <= 0.0f)
    {
        for (i = 0; i < ((u32) count); i += 1) {
            smallRange = 30.0f;
            largeBias = 3.25f;
            largeRange = 60.0f;
            smallBias = 1.25f;

            puff = spawn_swirl_particle(&gCamera, random_next() % 2);
            if (puff != NULL)
            {
                puff->vel.x = random_offset(smallRange);
                puff->vel.y = random_scaled(20.0f);
                puff->vel.z = random_offset(smallRange);
            }
            debris = spawn_effect_at(&gCamera, &gParticleVelBase, &D_21782C, 0, 1, 0);
            if (debris != NULL)
            {
                if (((u32) count) >= 5U)
                {
                    f32 posTempBig;
                    randVel = random_offset(4.0f);
                    debris->vel.x = randVel;
                    if (randVel < 0.0f)
                    {
                        velAdjustBig = randVel - largeBias;
                    }
                    else
                    {
                        velAdjustBig = randVel + largeBias;
                    }
                    debris->vel.x = velAdjustBig;
                    randVel2 = random_offset(4.0f);
                    debris->vel.z = randVel2;
                    debris->vel.z = (randVel2 < 0.0f) ? ((f32) (randVel2 - largeBias)) : ((f32) (randVel2 + largeBias));
                    posTempBig = debris->pos.x + random_offset(largeRange);
                    posRange = largeRange;
                    debris->pos.x = posTempBig;
                }
                else
                {
                    f32 posTempSmall;
                    randVel = random_offset(1.0f);
                    debris->vel.x = randVel;
                    if (randVel < 0.0f)
                    {
                        velAdjustSmall = randVel - smallBias;
                    }
                    else
                    {
                        velAdjustSmall = randVel + smallBias;
                    }
                    debris->vel.x = velAdjustSmall;
                    randVel2 = random_offset(1.0f);
                    debris->vel.z = randVel2;
                    if (randVel2 < 0.0f)
                    {
                        f32 velAdjustZ1;
                        velAdjustZ1 = randVel2 - smallBias;
                        debris->vel.z = velAdjustZ1;
                    }
                    else
                    {
                        f32 velAdjustZ2;
                        velAdjustZ2 = randVel2 + smallBias;
                        debris->vel.z = velAdjustZ2;
                    }
                    posTempSmall = debris->pos.x + random_offset(smallRange);
                    posRange = smallRange;
                    debris->pos.x = posTempSmall;
                }
                debris->pos.z = debris->pos.z + random_offset(posRange);
                do { debris->vel.y = 6.0f; debris->pos.y = debris->pos.y + (random_scaled(40.0f) + 20.0f); } while (0);
            }
        }
        if (((u32) count) >= 5U)
        {
            emitter->delay = 10.0f;
        }
        else
        {
            emitter->delay = 20.0f;
        }
    }
    else
    {
        emitter->delay = delayNow - gEffectFrameTimes.dt;
    }
    emitter->time = emitter->time + gEffectFrameTimes.dt;
    if (emitter->state == 2)
    {
        start_screen_fade(1, 5, 0xFF, 0xFF, 0xFF);
        zero = 0.0f;
        emitter->time = zero;
        emitter->field_50 = zero;
    }
}
