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

void set_current_actor(void *);
void restore_current_actor(void);
s32 force_play_actor_anim(s32, s32);
extern ShadowmanActorNode *gActor;

/**
 * Table-dispatched actor callback (no direct callers; the incoming
 * actor body pointer in $a0 is passed through to set_current_actor).
 * Binds it as the current actor, force-plays animation 4 on it, sets
 * bits 0x20088 in flags44 (+0x44) and bit 0x10 in flags48 (+0x48),
 * then restores the previously current actor.
 */
void actor_start_anim4(void *actorBody) {
    set_current_actor(actorBody);
    force_play_actor_anim(4, 0);
    gActor->flags44 |= 0x20088;
    gActor->flags48 |= 0x10;
    restore_current_actor();
}
