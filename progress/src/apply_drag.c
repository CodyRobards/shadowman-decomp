extern f32 gEffectDelta;

/* A velocity vector as apply_drag sees it: callers pass a particle
 * (EffectParticle), whose velocity velX/velY/velZ sits at +0x18. */
typedef struct { u8 pad[0x18]; f32 x, y, z; } VelocityVector;

/**
 * Applies drag to a particle's velocity for this frame: from the effect
 * timestep gEffectDelta it derives a tick count, scales the velocity by
 * drag^count, then shrinks it further by a blend of (constant - drag)
 * times the tick fraction. Callers (the particle update functions) pass
 * the particle and its per-particle drag factor (particle->drag).
 */
void apply_drag(VelocityVector *velocity, f32 drag) {
    s32 ticks = (s32)(gEffectDelta * *(f32 *)0x2158F8);
    s32 count = ticks / 10;
    f32 fraction = (f32)ticks * *(f32 *)0x2158FC;
    f32 scale = drag;
    f32 x, y, z, blend;
    s32 i;

    for (i = 1; i < count; i++) {
        scale *= drag;
    }
    x = velocity->x * scale;
    y = velocity->y * scale;
    z = velocity->z * scale;
    blend = (*(f32 *)0x215900 - drag) * fraction;
    velocity->x = x;
    velocity->z = z;
    velocity->y = y;
    velocity->x -= velocity->x * blend;
    velocity->y -= velocity->y * blend;
    velocity->z -= velocity->z * blend;
}
