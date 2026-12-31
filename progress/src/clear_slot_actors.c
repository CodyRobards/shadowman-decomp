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

M2C_UNK call_effect_channel_handler(M2C_UNK, M2C_UNK);            /* extern */
M2C_UNK unload_first_slot_actor(s32);                         /* extern */
M2C_UNK unload_second_slot_actor(s32);                         /* extern */

/**
 * Clears both actor slots: notifies effect channel 4 with -0x2774, then unloads slot 0 and slot 1,
 * passing saveFlag through to each unloader to save alongside the slot's actor id for later restore.
 */
void clear_slot_actors(s32 saveFlag) {
    call_effect_channel_handler(4, -0x2774);
    unload_first_slot_actor(saveFlag);
    unload_second_slot_actor(saveFlag);
}

