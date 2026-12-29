typedef struct {
    f32 x, y, z;
} Vec95904;

typedef struct {
    u8 pad0000[0x800];
    Vec95904 points[256];
    Vec95904 angles[256];
    u8 pad2000[0xC];
    void *sound;
    s32 scale;
    s32 start;
    s32 phase;
} ParticleState95904;

typedef struct {
    u8 pad[0x24];
    Vec95904 origin;
} ParticleOrigin95904;

extern ParticleState95904 *gBurstEffect;
extern ParticleOrigin95904 gCamera;
extern u8 gBurstColor[4];
extern u8 gBurstLines[], gBurstLinesLevel14[];
extern s32 D_80052770[], gLevelId, loadedObject;

void *play_sound_at(s32, s32, u16);
void stop_sound(void *);
u32 randomNext(void);
void spawnSprite(f32, f32, f32, f32, f32, f32, s32, s32, s32, s32, s32);
void anglesToMatrix(f32 *, f32 *);
void spawn_camera_motion_sparkles(void);
void updateEffectParticles(ParticleState95904 *, u8 *, s32, s32);
s32 acquireObject(s32);


static inline void mul(Vec95904 *out, Vec95904 *in, f32 *m) {
    f32 x = in->x;
    f32 y = in->y;
    f32 z = in->z;
    out->x = x * m[0] + y * m[1] + z * m[2];
    out->y = x * m[3] + y * m[4] + z * m[5];
    out->z = x * m[6] + y * m[7] + z * m[8];
}

/**
 * Advances the camera particle-burst effect one frame while sprite object 0x17 is loaded: phase 0
 * grows the burst's scale over a looping sound, then phase 1 spins and damps each still-alive
 * particle, scales it by that grown scale and spawns an 8x8 sprite at the camera origin while start
 * counts the particles down to zero. It finishes by drawing the camera-motion sparkles shared with the
 * other effect ticks.
 */
void spawn_particle_burst(void) {
    s32 index;
    Vec95904 point;
    f32 m[12];

    if (gBurstEffect == NULL) {
        return;
    }
    if ((loadedObject = acquireObject(0x17)) == 0) {
        return;
    }

    switch (gBurstEffect->phase) {
    case 0:
        if (gBurstEffect->sound == NULL) {
            gBurstEffect->sound = play_sound_at((s32)&gCamera.origin, 0x7F, 0x1AE);
        }
        if (gLevelId == 0xE) {
            updateEffectParticles(gBurstEffect, gBurstLinesLevel14, 0xA0, 0x100);
        } else {
            updateEffectParticles(gBurstEffect, gBurstLines, 0xA0, 0x100);
        }
        if (gBurstEffect->scale < 0xA0) {
            gBurstEffect->scale += D_80052770[1];
        } else {
            stop_sound(gBurstEffect->sound);
            gBurstEffect->sound = play_sound_at((s32)&gCamera.origin, 0x7F, 0x1AD);
            gBurstEffect->phase++;
        }
        break;
    case 1:
        if (gLevelId == 0xE) {
            updateEffectParticles(gBurstEffect, gBurstLinesLevel14, 0xA0, 0x100);
        } else {
            updateEffectParticles(gBurstEffect, gBurstLines, 0xA0, 0x100);
        }

        index = gBurstEffect->start;
        if (index < 0x100) {
            do {
                gBurstEffect->points[index].x -= gBurstEffect->points[index].x / (f32)((s32)randomNext() % 32 + 48);
                gBurstEffect->points[index].y -= gBurstEffect->points[index].y / (f32)((s32)randomNext() % 32 + 48);
                gBurstEffect->points[index].z -= gBurstEffect->points[index].z / (f32)((s32)randomNext() % 32 + 48);
                point = gBurstEffect->points[index];
                anglesToMatrix(&gBurstEffect->angles[index].x, m);
                gBurstEffect->angles[index].x += 4.0f;
                gBurstEffect->angles[index].y += 16.0f;
                gBurstEffect->angles[index].z += 8.0f;
                point.x *= (f32)gBurstEffect->scale;
                point.y *= (f32)gBurstEffect->scale;
                point.z *= (f32)gBurstEffect->scale;
                mul(&point, &point, m);
                point.x += gCamera.origin.x;
                point.y += gCamera.origin.y + 48.0f;
                point.z += gCamera.origin.z;
                if (loadedObject != 0) {
                    spawnSprite(point.x, point.y, point.z, 8.0f, 8.0f, 1.0f,
                                  gBurstColor[0], gBurstColor[1], gBurstColor[2], gBurstColor[3],
                                  loadedObject);
                }
                index++;
            } while (index < 0x100);
        }
        if (gBurstEffect->start > 0) {
            gBurstEffect->start -= 2;
        }
        break;
    default:
        return;
    }
    spawn_camera_motion_sparkles();
}
