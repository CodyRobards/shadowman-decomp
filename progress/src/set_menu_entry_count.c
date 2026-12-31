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

extern M2C_UNK gMenuEntries;

/**
 * Sets the count of every menu entry whose id matches: walks all 0x1E entries of gMenuEntries (32
 * bytes apart, advancing by 8 words) and, where the s16 id at +0 equals `entryId`, writes `count` into
 * the s16 at +6. init_menu_screen calls it with state values from get_state_value and bytes of
 * gRemainingInstanceCounts (and 0) to fill in the menu's entry counts at startup.
 */
void set_menu_entry_count(s32 entryId, s16 count) {
    M2C_UNK *entry;
    s32 index;

    index = 0;
    entry = &gMenuEntries;
    do {
        if (M2C_FIELD(entry, s16 *, 0) == entryId) {
            M2C_FIELD(entry, s16 *, 6) = count;
        }
        index += 1;
        entry += 8;
    } while (index < 0x1E);
}

