extern char D_80036D70[];
void *spawn_particle(s32, s32, void *);

/**
 * Spawns a particle at position with no velocity and the default template data, then sets its state to
 * 0, duration and life to the ROM float at 0x215CAC, scale to the ROM float at 0x215CB0, and rotation
 * (+0x24..+0x2C) to zero.
 */
void spawn_static_particle(s32 position) {
    char *rec;
    f32 zero;
    f32 durationAndLife;
    f32 particleScale;

    rec = spawn_particle(position, 0, D_80036D70);
    if (rec != NULL) {
        durationAndLife = *(f32 *)0x215CAC;
        particleScale = *(f32 *)0x215CB0;
        zero = 0.0f;
        *(s8 *)(rec + 0x73) = 0;
        *(f32 *)(rec + 0x50) = durationAndLife;
        *(f32 *)(rec + 0x54) = durationAndLife;
        *(f32 *)(rec + 0x4C) = particleScale;
        *(f32 *)(rec + 0x2C) = zero;
        *(f32 *)(rec + 0x28) = zero;
        *(f32 *)(rec + 0x24) = zero;
    }
}

