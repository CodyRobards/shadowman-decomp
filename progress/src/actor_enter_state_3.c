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

M2C_UNK set_actor_state(M2C_UNK);                     /* extern */
extern void *gActor;

/**
 * Puts the current actor (gActor) into state 3: sets the actor byte at +0x51 to 3, clears bit 0 of the
 * flags word at +0x44, then calls set_actor_state(3) to store the state id (at +0x3B) and reset the
 * state timer. Called when an actor starts moving/attacking (move_actor, actor_try_start_attack).
 */
void actor_enter_state_3(void) {
    M2C_FIELD(gActor, s8 *, 0x51) = 3;
    M2C_FIELD(gActor, s32 *, 0x44) = (s32) (M2C_FIELD(gActor, s32 *, 0x44) & ~1);
    set_actor_state(3);
}

