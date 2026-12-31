typedef struct { f32 x, y, z; } ActorVec3;
typedef struct { u8 pad0[0x18]; ActorVec3 rot; ActorVec3 pos; } ActorBody;
typedef struct {
    u8 pad0[0x44];
    s32 flags;
    s32 flags2;
    u8 pad4C[0x90 - 0x4C];
    s16 phase;
    u8 pad92[0xA];
    s16 scatterRange;
    s16 teleportRange;
    u8 padA0[2];
    s16 teleportTimer;
    u8 padA4[0xC];
    ActorVec3 savedPos;
    ActorVec3 homePos;
    u8 padC8[0x114 - 0xC8];
    void *collisionQuery;
} ScatterActorState;
extern u8 gCollisionQueryWorkspace[];
extern ActorBody *gBody;
extern ScatterActorState *gActor;
extern s32 gActorTriggerCooldown;
extern s32 random_next(void);
extern void transform_vector(f32, f32, f32, void *, void *);
extern void build_rotation_matrix(void *, void *, void *);
extern void set_current_actor(void);
extern void restore_current_actor(void);
extern void force_play_actor_anim(s32, s32);

/**
 * Initializes a scatter/turn-tracking actor as it spawns: arms the shared
 * trigger cooldown (1200 frames), activates the actor, points its collision
 * query at the static workspace, and records the spawn position as both its
 * saved position and its home anchor (home Y raised by a ROM float constant).
 * It sets short scatter/teleport ranges (300/800), a random teleport timer
 * and facing, resets the movement phase to 0, force-plays animation 0, and
 * enables contact queries (flag 0x100000) before restoring the previous actor.
 */
void init_scatter_actor(void) {
    f32 rotationMatrix[12];
    f32 scatterOffset[4];

    gActorTriggerCooldown = 1200;
    set_current_actor();
    gActor->collisionQuery = gCollisionQueryWorkspace;
    gActor->flags |= 4;
    gActor->savedPos.x = gBody->pos.x;
    gActor->savedPos.y = gBody->pos.y;
    gActor->savedPos.z = gBody->pos.z;
    gActor->scatterRange = 300;
    gActor->homePos.x = gBody->pos.x;
    {
        gActor->homePos.y = gBody->pos.y + *(f32 *)0x21497C;
    }
    gActor->homePos.z = gBody->pos.z;
    gActor->teleportRange = 800;
    gActor->flags2 &= ~0x40;
    gBody->rot.x = 0.0f;
    {
        s32 randomYaw = random_next();
        gBody->rot.z = 0.0f;
        gBody->rot.y = randomYaw % 360;
    }
    build_rotation_matrix(&gBody->rot, rotationMatrix, &gBody->pos);
    transform_vector(0.0f, 0.0f, random_next() % gActor->scatterRange, scatterOffset, rotationMatrix);
    gActor->teleportTimer = (random_next() & 0x3F) + 0x3F;
    gBody->rot.y = random_next() % 360;
    gActor->phase = 0;
    force_play_actor_anim(0, 0);
    gActor->flags = (gActor->flags & ~2) | 0x100000;
    restore_current_actor();
}
