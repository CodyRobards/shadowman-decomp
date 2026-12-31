s32 random_next(void);
void queue_camera_command(s32, f32, f32, f32);
void for_each_object(void *);
void build_yaw_matrix(f32);
void build_yaw_matrix(f32);
void spawn_effect_at(EffectVec *, EffectVec *, void *, s32, s32, s32);
void play_sound_by_index(EffectCopySource *, s32);
void run_contact_callback(EffectCopySource *, void *);
extern u8 D_217A0C[];
extern u8 D_2ADCB4[];
extern f32 gYawMatrix[9];
extern EffectVec D_80036DD8;
extern EffectCopySource *gRadialBurstOrigin;
extern s32 gRadialBurstSpawnCount;

inline static void rotate_vec_by_matrix(EffectVec *out, EffectVec *in, f32 *m)
{
    f32 x = ((in->x * m[0]) + (in->y * m[1])) + (in->z * m[2]);
    f32 y = ((in->x * m[3]) + (in->y * m[4])) + (in->z * m[5]);
    out->x = x;
    out->y = y;
    out->z = ((in->x * m[6]) + (in->y * m[7])) + (in->z * m[8]);
}

/**
 * On first contact (state 0, contact types 0 and 2) spawns a ring of up to
 * five effects around this object: first a per-actor callback is run over
 * nearby actors (each success raises gRadialBurstSpawnCount), then the
 * remaining count is spawned at 72-degree steps around a random starting
 * angle, 20 units out and 20 up. It then sets both life fields to 20,
 * advances the state, plays sound 5, queues a camera command, and for
 * contact type 2 chains into the object's contact callback.
 */
void spawn_radial_effect_burst(EffectCopySource *burstSource, s32 contactType, void *contactMessage)
{
    f32 angleStep = 72.0f;
    if ((burstSource->state == 0) && ((contactType == 0) || (contactType == 2)))
    {
        u32 ringIndex;
        f32 angle;
        EffectVec ringOffset;
        EffectVec *baseDirection;
        ringIndex = 0;
        angle = random_next() % 360;
        gRadialBurstOrigin = burstSource;
        gRadialBurstSpawnCount = 0;
        for_each_object(D_2ADCB4);
        for (; ringIndex < (5 - gRadialBurstSpawnCount); ringIndex++)
        {
            build_yaw_matrix(angle);
            baseDirection = &D_80036DD8;
            rotate_vec_by_matrix(&ringOffset, baseDirection, gYawMatrix);
            ringOffset.x *= 20.0f;
            ringOffset.y += 20.0f;
            ringOffset.z *= 20.0f;
            angle += angleStep;
            spawn_effect_at(&gRadialBurstOrigin->position, &ringOffset, D_217A0C, 0, 0, 0);
        }

        burstSource->lifeTotal = (burstSource->lifeRemaining = 20.0f);
        burstSource->state++;
        play_sound_by_index(burstSource, 5);
        queue_camera_command(1, 40.0f, 5.0f, 10.0f);
        if (contactType == 2)
        {
            run_contact_callback(burstSource, contactMessage);
        }
    }
}
