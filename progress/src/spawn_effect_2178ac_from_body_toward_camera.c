/* Position triple at +0x24 in both the body and camera objects used here. */
typedef struct {
    u8 pad[0x24];
    f32 x, y, z;
} BodyCameraPoint;

/* Current actor object: the byte at +0x40 selects the effect entry. */
typedef struct {
    u8 pad[0x40];
    u8 effectEntryId;
} EffectSpawnActor;

u32 random_next(void);
f32 clamp_f32_symmetric(f32);
void spawn_effect_at(f32 *, f32 *, void *, s32, s32, s32);
extern u8 D_2178AC[];
extern BodyCameraPoint *gBody;
extern BodyCameraPoint gCamera;
extern EffectSpawnActor *gActor;

static inline s32 random_in_range(u16 lowest, s32 highest) {
    s32 r = random_next();
    return r % (highest - lowest + 1) + lowest;
}

/**
 * Spawn effect D_2178AC at the current body, flying toward the camera.
 * The spawn point is the body position raised by the ROM height constant
 * at 0x214620. The direction is camera-minus-body with random jitter for
 * x/y (1..30, centred by the ROM constant at 0x214624; negated jitterX
 * for z and minus the height on y), and the y component is clamped
 * symmetrically. The actor byte at +0x40 selects the effect entry. The
 * absolute-address float constants are genuine ROM constants and are
 * load-bearing for the match.
 */
void spawn_effect_2178ac_from_body_toward_camera(void) {
    f32 velocity[3];
    f32 spawnPos[3];
    f32 heightOffset = *(f32 *)0x214620;
    f32 jitterX;
    f32 jitterY;

    spawnPos[0] = gBody->x;
    spawnPos[1] = gBody->y + heightOffset;
    spawnPos[2] = gBody->z;
    jitterX = random_in_range(1, 30);
    jitterY = random_in_range(1, 30);
    jitterX -= *(f32 *)0x214624;
    jitterY -= *(f32 *)0x214624;
    velocity[0] = gCamera.x - gBody->x + jitterX;
    velocity[1] = gCamera.y - gBody->y - heightOffset + jitterY;
    velocity[2] = gCamera.z - gBody->z - jitterX;
    velocity[1] = clamp_f32_symmetric(velocity[1]);
    spawn_effect_at(spawnPos, velocity, D_2178AC, 0, 1, gActor->effectEntryId);
}
