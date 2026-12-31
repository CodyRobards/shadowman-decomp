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

extern ShadowmanActorInfo gActorInfoTable;
void advance_actor_sequence(ShadowmanActorEntry *actorEntry);

/**
 * Actor behaviour handler (dispatched through a table, no direct callers)
 * that resets an actor entry: it advances the actor sequence, clears
 * bit 0 of the entity's flags word (+0x7E, the same flag cleared by
 * advance_actor_sequence_on_contact), zeroes the actor id, and points
 * the entry's info pointer back at the base of gActorInfoTable.
 */
void reset_actor_and_advance_sequence(ShadowmanActorEntry *actorEntry) {
    ShadowmanActorEntity *entity;

    advance_actor_sequence(actorEntry);
    entity = actorEntry->entity;
    entity->flags &= 0xFFFE;
    actorEntry->actorId = 0;
    actorEntry->info = &gActorInfoTable;
}
