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

extern char gObjectTypeTable[];

/* One entry (0x14 bytes) of the per-object-type table at
 * gObjectTypeTable; the spawned actor for that type is kept at +8
 * (the same layout spawn_actor_from_request indexes). */
typedef struct {
    char pad[8];
    ShadowmanActorEntity *actor;
    char tail[8];
} ObjectTypeTableEntry;

/* Stream request for this handler: the object type selects the spawned
 * actor, mode (+0x0A) is the behaviour/mode id written into that actor,
 * and the parameter bytes follow at +0x0C (the pointer returned). */
typedef struct {
    s32 pad00;
    s32 objectType;
    u8 pad08[2];
    u16 mode;
    u8 params[1];
} ActorModeRequest;

/**
 * Apply a stream request to a spawned actor: look the actor up in
 * gObjectTypeTable by the request's object type and store the request's
 * mode id into the actor's mode field at +0x7A. Returns a pointer to
 * the parameter bytes after the 0xC-byte request header, so stream
 * readers can continue from there.
 */
void *set_spawned_actor_mode_from_request(ActorModeRequest *request) {
    ShadowmanActorEntity *actor;

    actor = ((ObjectTypeTableEntry *)gObjectTypeTable)[request->objectType].actor;
    actor->mode = request->mode;
    return request->params;
}
