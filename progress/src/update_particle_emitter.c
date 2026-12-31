s32 random_next(void);
f32 random_offset(f32);
f32 random_scaled(f32);
void transform_motion_point(void *, s32, void *, void *);
s32 spawn_effect(s32, f32 *, f32 *, f32, f32, s32);
s32 spawn_scatter_particle(f32 *, f32 *, s32, f32, s32);
extern char gParticleVelBase[];
extern f32 gEffectFrameTimes[];

/**
 * Particle emitter update: scatters a spawn position around the emitter position, spawns a scatter
 * particle or effect 0xF/0x2C (by the +0xC state) with randomized velocity/life/size, occasionally
 * spawns a second effect (3 or 0x2B), then counts down the emitter timer at +0x54 by the frame delta,
 * clamped at zero.
 */
void update_particle_emitter(void *emitter)
{
    f32 sp18[3];
    f32 sp28[3];
    f32 jitterScale;
    f32 zeroVel;
    f32 sizeScale;
    f32 lifeScale;
    s32 n;
    s32 roll;

    jitterScale = *(f32 *)0x215FC8;
    transform_motion_point(*(s32 *)((char *)emitter + 0x44), *(s32 *)((char *)emitter + 0x6C), gParticleVelBase, emitter);
    sp28[0] = *(f32 *)((char *)emitter + 0) + random_offset(jitterScale);
    sp28[1] = *(f32 *)((char *)emitter + 4) + random_offset(jitterScale);
    sp28[2] = *(f32 *)((char *)emitter + 8) + random_offset(jitterScale);
    zeroVel = 0.0f;
    sp18[2] = zeroVel;
    sp18[0] = zeroVel;
    sp18[1] = random_scaled(*(f32 *)0x215FCC) + *(f32 *)0x215FD0;
    if ((random_next() % 10) >= 5) {
        spawn_scatter_particle(sp28, sp18, 0x3F666666, jitterScale, 2);
    } else {
        if (*(f32 *)((char *)emitter + 0xC) == 0.0f) {
            lifeScale = random_scaled(*(f32 *)0x215FD4);
            jitterScale = *(f32 *)0x215FD8;
            lifeScale += jitterScale;
            sizeScale = random_scaled(*(f32 *)0x215FDC);
            n = 0xF;
        } else {
            lifeScale = random_scaled(*(f32 *)0x215FE0);
            jitterScale = *(f32 *)0x215FE4;
            lifeScale += jitterScale;
            sizeScale = random_scaled(*(f32 *)0x215FE8);
            n = 0x2C;
        }
        spawn_effect(n, sp28, sp18, lifeScale, sizeScale + jitterScale, 1);
    }
    roll = random_next();
    if ((roll % 10) >= 9) {
        if (*(f32 *)((char *)emitter + 0xC) == 0.0f) {
            lifeScale = random_scaled(*(f32 *)0x215FEC) + *(f32 *)0x215FF0;
            sizeScale = random_scaled(*(f32 *)0x215FF4);
            n = 3;
          spawn_effect(n, sp28, sp18, lifeScale, sizeScale + *(f32 *)0x216004, 1);
        } else {
            lifeScale = random_scaled(*(f32 *)0x215FF8) + *(f32 *)0x215FFC;
            sizeScale = random_scaled(*(f32 *)0x216000);
            n = 0x2B;
          spawn_effect(n, sp28, sp18, lifeScale, sizeScale + *(f32 *)0x216004, 1);
        }
    }
    {
        f32 t = *(f32 *)((char *)emitter + 0x54) - gEffectFrameTimes[1];
        *(f32 *)((char *)emitter + 0x54) = t;
        if (t <= 0.0f) {
            *(f32 *)((char *)emitter + 0x54) = 0.0f;
        }
    }
}

