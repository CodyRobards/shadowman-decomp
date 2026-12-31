/* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2, tried by autopilot */

s32 random_next();                                /* extern */
f32 random_offset(f32);                             /* extern */
s32 spawn_scatter_particle(void *, f32 *, f32, f32, s32); /* extern */
s32 finish_expired_effect(void *);                      /* extern */
s32 update_effect();                            /* extern */
extern s32 gEffectFrameTimes;

/**
 * Step one scatter-effect emitter: advance the common effect state, count down its life remaining (at
 * +0x30) by the frame delta and clamp it at zero, and spawn 3 scatter particles along its direction
 * (+0x6C) from its position (+0x54). If the emitter position is past the plane at +0x0C (plane xyz dot
 * position + plane w > 0), zero the life, spawn a burst of 32 scatter particles with random
 * directions, and let it expire below via finish_expired_effect.
 */
void update_scatter_effect_emitter(void *emitter) {
    f32 randomDirection[3];
    f32 burstDirectionRange;
    f32 remainingLife;
    register u32 spawnIndex;
    unsigned burstIndex;
    void *burstPlane;

    update_effect();
    remainingLife = (*(f32 *)((char *)(emitter) + 0x30)) - (*(f32 *)((char *)(&gEffectFrameTimes) + 4));
    (*(f32 *)((char *)(emitter) + 0x30)) = remainingLife;
    if (remainingLife <= 0.0f) {
        (*(f32 *)((char *)(emitter) + 0x30)) = 0.0f;
    }
    spawnIndex = 0;
    do {/*__repair_loop_weight*/do {
        spawnIndex += 1;} while (0);
        spawn_scatter_particle(emitter + 0x54, emitter + 0x6C, 0.85f, 15.0f, (random_next() % 2) + 3);
    } while (spawnIndex < 3U);
    burstPlane = (*(void **)((char *)(emitter) + 0xC));
    if (burstPlane != NULL) {
        burstIndex = 0;
        if ((((*(f32 *)((char *)(burstPlane) + 0)) * (*(f32 *)((char *)(emitter) + 0x54))) + ((*(f32 *)((char *)(burstPlane) + 4)) * (*(f32 *)((char *)(emitter) + 0x58))) + ((*(f32 *)((char *)(burstPlane) + 8)) * (*(f32 *)((char *)(emitter) + 0x5C))) + (*(f32 *)((char *)(burstPlane) + 0xC))) > 0.0f) {
            burstDirectionRange = *(f32 *)0x216664;
            (*(f32 *)((char *)(emitter) + 0x30)) = 0.0f;
            do {
                randomDirection[0] = random_offset(burstDirectionRange);
                randomDirection[1] = random_offset(burstDirectionRange);
                randomDirection[2] = random_offset(burstDirectionRange);
                spawn_scatter_particle(emitter + 0x54, randomDirection, 0.95f, 15.0f, (random_next() % 2) + 3);
                burstIndex += 1;
            } while (burstIndex < 0x20U);
        }
    }
    if ((*(f32 *)((char *)(emitter) + 0x30)) <= 0.0f) {
        finish_expired_effect(emitter);
    }
}

