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

M2C_UNK handle_wanted_actor_spawn();                            /* extern */
extern s32 gWantedActorId;

/**
 * If the spawn request's actor type id (the s16 at +0x14, actorType in WantedSpawnRequest as used by
 * handle_wanted_actor_spawn) equals the currently wanted actor id gWantedActorId, handles the spawn by
 * calling handle_wanted_actor_spawn with no arguments (the request is left in place for it); otherwise
 * does nothing. Reached through a pointer/table rather than a direct call.
 */
void spawn_wanted_actor_if_match(void *request) {
    if (M2C_FIELD(request, s16 *, 0x14) == gWantedActorId) {
        handle_wanted_actor_spawn();
    }
}

