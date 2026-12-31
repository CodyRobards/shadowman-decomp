extern ParticleEffectState *gBurstEffect;
extern S_D_80075568_Layout gCamera;
extern u8 gBurstColor[4];
extern EffectVec gBurstLines[4], gBurstLinesLevel14[4];
extern s32 gFrameTicks, gLevelId, gLoadedObject;

void *play_sound_at(s32, s32, u16);
void stop_sound(void *);
u32 random_next(void);
void spawn_sprite(f32, f32, f32, f32, f32, f32, s32, s32, s32, s32, s32);
void angles_to_matrix(f32 *, f32 *);
void spawn_camera_motion_sparkles(void);
void update_effect_particles(ParticleEffectState *, EffectVec *, s32, s32);
s32 acquire_object(s32);


static inline void mul(EffectVec *out, EffectVec *in, f32 *matrix) {
    f32 x = in->x;
    f32 y = in->y;
    f32 z = in->z;
    out->x = x * matrix[0] + y * matrix[1] + z * matrix[2];
    out->y = x * matrix[3] + y * matrix[4] + z * matrix[5];
    out->z = x * matrix[6] + y * matrix[7] + z * matrix[8];
}

/**
 * Advances the camera particle-burst effect one frame while sprite object 0x17 is loaded: stage 0
 * grows the effect's age over a looping sound until it reaches 0xA0, then stage 1 spins and damps
 * every still-alive particle, scales it by that age and spawns an 8x8 sprite at the camera origin
 * while count keeps the particles alive and counts them down to zero. It finishes by drawing the
 * camera-motion sparkles shared with the other effect ticks.
 */
void spawn_particle_burst(void) {
    s32 index;
    EffectVec pos;
    f32 matrix[12];

    if (gBurstEffect == NULL) {
        return;
    }
    if ((gLoadedObject = acquire_object(0x17)) == 0) {
        return;
    }

    switch (gBurstEffect->stage) {
    case 0:
        if (gBurstEffect->sound == NULL) {
            gBurstEffect->sound = play_sound_at((s32)(intptr_t)&gCamera.pos, 0x7F, 0x1AE);
        }
        if (gLevelId == 0xE) {
            update_effect_particles(gBurstEffect, gBurstLinesLevel14, 0xA0, 0x100);
        } else {
            update_effect_particles(gBurstEffect, gBurstLines, 0xA0, 0x100);
        }
        if (gBurstEffect->age < 0xA0) {
            gBurstEffect->age += gFrameTicks;
        } else {
            stop_sound(gBurstEffect->sound);
            gBurstEffect->sound = play_sound_at((s32)(intptr_t)&gCamera.pos, 0x7F, 0x1AD);
            gBurstEffect->stage++;
        }
        break;
    case 1:
        if (gLevelId == 0xE) {
            update_effect_particles(gBurstEffect, gBurstLinesLevel14, 0xA0, 0x100);
        } else {
            update_effect_particles(gBurstEffect, gBurstLines, 0xA0, 0x100);
        }

        index = gBurstEffect->count;
        if (index < 0x100) {
            do {
                gBurstEffect->velocity[index].x -= gBurstEffect->velocity[index].x / (f32)((s32)random_next() % 32 + 48);
                gBurstEffect->velocity[index].y -= gBurstEffect->velocity[index].y / (f32)((s32)random_next() % 32 + 48);
                gBurstEffect->velocity[index].z -= gBurstEffect->velocity[index].z / (f32)((s32)random_next() % 32 + 48);
                pos = gBurstEffect->velocity[index];
                angles_to_matrix(&gBurstEffect->rotation[index].x, matrix);
                gBurstEffect->rotation[index].x += 4.0f;
                gBurstEffect->rotation[index].y += 16.0f;
                gBurstEffect->rotation[index].z += 8.0f;
                pos.x *= (f32)gBurstEffect->age;
                pos.y *= (f32)gBurstEffect->age;
                pos.z *= (f32)gBurstEffect->age;
                mul(&pos, &pos, matrix);
                pos.x += gCamera.pos.x;
                pos.y += gCamera.pos.y + 48.0f;
                pos.z += gCamera.pos.z;
                if (gLoadedObject != 0) {
                    spawn_sprite(pos.x, pos.y, pos.z, 8.0f, 8.0f, 1.0f,
                                  gBurstColor[0], gBurstColor[1], gBurstColor[2], gBurstColor[3],
                                  gLoadedObject);
                }
                index++;
            } while (index < 0x100);
        }
        if (gBurstEffect->count > 0) {
            gBurstEffect->count -= 2;
        }
        break;
    default:
        return;
    }
    spawn_camera_motion_sparkles();
}
