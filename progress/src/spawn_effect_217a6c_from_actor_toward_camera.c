extern u8 *gBody;
extern u8 gCamera[];
extern u8 *gActor;
extern s32 D_217A6C;
s32 random_next(void);
void transform_vector(f32 a0, f32 a1, f32 a2, f32 *a3, u8 *a4);
f32 clamp_f32_symmetric(f32 a0);
void spawn_effect_at(f32 *a0, f32 *a1, void *a2, s32 a3, s32 a4, s32 a5);

/**
 * Spawns effect definition D_217A6C for the current actor (gBody): the spawn point is (0,0,90)
 * transformed by the actor's matrix plus the actor's position and a height offset, and the direction
 * is the camera-to-actor delta offset by two random values in a 60-wide range, with the y component
 * clamped symmetrically. The entry is chosen by the actor byte at gActor+0x40.
 */
void spawn_effect_217a6c_from_actor_toward_camera(void) {
    f32 spawnPos[3];
    f32 spawnDir[3];
    f32 randomX;
    f32 randomXOffset;
    f32 randomHalfRange;
    s32 randomY;
    s16 randomRange;
    f32 randomYOffset;
    u8 *cameraBase;
    f32 heightOffset;

    randomRange = 60;
    transform_vector(0.0f, 0.0f, 90.0f, spawnPos, gBody + 0x34);
    spawnPos[0] += *(f32 *)(gBody + 0x24);
    heightOffset = *(f32 *)0x215604;
    spawnPos[1] += *(f32 *)(gBody + 0x28) + heightOffset;
    spawnPos[2] += *(f32 *)(gBody + 0x2C);
    randomX = (f32)(((s32)random_next() % (s32)randomRange) + 1);
    randomY = random_next() % randomRange;
    randomHalfRange = *(f32 *)0x215608;
    randomXOffset = randomX - randomHalfRange;
    cameraBase = gCamera;
    spawnDir[0] = (*(f32 *)(cameraBase + 0x24) - *(f32 *)(gBody + 0x24)) + randomXOffset;
    randomYOffset = (f32)(randomY + 1);
    randomYOffset -= randomHalfRange;
    spawnDir[1] = ((*(f32 *)(cameraBase + 0x28) - *(f32 *)(gBody + 0x28)) - heightOffset) + randomYOffset;
    spawnDir[2] = (*(f32 *)(cameraBase + 0x2C) - *(f32 *)(gBody + 0x2C)) - randomXOffset;
    spawnDir[1] = clamp_f32_symmetric(spawnDir[1]);
    spawn_effect_at(spawnPos, spawnDir, &D_217A6C, 0, 1, gActor[0x40]);
}

