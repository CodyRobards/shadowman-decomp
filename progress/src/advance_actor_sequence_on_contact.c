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

M2C_UNK advance_actor_sequence();                            /* extern */
extern void *gEffectContactOwner;

/**
 * Contact callback: when the contacting effect/object (gEffectContactOwner,
 * set by run_contact_callback) has mode 3 at +0x52, clear bit 0 of the
 * actor node's flags (+0x7E, reached through the entry's +8 pointer) and
 * advance the actor's sequence with advance_actor_sequence. Otherwise
 * do nothing.
 */
void advance_actor_sequence_on_contact(void *actorEntry) {
    void *actor;

    if ((gEffectContactOwner != NULL) && (M2C_FIELD(gEffectContactOwner, s16 *, 0x52) == 3)) {
        actor = M2C_FIELD(actorEntry, void **, 8);
        M2C_FIELD(actor, u16 *, 0x7E) = (u16) (M2C_FIELD(actor, u16 *, 0x7E) & 0xFFFE);
        advance_actor_sequence(actorEntry);
    }
}
