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

s32 flag_is_set(M2C_UNK);                         /* extern */

/**
 * When global flag 0xA4 is set, advances the entry's actor behaviour to phase 1. The actor node is at
 * entry+8 (the standard actor-entry layout), its behaviour state pointer is at actor+0x6C, and the
 * state's first word (phase) is set to 1 if it is not already 1. Called through a behaviour pointer
 * table; does nothing while the flag is clear. The M2C_FIELD offsets are kept because that is the
 * shape that matches.
 */
void set_actor_state_to_1_if_flag_a4_set(void *entry) {
    s32 *phase;

    if (flag_is_set(0xA4) != 0) {
        phase = M2C_FIELD(M2C_FIELD(entry, void **, 8), s32 **, 0x6C);
        if (*phase != 1) {
            *phase = 1;
        }
    }
}

