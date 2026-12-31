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

M2C_UNK free_texture_heap_slots_for_owner(s32);                         /* extern */

/**
 * Walks count entries (0x18 bytes apart, starting 0x10 bytes into the table) and frees the
 * texture-heap slots for each entry's owner, using the entry's alternate field when flag bit 0 is set
 * and skipping entries with flag bits 0x6 set. Unless flag bit 0x8 is set, each occupied entry's two
 * fields are then cleared.
 */
void free_texture_entries(void *table, s32 count) {
    s32 owner;
    s32 index;
    u16 flags;
    void *cursor;

    index = 0;
    if (count > 0) {
        cursor = (char *) table + 0x10;
        __repair_rows: {
            owner = M2C_FIELD(cursor, s32 *, 0);
            if (owner != 0) {
                flags = M2C_FIELD(cursor, u16 *, -2);
                if (!(flags & 6)) {
                    if (flags & 1) {
                        owner = M2C_FIELD(cursor, s32 *, 4);
                    }
                    free_texture_heap_slots_for_owner(owner);
                }
                index += 1;
                if (!(M2C_FIELD(cursor, u16 *, -2) & 8)) {
                    M2C_FIELD(cursor, s32 *, 4) = 0;
                    M2C_FIELD(cursor, s32 *, 0) = 0;
                }
            } else {
                index += 1;
            }
            cursor += 0x18;
        }
if (index < count) goto __repair_rows;
    }
}
