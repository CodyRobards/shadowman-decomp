void transform_motion_point(void *, s32, void *, void *);
void *spawn_particle();
extern char gParticleVelBase[];
extern char gParticleTemplateKind1[];
extern char gParticleTemplateKind4[];
extern char gParticleTemplateKind8[];
extern char gParticleTemplateKind2[];
extern char gCameraMotion[];
extern char gOneShotEffectFlags[];

/**
 * Spawns a one-off particle effect for a camera-motion slot, at most once until that particle dies: if
 * gOneShotEffectFlags[motionSlot] is clear it sets it, spawns the particle selected by effectKind
 * (1/2/4/8), places it by transforming gParticleVelBase through the slot's camera-motion entry, and
 * returns it (or NULL if already spawned or no particle was free).
 */
void *spawn_effect_once(u32 effectKind, s32 motionSlot) {
    u8 *spawnedFlag;
    void *particle;
    f32 lifetime;

    spawnedFlag = motionSlot + gOneShotEffectFlags;
    particle = NULL;
    if (*spawnedFlag != 1) {
        *spawnedFlag = 1;
        switch (effectKind) {
            case 2:
                particle = spawn_particle(gParticleVelBase, 0, gParticleTemplateKind2);
                if (particle != NULL) {
                    lifetime = *(f32 *)0x216228;
                    *(f32 *)((char *)particle + 0x54) = lifetime;
                    *(f32 *)((char *)particle + 0x50) = lifetime;
                }
                break;
            case 1:
                particle = spawn_particle(gParticleVelBase, 0, gParticleTemplateKind1);
                if (particle != NULL) {
                    lifetime = *(f32 *)0x21622C;
                    *(f32 *)((char *)particle + 0x54) = lifetime;
                    *(f32 *)((char *)particle + 0x50) = lifetime;
                }
                break;
            case 8:
                particle = spawn_particle(gParticleVelBase, 0, gParticleTemplateKind8);
                if (particle != NULL) {
                    lifetime = *(f32 *)0x21622C;
                    *(f32 *)((char *)particle + 0x54) = lifetime;
                    *(f32 *)((char *)particle + 0x50) = lifetime;
                }
                break;
            case 4:
                particle = spawn_particle(gParticleVelBase, 0, gParticleTemplateKind4);
                break;
        }
        if (particle != NULL) {
            *((s8 *)particle + 0x73) = 0;
            *(s32 *)((char *)particle + 0x6C) = motionSlot;
            transform_motion_point(gCameraMotion, motionSlot, gParticleVelBase, particle);
        }
    }
    return particle;
}
