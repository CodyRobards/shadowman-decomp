u32 random_next(void);
void transform_vector(f32, f32, f32, void *, void *);
f32 clamp_f32_symmetric(f32);
s32 spawn_spin_particle(void *, void *, void *, s32, f32, f32, s32);
s32 spawn_effect_at(void *, void *, void *, s32, s32, s32);
typedef struct { f32 x, y, z; } EffectVec;
typedef struct { u8 pad0[0x1C]; f32 height; u8 pad20[4]; EffectVec pos; u8 pad30[4]; f32 mtx[9]; } BodyEffectSource;
typedef struct { u8 pad0[0x24]; EffectVec pos; } CameraPosOnly;
extern s32 D_217B6C;
extern BodyEffectSource *gBody;
extern CameraPosOnly gCamera;
extern u8 *gActor;
static inline s32 randomMod(u16 n) { return (s32)random_next() % n; }

/**
 * Spawns effects at a point offset from the body by its matrix: the spawn
 * point is the body-local (localX, 0, localZ) transformed by the body's
 * matrix, moved to the body position and dropped by dropY locally in Y.
 * First a spinning particle (model 0x14) is spawned with zero velocity and a
 * vertical offset reaching up the body. Then the effect's direction is
 * either toward the camera with random jitter on X/Y/Z (when localX is
 * between 0 and an upper bound), or the transformed local offset itself;
 * its Y is clamped symmetrically. The effect def at D_217B6C is spawned at
 * the point in that direction, keyed by the current actor byte.
 * Called through a table by small wrappers passing constant offsets.
 * The float constants are absolute addresses in a data segment that is not
 * loaded in this project, so their values are not visible here.
 */
void spawn_effect_from_body(f32 localX, f32 dropY, f32 localZ) {
    EffectVec spawnPos; EffectVec spinVelocity; EffectVec spinOffset; EffectVec effectDir; f32 zeroF; f32 spinRadius;
    *(s32 *)&spinOffset.x = 0;
    spinOffset.y = gBody->height - *(f32 *)0x214BCC;
    spinOffset.z = 0.0f;
    zeroF = spinOffset.x;
    transform_vector(localX, zeroF, localZ, &spawnPos, gBody->mtx);
    spawnPos.x += gBody->pos.x;
    spawnPos.y += gBody->pos.y - dropY;
    spawnPos.z += gBody->pos.z;
    spinVelocity.x = zeroF; spinVelocity.y = zeroF; spinVelocity.z = zeroF;
    spinRadius = *(f32 *)0x214BD0;
    spawn_spin_particle(&spawnPos, &spinVelocity, &spinOffset, 0x14, spinRadius, spinRadius, 0);
    if (zeroF < localX && localX < *(f32 *)0x214BD4) {
        f32 jitterX; s32 jitterYRaw; f32 jitterHalf;
        jitterX = (f32)(randomMod(60) + 1);
        jitterYRaw = randomMod(60);
        jitterHalf = *(f32 *)0x214BD8;
        jitterX -= jitterHalf;
        effectDir.x = (gCamera.pos.x - gBody->pos.x) + jitterX;
        { f32 jitterY; jitterY = (f32)(jitterYRaw + 1) - jitterHalf; effectDir.y = (gCamera.pos.y - gBody->pos.y - *(f32 *)0x214BDC) + jitterY; }
        effectDir.z = (gCamera.pos.z - gBody->pos.z) - jitterX;
    } else {
        transform_vector(localX, 0.0f, localZ, &effectDir, gBody->mtx);
    }
    effectDir.y = clamp_f32_symmetric(effectDir.y);
    spawn_effect_at(&spawnPos, &effectDir, &D_217B6C, 0, 1, gActor[0x40]);
}
