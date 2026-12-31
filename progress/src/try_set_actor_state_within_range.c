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

void set_actor_state(u8);
f32 get_actor_range_or_sentinel(f32);
extern void *gActor;

/* The actor byte at +0x3C (between stateId at +0x3B and field3D at +0x3D in
 * SetActorStateActor): when it is 2, try_set_actor_state_within_range does
 * not switch state. Its fuller name is not known beyond that. */
typedef struct {
    u8 pad00[0x3C];
    u8 field3C;
} ActorStateGate;

/**
 * Switches the current actor (gActor) to a new state when it is in range:
 * the byte at actor+0x3C must not be 2, and get_actor_range_or_sentinel must
 * return nonzero for rangeLimit (it returns its argument when the actor's
 * +0x80 float is below rangeLimit squared, else a ROM sentinel).
 */
void try_set_actor_state_within_range(f32 rangeLimit, s32 newState) {
    if (((ActorStateGate *)gActor)->field3C != 2 && get_actor_range_or_sentinel(rangeLimit) != 0.0f) {
        set_actor_state(newState & 0xFF);
    }
}
