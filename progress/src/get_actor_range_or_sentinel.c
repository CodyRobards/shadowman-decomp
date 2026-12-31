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

extern void *gActor;

/**
 * Returns distance when the current actor has a usable range (gActor+0x80) that is not the sentinel
 * float at 0x213FD4 and is less than distance squared; otherwise returns that sentinel. Callers pass a
 * candidate range/distance and test the result against their own sentinel constant to decide whether
 * the actor is in range (attack, aim and camera-shake range checks).
 */
f32 get_actor_range_or_sentinel(f32 distance) {
    f32 sentinel;
    f32 actorRange;
    f32 result;

    sentinel = *(f32 *)0x213FD4;
    actorRange = M2C_FIELD(gActor, f32 *, 0x80);
    result = distance;
    if (actorRange != sentinel) {
        if (!(actorRange < (result * result))) {
            return (*(f32 *)0x213FD4);
        }
        /* Duplicate return node #4. Try simplifying control flow for better match */
        return result;
    }
    result = sentinel;
    return result;
}

