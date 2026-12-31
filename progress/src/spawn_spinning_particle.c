s32 random_next(void);
f32 random_scaled(f32 a);
void *spawn_particle(s32 a, s32 b, void *c);
extern char D_80036CD8[];

/**
 * Spawns one particle from template D_80036CD8 at the caller's position with the caller's velocity
 * offset (see spawn_particle). On success it gives the particle a random spin angle (random_next() %
 * 360 at +0x2C), clears the word at +0x58, stores pooled constants at +0x4C and +0x5C, and sets the
 * equal fields at +0x50/+0x54 to random_scaled(range) plus a pooled constant. Returns the particle, or
 * NULL if no particle slot was free. Its one known caller is the ring effect, which spawns it
 * occasionally at the ring position with a random velocity offset.
 */
void *spawn_spinning_particle(s32 position, s32 velocityOffset) {
    s32 *particle;
    s32 randomAngle;
    s32 angleQuotient;
    f32 randomScale;
    f32 firstConst;
    f32 secondConst;
    f32 randomRange;

    particle = spawn_particle(position, velocityOffset, D_80036CD8);
    if (particle != NULL) {
        randomAngle = random_next();
        firstConst = *(f32 *)0x2159B8;
        secondConst = *(f32 *)0x2159BC;
        randomRange = *(f32 *)0x2159C0;
        *(f32 *)((s8 *)particle + 0x54) = firstConst;
        *(f32 *)((s8 *)particle + 0x4C) = secondConst;
        *(s32 *)((s8 *)particle + 0x58) = 0;
        angleQuotient = randomAngle / 360;
        *(f32 *)((s8 *)particle + 0x2C) = (f32)(randomAngle % 360);
        randomScale = random_scaled(randomRange) + *(f32 *)0x2159C4;
        *(f32 *)((s8 *)particle + 0x5C) = *(f32 *)0x2159C8;
        *(f32 *)((s8 *)particle + 0x54) = randomScale;
        *(f32 *)((s8 *)particle + 0x50) = randomScale;
    }
    return particle;
}

