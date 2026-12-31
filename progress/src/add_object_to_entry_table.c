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

extern M2C_UNK gEntryTable;

/**
 * Registers an object in the collected-entry table: scans the 20 entries (8 bytes each) for the first
 * whose object word (+4) is zero, then stores the object there and bitIndex in the preceding word
 * (+0). collect_entry later finds the entry by that object pointer to set its collected bit. Does
 * nothing if the table is full. Called when spawning/configuring a particle that can be collected.
 */
void add_object_to_entry_table(s32 object, s32 bitIndex) {
    M2C_UNK *entry;
    s32 index;

    index = 0;
    entry = &gEntryTable;
loop_1:
    index += 1;
    if (M2C_FIELD(entry, s32 *, 4) == 0) {
        M2C_FIELD(entry, s32 *, 4) = object;
        M2C_FIELD(entry, s32 *, 0) = bitIndex;
        return;
    }
    entry += 2;
    if (index >= 0x14) {
        return;
    }
    goto loop_1;
}

