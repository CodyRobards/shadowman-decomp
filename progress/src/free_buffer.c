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

extern s32 gDisplayListRemainingUnits;
extern s32 gDisplayListCursor;

/**
 * Rewinds the display-list cursor to new_cursor and returns the freed space to the remaining-units
 * count, (old_cursor - new_cursor) / 8 units.
 */
void free_buffer(s32 new_cursor) {
    s32 old_cursor;

    old_cursor = gDisplayListCursor;
    gDisplayListCursor = new_cursor;
    gDisplayListRemainingUnits += (s32) (old_cursor - new_cursor) >> 3;
}

