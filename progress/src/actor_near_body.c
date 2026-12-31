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

extern ShadowmanActorBody *gBody;
extern ShadowmanActorNode *gActor;

/**
 * Returns 1 when the current actor's position (gActor+0x70) is strictly
 * closer than maxDistance to the body position (gBody+0x24), else 0.
 * The actor-move commands use it to tell whether the actor has arrived.
 */
s32 actor_near_body(f32 maxDistance) {
    f32 dx;
    f32 dz;
    f32 dy;
    s32 near;

    dx = fabsf(gBody->position[0] - gActor->position[0]);
    dz = fabsf(gBody->position[2] - gActor->position[2]);
    dy = fabsf(gBody->position[1] - gActor->position[1]);
    near = 1;
    if (!((f32) sqrt((f64) ((dx * dx) + (dz * dz) + (dy * dy))) < maxDistance)) {
        near = 0;
    }
    return near;
}
