s32 random_next();
void transform_vector(f32, f32, f32, f32 *, void *);
void build_rotation_matrix();
void commit_actor_attack();
extern ShadowmanActorBody *gBody;
extern ShadowmanActorNode *gActor;

/**
 * Teleports the current actor to a random spot near its base position:
 * picks a random yaw (0..359), builds a rotation matrix from it,
 * transforms a random forward offset (less than teleportRange) by that
 * matrix and adds it to basePosition, storing the result in position.
 * It then marks the next teleport to go home (teleportHome = 1),
 * reloads the teleport timer with a short random delay (7..22, versus
 * 15..78 in teleport_actor_to_random_spot), commits the attack, and
 * restores the body yaw from savedYaw. Called by the wander AI when
 * teleportHome is clear, and by the random teleport-attack setup.
 */
void teleport_actor_to_random_spot_short_timer(void) {
    f32 rotationMatrix[12];
    f32 forwardOffset[3];

    gBody->rotation[0] = 0;
    gBody->rotation[1] = random_next() % 360;
    gBody->rotation[2] = 0;
    build_rotation_matrix(&gBody->rotation[0], rotationMatrix, &gBody->position[0], gBody);
    transform_vector(0.0f, 0.0f, random_next() % gActor->teleportRange, forwardOffset, rotationMatrix);
    gActor->position[0] = gActor->basePosition[0] + forwardOffset[0];
    gActor->position[1] = gActor->basePosition[1] + forwardOffset[1];
    gActor->position[2] = gActor->basePosition[2] + forwardOffset[2];
    gActor->teleportHome = 1;
    gActor->teleportTimer = (random_next() & 0xF) + 0x7;
    commit_actor_attack(gActor->attackType);
    gBody->rotation[1] = gActor->savedYaw;
}
