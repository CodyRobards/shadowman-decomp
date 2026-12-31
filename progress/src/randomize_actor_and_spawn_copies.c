typedef struct { f32 x, y, z; } Vec802847D0;
typedef struct { u8 pad0[0x18]; Vec802847D0 rot; Vec802847D0 pos; } Actor802847D0;
typedef struct { u8 pad0[0x38]; u8 spawnCount; u8 pad39[0xB]; s32 flags; u8 pad48[0x54]; s16 scatterRange; s16 teleportRange; u8 padA0[2]; s16 teleportTimer; u8 padA4[4]; s16 unkA8; u8 padAA[6]; Vec802847D0 savedPos; Vec802847D0 homePos; } State802847D0;
extern Actor802847D0 *gBody;
extern State802847D0 *gActor;
u32 random_next(void);
void set_current_actor(void);
void restore_current_actor(void);
void teleport_actor_to_random_spot(void);
void build_rotation_matrix(void *, void *, void *);
void transform_vector(f32, f32, f32, void *, void *);
void spawn_actor(void *, void *, s32, s32, s32, s32);

/**
 * Activates this actor, records its current position as both its saved
 * position and its home anchor, and gives it random facing plus short
 * scatter/teleport ranges (500/800). It then teleports the actor to a
 * random spot around home and, if spawnCount is nonzero, spawns that
 * many type-0x1C copies at its position (leaving spawnCount at 1), before
 * restoring the previously current actor.
 */
void randomize_actor_and_spawn_copies(void) {
    f32 matrix[12];
    Vec802847D0 scatterOffset;
    State802847D0 *savedActor;
    Actor802847D0 *savedBody;
    u32 spawned;

    set_current_actor();
    gActor->flags |= 4;
    gActor->savedPos.x = gBody->pos.x;
    gActor->savedPos.y = gBody->pos.y;
    gActor->savedPos.z = gBody->pos.z;
    gActor->scatterRange = 500;
    gActor->homePos.x = gBody->pos.x;
    gActor->homePos.y = gBody->pos.y;
    gActor->homePos.z = gBody->pos.z;
    gActor->teleportRange = 800;
    gBody->rot.x = 0.0f;
    gBody->rot.y = (s32)random_next() % 360;
    gBody->rot.z = 0.0f;
    build_rotation_matrix(&gBody->rot, matrix, &gBody->pos);
    transform_vector(0.0f, 0.0f, (s32)random_next() % gActor->scatterRange, &scatterOffset, matrix);
    gActor->teleportTimer = 1;
    gActor->unkA8 = 1;
    gBody->rot.y = (s32)random_next() % 360;
    gActor->flags &= ~2;
    gActor->teleportTimer = (random_next() & 0x1F) + 0x1F;
    teleport_actor_to_random_spot();
    if (gActor->spawnCount != 0) {
        savedActor = gActor;
        do { savedBody = gBody;
        spawned = 0;
        do {
            spawn_actor(&gBody->pos, &gBody->rot, 0x1C, 0, 0, 0);
            spawned++;
        } while (gActor->spawnCount >= spawned); } while (0);
        gActor->spawnCount = 1;
        gBody = savedBody;
        gActor = savedActor;
    }
    restore_current_actor();
}
