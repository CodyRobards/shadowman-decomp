/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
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

M2C_UNK shatter_actor_into_fragments(void *);                      /* extern */
M2C_UNK dispatch_flagged_callbacks(M2C_UNK, M2C_UNK *);          /* extern */
extern M2C_UNK D_24F7E0;
extern s32 gWantedActorId;

/**
 * Shatters an actor into fragments. If the actor entry's id (+0x14) is
 * 0x1C5, it first sets gWantedActorId to 0x1A6 and dispatches
 * apply_wanted_actor_info (at D_24F7E0, flag mask 2) over the flagged
 * objects, so the wanted actor's info is recorded before this actor
 * breaks apart.
 */
void shatter_actor_and_apply_wanted_info(void *actorEntry) {
    if (M2C_FIELD(actorEntry, s16 *, 0x14) == 0x1C5) {
        gWantedActorId = 0x1A6;
        dispatch_flagged_callbacks(2, &D_24F7E0);
    }
    shatter_actor_into_fragments(actorEntry);
}
