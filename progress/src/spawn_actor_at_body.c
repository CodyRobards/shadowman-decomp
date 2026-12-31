void *spawn_actor(f32 *, s32 *, s32, s32, s32, s32);
extern s32 D_80030C50;
extern u8 *gBody;

/**
 * Spawns an actor at the current body position (gBody +0x24) plus the given XYZ offset, with zero
 * rotation. The counter word D_80030C50 is saved and zeroed for the spawn_actor call, then restored;
 * on success the spawned actor's +0x110 field is set to the current body.
 */
void spawn_actor_at_body(f32 offsetX, f32 offsetY, f32 offsetZ, u8 actorType, u8 spawnFlags) {
    f32 position[3];
    s32 rotation[3];
    s32 savedSpawnCounter;
    u8 *body;
    u8 *spawnedActor;

    position[0] = *(f32 *)(gBody + 0x24) + offsetX;
    body = gBody;
    position[1] = *(f32 *)(body + 0x28) + offsetY;
    savedSpawnCounter = D_80030C50;
    position[2] = *(f32 *)(body + 0x2C) + offsetZ;
    D_80030C50 = 0;
    rotation[0] = 0;
    rotation[1] = 0;
    rotation[2] = 0;
    spawnedActor = spawn_actor(position, rotation, actorType, spawnFlags, 0, 0);
    if (spawnedActor != 0) {
        *(u8 **)(spawnedActor + 0x110) = gBody;
    }
    D_80030C50 = savedSpawnCounter;
}

