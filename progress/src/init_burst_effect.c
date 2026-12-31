extern ParticleEffectState *gBurstEffect;
extern EffectVec gBurstLines[];
extern EffectVec gBurstLines2[];
extern EffectVec gBurstLinesLevel14[];
extern s32 gLevelId;
extern EffectVec gCamera[];
extern EffectVec D_8007B650;
extern void *alloc_zeroed_block(s32, s32, s32);
extern void set_mem(void *, s32, s32);
extern s32 random_next(void);
extern void normalize_vec(void *);
extern void play_sound(s32, void *, s32);

/**
 * First-use setup of the shared camera particle-burst state (gBurstEffect). It allocates and zeroes
 * the 0x201C-byte block, gives each of the 256 particles a random phase, a speed of 1 or 2, a random
 * unit direction and a random spin angle, records the camera position as the burst origin, and starts
 * the burst's sounds - plus the four line-position sounds used by levels 9, 12 and 14.
 */
void init_burst_effect(void) {
    s32 i;
    if (gBurstEffect == NULL) {
        gBurstEffect = alloc_zeroed_block(0x201C, 2, 0);
        set_mem(gBurstEffect, 0, 0x201C);
        gBurstEffect->count = 0x100;
        for (i = 0; i < 256; i++) {
            gBurstEffect->phase[i] = random_next() % 511;
            gBurstEffect->speed[i] = random_next() % 2 + 1;
        }
        for (i = 0; i < 256; i++) {
            gBurstEffect->velocity[i].x = random_next() % 320 - 160;
            gBurstEffect->velocity[i].y = random_next() % 320 - 160;
            gBurstEffect->velocity[i].z = random_next() % 320 - 160;
            normalize_vec(&gBurstEffect->velocity[i]);
            gBurstEffect->rotation[i].x = random_next() % 320;
            gBurstEffect->rotation[i].y = random_next() % 320;
            gBurstEffect->rotation[i].z = random_next() % 320;
        }
        gBurstEffect->origin = gCamera[3];
        D_8007B650 = gCamera[3];
        play_sound(0x1AB, &gCamera[3], 0);
        switch (gLevelId) {
        case 9:
            for (i = 0; i < 4; i++) play_sound(0x1AA, &gBurstLines[i], 0);
            break;
        case 12:
            for (i = 0; i < 4; i++) play_sound(0x1AA, &gBurstLines2[i], 0);
            break;
        case 14:
            for (i = 0; i < 4; i++) play_sound(0x1AA, &gBurstLinesLevel14[i], 0);
            break;
        }
    }
}
