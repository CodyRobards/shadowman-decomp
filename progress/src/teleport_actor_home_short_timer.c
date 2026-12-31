/* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

s32 random_next();
void commit_actor_attack();
extern ShadowmanActorBody *gBody;
extern ShadowmanActorNode *gActor;

/**
 * Teleports the wandering actor back to its saved home position:
 * clears teleportHome, copies savedPosition into position, reloads
 * the teleport timer with a short random delay (7..22, matching
 * teleport_actor_to_random_spot_short_timer), commits the actor's
 * attack, and restores the body yaw from savedYaw. Called by
 * update_wander_ai when the actor is away from home or its wander
 * timer expires.
 */
void teleport_actor_home_short_timer(void) {
    gActor->teleportHome = 0;
    gActor->position[0] = gActor->savedPosition[0];
    gActor->position[1] = gActor->savedPosition[1];
    gActor->position[2] = gActor->savedPosition[2];
    gActor->teleportTimer = (random_next() & 0xF) + 7;
    commit_actor_attack(gActor->attackType);
    gBody->rotation[1] = gActor->savedYaw;
}
