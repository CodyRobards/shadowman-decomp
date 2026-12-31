s32 random_next();
void spawn_scatter_particle(f32 *, f32 *, f32, f32, s32);

/* One orbiting part of the effect in update_burst_effect_object: current position at +0x00
 * and the position saved before this frame's move at +0x0C (prevPos), so
 * pos - prevPos is the part's per-frame displacement. */
typedef struct {
    f32 pos[3];
    f32 prevPos[3];
} TrailPart;

/* The effect object owning the parts: its world position is at +0x54. */
typedef struct {
    u8 pad00[0x54];
    f32 pos[3];
} TrailEffectObject;

/**
 * Spawn one scatter particle trailing an orbiting part. The particle spawns at
 * part->pos + object->pos, with direction (part->pos - part->prevPos) scaled by
 * the ROM float constant at 0x216830 (the part's per-frame displacement), and a
 * random kind flag of 1 or 2. Called once per part per frame by update_burst_effect_object
 * while the part orbits. The trailing arg2/arg3 of the original signature were
 * unused and are dropped (the caller passes only the part and the object).
 */
void spawn_part_trail_scatter_particle(TrailPart *part, TrailEffectObject *effectObject) {
    f32 spawnPos[3];
    f32 direction[3];
    f32 displacementScale;
    s32 randomValue;

    spawnPos[0] = part->pos[0] + effectObject->pos[0];
    spawnPos[1] = part->pos[1] + effectObject->pos[1];
    spawnPos[2] = part->pos[2] + effectObject->pos[2];
    displacementScale = *(f32 *)0x216830;
    direction[0] = (part->pos[0] - part->prevPos[0]) * displacementScale;
    do { direction[1] = (part->pos[1] - part->prevPos[1]) * displacementScale;
    direction[2] = (part->pos[2] - part->prevPos[2]) * displacementScale; } while (0);
    randomValue = random_next();
    randomValue = randomValue - (randomValue / 2) * 2;
    spawn_scatter_particle(spawnPos, direction, 0.95f, 25.0f, randomValue + 1);
}
