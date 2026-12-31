s32 play_sound(s32, void *, s32);
f32 random_scaled(f32);
s32 point_hits_box_list(void *, f32, s32);
void *spawn_particle(void *, s32, s32 *);
extern s32 D_80036D10;
extern f32 gEffectFrameTimes[];
typedef struct { char pad00[12]; f32 intervalScale; char pad10[0x44]; f32 timer; } EmitterActor;
typedef struct { char pad00[0x4C]; f32 field4C; char pad50[4]; f32 field54; s32 field58; f32 field5C; } SpawnedParticle;

/**
 * Periodic particle emitter attached to an actor. Counts timer down by
 * the effect frame time (gEffectFrameTimes[1]); when it expires and the
 * actor's point is inside the box list, plays sound 0x10E and spawns a
 * particle initialised from the ROM float constants at 0x215EA4.., then
 * resets the timer to intervalScale * (random + constant). The ROM
 * float addresses are absolute level-data addresses, kept as-is.
 */
void update_periodic_particle_emitter(EmitterActor *actor) {
    f32 timer = actor->timer;
    f32 step = gEffectFrameTimes[1];
    SpawnedParticle *spawn;

    if (timer <= step) {
        if (point_hits_box_list(actor, 100.0f, 0)) {
            play_sound(0x10E, actor, 0);
            spawn = spawn_particle(actor, 0, &D_80036D10);
            if (spawn) {
                f32 random = random_scaled(*(f32 *)(uintptr_t)0x215EA4);
                f32 baseValue = *(f32 *)(uintptr_t)0x215EA8;
                spawn->field58 = 0;
                spawn->field54 = *(f32 *)(uintptr_t)0x215EAC;
                spawn->field5C = *(f32 *)(uintptr_t)0x215EB0;
                spawn->field4C = random + baseValue;
            }
        }
        actor->timer = actor->intervalScale * (random_scaled(*(f32 *)(uintptr_t)0x215EB4) + *(f32 *)(uintptr_t)0x215EB8);
    } else {
        actor->timer = timer - step;
    }
}
