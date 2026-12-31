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

M2C_UNK activate_first_entry_of_type(s32);                         /* extern */

/**
 * One step of a walk over 8-byte records: activates the first table
 * entry of the type stored at cursor+4 (activate_first_entry_of_type),
 * then returns cursor+8 so the caller can step to the next record.
 * The activate call's result is discarded. Reached through a table.
 */
void *activate_cursor_entry_type_and_advance(const void *cursor) {
    activate_first_entry_of_type(M2C_FIELD(cursor, const s32 *, 4));
    return cursor + 8;
}
