extern char gObjectTypeTable[];
extern char D_80045C68[];
void spawn_actor(void *, void *, s32, s32, s32, s32);

/* A spawn request: the object type plus the parameter bytes that follow. */
typedef struct { s32 pad; s32 type; char params[1]; } Request;

/* One entry of the per-type object table (16 bytes); the spawned actor
 * for that type is kept at +8. */
typedef struct { char pad[8]; void *actor; char tail[8]; } ObjectTypeEntry;

/* The parts of a spawned actor this handler touches: its AI block at
 * +0x6C and its task at +0x88 (see spawn_actor). */
typedef struct {
    unsigned char pad0[0x6C];
    void *ai;
    unsigned char pad70[0x18];
    void *task;
} SpawnedActor;

typedef struct {
    unsigned char pad0[0x18];
    s32 state;
} ActorTask;

typedef struct {
    unsigned char pad0[0x44];
    s32 flags;
} ActorAi;

/**
 * Handle a spawn request: spawn the actor kind mapped from the request
 * type (types 3, 5, 18, 13, 15 and 6 each spawn a fixed kind at the
 * default position), then take the actor registered for the type and, if
 * its task state is 1, clear flag 0x10 on its AI flags. Returns a pointer
 * to the request's parameter bytes.
 */
void *spawn_actor_from_request(Request *request)
{
    void *actor;
    void *ai;
    s32 aiFlags;
    switch (request->type) {
        case 3: spawn_actor(D_80045C68,D_80045C68,0x1D,0,0,0); break;
        case 5: spawn_actor(D_80045C68,D_80045C68,0x1E,0,0,0); break;
        case 18: spawn_actor(D_80045C68,D_80045C68,0x39,0,0,0); break;
        case 13: spawn_actor(D_80045C68,D_80045C68,0x35,0,0,0); break;
        case 15: spawn_actor(D_80045C68,D_80045C68,7,0,0,0); break;
        case 6: spawn_actor(D_80045C68,D_80045C68,0x1F,0,0,0); break;
    }
    actor = ((ObjectTypeEntry *)gObjectTypeTable)[request->type].actor;
    if (actor && ((ActorTask *)((SpawnedActor *)actor)->task)->state == 1) {
        ai = ((SpawnedActor *)actor)->ai;
        aiFlags = ((ActorAi *)ai)->flags;
        if (aiFlags & 0x10) {
            ((ActorAi *)ai)->flags = aiFlags ^ 0x10;
        }
    }
    return request->params;
}
