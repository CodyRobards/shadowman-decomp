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

s32 set_state_if_anim_done(u8);                              /* extern */
M2C_UNK trigger_actor_reaction_once();                            /* extern */
extern void *gActor;

/**
 * Starts the current actor's reaction (trigger_actor_reaction_once) when forced (force == -1, as
 * apply_actor_damage passes) or when the actor's current state at gActor+0x3B has finished its
 * animation (set_state_if_anim_done returns 1); otherwise does nothing. Called from apply_actor_damage
 * and play_actor_state_animation.
 */
void start_actor_reaction(s32 force) {
    if ((force == -1) || ((set_state_if_anim_done(M2C_FIELD(gActor, u8 *, 0x3B)) & 0xFF) == 1)) {
        trigger_actor_reaction_once();
    }
}

