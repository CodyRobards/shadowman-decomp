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

M2C_UNK clear_actor_slot(M2C_UNK);                     /* extern */
M2C_UNK call_effect_channel_handler(M2C_UNK, M2C_UNK);            /* extern */

/**
 * Fires effect channel 4's handler with value -10000 (call_effect_channel_handler), then clears actor
 * slot 1 with clear_actor_slot(1), i.e. set_slot_actor(-1, 1). Its neighbour reset_effect_channel4_and_actor_slot0 is the same
 * pair of steps with slot 0; neither has direct callers, so both are reached through a table in the
 * camera unit.
 */
void trigger_effect_channel4_and_clear_actor_slot1(void) {
    call_effect_channel_handler(4, -0x2710);
    clear_actor_slot(1);
}

