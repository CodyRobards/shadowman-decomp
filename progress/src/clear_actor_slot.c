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

M2C_UNK set_slot_actor(M2C_UNK, s32);                /* extern */

/**
 * Clears one actor slot by calling set_slot_actor with actor id -1: the slot's effect channel is
 * released, any actor in the slot is retired, its model entry id is unloaded, and the slot record is
 * emptied.
 */
void clear_actor_slot(s32 slot) {
    set_slot_actor(-1, slot);
}

