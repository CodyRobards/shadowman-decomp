u32 random_next(void);
void transform_vector(f32, f32, f32, f32 *, void *);
void spawn_spin_particle(f32 *, f32 *, f32 *, s32, f32, f32, s32);
void spawn_effect_at(f32 *, f32 *, void *, s32, s32, s32);
extern u8 D_217AAC[];
extern u8 *gBody;
extern u8 *gActor;

typedef struct { f32 x, y, z; } V287EC0;

/**
 * Actor behaviour (called via a table, uses the current actor gBody/gActor): builds a point ahead of
 * the actor body (forward vector scaled by a constant, plus a height lift), spawns a spinning particle
 * there using (0, actor yaw - constant, 0) as its spin, advances the RNG twice, then spawns the effect
 * definition at 0x217AAC at that point facing forward, selecting its entry by the current actor's byte
 * at +0x40.
 */
void spawn_actor_forward_effects(void)
{
    V287EC0 spawnPos;
    V287EC0 zeroVel;
    V287EC0 spinAngles;
    V287EC0 forwardDir;
    f32 zeroVal;
    f32 forwardDist;

    spinAngles.x = 0.0f;
    zeroVal = spinAngles.x;
    forwardDist = *(f32 *)0x215064;
    spinAngles.y = *(f32 *)(gBody + 0x1C) - *(f32 *)0x215068;
    *(s32 *)&spinAngles.z = 0;
    transform_vector(zeroVal, zeroVal, forwardDist, &spawnPos.x, gBody + 0x34);
    spawnPos.x += *(f32 *)(gBody + 0x24);
    spawnPos.y += *(f32 *)(gBody + 0x28) + *(f32 *)0x21506C;
    spawnPos.z += *(f32 *)(gBody + 0x2C);
    zeroVel.x = zeroVal;
    zeroVel.y = zeroVal;
    zeroVel.z = zeroVal;
    spawn_spin_particle(&spawnPos.x, &zeroVel.x, &spinAngles.x, 0x14, *(f32 *)0x215070, *(f32 *)0x215070, 0);
    random_next();
    random_next();
    transform_vector(zeroVal, zeroVal, forwardDist, &forwardDir.x, gBody + 0x34);
    spawn_effect_at(&spawnPos.x, &forwardDir.x, D_217AAC, 0, 1, gActor[0x40]);
}

