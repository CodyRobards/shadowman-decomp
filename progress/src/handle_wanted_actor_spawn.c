extern s32 D_8007BE5C;
void register_actor_spawn(void *, s32);
void play_sound(s32, void *, s32);

/* Actor being spawned: +0x24 is its position (sound/spawn point),
 * +0x6C links to a spawn counter incremented below. */
typedef struct {
    u8 pad00[0x24];
    u8 position[4];
    u8 pad28[0x44];
    s32 *spawnCounter;
} SpawnActor;

/* Spawn request: +8 links the actor, +0x14 is its actor type id
 * (the caller already matched it against gWantedActorId). */
typedef struct {
    u8 pad00[8];
    SpawnActor *actor;
    u8 pad0C[8];
    s16 actorType;
} WantedSpawnRequest;

/**
 * Registers the wanted actor's spawn and plays its type-based sound:
 * sound 0x1B0 for type 0x1DD, 0x15B for types 0x1B6/0x1C2/0x1C3, else 0x146.
 * Suppressed entirely while camera mode word D_8007BE5C is nonzero
 * (left unnamed: its exact subsystem is unconfirmed).
 */
void handle_wanted_actor_spawn(WantedSpawnRequest *request) {
    SpawnActor *actor;
    s32 *spawnCounter;
    s32 soundId;
    s32 actorType;
    if (D_8007BE5C == 0) {
        actor = request->actor;
        spawnCounter = actor->spawnCounter;
        register_actor_spawn(actor, 0);
        actorType = request->actorType;
        if (actorType == 0x1DD) {
            soundId = 0x1B0;
        } else if (actorType == 0x1B6 || actorType == 0x1C2 || actorType == 0x1C3) {
            soundId = 0x15B;
        } else {
            soundId = 0x146;
        }
        play_sound(soundId, actor->position, 0);
        *spawnCounter += 1;
    }
}
