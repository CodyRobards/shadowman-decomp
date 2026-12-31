extern ParticleEffectState *gBurstEffect2;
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
 * First-use setup of the second camera particle-burst state (gBurstEffect2), a twin of
 * init_burst_effect: it allocates and zeroes the 0x201C-byte block, gives each of the 256 particles a
 * random phase, a speed of 1 or 2, a random unit direction and a random spin angle, records the camera
 * position as the burst origin, and starts the burst's sounds - plus the four line-position sounds used
 * by levels 9, 12 and 14.
 */
void init_burst_effect2(void) {
    s32 i;
    if (gBurstEffect2 == NULL) {
        gBurstEffect2 = alloc_zeroed_block(0x201C, 2, 0);
        set_mem(gBurstEffect2, 0, 0x201C);
        gBurstEffect2->count = 0x100;
        for (i = 0; i < 256; i++) {
            gBurstEffect2->phase[i] = random_next() % 511;
            gBurstEffect2->speed[i] = random_next() % 2 + 1;
        }
        for (i = 0; i < 256; i++) {
            gBurstEffect2->velocity[i].x = random_next() % 320 - 160;
            gBurstEffect2->velocity[i].y = random_next() % 320 - 160;
            gBurstEffect2->velocity[i].z = random_next() % 320 - 160;
            normalize_vec(&gBurstEffect2->velocity[i]);
            gBurstEffect2->rotation[i].x = random_next() % 320;
            gBurstEffect2->rotation[i].y = random_next() % 320;
            gBurstEffect2->rotation[i].z = random_next() % 320;
        }
        gBurstEffect2->origin = gCamera[3];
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
