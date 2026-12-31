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

extern f32 gSlotRestoreFloat;

/**
 * Sets the slot-restore float gSlotRestoreFloat (0x8003B688) to its default value, loaded from the ROM
 * float constant at 0x217F40. Sibling clear_slot_restore_float_and_restore_actors instead zeroes it
 * and restores both actor slots; this handler is reached through a table (no direct callers).
 */
void set_slot_restore_float_to_default(void) {
    gSlotRestoreFloat = *(f32 *)0x217F40;
}

