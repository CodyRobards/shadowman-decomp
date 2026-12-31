s32 start_screen_fade(s32, s32, s32, s32, s32);
void *spawn_particle(s32 *, s32, s32 *);
extern s32 gParticleVelBase;
extern s32 gCollectParticleType;
extern s32 gCamera;
extern void *gCollectParticle;
extern s8 gFreezeUpdates;
typedef struct { s32 a; s32 b; s32 c; } Words3;

/**
 * Plays the spirit-collect effect: spawns the collect particle (gCollectParticleType) at the camera
 * position, marks its kind byte (+0x72) with whether this collect levelled the player up (leveledUp,
 * passed by collect_entry), sets level -1 (active in every level) and the pooled duration/life
 * (+0x50/+0x54) from the constant at 0x2160E0, and remembers the particle in gCollectParticle so it
 * can be expired when the freeze ends. It also freezes game updates (gFreezeUpdates) for a beat and
 * starts a 10-frame white screen fade. Does nothing if the particle pool is empty.
 */
void trigger_collect_entry_effect(s8 leveledUp) {
    s32 *camera;
    u8 *particle;
    f32 lifeSpan;

    particle = spawn_particle(&gParticleVelBase, 0, &gCollectParticleType);
    if (particle != NULL) {
        camera = &gCamera;
        *(Words3 *)particle = *(Words3 *)&camera[9];
        *(s16 *)(particle + 0x70) = -1;
        particle[0x72] = leveledUp;
        particle[0x73] = 0;
        gCollectParticle = particle;
        lifeSpan = *(f32 *)0x2160E0;
        *(f32 *)(particle + 0x54) = lifeSpan;
        *(f32 *)(particle + 0x50) = lifeSpan;
        gFreezeUpdates = 1;
        start_screen_fade(0, 10, 0xFF, 0xFF, 0xFF);
    }
}

