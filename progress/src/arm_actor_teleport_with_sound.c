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

s32 play_sound_at(s32, M2C_UNK, M2C_UNK);           /* extern */
M2C_UNK set_current_actor();                            /* extern */
M2C_UNK restore_current_actor();                            /* extern */
extern s32 gBody;
extern void *gActor;

/**
 * Arm the current actor for its teleport behaviour and start its sound:
 * clear teleportHome, set flags44 bits 0x20088, then restore teleportHome
 * to 1 when the actor's mode byte is 1. Plays the positional sound at the
 * body position (gBody + 0x24) and stores the returned handle in the
 * actor's soundHandle field before restoring the previous actor.
 * The actor is reached through &gActor each time (actorSlot), as in the
 * original: set_current_actor reloads gActor, so the field accesses must
 * re-read *actorSlot rather than hold the actor pointer in a register.
 */
void arm_actor_teleport_with_sound(void) {
    ShadowmanActorNode **actorSlot;
    s32 mode;

    set_current_actor();
    actorSlot = (ShadowmanActorNode **)&gActor;
    (*actorSlot)->teleportHome = 0;
    (*actorSlot)->flags44 |= 0x20088;
    mode = (*actorSlot)->mode;
    if (mode == 1) {
        (*actorSlot)->teleportHome = (u16)mode;
    }
    (*actorSlot)->soundHandle = play_sound_at(gBody + 0x24, 0x7F, -1);
    restore_current_actor();
}
