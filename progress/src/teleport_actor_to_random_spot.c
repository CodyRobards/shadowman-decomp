s32 random_next();
void transform_vector(f32, f32, f32, f32 *, void *);
void build_rotation_matrix();
void commit_actor_attack();
/* Actor body transform: rotation angles (pitch, yaw, roll) at +0x18 and
 * world position at +0x24, as build_rotation_matrix consumes them. */
typedef struct { u8 pad0[0x18]; f32 rotation[3]; f32 position[3]; } TeleportBody;
/* Teleporting actor node: savedYaw at +0x2C is restored into the body yaw
 * after the attack is committed, attackType at +0x3B starts that attack,
 * position at +0x70 receives the new spot, atRandomSpot (+0x90) is set to
 * mark the actor away from home, teleportRange (+0x9E) bounds the random
 * forward offset, teleportTimer (+0xA0) is re-armed, and basePosition
 * (+0xBC) is the point the random offset is added to. */
typedef struct { u8 pad0[0x2C]; u16 savedYaw; u8 pad2E[0xD]; u8 attackType; u8 pad3C[0x34]; f32 position[3]; u8 pad7C[0x14]; u16 atRandomSpot; u8 pad92[0xC]; s16 teleportRange; s16 teleportTimer; u8 padA2[0x1A]; f32 basePosition[3]; } TeleportActorNode;
extern TeleportBody *gBody;
extern TeleportActorNode *gActor;

/**
 * Teleports the actor to a random spot: gives the body a random yaw,
 * builds its rotation matrix, transforms a forward offset of
 * random_next() % teleportRange by that rotation, and places the actor at
 * basePosition plus the offset. Marks the actor atRandomSpot, re-arms the
 * teleport timer, commits its attack, then restores the body yaw to the
 * actor's saved yaw.
 */
void teleport_actor_to_random_spot(void) {
    f32 rotationMatrix[12];
    f32 teleportOffset[3];

    gBody->rotation[0] = 0;
    gBody->rotation[1] = random_next() % 360;
    gBody->rotation[2] = 0;
    build_rotation_matrix(&gBody->rotation[0], rotationMatrix, &gBody->position[0], gBody);
    transform_vector(0.0f, 0.0f, random_next() % gActor->teleportRange, teleportOffset, rotationMatrix);
    gActor->position[0] = gActor->basePosition[0] + teleportOffset[0];
    gActor->position[1] = gActor->basePosition[1] + teleportOffset[1];
    gActor->position[2] = gActor->basePosition[2] + teleportOffset[2];
    gActor->atRandomSpot = 1;
    gActor->teleportTimer = (random_next() & 0x3F) + 0xF;
    commit_actor_attack(gActor->attackType);
    gBody->rotation[1] = gActor->savedYaw;
}
